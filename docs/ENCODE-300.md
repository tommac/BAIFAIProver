# examples/selfhost

Flat-SSA v2 · English reading guide

This guide explains source code. Check the original instructions and rules for evidence.

Compared with supplied bytes · SHA-256 be62f1b7813237eea17bd6c919c455e08908b1d27550ae9c3607e8a5056f240b

## bin.uleb128

Pack the low 32 bits of the input into as few bytes as possible. Take seven bits at a time, starting at the right. Set the high bit on every byte except the last to tell a reader that another byte follows.

Guide for this exact node.

**Example**  300 = 2 × 128 + 44. Mark 44 as continuing by adding 128. The two bytes are AC and 02.

**Inputs**  number ($0) · signed 64-bit integer

**Returns**  bytes

**Calls**  bin.u8

**Called by**  bf.operand_bytes · bf.encode_module · bf.opt_region_bytes · bf.operands_bytes · bf.inst_bytes · bf.mocks_bytes · bin.raw_bytes

Node 82ee97e6aea86358509d90c1b2cf925f82d8c78eeed009a01821cd5208636c4a · bytes [118354, 118592)


### Main calculation · B0

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[91].body.b[0].i[0] · byte 118404 | <code>[0,&quot;bit_and&quot;,&quot;$0&quot;,4294967295]</code> | Keep only the lowest 32 bits of number ($0) (mask 4294967295) and save the result in %0. |
| declarations[91].body.b[0].i[1] · byte 118414 | <code>[1,&quot;const_bytes&quot;,&quot;&quot;]</code> | Save an empty byte sequence in %1. |
| declarations[91].body.b[0].t · byte 118417 | <code>[&quot;jmp&quot;,[1,&quot;%0&quot;,&quot;%1&quot;,6]]</code> | Go to B1 with value %0 in slot 0, value %1 in slot 1, and 6 in slot 2. |

### Main calculation · B1

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[91].body.b[1] · byte 118426 | <code>{&quot;dec&quot;:&quot;%4&quot;,&quot;loop&quot;:true,&quot;p&quot;:[&quot;i64&quot;,&quot;bytes&quot;,&quot;i64&quot;]}</code> | This block is the loop header. Receive ^0 (signed 64-bit integer), ^1 (bytes), ^2 (signed 64-bit integer). On a return through the loop, check that value %4 is nonnegative and smaller than the previous measure. |
| declarations[91].body.b[1].i[0] · byte 118434 | <code>[2,&quot;copy&quot;,&quot;^0&quot;]</code> | Copy slot ^0 into %2. |
| declarations[91].body.b[1].i[1] · byte 118438 | <code>[3,&quot;copy&quot;,&quot;^1&quot;]</code> | Copy slot ^1 into %3. |
| declarations[91].body.b[1].i[2] · byte 118442 | <code>[4,&quot;copy&quot;,&quot;^2&quot;]</code> | Copy slot ^2 into %4. |
| declarations[91].body.b[1].i[3] · byte 118446 | <code>[5,&quot;bit_and&quot;,&quot;%2&quot;,127]</code> | Keep only the lowest 7 bits of value %2 (mask 127) and save the result in %5. |
| declarations[91].body.b[1].i[4] · byte 118453 | <code>[6,&quot;ushr&quot;,&quot;%2&quot;,7]</code> | Shift value %2 right by 7 bits with zeros filling the vacated bits and save the result in %6. |
| declarations[91].body.b[1].i[5] · byte 118459 | <code>[7,&quot;ne&quot;,&quot;%6&quot;,0]</code> | Save whether value %6 differs from 0 in %7. |
| declarations[91].body.b[1].t · byte 118465 | <code>[&quot;br&quot;,&quot;%7&quot;,[2],[3]]</code> | Go to B2 if value %7 is true, or to B3 if it is false. |

### Main calculation · B2

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[91].body.b[2].i[0] · byte 118475 | <code>[8,&quot;bit_or&quot;,&quot;%5&quot;,128]</code> | Set bit 7 of value %5 (mask 128, counting from zero) and save the result in %8. |
| declarations[91].body.b[2].i[1] · byte 118482 | <code>[9,&quot;call&quot;,&quot;#490121cf9c89521841a94fc8f50c11fed517296459673909611d7dadd5ae4de3&quot;,&quot;%8&quot;]</code> | Call bin.u8 with value %8 and save its return value in %9. |
| declarations[91].body.b[2].i[2] · byte 118520 | <code>[10,&quot;bytes_concat&quot;,&quot;%3&quot;,&quot;%9&quot;]</code> | Append value %9 to value %3 and save the combined byte sequence in %10. |
| declarations[91].body.b[2].i[3] · byte 118526 | <code>[11,&quot;wsub&quot;,&quot;%4&quot;,1]</code> | Subtract 1 from value %4, wrap modulo 2^64 and save the signed result in %11. |
| declarations[91].body.b[2].t · byte 118532 | <code>[&quot;jmp&quot;,[1,&quot;%6&quot;,&quot;%10&quot;,&quot;%11&quot;]]</code> | Go to B1 with value %6 in slot 0, value %10 in slot 1, and value %11 in slot 2. |

### Main calculation · B3

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| declarations[91].body.b[3].i[0] · byte 118544 | <code>[12,&quot;call&quot;,&quot;#490121cf9c89521841a94fc8f50c11fed517296459673909611d7dadd5ae4de3&quot;,&quot;%5&quot;]</code> | Call bin.u8 with value %5 and save its return value in %12. |
| declarations[91].body.b[3].i[1] · byte 118582 | <code>[13,&quot;bytes_concat&quot;,&quot;%3&quot;,&quot;%12&quot;]</code> | Append value %12 to value %3 and save the combined byte sequence in %13. |
| declarations[91].body.b[3].t · byte 118588 | <code>[&quot;ret&quot;,&quot;%13&quot;]</code> | Return value %13 from this region. |

### Recorded example

bin.uleb128 · rows 1–51 of 51 · output AC 02

| Row | Recorded event | What happened |
| ---: | --- | --- |
| 1 | <code>1 ENTER 118354 D0 300</code> | Enter bin.uleb128 at depth 0 with 300. |
| 2 | <code>2 REGION body</code> | Start the main calculation. |
| 3 | <code>3 F 118404 and_bits 300 4294967295 -&gt; %0=300</code> | 300 AND 4294967295 gives 300. Save it in %0. |
| 4 | <code>4 F 118414 const_bytes -&gt; %1=X0@4</code> | Save an empty byte sequence in %1. Here %1 holds empty bytes. |
| 5 | <code>5 F 118417 jmp () -&gt; B1 300 X0@4 6</code> | Go to B1 with 300, empty bytes, 6. |
| 6 | <code>6 F 118434 copy 300 -&gt; %2=300</code> | Copy 300 into %2. |
| 7 | <code>7 F 118438 copy X0@4 -&gt; %3=X0@7</code> | Copy empty bytes into %3. |
| 8 | <code>8 F 118442 copy 6 -&gt; %4=6</code> | Copy 6 into %4. |
| 9 | <code>9 F 118446 and_bits 300 127 -&gt; %5=44</code> | 300 AND 127 gives 44. Save it in %5. |
| 10 | <code>10 F 118453 ushr 300 7 -&gt; %6=2</code> | 300 shifted right with zero fill by 7 gives 2. Save it in %6. |
| 11 | <code>11 F 118459 ne 2 0 -&gt; %7=true</code> | 2 ≠ 0 gives true. Save it in %7. |
| 12 | <code>12 RANK 118426 6 back=false previous=None</code> | The measure is 6. Save it for the next comparison. |
| 13 | <code>13 F 118465 br true -&gt; B2</code> | The condition is true. Go to B2. |
| 14 | <code>14 F 118475 or_bits 44 128 -&gt; %8=172</code> | 44 OR 128 gives 172. Save it in %8. |
| 15 | <code>15 F 118482 call 172</code> | Pause here and call bin.u8 with 172. |
| 16 | <code>16 ENTER 60216 D1 172</code> | Enter bin.u8 at depth 1 with 172. |
| 17 | <code>17 REGION body</code> | Start the main calculation. |
| 18 | <code>18 F 60266 const_bytes -&gt; %0=X256@18</code> | Save the 256 bytes from 00 through ff in hexadecimal order in %0. Here %0 holds 256 bytes from row 18. |
| 19 | <code>19 F 60269 and_bits 172 255 -&gt; %1=172</code> | 172 AND 255 gives 172. Save it in %1. |
| 20 | <code>20 F 60276 wadd 172 1 -&gt; %2=173</code> | 172 + 1 with 64-bit wraparound gives 173. Save it in %2. |
| 21 | <code>21 F 60282 bytes_slice X256@18 172 173 -&gt; %3=tag1@21</code> | Save Some containing the bytes of value %0 from byte offset value %1 up to but excluding value %2 in %3, or None for invalid bounds. Here %3 holds choice 1 from row 21. |
| 22 | <code>22 F 60290 match tag1@21 -&gt; B2 X1@21</code> | Use choice 1 from row 21. Go to B2 with 1 byte from row 21. |
| 23 | <code>23 F 60312 ret X1@21</code> | Return 1 byte from row 21 from this region. |
| 24 | <code>24 LEAVE 60216 D1 X1@21</code> | bin.u8 finishes with 1 byte from row 21. |
| 25 | <code>25 BIND 118482 %9=X1@21</code> | Resume bin.uleb128. Store 1 byte from row 21 in %9. |
| 26 | <code>26 F 118520 bytes_concat X0@7 X1@21 -&gt; %10=X1@26</code> | Append value %9 to value %3 and save the combined byte sequence in %10. Here %10 holds 1 byte from row 26. |
| 27 | <code>27 F 118526 wsub 6 1 -&gt; %11=5</code> | 6 − 1 with 64-bit wraparound gives 5. Save it in %11. |
| 28 | <code>28 F 118532 jmp () -&gt; B1 2 X1@26 5</code> | Go to B1 with 2, 1 byte from row 26, 5. |
| 29 | <code>29 F 118434 copy 2 -&gt; %2=2</code> | Copy 2 into %2. |
| 30 | <code>30 F 118438 copy X1@26 -&gt; %3=X1@30</code> | Copy 1 byte from row 26 into %3. |
| 31 | <code>31 F 118442 copy 5 -&gt; %4=5</code> | Copy 5 into %4. |
| 32 | <code>32 F 118446 and_bits 2 127 -&gt; %5=2</code> | 2 AND 127 gives 2. Save it in %5. |
| 33 | <code>33 F 118453 ushr 2 7 -&gt; %6=0</code> | 2 shifted right with zero fill by 7 gives 0. Save it in %6. |
| 34 | <code>34 F 118459 ne 0 0 -&gt; %7=false</code> | 0 ≠ 0 gives false. Save it in %7. |
| 35 | <code>35 RANK 118426 5 back=true previous=Some(6)</code> | The measure is 5. It must be nonnegative and smaller than 6. |
| 36 | <code>36 F 118465 br false -&gt; B3</code> | The condition is false. Go to B3. |
| 37 | <code>37 F 118544 call 2</code> | Pause here and call bin.u8 with 2. |
| 38 | <code>38 ENTER 60216 D1 2</code> | Enter bin.u8 at depth 1 with 2. |
| 39 | <code>39 REGION body</code> | Start the main calculation. |
| 40 | <code>40 F 60266 const_bytes -&gt; %0=X256@40</code> | Save the 256 bytes from 00 through ff in hexadecimal order in %0. Here %0 holds 256 bytes from row 40. |
| 41 | <code>41 F 60269 and_bits 2 255 -&gt; %1=2</code> | 2 AND 255 gives 2. Save it in %1. |
| 42 | <code>42 F 60276 wadd 2 1 -&gt; %2=3</code> | 2 + 1 with 64-bit wraparound gives 3. Save it in %2. |
| 43 | <code>43 F 60282 bytes_slice X256@40 2 3 -&gt; %3=tag1@43</code> | Save Some containing the bytes of value %0 from byte offset value %1 up to but excluding value %2 in %3, or None for invalid bounds. Here %3 holds choice 1 from row 43. |
| 44 | <code>44 F 60290 match tag1@43 -&gt; B2 X1@43</code> | Use choice 1 from row 43. Go to B2 with 1 byte from row 43. |
| 45 | <code>45 F 60312 ret X1@43</code> | Return 1 byte from row 43 from this region. |
| 46 | <code>46 LEAVE 60216 D1 X1@43</code> | bin.u8 finishes with 1 byte from row 43. |
| 47 | <code>47 BIND 118544 %12=X1@43</code> | Resume bin.uleb128. Store 1 byte from row 43 in %12. |
| 48 | <code>48 F 118582 bytes_concat X1@30 X1@43 -&gt; %13=X2@48</code> | Append value %12 to value %3 and save the combined byte sequence in %13. Here %13 holds 2 bytes from row 48. |
| 49 | <code>49 F 118588 ret X2@48</code> | Return 2 bytes from row 48 from this region. |
| 50 | <code>50 LEAVE 118354 D0 X2@48</code> | bin.uleb128 finishes with 2 bytes from row 48. |
| 51 | <code>51 HALT returned X2@48 F=37 C=0</code> | Finished with 2 bytes from row 48. Count 37 calculation steps and 0 contract steps. |
