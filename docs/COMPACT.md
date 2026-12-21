# reading

Compact source · English reading guide

This guide explains source code. Check the original instructions and rules for evidence.

## absolute

If the first argument is less than 0, return (0) minus (the first argument), with a trap on signed 64-bit overflow. Otherwise return the first argument.

Compact syntax reading.

**Called by**  largest_absolute


### Source lines

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| Line 3 | <code>fn absolute (i) -&gt; i</code> | absolute takes signed 64-bit integer and returns signed 64-bit integer. |
| Line 4 | <code>  ? (&gt; $0 -9223372036854775808)</code> | Require before entry that the first argument is greater than -9223372036854775808. |
| Line 5 | <code>  ! (&gt;= $ret 0)</code> | Require on return that the return value is at least 0. |
| Line 6 | <code>  = (if (&lt; $0 0) (- 0 $0) $0)</code> | If the first argument is less than 0, return (0) minus (the first argument), with a trap on signed 64-bit overflow. Otherwise return the first argument. |

## safe_div

Evaluate all three arguments. For division by zero or −2^63 divided by −1, use the third argument as the fallback. Otherwise divide the first argument by the second argument and use the quotient rounded toward zero.

Compact syntax reading.

**Called by**  arithmetic


### Source lines

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| Line 8 | <code>fn safe_div (i i i) -&gt; i = (sdiv_or $0 $1 $2)</code> | safe_div takes 3 arguments of type signed 64-bit integer and returns signed 64-bit integer. Evaluate all three arguments. For division by zero or −2^63 divided by −1, use the third argument as the fallback. Otherwise divide the first argument by the second argument and use the quotient rounded toward zero. |

## bigger

If the first argument is greater than the second argument, return the first argument. Otherwise return the second argument.

Compact syntax reading.

**Called by**  largest_absolute


### Source lines

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| Line 10 | <code>fn bigger (i i) -&gt; i = (if (&gt; $0 $1) $0 $1)</code> | bigger takes 2 arguments of type signed 64-bit integer and returns signed 64-bit integer. If the first argument is greater than the second argument, return the first argument. Otherwise return the second argument. |

## largest_absolute

Return bigger(absolute(the first argument), absolute(the second argument)).

Compact syntax reading.

**Calls**  bigger · absolute

**Called by**  arithmetic


### Source lines

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| Line 12 | <code>fn largest_absolute (i i) -&gt; i</code> | largest_absolute takes 2 arguments of type signed 64-bit integer and returns signed 64-bit integer. |
| Line 13 | <code>  ? (&amp; (&gt; $0 -9223372036854775808) (&gt; $1 -9223372036854775808))</code> | Require before entry that (the first argument is greater than -9223372036854775808) and (the second argument is greater than -9223372036854775808). |
| Line 14 | <code>  = (@bigger (@absolute $0) (@absolute $1))</code> | Return bigger(absolute(the first argument), absolute(the second argument)). |

## arithmetic

Contains 2 assertions involving safe_div, largest_absolute.

Compact syntax reading.

**Calls**  safe_div · largest_absolute


### Source lines

| Location | BAIFAI | In plain English |
| --- | --- | --- |
| Line 16 | <code>test arithmetic =</code> | Define the test arithmetic. |
| Line 17 | <code>  (do</code> | Evaluate the expressions in order and use the last result. |
| Line 18 | <code>    (assert (== (@safe_div 9 0 42) 42))</code> | Check that safe_div(9, 0, 42) equals 42. |
| Line 19 | <code>    (assert (== (@largest_absolute -7 4) 7)))</code> | Check that largest_absolute(-7, 4) equals 7. |
