# baifai/compiler

Flat-SSA v2 · English reading guide

This guide explains source code. Check the original instructions and rules for evidence.

Reconstructed from wire source · SHA-256 4542965b0d9f24e64b836ee3ffa89f052a994f8381b8c882ae52fd8ca6906fe0

## selfhost.compile_wire_to_bf

Compiles a program. Reads its declarations, links calls to their targets, checks the resulting module and writes its binary form. Returns the first reported error if a stage fails.

Guide for this exact node.

**Inputs**  JSON source bytes ($0) · bytes

**Returns**  choice (text or bytes)

**Calls**  wire.parse_document · hash.integrate_wire_doc · check.check_module · bf.encode_module

**Called by**  test.compile_and_roundtrip · test.static_checker_diagnostics

Node 6a1ae702cb003291fc362d9cad0b66e01723a825092c287882b01f277beff0a6 · bytes [87785, 88084)


### Main calculation · B0

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[115].body.b[0].i[0] · byte 87835 | <code>[0,&quot;call&quot;,&quot;@wire.parse_document&quot;,&quot;$0&quot;]</code> | Call wire.parse_document with JSON source bytes ($0) and save its return value in %0. |
| declarations[115].body.b[0].t · byte 87873 | <code>[&quot;match&quot;,&quot;%0&quot;,[[1],[2]]]</code> | Match value %0 by going to B1 with the payload in slot 0 for tag 0 or B2 with the payload in slot 0 for tag 1. |

### Main calculation · B1

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[115].body.b[1] · byte 87881 | <code>{&quot;p&quot;:[&quot;str&quot;]}</code> | Receive ^0 (text). |
| declarations[115].body.b[1].i[0] · byte 87885 | <code>[1,&quot;inj&quot;,0,46,&quot;^0&quot;]</code> | Save slot ^0 with tag 0 in %1 (type pool entry 46). |
| declarations[115].body.b[1].t · byte 87891 | <code>[&quot;ret&quot;,&quot;%1&quot;]</code> | Return value %1 from this region. |

### Main calculation · B2

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[115].body.b[2] · byte 87894 | <code>{&quot;p&quot;:[63]}</code> | Receive ^0 (group (text, list of group of 2 fields values, list of group of 12 fields values, map from text to text)). |
| declarations[115].body.b[2].i[0] · byte 87898 | <code>[2,&quot;copy&quot;,&quot;^0&quot;]</code> | Copy slot ^0 into %2. |
| declarations[115].body.b[2].i[1] · byte 87902 | <code>[3,&quot;call&quot;,&quot;@hash.integrate_wire_doc&quot;,&quot;%2&quot;]</code> | Call hash.integrate_wire_doc with value %2 and save its return value in %3. |
| declarations[115].body.b[2].t · byte 87940 | <code>[&quot;match&quot;,&quot;%3&quot;,[[3],[4]]]</code> | Match value %3 by going to B3 with the payload in slot 0 for tag 0 or B4 with the payload in slot 0 for tag 1. |

### Main calculation · B3

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[115].body.b[3] · byte 87948 | <code>{&quot;p&quot;:[&quot;str&quot;]}</code> | Receive ^0 (text). |
| declarations[115].body.b[3].i[0] · byte 87952 | <code>[4,&quot;inj&quot;,0,46,&quot;^0&quot;]</code> | Save slot ^0 with tag 0 in %4 (type pool entry 46). |
| declarations[115].body.b[3].t · byte 87958 | <code>[&quot;ret&quot;,&quot;%4&quot;]</code> | Return value %4 from this region. |

### Main calculation · B4

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[115].body.b[4] · byte 87961 | <code>{&quot;p&quot;:[40]}</code> | Receive ^0 (group of 5 fields). |
| declarations[115].body.b[4].i[0] · byte 87965 | <code>[5,&quot;copy&quot;,&quot;^0&quot;]</code> | Copy slot ^0 into %5. |
| declarations[115].body.b[4].i[1] · byte 87969 | <code>[6,&quot;call&quot;,&quot;@check.check_module&quot;,&quot;%5&quot;]</code> | Call check.check_module with value %5 and save its return value in %6. |
| declarations[115].body.b[4].t · byte 88007 | <code>[&quot;match&quot;,&quot;%6&quot;,[[5],[6]]]</code> | Match value %6 by going to B5 with the payload in slot 0 for tag 0 or B6 with the payload in slot 0 for tag 1. |

### Main calculation · B5

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[115].body.b[5] · byte 88015 | <code>{&quot;p&quot;:[&quot;str&quot;]}</code> | Receive ^0 (text). |
| declarations[115].body.b[5].i[0] · byte 88019 | <code>[7,&quot;inj&quot;,0,46,&quot;^0&quot;]</code> | Save slot ^0 with tag 0 in %7 (type pool entry 46). |
| declarations[115].body.b[5].t · byte 88025 | <code>[&quot;ret&quot;,&quot;%7&quot;]</code> | Return value %7 from this region. |

### Main calculation · B6

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[115].body.b[6] · byte 88028 | <code>{&quot;p&quot;:[&quot;str&quot;]}</code> | Receive ^0 (text). |
| declarations[115].body.b[6].i[0] · byte 88032 | <code>[8,&quot;copy&quot;,&quot;^0&quot;]</code> | Copy slot ^0 into %8. |
| declarations[115].body.b[6].i[1] · byte 88036 | <code>[9,&quot;call&quot;,&quot;@bf.encode_module&quot;,&quot;%5&quot;]</code> | Call bf.encode_module with value %5 and save its return value in %9. |
| declarations[115].body.b[6].i[2] · byte 88074 | <code>[10,&quot;inj&quot;,1,46,&quot;%9&quot;]</code> | Save value %9 with tag 1 in %10 (type pool entry 46). |
| declarations[115].body.b[6].t · byte 88080 | <code>[&quot;ret&quot;,&quot;%10&quot;]</code> | Return value %10 from this region. |
