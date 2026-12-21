# examples/core

Flat-SSA v2 · English reading guide

This guide explains source code. Check the original instructions and rules for evidence.

Compared with supplied bytes · SHA-256 5f072da687e9f75415547369445f561c67b22eea5cfc859d4db5abf3c3483f44

## math.factorial

Multiply all the whole numbers from 1 through the input. For 0 or 1, return 1. For a larger number, call this function again with one less, then multiply. The first check accepts only 0 through 20 so the result fits in a signed 64-bit integer.

Guide for this exact node.

**Example**  5! = 5 × 4 × 3 × 2 × 1 = 120

**Inputs**  number ($0) · signed 64-bit integer

**Returns**  signed 64-bit integer

**Calls**  math.factorial

**Called by**  math.factorial · test.arithmetic

Node 7fe31f1e15cdf758a07c4a48cf115d5175169aa892edc7a63bb4a0e793809fad · bytes [383, 521)


### Before the call · B0

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[2].pre.b[0].i[0] · byte 438 | <code>[0,&quot;ge&quot;,&quot;$0&quot;,0]</code> | Save whether number ($0) is at least 0 in %0. |
| declarations[2].pre.b[0].i[1] · byte 444 | <code>[1,&quot;le&quot;,&quot;$0&quot;,20]</code> | Save whether number ($0) is at most 20 in %1. |
| declarations[2].pre.b[0].i[2] · byte 450 | <code>[2,&quot;and&quot;,&quot;%0&quot;,&quot;%1&quot;]</code> | Save whether both value %0 and value %1 are true in %2. |
| declarations[2].pre.b[0].t · byte 456 | <code>[&quot;ret&quot;,&quot;%2&quot;]</code> | Return value %2 from this region. |

### Measure for recursive calls · B0

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[2].dec.b[0].t · byte 430 | <code>[&quot;ret&quot;,&quot;$0&quot;]</code> | Return number ($0) from this region. |

### Main calculation · B0

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[2].body.b[0].i[0] · byte 477 | <code>[0,&quot;le&quot;,&quot;$0&quot;,1]</code> | Save whether number ($0) is at most 1 in %0. |
| declarations[2].body.b[0].t · byte 483 | <code>[&quot;br&quot;,&quot;%0&quot;,[1],[2]]</code> | Go to B1 if value %0 is true, or to B2 if it is false. |

### Main calculation · B1

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[2].body.b[1].t · byte 493 | <code>[&quot;ret&quot;,1]</code> | Return 1 from this region. |

### Main calculation · B2

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[2].body.b[2].i[0] · byte 499 | <code>[1,&quot;sub&quot;,&quot;$0&quot;,1]</code> | Subtract 1 from number ($0) and save the result in %1, stopping on signed 64-bit overflow. |
| declarations[2].body.b[2].i[1] · byte 505 | <code>[2,&quot;call_self&quot;,&quot;%1&quot;]</code> | Call math.factorial with value %1 and save its return value in %2. |
| declarations[2].body.b[2].i[2] · byte 511 | <code>[3,&quot;mul&quot;,&quot;$0&quot;,&quot;%2&quot;]</code> | Multiply number ($0) by value %2 and save the result in %3, stopping on signed 64-bit overflow. |
| declarations[2].body.b[2].t · byte 517 | <code>[&quot;ret&quot;,&quot;%3&quot;]</code> | Return value %3 from this region. |

### Check the result · B0

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[2].post.b[0].i[0] · byte 464 | <code>[0,&quot;ge&quot;,&quot;$ret&quot;,1]</code> | Save whether the returned value is at least 1 in %0. |
| declarations[2].post.b[0].t · byte 469 | <code>[&quot;ret&quot;,&quot;%0&quot;]</code> | Return value %0 from this region. |

### Recorded example

math.factorial · rows 103–112 of 112

| Row | Recorded event | What happened |
| ---: | --- | --- |
| 103 | <code>103 LEAVE 383 D1 24</code> | math.factorial finishes with 24. |
| 104 | <code>104 BIND 505 %2=24</code> | Resume math.factorial. Store 24 in %2. |
| 105 | <code>105 F 511 mul 5 24 -&gt; %3=120</code> | 5 × 24 gives 120. Save it in %3. |
| 106 | <code>106 F 517 ret 120</code> | Return 120 from this region. |
| 107 | <code>107 REGION post</code> | Check the value being returned. |
| 108 | <code>108 C 464 ge 120 1 -&gt; %0=true</code> | 120 ≥ 1 gives true. Save it in %0. |
| 109 | <code>109 C 469 ret true</code> | Return true from this region. |
| 110 | <code>110 POST true</code> | Result check passed. |
| 111 | <code>111 LEAVE 383 D0 120</code> | math.factorial finishes with 120. |
| 112 | <code>112 HALT returned 120 F=27 C=35</code> | Finished with 120. Count 27 calculation steps and 35 contract steps. |
