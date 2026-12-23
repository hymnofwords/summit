## The 60-second version

A variable’s type limits what it can store. **Check the operands of each operation as well as the destination.** Two ordinary integers can overflow during multiplication before a wider variable receives the result. Work out the largest intermediate value first, then choose the types that will actually perform the calculation.

- `int x = 5;` makes a box with a name, a type and a first value. `x = 7;` replaces the value. It is a step, not an equation ([[LNG-04.01]]).
- `int` holds about **2·10^9**, `long long` about **9·10^18**. Put the largest allowed values into your formula before you choose ([[LNG-04.02]]).
- int · int is calculated as `int`, even if the result goes into a `long long`. Convert one number **first**: `(long long)a * b` ([[LNG-04.03]]).
- whole / whole cuts the fraction off, towards zero. Multiply first and divide last, or make one number a decimal: `1.0 * a / b` ([[LNG-04.04]]).
- A `double` has about 15 good digits. Whole numbers are exact up to 2^53, about 9·10^15. 0.1 isn't exact at all ([[LNG-04.05]]).
- Don't compare decimals with `==`. Count in whole units, compare products in place of fractions, or use a tolerance, in this order ([[LNG-04.06]]).
- If only the middle of a calculation is too large, `__int128` holds up to about 10^38 ([[LNG-04.07]]).

## Use this when

**You are on Ladder days 10 and 11.** Read sections 01 to 04 in order and solve tasks 01 and 02 below. Sections 05 and 06 belong to day 11. Section 07 can wait until you meet limits of 10^18 in products.

**The output is negative, and it should be positive.** An overflow: [[LNG-04.03]].

**The samples pass, and a large test fails.** Make the table of largest values from [[LNG-04.02]], also for the steps in the middle.

**The result is 0, or it has no fraction.** Whole division: [[LNG-04.04]].

**The answer is off by one for large inputs.** Look for `sqrt`, `pow`, or a whole number that went through a `double`: [[LNG-04.05]].

**A loop with decimals runs once too often, or never ends.** [[LNG-04.06]].

**One cent is missing.** `(int)(x * 100)`: [[LNG-04.06]].

**Not this article:**
- How to print a fixed number of decimals: [[LNG-03.07]].
- Precedence, `+=`, `++` and rounding up: the article on operators (LNG-05).
- Answers modulo 10^9 + 7: the article on modular arithmetic (NT-03).
- Single bits and `&`, `|`, `^`: the article on binary numbers (BITS-01).

## When you're stuck on a problem like this

Ask these in order. Stop at the first one that gives you something to do.

1. **What is the largest value of every variable?** Write it beside the variable. Use the limits in the statement, not the sample ([[LNG-04.02]]).
2. **What is the largest value in the middle of each formula?** Products and sums first ([[LNG-04.02]]).
3. **In which type is each operation done?** Look at its two neighbours ([[LNG-04.03]]).
4. **Should the answer keep a fraction?** With two integer operands, `/` discards the fractional part before assignment ([[LNG-04.04]]).
5. **Can either operand be negative?** Check how truncation affects the result. Rule out a zero divisor before `/` or `%` ([[LNG-04.04]]).
6. **Do I really need decimals?** Cents, minutes, squares and products are whole numbers ([[LNG-04.06]]).
7. **If I need them: how many digits are true at the end?** Steps · largest value · 10^−16 ([[LNG-04.05]]).
8. **Does every variable have a first value?** ([[LNG-04.01]])
9. **What does the checking build say about the largest input?** Run it once, before you submit ([[LNG-04.03]]).

## Cheat card

**Types.**

| Type | Holds | Bytes |
|---|---|---:|
| `int` | up to 2,147,483,647, about 2·10^9 | 4 |
| `long long` | up to about 9.2·10^18 | 8 |
| `__int128` | up to about 1.7·10^38, no `cin` or `cout` | 16 |
| `double` | about 15 digits, whole numbers exact up to 9·10^15 | 8 |
| `long double` | about 18 digits with GNU C++ | 16 |
| `char` | one character, really a number: `'0'` is 48, `'A'` is 65 | 1 |
| `bool` | `true` or `false`, printed as 1 or 0 | 1 |

**Which type?**

| Largest value | Type |
|---|---|
| Sum of 2·10^5 values up to 10^9 | 2·10^14: `long long` |
| Product of two values up to 10^9 | 10^18: `long long` |
| Number of pairs of 10^5 things | 5·10^9: `long long` |
| Product of two values up to 10^18 | 10^36: `__int128` |

**Write it like this.**

| You want | You write |
|---|---|
| Exchange two values | `swap(a, b);` |
| A large product of two `int` | `1LL * a * b` |
| Is n · p at most k? | `n <= k / p` (p > 0) |
| The middle | `left + (right - left) / 2` |
| Percent, rounded down | `100 * part / total` |
| A decimal quotient | `1.0 * a / b` |
| Nearest whole number of a/b (positive) | `(a + b / 2) / b` |
| Non-negative remainder for `m > 0` | `auto r = x % m; if (r < 0) r += m;` |
| Odd? | `x % 2 != 0` |
| Digit from a character | `c - '0'` |
| Euros to cents | `llround(x * 100)` |
| Is a/b larger than c/d (b, d > 0)? | `a * d > c * b` |
| Nearly equal | `abs(a - b) <= 1e-9 * max({1.0, abs(a), abs(b)})` |
| Root of x, cut | `s = sqrt(x)`, then repair with `s * s` and `(s + 1) * (s + 1)` |
| a · b mod m with large m | `(__int128)a * b % m` |

**Powers of two:** 2^10 ≈ 10^3, 2^20 ≈ 10^6, 2^30 ≈ 10^9, 2^60 ≈ 10^18.

**Most common mistakes.** `long long x = a * b` with two `int`. `part / total * 100`. `double avg = sum / n`. `v.size() - 1` for an empty list. `x % 2 == 1` for negative x. `while (x != 1.0)`. A variable without a first value.

### Practice assignment · Five problems

The calculations are short. What counts is the choice of the types and the order of the steps. Tasks 01 to 04 use sections 01 to 06. Task 05 is for section 07, so leave it for later if you haven't read that one. Plan about an hour and a half.

**Before you code, write the table:** each step of your formula, with its largest value. Then choose the types. Only after that, type.

**Run your code.** Open `learn/work/LNG-04/Practice`, write your solution in the matching file and run `node check.mjs 01` from that folder.

#### 01 · The concert

A hall has some rows with equally many seats. A percentage of all seats has been sold, **rounded down** to a whole number of tickets. Every ticket costs the same. Print the number of tickets sold and the income in cents.

**Input** — Three lines: the number of rows and the seats per row (1 to 10^6 each), the percentage (a whole number from 0 to 100), and the price of a ticket in cents (1 to 10^6).

**Output** — Two lines: the tickets sold, and the income in cents.

**Sample input**

```input
30 40
75
1250
```

**Sample output**

```output
900
1125000
```

The hall has 1200 seats, and 75 percent of them are 900.

<details class="spoiler">
<summary>Hint for 01</summary>

There are three multiplications and one division. In which order do you lose nothing? And how large is the largest number on the way?

</details>

<details class="spoiler">
<summary>Check 01 against 3 more cases</summary>

`rows * seats * percent / 100` with `long long`. The largest value before the division is 10^14, and the income is at most 10^18.

**Test 1**

```input
3 3
50
100
```

```output
4
400
```

Half of nine seats is 4.5, so 4 tickets. If you got 0, you divided the percentage by 100 first.

**Test 2**

```input
50000 50000
99
100
```

```output
2475000000
247500000000
```

A negative number here means that rows · seats was calculated as `int`.

**Test 3**

```input
1000000 1000000
100
1000000
```

```output
1000000000000
1000000000000000000
```

</details>

<details>
<summary>02 · Turn the clock back</summary>

A clock shows a time. Turn it back by x minutes. Which time does it show now?

**Input** — The time in the form HH:MM, from 00:00 to 23:59, and on the next line x (0 to 10^18).

**Output** — The new time in the same form, always with two digits on each side of the colon.

**Sample input**

```input
14:05
50
```

**Sample output**

```output
13:15
```

<details class="spoiler">
<summary>Hint for 02</summary>

Read the time as a number, one character and a number. Then use a single number for the time: minutes since midnight. After how many minutes does the clock show the same time again?

</details>

<details class="spoiler">
<summary>Check 02 against 3 more cases</summary>

With `now = h * 60 + m - x`, the new time is `(now % 1440 + 1440) % 1440`. The hours are this value `/ 60` and the minutes are `% 60`. Both need `setw(2)` and `setfill('0')`.

**Test 1**

```input
00:10
15
```

```output
23:55
```

If you see a minus sign, the remainder was negative.

**Test 2**

```input
00:00
1440
```

```output
00:00
```

Exactly one day. Without the second `%` you get `24:00`.

**Test 3**

```input
23:59
1000000000000000000
```

```output
13:19
```

x needs a `long long`. A loop that subtracts 1440 again and again would take far too long.

</details>

</details>

<details>
<summary>03 · The speed camera</summary>

Two cameras measure how long a car needs for a stretch of road. For each car, decide whether its average speed was higher than the limit. A car that drove **exactly** at the limit is fine.

**Input** — The first line has t (1 ≤ t ≤ 1,000). Each of the next t lines has the length of the road in metres (1 to 10^9), the time in seconds (1 to 10^9) and the limit in kilometres per hour (1 to 1,000). All are whole numbers.

**Output** — For each car `TOO FAST` or `OK`.

**Sample input**

```input
3
100 4 90
101 4 90
5000 600 50
```

**Sample output**

```output
OK
TOO FAST
OK
```

The first car drove 25 metres per second. That is exactly 90 kilometres per hour.

<details class="spoiler">
<summary>Hint for 03</summary>

Write the condition on paper with fractions: metres/1000 divided by seconds/3600 is larger than the limit. Now multiply until no fraction is left.

</details>

<details class="spoiler">
<summary>Check 03 against 2 more cases</summary>

`metres * 3600 > limit * 1000 * seconds`. The right side is at most 10^15.

**Test 1**

```input
1
1100 132 30
```

```output
OK
```

1100 metres in 132 seconds are exactly 30 kilometres per hour. With `double`, `1.0 * metres / seconds * 3.6` comes out a tiny bit above 30, and an honest driver gets a fine.

**Test 2**

```input
2
1000000000 1 1000
1 1000000000 1
```

```output
TOO FAST
OK
```

</details>

</details>

<details>
<summary>04 · The receipt</summary>

You check a receipt. It has a list of prices and a printed total. Is the total right?

**Input** — The first line has n (1 ≤ n ≤ 10^5). Then follow n prices from 0.01 to 10000.00, and after them the printed total. All have exactly two decimals.

**Output** — `CORRECT`, or by how many cents the printed total is off, as a positive whole number.

**Sample input**

```input
3
0.10 0.20 0.29
0.59
```

**Sample output**

```output
CORRECT
```

<details class="spoiler">
<summary>Hint for 04</summary>

In which unit are all these numbers whole? How do you get there from a `double` without losing a cent?

</details>

<details class="spoiler">
<summary>Check 04 against 3 more cases</summary>

Turn every price into cents with `llround(price * 100)` directly after reading. Add the cents in a `long long`, do the same with the total, and compare with `==`.

**Test 1**

```input
2
0.10 0.20
0.31
```

```output
1
```

**Test 2**

```input
1
0.29
0.28
```

```output
1
```

If you print 0 or `CORRECT` here, your conversion cuts: 0.29 became 28 cents.

**Test 3**

```input
3
10000.00 10000.00 9999.99
30000.00
```

```output
1
```

</details>

</details>

<details>
<summary>05 · Two fields</summary>

Two rectangular fields are for sale. Which one is larger, and by how much?

**Input** — The first line has t (1 ≤ t ≤ 1,000). Each of the next t lines has four whole numbers a, b, c and d from 1 to 10^18. The first field measures a by b, the second one c by d.

**Output** — For each pair `FIRST` or `SECOND`, a space, and the difference of the areas. If both are equally large, print only `SAME`.

**Sample input**

```input
3
3 4 2 5
6 6 4 9
10 10 11 10
```

**Sample output**

```output
FIRST 2
SAME
SECOND 10
```

<details class="spoiler">
<summary>Hint for 05</summary>

How many digits can an area have? And how many can the difference have? The difference has to be printed, so think about the narrow door.

</details>

<details class="spoiler">
<summary>Check 05 against 3 more cases</summary>

Calculate both areas as `(__int128)a * b`. Subtract the smaller one from the larger one, so that the difference is never negative. Print it digit by digit.

**Test 1**

```input
1
1000000000000000000 1000000000000000000 1000000000000000000 999999999999999999
```

```output
FIRST 1000000000000000000
```

**Test 2**

```input
2
1000000000000000000 1000000000000000000 1 1
1 1 1000000000000000000 1000000000000000000
```

```output
FIRST 999999999999999999999999999999999999
SECOND 999999999999999999999999999999999999
```

36 digits. If your output is shorter, the difference went through a `long long`.

**Test 3**

```input
1
4000000001 3999999999 4000000000 4000000000
```

```output
SECOND 1
```

The areas have 20 digits and differ by 1. A `double` sees no difference at all.

</details>

</details>

#### Where to return if you get stuck

- **01** · [[LNG-04.04|Whole division]] for the order, [[LNG-04.03|Overflow]] for the types.
- **02** · [[LNG-04.04|Whole division]], the part about going in a circle, [[LNG-04.01|Variables and their types]] for the `char`, and [[LNG-03.07|Printing decimals]] for `setw`.
- **03** · [[LNG-04.06|Comparing decimals]], Example 2.
- **04** · [[LNG-04.06|Comparing decimals]], Examples 1 and 3.
- **05** · [[LNG-04.07|__int128]], Example 2.
