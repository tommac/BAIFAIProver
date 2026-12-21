"""Explain a subset of BAIFAI compact syntax without compiling or running it.

Locations are one-based. A source span runs from fn/test to the last token
of its body. Steps retain the original code on each physical source line.
Calls are explicit @ references, in lexical order, deduplicated. This is a
syntax reader. It does not type-check, resolve aliases or establish contracts.
"""
from dataclasses import dataclass
import re


@dataclass(frozen=True)
class Form:
    token: str
    line: int
    start: int
    end: int
    items: tuple = ()

    @property
    def head(self):
        return self.items[0].token if self.token == '(' and self.items else ''

    @property
    def args(self):
        return self.items[1:]


# Quoted strings and comments are consumed as tokens before scanning for
# delimiters. A colon inside a qualified constructor (Option::Some) is retained.
_TOKEN = re.compile(
    r'\s+|;[^\n]*|b?"(?:[^"\\]|\\[\s\S])*"|->|[()\[\]{}]|:(?!:)|'
    r'(?:(?!->)(?:::|[^\s()\[\]{}";:]))+'
)


def _forms(text):
    stack, current, lines = [], [], set()
    pos, line = 0, 1
    while pos < len(text):
        m = _TOKEN.match(text, pos)
        if not m:
            raise ValueError(f'Line {line} has an unterminated string or invalid token')
        raw = m.group()
        start, first = pos, line
        pos, line = m.end(), line + raw.count('\n')
        if raw.isspace() or raw.startswith(';'):
            continue
        lines.update(range(first, line + 1))
        if raw in ('(', '[', '{'):
            if len(stack) >= 100:
                raise ValueError(f'Line {first} exceeds the translation nesting limit')
            stack.append((current, Form(raw, first, start, pos)))
            current = []
            continue
        if raw in (')', ']', '}'):
            if not stack or stack[-1][1].token != {')': '(', ']': '[', '}': '{'}[raw]:
                raise ValueError(f'Line {first} has an unmatched {raw}')
            items = tuple(current)
            current, opening = stack.pop()
            current.append(Form(opening.token, opening.line, opening.start, pos, items))
            continue
        if raw.startswith('b"') and not re.fullmatch('b"(?:[a-fA-F0-9]{2})*"', raw):
            raise ValueError(f'Line {first} has an invalid hex byte literal')
        if raw.startswith('"') and re.search(r'\\[^nrt0\\"]', raw.replace('\\\\', '')):
            raise ValueError(f'Line {first} has an unsupported escape')
        # Postfix ? must touch the expression. A free ? starts a precondition.
        base = raw.rstrip('?')
        if not base and not (current and current[-1].end == start and current[-1].token in ('(', '[')):
            base = '?'
        if base:
            current.append(Form(base, first, start, start + len(base)))
        if len(raw) - len(base) > 32:
            raise ValueError(f'Line {first} has too many propagation operators')
        for i in range(start + len(base), pos):
            x = current.pop()
            current.append(Form('(', x.line, x.start, i + 1, (Form('try', first, i, i+1), x)))
    if stack:
        opening = stack[-1][1]
        raise ValueError(f'Line {opening.line} has an unclosed {opening.token}')
    return current, lines


def _walk(x):
    yield x
    for child in x.items:
        yield from _walk(child)


def _ordinal(i):
    return ['first', 'second', 'third', 'fourth', 'fifth'][i] if i < 5 else f'number {i + 1}'


def _type(x, text, variables):
    if x.token == '[' and len(x.items) == 1:
        return 'list of ' + _type(x.items[0], text, variables) + ' values'
    if x.head in ('*', 'tuple'):
        return 'tuple of ' + ' and '.join(_type(v, text, variables) for v in x.args)
    names = {'i': 'signed 64-bit integer', 'b': 'Boolean', 's': 'text', 'u': 'unit',
             'y': 'bytes', 'bi': 'arbitrary-precision integer', 'i64': 'signed 64-bit integer'}

    def simple(token):
        if token in variables:
            return token
        return names.get(token.lower(), token)

    opt = re.fullmatch(r'(?:Opt|O)<([^<>,]+)>', x.token)
    if opt:
        return 'optional ' + simple(opt[1])
    res = re.fullmatch(r'(?:Res|R)<([^<>,]+),([^<>,]+)>', x.token)
    if res:
        return simple(res[2]) + ' or an error of type ' + simple(res[1])
    return simple(text[x.start:x.end])


class Unsupported(Exception):
    site = None


_CMP = {'==': 'equals', '!=': 'differs from', '<': 'is less than',
        '>': 'is greater than', '<=': 'is at most', '>=': 'is at least'}
_ALIASES = dict(zip('eq ne lt gt le ge add sub mul div mod bit_and bit_or bit_xor shr shl ushr'.split(),
                    '== != < > <= >= + - * / % band bor bxor >> << >>>'.split()))
_ALIASES.update({'bi_mul': 'bi*', 'bi_add': 'bi+', 'bi_sub': 'bi-', 'bi_from_i64': 'bi',
                 'and': '&', 'or': '|', 'not': '!', 'pipe': '|>', '?': 'try',
                 'match_adt': 'match', 'fold_adt': 'cata', 'wadd': 'w+', 'wsub': 'w-', 'wmul': 'w*'})
for _name in ('fold', 'range', 'map', 'filter', 'scan', 'tabulate'):
    _ALIASES['list_' + _name] = _name


class Reader:
    def __init__(self, text, constructors):
        self.text = text
        self.constructors = constructors

    def raw(self, x):
        return self.text[x.start:x.end]

    def arm(self, x, index):
        if x.token != '(' or len(x.items) != 2:
            raise Unsupported('match arm')
        pat, value = x.items
        if pat.token == '(':
            if pat.head in self.constructors:
                name, fields = pat.head, pat.args
            else:
                name, fields = f'variant {index}', pat.items
        else:
            name, fields = pat.token, ()
        names = [self.raw(v) for v in fields]
        if names:
            name += ' (' + ', '.join('ignored' if v == '_' else v for v in names) + ')'
        return f'for {name}, use {self.expr(value)}'

    def binding(self, pair):
        if pair.token != '(' or len(pair.items) != 2:
            raise Unsupported('let binding')
        return f'set {pair.items[0].token} to {self.expr(pair.items[1])}'

    def expr(self, x):
        if x.token != '(':
            t = x.token
            if t in ('[', '{'):
                raise Unsupported(self.raw(x))
            if t in ('$ret', '$r'):
                return 'the return value'
            if re.fullmatch(r'\$[0-9]{1,10}', t):
                return 'the ' + _ordinal(int(t[1:])) + ' argument'
            if t == 'none':
                return 'no value'
            if t.startswith('@'):
                return t[1:]
            return t
        if not x.items:
            return 'unit'
        try:
            return self.apply(x.head, x.args)
        except Unsupported as exc:
            if exc.site is None:
                exc.site = x
            raise

    def apply(self, op, operands):
        op = _ALIASES.get(op, op)
        xs = list(operands)
        n = len(xs)
        if op in ('cfg', 'hole'):
            raise Unsupported(f'{op} form')
        if op == 'if' and n == 3:
            return f'{self.expr(xs[1])} if {self.expr(xs[0])}, otherwise {self.expr(xs[2])}'
        if op == 'let' and n == 2 and xs[0].token == '(':
            return 'the result after ' + ', then '.join(
                [self.binding(p) for p in xs[0].items] + ['use ' + self.expr(xs[1])])
        if op == 'do':
            return 'the sequence ' + ', then '.join(self.expr(v) for v in xs)
        if op in ('match', 'cata') and n >= 2:
            offset = 2 if op == 'cata' else 1
            arms = '. '.join(self.arm(arm, i) for i, arm in enumerate(xs[offset:]))
            if op == 'cata':
                return (f'a bottom-up traversal of {self.expr(xs[0])} using previously computed '
                        f'child results and default {self.expr(xs[1])}. ' + arms)
            return f'the case selected by {self.expr(xs[0])}. ' + arms
        if op == '|>' and n:
            # Each pipeline stage receives the preceding result as its FIRST argument.
            value = self.expr(xs[0])
            for stage in xs[1:]:
                head = stage.head if stage.token == '(' else stage.token
                passed = Form(value, stage.line, stage.start, stage.end)
                value = self.apply(head, [passed, *stage.args])
            return value
        if op.startswith('@') or op in self.constructors:
            if xs and xs[0].token == '[':
                xs.pop(0)
            args = ', '.join(self.expr(v) for v in xs)
            name = op[1:] if op.startswith('@') else op
            return f'{name}({args})'
        if op in ('some', 'err', 'ok') and n in (1, 2):
            kind = {'some': 'a present value', 'err': 'an error', 'ok': 'a success'}[op]
            return f'{kind} containing {self.expr(xs[-1])}'
        if op == 'none' and n <= 1:
            return 'no value'
        if op == 'tup':
            if not xs:
                return 'unit'
            return 'the tuple (' + ', '.join(self.expr(v) for v in xs) + ')'
        if op in ('&', '|'):
            if not xs:
                return 'true' if op == '&' else 'false'
            return (' and ' if op == '&' else ' or ').join('(' + self.expr(v) + ')' for v in xs)
        args = [self.expr(v) for v in xs]
        if n == 1:
            a = args[0]
            if re.fullmatch(r'\.[0-9]{1,10}', op):
                return f'the {_ordinal(int(op[1:]))} field of {a}'
            templates = {'!': 'the opposite of {}', '-': 'the checked negation of {}',
                         'neg': 'the checked negation of {}', 'bi': '{} as an arbitrary-precision integer',
                         'bi_to_str': '{} written as decimal text', 'list_len': 'the length of {}',
                         'assert': 'check that {}', 'try': 'the value from {} (return early on error or absence)'}
            if op in templates:
                return templates[op].format(a)
        if n == 2:
            a, b = args
            if op in _CMP or op.startswith('bi') and op[2:] in _CMP:
                return f'{a} {_CMP[op if op in _CMP else op[2:]]} {b}'
            if op in ('+', '-', '*', 'sadd', 'ssub', 'smul', 'bi+', 'bi-', 'bi*', 'w+', 'w-', 'w*'):
                word = {'sadd': 'sum', 'ssub': 'difference', 'smul': 'product',
                        '+': 'sum', '-': 'difference', '*': 'product'}.get(op, '')
                if not word:
                    word = {'+': 'sum', '-': 'difference', '*': 'product'}[op[-1]]
                how = ('clamped to the signed 64-bit range' if op.startswith('s') else
                       'with arbitrary precision' if op.startswith('bi') else
                       'with 64-bit wraparound' if op.startswith('w') else
                       'with a trap on signed 64-bit overflow')
                if word == 'difference':
                    return f'({a}) minus ({b}), {how}'
                return f'the {word} of {a} and {b}, {how}'
            if op in ('/', '%'):
                what = 'quotient rounded toward zero' if op == '/' else 'remainder after division toward zero'
                return f'the {what} of {a} divided by {b} (trap on zero divisor or overflow)'
            if op in ('>>', '>>>', '<<'):
                shift = {'>>': 'right with sign extension', '>>>': 'right with zero fill', '<<': 'left'}[op]
                return f'({a}) shifted {shift} by {b} bits (count modulo 64)'
            if op in ('band', 'bor', 'bxor'):
                return f'the bitwise {op[1:].upper()} of {a} and {b}'
            if op == 'list_get':
                return f'the item at zero-based index {b} in {a}, or no value if out of bounds'
            if op == 'range':
                return (f'a sequence starting at {a} with length given by {b} and 64-bit wraparound '
                        '(empty for a nonpositive count)')
        if n == 3:
            a, b, c = args
            if op in ('sdiv_or', 'smod_or'):
                what = 'quotient rounded toward zero' if op == 'sdiv_or' else 'remainder after division toward zero'
                return (f'the {what} of {a} divided by {b} (use {c} for division by zero '
                        'or −2^63 divided by −1, with all three arguments evaluated first)')
            if op == 'clamp':
                return f'{a} raised to at least {b}, then capped at {c}'
            if op == 'sel':
                return f'{b} if {a}, otherwise {c} (both values are evaluated)'
        if op in ('map', 'filter', 'tabulate') and n >= 2:
            a, fn, *env = args
            tail = ', passing extra arguments ' + ', '.join(env) if env else ''
            if op == 'map':
                return f'the results of applying {fn} to each item in {a}' + tail
            if op == 'filter':
                return f'the items in {a} for which {fn} is true' + tail
            return f'the results of {fn} at indices from 0 up to but excluding {a}' + tail
        if op in ('fold', 'scan') and n >= 3:
            a, start, fn, *env = args
            goal = 'the final value' if op == 'fold' else 'each updated value in order'
            extra = ', ' + ', '.join(env) if env else ''
            return (f'{goal} from processing {a} in order, starting at {start} '
                    f'and applying {fn}(running value, item{extra})')
        raise Unsupported(f'operator {op!r} with {n} arguments')

    def collection(self, x):
        """Expand collection composition in data-flow order."""
        op, xs = _ALIASES.get(x.head, x.head), x.args
        if op == 'range' and len(xs) == 2:
            a, b = map(self.expr, xs)
            return (f'Generate consecutive integers starting at {a}. Use {b} as the count, '
                    'with an empty list for a nonpositive count and 64-bit wraparound.')
        if op == 'tabulate' and len(xs) == 2:
            count, fn = map(self.expr, xs)
            return f'Apply {fn} to each index from zero up to but excluding {count}.'
        if op in ('filter', 'map') and len(xs) == 2:
            fn = self.expr(xs[1])
            action = (f'Keep each item for which {fn} returns true.' if op == 'filter'
                      else f'Apply {fn} to each item.')
            return self.collection(xs[0]) + ' ' + action
        if op in ('fold', 'scan') and len(xs) == 3:
            init, fn = map(self.expr, xs[1:])
            end = 'the final value' if op == 'fold' else 'a list of the updated values, excluding the initial value'
            prior = self.collection(xs[0]) + ' ' if xs[0].token != 'the previous result' else ''
            return (prior + f'Start at {init}. For each item from left to right, '
                    f'call {fn} with the running value and the item. Keep {end}.')
        return f'Use {self.expr(x)}.'

    def describe(self, x, prefix='Return '):
        """Prefer concise statements for top-level forms."""
        op, xs = _ALIASES.get(x.head, x.head), x.args
        if op == 'bi_to_str' and len(xs) == 1:
            return f'Write {self.expr(xs[0])} as decimal text.'
        if op == 'if' and len(xs) == 3:
            return (f'If {self.expr(xs[0])}, {prefix.lower()}{self.expr(xs[1])}. '
                    f'Otherwise {prefix.lower()}{self.expr(xs[2])}.')
        if op == 'assert' and len(xs) == 1:
            return f'Check that {self.expr(xs[0])}.'
        if op == 'let' and len(xs) == 2 and xs[0].token == '(':
            names = '. '.join(self.binding(p) for p in xs[0].items)
            return _sentence(names) + ' ' + self.describe(xs[1], prefix)
        if op == 'do':
            return 'Evaluate the expressions in order and use the last result.' if xs else 'Produce unit.'
        if op in ('match', 'cata') and len(xs) >= 2:
            first = (f'Choose the case that matches {self.expr(xs[0])}.' if op == 'match' else
                     f'Process {self.expr(xs[0])} from the leaves up. Use the computed results '
                     f'of child nodes, with {self.expr(xs[1])} as the default.')
            arms = xs[1:] if op == 'match' else xs[2:]
            return first + ' ' + ' '.join(_sentence(self.arm(v, i)) for i, v in enumerate(arms))
        if op in ('sdiv_or', 'smod_or') and len(xs) == 3:
            a, b, fallback = map(self.expr, xs)
            result = 'the quotient rounded toward zero' if op == 'sdiv_or' else 'the remainder after division toward zero'
            return (f'Evaluate all three arguments. For division by zero or −2^63 divided by −1, '
                    f'use {fallback} as the fallback. Otherwise divide {a} by {b} and use {result}.')
        if op in ('sadd', 'ssub', 'smul') and len(xs) == 2:
            a, b = map(self.expr, xs)
            action = {'sadd': f'Add {a} and {b}', 'ssub': f'Subtract {b} from {a}',
                      'smul': f'Multiply {a} by {b}'}[op]
            return action + '. Clamp the result to the signed 64-bit range.'
        if op in _CMP or op in ('&', '|', '!'):
            return prefix + 'whether ' + self.expr(x) + '.'
        if op in ('fold', 'scan', 'range', 'filter', 'map', 'tabulate'):
            return self.collection(x)
        if op == '|>' and xs:
            # Thread an explicit placeholder for every stage, in source order.
            stages = [self.collection(xs[0])]
            for stage in xs[1:]:
                head = stage.items[0] if stage.head else stage
                prior = Form('the previous result', stage.line, stage.start, stage.end)
                threaded = Form('(', stage.line, stage.start, stage.end, (head, prior, *stage.args))
                stages.append(self.describe(threaded, 'Use '))
            return ' '.join(stages)
        return prefix + self.expr(x) + '.'

    def explain(self, x, add, prefix='Return '):
        """Keep branch-specific explanations attached to their source lines."""
        op, xs = x.head, x.args
        if op == 'do':
            add(x, self.describe(x))
            for i, child in enumerate(xs):
                self.explain(child, add, prefix if i == len(xs)-1 else 'Evaluate ')
            return
        if op == 'let' and len(xs) == 2 and xs[0].token == '(':
            for pair in xs[0].items:
                add(pair, _sentence(self.binding(pair)))
            self.explain(xs[1], add, prefix)
            return
        if op == 'if' and len(xs) == 3 and xs[1].line != x.line:
            add(x, f'Check whether {self.expr(xs[0])}.')
            add(xs[1], f'If true, use {self.expr(xs[1])}.')
            if xs[2].head == 'if':
                add(xs[2], 'Otherwise continue with the next condition.')
                self.explain(xs[2], add, prefix)
            else:
                add(xs[2], f'If false, use {self.expr(xs[2])}.')
            return
        if op in ('match', 'cata', 'match_adt', 'fold_adt') and len(xs) >= 2:
            cat = op in ('cata', 'fold_adt')
            if cat:
                add(x, f'Process {self.expr(xs[0])} from the leaves up. Use each child’s '
                       f'computed result and default to {self.expr(xs[1])} if missing.')
            else:
                add(x, f'Choose the case that matches {self.expr(xs[0])}.')
            for i, arm in enumerate(xs[2 if cat else 1:]):
                add(arm, _sentence(self.arm(arm, i)))
            return
        if op in ('fold', 'scan') and len(xs) == 3 and xs[0].line != x.line:
            add(x, 'Combine the items from left to right. ' +
                ('Return the final value.' if op == 'fold' else 'Keep each updated value.'))
            add(xs[0], self.collection(xs[0]))
            add(xs[1], 'Start with ' + self.expr(xs[1]) + '.')
            add(xs[2], 'Call ' + self.expr(xs[2]) + ' with the running value and each item.')
            return
        add(x, self.describe(x, prefix))


def _sentence(s):
    return s[:1].upper() + s[1:] + '.'


def _constructors(forms):
    names = set()
    for i, f in enumerate(forms):
        if f.token != 'adt' or i+2 >= len(forms):
            continue
        alias = forms[i+1].token
        j = i+2
        if forms[j].token == '[':
            j += 1
        if j >= len(forms) or forms[j].token != '=':
            continue
        j += 1
        while j < len(forms):
            if forms[j].token == '|':
                j += 1
            if j >= len(forms):
                break
            name = forms[j].token
            names.update((name, alias + '::' + name))
            j += 1
            if j < len(forms) and forms[j].token == '(':
                j += 1
            if j >= len(forms) or forms[j].token != '|':
                break
    return names


_CONTRACTS = {'?': 'Require before entry', 'pre': 'Require before entry',
              '!': 'Require on return', 'post': 'Require on return',
              '~': 'Use this decreasing measure', 'dec': 'Use this decreasing measure'}


def _declaration(forms, first, reader, lines):
    start = forms[first]
    kind = start.token
    i = first + 1
    notes = {}
    problems = []

    def add(f, message):
        notes.setdefault(f.line, []).append(message)

    def take(what):
        nonlocal i
        if i >= len(forms) or forms[i].token in ('fn', 'test'):
            raise ValueError(f'Line {start.line} is missing {what}')
        i += 1
        return forms[i-1]

    def peek():
        return forms[i].token if i < len(forms) else None

    def unsupported(x, what):
        msg = f'Unsupported {what} on line {x.line}.'
        add(x, msg)
        problems.append(msg)

    name = take('a name').token
    if kind == 'fn':
        types = []
        if peek() == '[':
            types = [v.token for v in take('type parameters').items]
        params = take('a parameter list')
        if params.token != '(':
            raise ValueError(f'Line {params.line} expected a parenthesized parameter list')
        output = None
        if peek() == '->':
            i += 1
            output = take('a return type')
        if not types:
            types = list(dict.fromkeys(re.findall(r"'\d+", reader.text[params.start:(output or params).end])))
        param_types = [_type(p, reader.text, types) for p in params.items]
        signature = ', '.join(param_types) or 'no arguments'
        if len(param_types) > 1 and len(set(param_types)) == 1:
            signature = f'{len(param_types)} arguments of type {param_types[0]}'
        result = _type(output, reader.text, types) if output else 'unit'
        generic = ' Type parameters are ' + ', '.join(types) + '.' if types else ''
        add(start, f'{name} takes {signature} and returns {result}.' + generic)
    else:
        add(start, f'Define the test {name}.')
    while peek() not in ('=', ':', 'body'):
        tag = take('a body separator')
        if tag.token in ('eff', 'mocks'):
            detail = take(tag.token)
            add(tag, ('Declared effects are ' if tag.token == 'eff' else 'Use mock values ') +
                reader.raw(detail) + '.')
        elif tag.token in _CONTRACTS:
            clause = take('a contract expression')
            try:
                if tag.token in ('~', 'dec'):
                    add(tag, 'Use ' + reader.expr(clause) + ' as the decreasing measure.')
                elif clause.head == 'match':
                    add(tag, _CONTRACTS[tag.token] + ' that the selected case is true. ' +
                        reader.describe(clause))
                else:
                    add(tag, f'{_CONTRACTS[tag.token]} that {reader.expr(clause)}.')
            except Unsupported as exc:
                unsupported(exc.site or tag, str(exc))
        else:
            unsupported(tag, 'declaration modifier ' + repr(tag.token))
    i += 1
    body = take('a body expression')
    source = reader.text[start.start:body.end]
    calls = list(dict.fromkeys(f.token[1:] for root in forms[first+2:i] for f in _walk(root)
                               if f.token.startswith('@') and len(f.token) > 1))
    try:
        reader.explain(body, add, 'Return ' if kind == 'fn' else 'Evaluate ')
        summary = reader.describe(body, 'Return ' if kind == 'fn' else 'Evaluate ')
        if kind == 'test' or body.head == 'do':
            assertions = sum(f.head == 'assert' for f in _walk(body))
            if assertions:
                noun = 'assertion' if assertions == 1 else 'assertions'
                involving = ' involving ' + ', '.join(calls[:5]) if calls else ''
                if len(calls) > 5:
                    involving += f' and {len(calls)-5} other functions'
                summary = f'Contains {assertions} {noun}{involving}.'
    except Unsupported as exc:
        unsupported(exc.site or body, str(exc))
        summary = ''
    if problems:
        summary = ' '.join(problems)
    steps = []
    for number, line in enumerate(source.split('\n'), start.line):
        if number in lines:
            explanation = ' '.join(notes.get(number, ['Continue the expression from the preceding line.']))
            steps.append({'line': number, 'source': line.rstrip('\r'), 'english': explanation})
    return dict(name=name, kind=kind, line=start.line, source=source, summary=summary,
                steps=steps, calls=calls), i


def translate(text: str) -> list[dict]:
    """Return fn and test descriptions in source order, without evaluating code."""
    forms, lines = _forms(text)
    reader = Reader(text, _constructors(forms))
    result = []
    i = 0
    while i < len(forms):
        if forms[i].token in ('fn', 'test'):
            info, i = _declaration(forms, i, reader, lines)
            result.append(info)
        else:
            i += 1
    return result
