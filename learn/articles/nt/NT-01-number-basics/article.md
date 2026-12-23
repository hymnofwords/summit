## The 60-second version

**What stays the same when the numbers change?** A move that adds two preserves parity. A divisor pairs with a second divisor to give the original number. These observations can replace long searches. For questions about groups or digits, check what happens at zero, just below a multiple and exactly on it.

- **Parity** ([[NT-01.01]]). Find a count that every move changes by an even amount. If the target has the other parity, it is unreachable. Matching parity proves nothing, so build the moves. In code, test oddness with `x % 2 != 0`, because `-7 % 2` is `-1`.
- **Floor and ceiling** ([[NT-01.02]]). For `a ≥ 0` and `b > 0`, the ceiling is `a / b + (a % b != 0)`. For `d > 0`, count multiples in `[l, r]` with `⌊r/d⌋ − ⌊(l−1)/d⌋`. If a numerator is negative, remember that C++ integer division rounds towards zero.
- **Digits** ([[NT-01.03]]). `n % 10` is the last digit and `n /= 10` removes it. Use a `do-while` so that 0 has one digit. A number and its digit sum leave the same remainder modulo 9. A `long long` has at most 19 digits.
- **gcd and lcm** ([[NT-01.04]]). The largest modulus giving every value the same remainder is the gcd of the differences, unless all values are equal. Then every positive modulus works. For positive `a` and `b`, divide by their gcd before multiplying to find the lcm.
- **Divisors in** `O(√n)` ([[NT-01.05]]). For positive `n`, try `d` from `1` while `d <= n / d`. Each divisor pairs with `n / d`. Count equal partners once. Only squares have an odd number of divisors.
- **Counting divisors** ([[NT-01.06]]). With `n = Π p^e`, the count is `Π (e + 1)` and the sum is `Π (1 + p + … + p^e)`. A sieve adds 1 to every multiple of every `d` to count for all numbers up to `N`.

## Use this when

**You are on Ladder days 121 to 128.** These days are the number-basics block. Day 125 is a contest day and day 126 is a review day. Use the four tasks below on day 128, and for each one write down which of the six tools it needs before you code.

**A statement says "possible", "impossible" or "can you reach".** Look for an invariant and test its parity ([[NT-01.01]]).

**A statement has "at least", "at most", "how many fit" or "how many are needed".** Write it as a floor or a ceiling ([[NT-01.02]]).

**A statement is about the digits of a number.** Take the digits apart with `% 10` and `/ 10` ([[NT-01.03]]).

**A statement mentions "same remainder", "common time", "reduce", "measure" or "reachable positions".** Think gcd and lcm ([[NT-01.04]]).

**A statement asks about divisors of one big number.** Think pairs `(d, n / d)` and the formula over exponents ([[NT-01.05]], [[NT-01.06]]).

**Not this article:**
- Primes in bulk, the sieve of Eratosthenes, prime factorisation of many numbers: the next number-theory articles.
- Modular arithmetic with a prime modulus, powers modulo `p`, inverses: later number-theory articles.
- General proof technique: [[MTH-02]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that explains the failure.

1. **Did a negative number reach** `/` **or** `%`**?** C++ truncates towards zero, so the floor and the remainder differ from what you expect ([[NT-01.02]]).
2. **Is the ceiling written correctly?** For `a ≥ 0` use `a / b + (a % b != 0)`. Plain `a / b` with no repair is a floor.
3. **Is the oddness test safe?** Use `x % 2 != 0`, never `x % 2 == 1` ([[NT-01.01]]).
4. **Could a product or a sum overflow?** Check `a * b`, `a + b − 1`, `d * d` and the lcm against the limit. Use `long long`, divide first, or cap ([[LNG-04.03]]).
5. **Is the zero or one case right?** Check `n = 0` for digits, `n = 1` for divisors, `gcd(0, x)` and `lcm(0, x)`.
6. **Does the loop stop at** `d * d > n`**?** A loop up to `n` is too slow once `n` passes about 10⁸.
7. **Is a square root counted twice?** Add the partner `n / d` only when `d != n / d`.
8. **Does the approach scale to the number of queries?** `q · √n` steps may be too many. Prepare all answers up to `N` with a sieve, or use a formula ([[NT-01.06]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| odd test | `x % 2 != 0` or `x & 1` |
| pairs with equal parity | `e * (e - 1) / 2 + o * (o - 1) / 2` |
| floor of `a / b`, any sign, `b > 0` | `q = a / b; if (a % b != 0 && a < 0) --q;` |
| remainder in `0..b-1` | `((a % b) + b) % b` |
| ceiling for `a >= 0` | `a / b + (a % b != 0)` |
| multiples of `d` in `l..r` | `r / d - (l - 1) / d` |
| digits, right to left | `do { d = n % 10; n /= 10; } while (n > 0);` |
| digit sum modulo 9 | the same as `n % 9` |
| gcd of a list | start at 0, `g = gcd(g, x)` |
| lcm without overflow | `a / gcd(a, b) * b`, check against the limit first |
| all divisors of `n` | `for (d = 1; d * d <= n; ++d) if (n % d == 0)` add `d` and `n / d` |
| divisor count | product of `(e + 1)` over the prime exponents |

**Sizes to remember.** `long long` holds 19 digits. `lcm(1..43)` passes 10¹⁸. A number up to 10¹⁸ has at most 103,680 divisors, and up to 10⁶ at most 240. Divisors of one number cost `√n`. Euclid takes at most about 90 steps for 64-bit values.

**The three most common mistakes.** Using `/` and `%` on negative numbers as if they were floor and floor remainder. Computing `a * b / gcd`. Looping `d` up to `n` instead of `√n`.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a parity count (01), floor and ceiling with negative numbers (02), digits with a divisibility test (03), and gcd with divisor counting (04). Plan about an hour and a half for all four. For each, say in a comment which tool it needs before you write code.

**Run your code locally.** Open `learn/work/NT-01/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Pairs with an even sum

Read `n` (`1 ≤ n ≤ 2 · 10^5`) and then `n` integers `a₁ … a_n` with `|a_i| ≤ 10^18`. Count the pairs of positions `i < j` for which `a_i + a_j` is even. Print the count.

**Sample input**

```input
5
1 2 3 4 5
```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 01</summary>

A sum is even exactly when both numbers are even or both are odd ([[NT-01.01]]). Count the evens and the odds once, then choose two from each group. The count can reach about `2 · 10^10`, so use `long long`. Negative odd numbers leave remainder `−1` in C++, so test oddness with `!= 0`. In the sample, 1, 3 and 5 are odd (3 pairs) and 2 and 4 are even (1 pair).

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A single number

```input
1
7
```

```output
0
```

**Test 2** — Negative odd numbers

```input
2
-3 5
```

```output
1
```

**Test 3** — Only negative numbers

```input
3
-1 -2 -3
```

```output
1
```

**Test 4** — Values near 10^18

```input
4
1000000000000000000 -1000000000000000000 999999999999999999 -999999999999999999
```

```output
2
```

</details>

#### 02 · Floor, ceiling and remainder

Read `q` (`1 ≤ q ≤ 10^4`), then `q` lines each holding two integers `a` and `b` with `|a| ≤ 10^18` and `1 ≤ b ≤ 10^18`. For each line print three numbers separated by spaces: the floor of `a / b`, the ceiling of `a / b`, and the remainder of `a` after division by `b`, taken in the range `0` to `b − 1`.

**Sample input**

```input
3
7 3
-7 3
0 5
```

**Sample output**

```output
2 3 1
-3 -2 2
0 0 0
```

<details class="spoiler">
<summary>Hint for 02</summary>

C++ rounds `a / b` towards zero, so for negative `a` it can be one too large ([[NT-01.02]]). Compute the remainder first, as `((a % b) + b) % b`. Then `(a − remainder) / b` is the floor exactly, and the ceiling is the floor plus one when the remainder is not 0. Avoid `a + b − 1`, which assumes `a ≥ 0`. In the sample, −7 divided by 3 has floor −3, ceiling −2 and remainder 2.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A huge divisor

```input
2
-1 1000000000000000000
1 1000000000000000000
```

```output
-1 0 999999999999999999
0 1 1
```

**Test 2** — Exact divisions

```input
2
-6 3
6 3
```

```output
-2 -2 0
2 2 0
```

**Test 3** — A large negative numerator

```input
1
-1000000000000000000 7
```

```output
-142857142857142858 -142857142857142857 6
```

**Test 4** — One below the divisor

```input
1
999999999999999999 1000000000000000000
```

```output
0 1 999999999999999999
```

</details>

#### 03 · Divisible by the digit sum

Read a number `N` (`1 ≤ N ≤ 10^7`). Count the integers `x` from 1 to `N` such that `x` is divisible by the sum of its own digits. Print the count.

**Sample input**

```input
20
```

**Sample output**

```output
13
```

<details class="spoiler">
<summary>Hint for 03</summary>

Take the digits of each `x` with `% 10` and `/ 10`, add them, and test `x % digitSum == 0` ([[NT-01.03]]). The digit sum is never 0 for `x ≥ 1`, so the division is safe. About `10^7` numbers with at most 8 digits each is roughly `8 · 10^7` steps, which is fast enough. In the sample, the numbers from 1 to 10 all pass, and so do 12, 18 and 20, which makes 13.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — The smallest limit

```input
1
```

```output
1
```

**Test 2** — A one-digit limit

```input
9
```

```output
9
```

**Test 3** — A three-digit limit

```input
100
```

```output
33
```

**Test 4** — A four-digit limit

```input
1000
```

```output
213
```

</details>

#### 04 · Square tiles

Read two integers `w` and `h` (`1 ≤ w, h ≤ 10^9`), the sides of a rectangular floor in cells. Print three numbers separated by spaces: the side of the largest square tile that covers the floor exactly, the number of those tiles needed, and the number of different square sizes (any side length) that cover the floor exactly.

**Sample input**

```input
12 18
```

**Sample output**

```output
6 6 4
```

<details class="spoiler">
<summary>Hint for 04</summary>

A square of side `s` covers the floor exactly when `s` divides both `w` and `h`, so the tile sizes are the common divisors, and the largest is `gcd(w, h)` ([[NT-01.04]]). The common divisors of `w` and `h` are exactly the divisors of that gcd, so list the divisors of the gcd with the `√` loop ([[NT-01.05]]). The tile count is `(w / g) · (h / g)`, which can reach `10^18`, so use `long long`. For the sample, `gcd(12, 18) = 6` has divisors 1, 2, 3 and 6.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Coprime sides

```input
7 13
```

```output
1 91 1
```

**Test 2** — A square floor

```input
36 36
```

```output
36 1 9
```

**Test 3** — A strip of width 1

```input
1000000000 1
```

```output
1 1000000000 1
```

**Test 4** — Neighbouring sides

```input
999999999 1000000000
```

```output
1 999999999000000000 1
```

</details>
