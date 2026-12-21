import unittest

try:
    from compact_words import translate
except ModuleNotFoundError:
    from tools.compact_words import translate


class CompactWordsTests(unittest.TestCase):
    def test_division_is_eager_and_guards_both_cases(self):
        for op, word in [('sdiv_or', 'quotient'), ('smod_or', 'remainder')]:
            text = 'fn misleading_name (i i i) -> i = (' + op + ' $0 $1 $2)'
            result, = translate(text)
            self.assertEqual(result['source'], text)
            self.assertEqual((result['name'], result['kind'], result['line']),
                             ('misleading_name', 'fn', 1))
            for fragment in ['zero', '−2^63', '−1', 'third argument', 'all three', 'toward zero', word]:
                self.assertIn(fragment, result['summary'])
            self.assertNotIn('misleading_name', result['summary'])

    def test_preserves_physical_lines_and_arguments(self):
        text = '; preamble\r\n\r\nfn safe (i i) -> i\r\n  ? (> $1 0)\r\n  ! (>= $r 1)\r\n  = (if (< $0 0)\r\n    1\r\n    ; leave it alone\r\n    $0)\r\n\r\ntest check = (assert (== (@safe 1 1) 1))'
        one, two = translate(text)
        self.assertEqual(one['source'], text[text.index('fn '):text.index('\r\n\r\ntest')])
        self.assertEqual([v['line'] for v in one['steps']], [3, 4, 5, 6, 7, 9])
        for v in one['steps']:
            self.assertEqual(v['source'], text.splitlines()[v['line']-1])
        words = ' '.join(v['english'] for v in one['steps'])
        for fragment in ['before entry', 'on return', 'If true', 'If false']:
            self.assertIn(fragment, words)
        self.assertEqual((two['kind'], two['line'], two['calls']), ('test', 11, ['safe']))
        self.assertIn('1 assertion', two['summary'])
        self.assertNotIn('passed', two['summary'])

    def test_quotes_comments_and_offsets(self):
        text = ('; fn fake (i) = 0\nfn msg() -> S : "hello ; \\"@not_a_call\\"\n'
                'fn example () = 1" ; @hidden\nfn x(I)->I:(@id[i] $0)')
        a, b = translate(text)
        self.assertEqual(a['calls'], [])
        self.assertIn('hello ;', a['summary'])
        self.assertIn('fn example', a['source'])
        self.assertEqual(b['calls'], ['id'])
        self.assertEqual(b['line'], 4)

    def test_multiple_definitions_on_one_line(self):
        a, b = translate('fn x(I)->I:$0 fn y(I)->I:(sadd $0 1)')
        self.assertEqual(a['source'], 'fn x(I)->I:$0')
        self.assertEqual(b['source'], 'fn y(I)->I:(sadd $0 1)')
        self.assertEqual((a['line'], b['line']), (1, 1))

    def test_named_and_positional_generics(self):
        a, b = translate("fn swap [A B] ((* A B)) -> (* B A) = (tup (.1 $0) (.0 $0))\n"
                         "fn fst_db((* '0 '1))->'0:(.0 $0)")
        self.assertIn('Type parameters are A, B.', a['steps'][0]['english'])
        self.assertNotIn('Boolean', a['steps'][0]['english'])
        self.assertIn('second field', a['summary'])
        self.assertIn("'0, '1", b['steps'][0]['english'])

    def test_collections_calls_and_scan(self):
        a, b = translate('fn aggregate (i i) -> i =\n  (fold\n'
                         '    (map (filter (range $0 $1) @keep) @square)\n    0\n    @add)\n'
                         'fn triangle(I)->[I]:(|> (tabulate $0 @next) (scan 0 @add))')
        self.assertEqual(a['calls'], ['keep', 'square', 'add'])
        self.assertEqual([x['line'] for x in a['steps']], [1, 2, 3, 4, 5])
        for fragment in ['wraparound', 'nonpositive', 'keep', 'square', 'running value']:
            self.assertIn(fragment, a['summary'])
        self.assertIn('excluding the initial value', b['summary'])
        self.assertEqual(b['calls'], ['next', 'add'])

    def test_contracts_propagation_and_pipeline(self):
        f, = translate('fn inc(I)->R<S,I> ! (match $r ((_) true) ((v) (> v 0))) :\n'
                       '  (|> (@step $0)? (+ 1) ok)')
        self.assertIn('return early', f['summary'])
        self.assertIn('sum of the previous result and 1', f['summary'])
        self.assertIn('variant 1', f['steps'][0]['english'])
        self.assertEqual(f['calls'], ['step'])

    def test_match_and_recursive_fold(self):
        a, b = translate('adt Expr = Lit(I) | Neg(Expr)\n'
                         'fn f(Expr)->I:(cata $0 0 ((Lit x) x) ((Neg z) (ssub 0 z)))\n'
                         'adt Result [T E] = Err(E) | Ok(T)\n'
                         'fn g((Result i i))->i:(match $0 ((Err _) 0) ((Ok x) x))')
        self.assertIn('leaves up', a['summary'])
        self.assertIn('Neg (z)', a['summary'])
        self.assertIn('Err (ignored)', b['summary'])

    def test_unsupported_is_explicit(self):
        a, b = translate('fn f(i)->i:(cfg (b0))\nfn bad(i)->i:(sdiv_or $0 1)')
        for x in (a, b):
            self.assertIn('Unsupported', x['summary'])
            self.assertIn('Unsupported', x['steps'][0]['english'])

    def test_unknown_step_is_located_and_not_executed(self):
        trial, = translate('test inquiry = (do\n (assert true)\n (unsupported_opcode "xyz"))')
        self.assertIn('line 3', trial['summary'])
        self.assertIn('Unsupported', trial['steps'][-1]['english'])

    def test_malformed_input(self):
        for broken in ('fn x() = (assert', 'fn x() = "no closing quote', 'fn x() = [1)',
                       'fn x() =', 'fn x() = "xyz', 'fn x() = b"xy"'):
            with self.subTest(broken=broken), self.assertRaisesRegex(ValueError, 'Line 1'):
                translate(broken)


if __name__ == '__main__':
    unittest.main()
