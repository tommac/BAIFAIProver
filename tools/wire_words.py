"""Plain-language reading of BAIFAI v2 wire instructions and region exits.

Use the original JSON rows. The caller supplies names for operands and calls,
and handles presentation escaping. Type descriptions summarize shape. The
original wire row remains the source for exact nested types and register IDs.
"""
import json


def _quote(text):
    # Keep literal newlines and quotes distinct from our own text.
    return json.dumps(text, ensure_ascii=False)


def _type(t):
    if type(t) is int:
        return f'type pool entry {t}'
    if isinstance(t, str):
        return {'unit': 'unit', 'bool': 'Boolean', 'i64': 'signed 64-bit integer',
                'bytes': 'byte sequence', 'str': 'text'}[t]
    if 'tuple' in t:
        n = len(t['tuple'])
        return f'tuple of {n} fields' if n else 'unit'
    if 'sum' in t:
        return f'choice of {len(t["sum"])} variants'
    if 'list' in t:
        return f'list of elements of type {_type(t["list"])}'
    if 'map' in t:
        return 'key-value map'
    raise ValueError('unknown wire type')


def _join(words, conjunction='and'):
    if len(words) < 3:
        return f' {conjunction} '.join(words)
    return ', '.join(words[:-1]) + f', {conjunction} ' + words[-1]


def _bits(op, a, b, operand):
    left, right = operand(a), operand(b)
    if type(b) is int and b > 0:
        if op == 'bit_and' and b & (b + 1) == 0:
            bits = 'lowest bit' if b == 1 else f'lowest {b.bit_length()} bits'
            return f'Keep only the {bits} of {left} (mask {right})'
        if b & (b - 1) == 0:
            action = {'bit_and': 'Keep only', 'bit_or': 'Set', 'bit_xor': 'Flip'}[op]
            return f'{action} bit {b.bit_length()-1} of {left} (mask {right}, counting from zero)'
    rule = {'bit_and': 'both', 'bit_or': 'at least one of', 'bit_xor': 'exactly one of'}[op]
    return f'Keep each bit set in {rule} {left} and {right}'


def _shift(op, a, b, operand):
    count = operand(b)
    if type(b) is int:
        n = b % 64
        amount = f'{count} bit' if n == 1 else f'{count} bits'
        if b != n:
            amount = f'{n} bit' + ('s' if n != 1 else '') + f' ({count} modulo 64)'
    else:
        amount = f'the count in the low six bits of {count}'
    if op == 'shl':
        return f'Shift {operand(a)} left by {amount} with zero fill, keep only the low 64 bits'
    fill = 'copies of the sign bit' if op == 'shr' else 'zeros'
    return f'Shift {operand(a)} right by {amount} with {fill} filling the vacated bits'


def instruction(ins, resolve, operand) -> str:
    """Describe a supported [destination, operation, ...] in its original naming."""
    dest, op, *args = ins
    out = f'%{dest}'

    def save(action):
        return f'{action} and save the result in {out}.'

    if op == 'const_str':
        text, = args
        return f'Save the text {_quote(text)} in {out}.'
    if op == 'const_bytes':
        raw, = args
        data = bytes.fromhex(raw)
        if not data:
            return f'Save an empty byte sequence in {out}.'
        if data == bytes(range(256)):
            return f'Save the 256 bytes from 00 through ff in hexadecimal order in {out}.'
        unit = 'byte' if len(data) == 1 else 'bytes'
        return f'Save the hexadecimal {unit} {data.hex(" ")} in {out}.'
    if op == 'copy':
        value, = args
        return f'Copy {operand(value)} into {out}.'

    if op in ('add', 'sub', 'mul', 'neg', 'wadd', 'wsub', 'wmul'):
        if op == 'neg':
            value, = args
            action = f'Negate {operand(value)}'
        else:
            a, b = map(operand, args)
            action = {'add': f'Add {a} and {b}', 'sub': f'Subtract {b} from {a}',
                      'mul': f'Multiply {a} by {b}'}[op.lstrip('w')]
        if op.startswith('w'):
            return f'{action}, wrap modulo 2^64 and save the signed result in {out}.'
        return f'{action} and save the result in {out}, stopping on signed 64-bit overflow.'
    if op in ('div', 'mod'):
        a, b = map(operand, args)
        part = 'quotient' if op == 'div' else 'remainder'
        return (f'Divide {a} by {b} with the quotient rounded toward zero and save the {part} '
                f'in {out} (stop on a zero divisor or on -2^63 divided by -1).')
    if op in ('bit_and', 'bit_or', 'bit_xor'):
        a, b = args
        return save(_bits(op, a, b, operand))
    if op in ('shl', 'shr', 'ushr'):
        a, b = args
        return save(_shift(op, a, b, operand))

    comparisons = {'eq': 'equals', 'ne': 'differs from', 'lt': 'is less than',
                   'le': 'is at most', 'gt': 'is greater than', 'ge': 'is at least'}
    if op in comparisons:
        a, b = map(operand, args)
        return f'Save whether {a} {comparisons[op]} {b} in {out}.'
    if op == 'not':
        a, = map(operand, args)
        return f'Save the Boolean opposite of {a} in {out}.'
    if op in ('and', 'or'):
        a, b = map(operand, args)
        condition = f'both {a} and {b} are true' if op == 'and' else f'at least one of {a} and {b} is true'
        return f'Save whether {condition} in {out}.'
    if op == 'sel':
        flag, yes, no = map(operand, args)
        return f'Save {yes} in {out} if {flag} is true, or {no} if it is false.'

    if op == 'tup':
        if not args:
            return f'Save the unit value in {out}.'
        return f'Save the ordered tuple ({", ".join(map(operand, args))}) in {out}.'
    if op == 'proj':
        index, value = args
        return f'Copy field {index} of {operand(value)} into {out}, counting fields from zero.'
    if op == 'inj':
        index, typ, value = args
        return f'Save {operand(value)} with tag {index} in {out} ({_type(typ)}).'

    if op in ('str_len', 'bytes_len'):
        value, = map(operand, args)
        unit = 'UTF-8 bytes' if op == 'str_len' else 'bytes'
        return f'Count the {unit} in {value} and save the count in {out}.'
    if op in ('str_concat', 'bytes_concat'):
        a, b = map(operand, args)
        kind = 'text' if op == 'str_concat' else 'byte sequence'
        return f'Append {b} to {a} and save the combined {kind} in {out}.'
    if op in ('str_slice', 'bytes_slice'):
        value, start, end = map(operand, args)
        kind = 'text' if op == 'str_slice' else 'bytes'
        bad = 'invalid bounds or a split UTF-8 character' if op == 'str_slice' else 'invalid bounds'
        return (f'Save Some containing the {kind} of {value} from byte offset {start} up to '
                f'but excluding {end} in {out}, or None for {bad}.')
    if op == 'byte_at':
        value, index = map(operand, args)
        return (f'Save Some containing the byte at offset {index} in {value} as a number '
                f'from 0 to 255 in {out}, or None if out of range.')
    if op == 'str_to_bytes':
        value, = map(operand, args)
        return f'Encode {value} as UTF-8 and save the bytes in {out}.'
    if op == 'bytes_to_str':
        value, = map(operand, args)
        return f'Decode {value} as UTF-8 and save Some containing the text in {out}, or None for invalid UTF-8.'

    if op in ('list_new', 'list_of'):
        typ, *items = args
        if op == 'list_new' and items:
            raise ValueError('list_new expects only an element type')
        content = f'the list [{", ".join(map(operand, items))}]' if items else 'an empty list'
        return f'Save {content} in {out} (element type {_type(typ)}).'
    if op in ('list_len', 'map_len'):
        value, = map(operand, args)
        what = 'elements' if op == 'list_len' else 'entries'
        return f'Count the {what} in {value} and save the count in {out}.'
    if op == 'list_push':
        value, item = map(operand, args)
        return f'Append {item} to a copy of {value} and save the new list in {out}.'
    if op == 'list_get':
        value, index = map(operand, args)
        return (f'Save Some containing the element at zero-based index {index} of {value} '
                f'in {out}, or None if out of range.')
    if op == 'list_set':
        value, index, item = map(operand, args)
        return (f'Replace the element at zero-based index {index} in a copy of {value} with {item} and save Some '
                f'containing the new list in {out}, or None if out of range.')
    if op == 'map_new':
        key, value = args
        return f'Save an empty map in {out} (key type {_type(key)}, value type {_type(value)}).'
    if op == 'map_get':
        value, key = map(operand, args)
        return f'Look up key {key} in {value} and save Some containing its value in {out}, or None if absent.'
    if op == 'map_put':
        value, key, item = map(operand, args)
        return f'Set key {key} to {item} in a copy of {value} and save the new map in {out}.'
    if op == 'map_del':
        value, key = map(operand, args)
        return f'Remove key {key} if present in a copy of {value} and save the resulting map in {out}.'
    if op == 'map_keys':
        value, = map(operand, args)
        return f'Save the keys of {value} as a list in ascending order in {out}.'

    if op in ('call', 'call_self'):
        if op == 'call':
            ref, *args = args
        else:
            ref = '@self'
        inputs = _join(list(map(operand, args))) or 'no arguments'
        return f'Call {resolve(ref)} with {inputs} and save its return value in {out}.'
    if op == 'assert':
        value, = map(operand, args)
        return f'Save the unit value in {out} if {value} is true, or stop with E_TEST_ASSERT if false.'
    if op == 'hole':
        index, typ, *hints = args
        hint = f' with hints {_join(list(map(operand, hints)))}' if hints else ''
        return (f'Stop with E_HOLE_REACHED at unfilled hole {index} of type {_type(typ)}'
                f'{hint} before writing {out}.')
    requests = {'emit': 'print {}', 'clock_now': 'read the clock', 'rand_i64': 'draw a random integer',
                'fs_read': 'read file {}', 'net_call': 'contact {} with payload {}'}
    if op in requests:
        if len(args) != requests[op].count('{}'):
            raise ValueError(f'wrong argument count for {op}')
        request = requests[op].format(*map(operand, args))
        return f'The pure recorder denies the request to {request} and stops with E_CAPABILITY before writing {out}.'
    raise ValueError(f'unsupported wire instruction {op!r}')


def terminator(t, operand) -> str:
    """Describe a region exit or simultaneous transfer to another block."""
    def edge(target, payload=False):
        block, *args = target
        values = (['the payload'] if payload else []) + list(map(operand, args))
        slots = _join([f'{v} in slot {i}' for i, v in enumerate(values)])
        return f'B{block}' + (f' with {slots}' if slots else '')

    op, *args = t
    if op == 'ret':
        value, = args
        return f'Return {operand(value)} from this region.'
    if op == 'jmp':
        target, = args
        return f'Go to {edge(target)}.'
    if op == 'br':
        flag, yes, no = args
        return f'Go to {edge(yes)} if {operand(flag)} is true, or to {edge(no)} if it is false.'
    if op == 'match':
        value, arms = args
        if not arms:
            raise ValueError('match needs at least one arm')
        choices = [f'{edge(target, True)} for tag {tag}' for tag, target in enumerate(arms)]
        return f'Match {operand(value)} by going to {_join(choices, "or")}.'
    if op == 'trap':
        reason, = args
        return f'Stop with E_TRAP for the reason {_quote(reason)}.'
    raise ValueError(f'unsupported wire terminator {op!r}')
