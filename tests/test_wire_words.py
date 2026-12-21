"""Tests for the plain-language reading of original, unnumbered wire rows."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))

from correspondence import OPS
from wire_words import instruction, terminator


def operand(x):
    if isinstance(x, str):
        if x[0] == '%':
            return f'value {x}'
        if x[0] == '^':
            return f'slot {x[1:]}'
        if x == '$0':
            return 'the input number'
    elif x is None:
        return 'unit'
    elif isinstance(x, int):
        return str(x).lower()
    raise AssertionError(f'Unexpected operand {x!r}')


def describe(op, *args):
    return instruction([20, op, *args], lambda ref: f'target {ref}', operand)


class WireWordsTests(unittest.TestCase):
    def test_profile_coverage(self):
        samples = {'o': '%1', 'n': 1, 't': {'sum': ['unit', 'i64']},
                   's': 'abc', 'h': '0001', 'c': '@f', '*': '^0'}
        for op, (_, fields) in OPS.items():
            with self.subTest(op=op):
                text = describe(op, *(samples[f] for f in fields))
                self.assertIn('%20', text)
                self.assertTrue(text.endswith('.'))
                self.assertEqual(len(text.splitlines()), 1)
                if 'o' in fields:
                    self.assertIn('value %1', text)
                if '*' in fields:
                    self.assertIn('slot 0', text)

    def test_arithmetic(self):
        self.assertIn('Subtract 2 from the input number', describe('sub', '$0', 2))
        for op in ('add', 'sub', 'mul'):
            self.assertIn('overflow', describe(op, '%0', 2))
            self.assertIn('wrap modulo 2^64', describe('w' + op, '%0', 2))
        self.assertIn('overflow', describe('neg', '$0'))
        for op, result in [('div', 'quotient'), ('mod', 'remainder')]:
            text = describe(op, -9, 2)
            for phrase in ('Divide -9 by 2', 'toward zero', 'save the ' + result,
                           'zero divisor', '-2^63 divided by -1'):
                self.assertIn(phrase, text)

    def test_bit_operations(self):
        for width in (7, 8, 32):
            self.assertIn(f'lowest {width} bits', describe('bit_and', '$0', (1 << width) - 1))
        self.assertIn('Set bit 7', describe('bit_or', '%3', 128))
        self.assertIn('Flip bit 7', describe('bit_xor', '%3', 128))
        self.assertIn('both value %0 and slot 1', describe('bit_and', '%0', '^1'))
        self.assertIn('left by 1 bit (65 modulo 64)', describe('shl', '$0', 65))
        self.assertIn('low 64 bits', describe('shl', '$0', 3))
        self.assertIn('right by 63 bits', describe('shr', '$0', -1))
        self.assertIn('sign bit', describe('shr', '$0', 7))
        self.assertIn('zeros', describe('ushr', '$0', 7))
        self.assertIn('low six bits of value %6', describe('shr', '$0', '%6'))

    def test_constants_and_types(self):
        self.assertIn(r'"a\n\"b"', describe('const_str', 'a\n"b'))
        self.assertIn('empty byte sequence', describe('const_bytes', ''))
        self.assertIn('00 ab ff', describe('const_bytes', '00ABff'))
        self.assertIn('00 through ff', describe('const_bytes', bytes(range(256)).hex()))
        self.assertIn('unit value', describe('tup'))
        self.assertIn('field 0 of slot 2', describe('proj', 0, '^2'))
        self.assertIn('tag 1', describe('inj', 1, {'sum': ['unit', 'i64']}, 42))
        self.assertIn('type pool entry 4', describe('list_new', 4))
        self.assertIn('tuple of 2 fields', describe('list_of', {'tuple': ['str', 'i64']}, '%3'))
        self.assertIn('list of elements', describe('list_new', {'list': 'str'}))
        self.assertIn('key-value map', describe('list_new', {'map': ['i64', 'bool']}))

    def test_optional_results_and_new_collections(self):
        for op in ('bytes_slice', 'str_slice'):
            text = describe(op, '%1', 3, 5)
            self.assertIn('byte offset 3 up to but excluding 5', text)
            self.assertEqual('UTF-8' in text, op == 'str_slice')
        for op, args in [('bytes_slice', (1, 2)), ('str_slice', (1, 2)), ('byte_at', (1,)),
                         ('bytes_to_str', ()), ('list_get', (1,)), ('list_set', (1, 10)),
                         ('map_get', (1,))]:
            text = describe(op, '%3', *args)
            self.assertIn('Some', text)
            self.assertIn('None', text)
        for op, args in [('list_set', (1, 10)), ('list_push', (10,)),
                         ('map_put', (1, 10)), ('map_del', (1,))]:
            self.assertIn('a copy of value %4', describe(op, '%4', *args))
        self.assertIn('ascending order', describe('map_keys', '%0'))

    def test_calls(self):
        self.assertEqual(describe('call_self', '$0'), describe('call', '@self', '$0'))
        self.assertIn('target @self with no arguments', describe('call_self'))
        self.assertIn('target @helper with slot 1 and value %3', describe('call', '@helper', '^1', '%3'))
        ref = '#' + 'be' * 32
        self.assertIn('target ' + ref, describe('call', ref))

    def test_stop_reasons(self):
        for op, args in [('emit', ('%2',)), ('clock_now', ()), ('rand_i64', ()),
                         ('fs_read', ('%3',)), ('net_call', ('%4', '%2'))]:
            text = describe(op, *args)
            self.assertIn('pure recorder', text)
            self.assertIn('E_CAPABILITY before writing %20', text)
        self.assertIn('E_TEST_ASSERT', describe('assert', False))
        self.assertIn('E_HOLE_REACHED', describe('hole', 4, 'str', '%3'))
        self.assertIn(r'E_TRAP for the reason "x\ny"', terminator(['trap', 'x\ny'], operand))

    def test_transfers(self):
        self.assertEqual(terminator(['ret', None], operand), 'Return unit from this region.')
        self.assertEqual(terminator(['jmp', [2, '^1', '^0']], operand),
                         'Go to B2 with slot 1 in slot 0 and slot 0 in slot 1.')
        self.assertEqual(terminator(['br', '%3', [1, 10], [2]], operand),
                         'Go to B1 with 10 in slot 0 if value %3 is true, or to B2 if it is false.')
        match = terminator(['match', '%1', [[4], [7, 6, '%8']]], operand)
        self.assertIn('B4 with the payload in slot 0 for tag 0', match)
        self.assertIn('B7 with the payload in slot 0, 6 in slot 1, and value %8 in slot 2 for tag 1', match)

    def test_reject_unknown_forms(self):
        for op, args in [('unknown', ()), ('clock_now', (3,)), ('net_call', (1,)), ('list_new', (2, 3))]:
            with self.assertRaises(ValueError):
                describe(op, *args)
        for row in (['match', '%3', []], ['unknown', True]):
            with self.assertRaises(ValueError):
                terminator(row, operand)


if __name__ == '__main__':
    unittest.main()
