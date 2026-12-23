## The 60-second version

On paper, two equal formulas give the same answer. In C++, one may overflow or throw away a fraction halfway through. **Check the intermediate values.** To sum 1 through 5, dividing 5 by 2 first gives 2 and then multiplying by 6 gives 12. Halve the even factor 6 instead and you get 15. The same habit helps with multiples, divisors and square-root loop bounds.

- For `d > 0`, test divisibility with `n % d == 0`. In a positive interval `1 ≤ lo ≤ hi`, count multiples with `hi / d − (lo − 1) / d` ([[MTH-01.01]]).
- For `m > 0`, compute `r = a % m`. If `r < 0`, add `m` once. For example, `-7 % 3` gives `-1`, and `-1 + 3` gives `2` ([[MTH-01.02]]).
- Test oddness with `x % 2 != 0` or `x & 1`, never `x % 2 == 1`. A sum is odd exactly when it has an odd number of odd terms ([[MTH-01.03]]).
- For `n ≥ 2`, try divisors from `x = 2` while `x <= n / x`. Finding one proves `n` is composite. `1` is neither prime nor composite ([[MTH-01.04]]).
- For positive `n`, test each `i` from `1` while `i <= n / i`. If `n % i == 0`, record `i` and its partner `n / i`. Record the partner only if different ([[MTH-01.05]]).
- `std::gcd` and `std::lcm` live in `<numeric>`. Start a running gcd at `0` and a running lcm at `1`. Try both on the first value `6` to see why ([[MTH-01.06]]).
- For positive `a` and `b`, let `g = gcd(a, b)`. Check `a / g <= LIMIT / b` before computing `a / g * b` ([[MTH-01.07]]).
- `1 + ⋯ + n = n(n + 1) / 2`, squares `n(n + 1)(2n + 1) / 6`, geometric `a(r^m − 1) / (r − 1)`. Multiply first and divide last, or halve the even factor ([[MTH-01.08]]).

## Use this when

**You are on Ladder day 50.** Read [[MTH-01.01]], [[MTH-01.02]] and [[MTH-01.03]], then solve task 01 (`Dial after commands`). Focus on the floor remainder, on checking `d != 0`, and on testing negative samples.

**You are on Ladder day 51.** Read [[MTH-01.04]] and [[MTH-01.05]], then solve task 02 (`Divisor report`). Focus on `i * i <= n` with `long long`, on perfect squares and on `n = 1`.

**You are on Ladder day 52.** Read [[MTH-01.06]], [[MTH-01.07]] and [[MTH-01.08]], then solve tasks 03 (`Two lighthouses`) and 04 (`Gifts at multiples`). Focus on dividing before multiplying, on the capped lcm and on the sum of multiples.

**Your program prints a negative number where the answer must be in** `0 … m − 1`. Add the modulus and take `%` again: [[MTH-01.02]].

**Your program is right on small tests and wrong on big ones, and it uses** `a * b / g`. Divide first: [[MTH-01.07]].

**A prime test or divisor loop times out for** `n` **near** `10^12`. Stop at `i * i <= n`: [[MTH-01.04]] and [[MTH-01.05]].

**A perfect square reports one divisor too many.** Check `n / i != i` before adding the partner: [[MTH-01.05]].

**Your answer for a sum over** `1 … n` **is off by half, or negative.** Multiply before dividing, and use `long long`: [[MTH-01.08]].

**Not this article:**
- Sieves, fast factorisation and many queries: [[NT-02]].
- Modular powers, inverses and answers modulo `10^9 + 7`: [[NT-03]].
- Proofs by induction and invariants: [[MTH-02]].
- Extended Euclid and Diophantine equations: [[NT-04]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first line that exposes the bug.

1. **Can the divisor be zero?** Read the constraints, and test `d = 0` if they allow it ([[MTH-01.01]]).
2. **Can a value be negative when you take** `%` **or** `/`? Run a negative sample by hand ([[MTH-01.02]]).
3. **Subtracting under a modulus?** Reduce both operands first. If their difference is negative, add the modulus once ([[MTH-01.02]]).
4. **Does a parity argument settle the question?** Count the odd terms, or colour the board ([[MTH-01.03]]).
5. **Is** `n` **large enough that** `O(n)` **is too slow?** Use `√n` loops for primes and divisors ([[MTH-01.04]], [[MTH-01.05]]).
6. **Does** `x * x` **fit in the type of** `x`? Use `long long` ([[MTH-01.04]]).
7. **Does** `a * b` **fit?** Compute `a / gcd(a, b) * b` and test against the limit ([[MTH-01.07]]).
8. **Can a loop be replaced by a formula?** Check the sum shape: first `n`, multiples, progressions ([[MTH-01.08]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Does `d` divide `n`? | `d != 0 && n % d == 0` |
| Multiples in `[lo, hi]` for positive `lo` and `d` | `hi / d - (lo - 1) / d` |
| Floor remainder (`m > 0`) | `auto r = a % m; if (r < 0) r += m;` |
| Floor quotient | `a / m - (a % m != 0 && (a < 0) != (m < 0))` |
| Subtract under a positive modulus | `floorMod(floorMod(a, m) - floorMod(b, m), m)` |
| Ring position after a shift | `addMod(i, shift, n)` for `n > 0` |
| Is `x` odd? | `x % 2 != 0` or `x & 1` |
| Is `n` prime? | `n >= 2` and no divisor `x` from `2` while `x <= n / x` |
| Divisors of positive `n` | For `i` from 1 while `i <= n / i`, if `n % i == 0`, add both partners, skipping duplicates |
| Divisor count and sum | `∏ (e + 1)` and `∏ (1 + p + ⋯ + p^e)` |
| gcd, lcm | `std::gcd(a, b)`, `a / std::gcd(a, b) * b` |
| gcd of an array | start at `0`, `g = std::gcd(g, x)` |
| lcm fits in `L`? | `a / g <= L / b` before multiplying |
| `1 + ⋯ + n` | `n % 2 == 0 ? n / 2 * (n + 1) : n * ((n + 1) / 2)` |
| Sum of multiples of `d` up to `n` | `k = n / d; d * (k * (k + 1) / 2)` |

**The three most common bugs.** A negative remainder printed or used as an index. `a * b / g` overflowing before the division. `i * i < n` (or `<= sqrt(n)`) missing the square root of a perfect square.

### Practice assignment · Four problems

Each task asks for one complete C++20 program practising the floor remainder on a dial (01), divisors and a prime test up to `10^12` (02), gcd with a safe lcm (03), and a sum of multiples that combines the sum formula with the lcm (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/MTH-01/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Dial after commands

Read integers `m`, `p` and `n`, then `n` integers `d` on the next line (each between `−10^9` and `10^9`, positive or negative). A dial has positions `0 … m − 1` in a circle. It starts at position `p`. Each `d` turns it `d` places forward, and a negative `d` turns it backward. Print the final position, a number from `0` to `m − 1`.

**Sample input**

```input
10 3 3
5 -8 2
```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 01</summary>

Add up `p` and every `d` in a `long long`. Compute `r = total % m` and add `m` if `r < 0`. The total can reach about `10^10`, so an `int` is too small.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One step backward from position `0`

```input
7 0 1
-1
```

```output
6
```

**Test 2** — Four big negative turns (total overflows `int`)

```input
100 50 4
-1000000000 -1000000000 -1000000000 -1000000000
```

```output
50
```

**Test 3** — Negative total with a non-zero remainder

```input
13 5 2
-20 3
```

```output
1
```

**Test 4** — A dial with one position

```input
1 0 3
4 -4 9
```

```output
0
```

</details>

#### 02 · Divisor report

Read an integer `n` with `1 ≤ n ≤ 10^12`. Print three things on one line, separated by single spaces: the number of divisors of `n`, the sum of all divisors of `n`, and `yes` if `n` is prime or `no` if it is not.

**Sample input**

```input
1
```

**Sample output**

```output
1 1 no
```

<details class="spoiler">
<summary>Hint for 02</summary>

Loop `i` from `1` while `i * i <= n`, with `i` a `long long`. Each `i` that divides `n` gives the divisor `i` and the partner `n / i`. Add the partner only when it differs from `i`. A number is prime exactly when it has two divisors.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A perfect square

```input
36
```

```output
9 91 no
```

**Test 2** — A small prime

```input
97
```

```output
2 98 yes
```

**Test 3** — A large number with many divisors

```input
1000000000000
```

```output
169 2499694822171 no
```

**Test 4** — A prime near the upper limit

```input
999999999989
```

```output
2 999999999990 yes
```

</details>

#### 03 · Two lighthouses

Read integers `a` and `b` (each between `1` and `10^18`). Two lighthouses flash every `a` and every `b` seconds, and they flash together at time `0`. Print `gcd(a, b)`, a space, and the next time both flash together. If that time is above `10^18`, print `TOOLATE` in its place.

**Sample input**

```input
12 18
```

**Sample output**

```output
6 36
```

<details class="spoiler">
<summary>Hint for 03</summary>

The next common time is `lcm(a, b) = a / g * b`. Do not multiply first. Check `a / g <= 10^18 / b` before the multiplication, and print `TOOLATE` when the check fails. A value of exactly `10^18` is still allowed.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Coprime numbers whose lcm is just above the limit

```input
1000000000 1000000001
```

```output
1 TOOLATE
```

**Test 2** — Both equal to the limit

```input
1000000000000000000 1000000000000000000
```

```output
1000000000000000000 1000000000000000000
```

**Test 3** — A big gcd makes the lcm small although `a * b` overflows

```input
5000000000 3000000000
```

```output
1000000000 15000000000
```

**Test 4** — Coprime numbers whose lcm is just below the limit

```input
1000000000 999999999
```

```output
1 999999999000000000
```

</details>

#### 04 · Gifts at multiples

Read integers `n`, `a` and `b` (`1 ≤ n ≤ 10^9`, `1 ≤ a, b ≤ 10^18`). Print the sum of all integers from `1` to `n` that are divisible by `a` or by `b` (or both).

**Sample input**

```input
999 3 5
```

**Sample output**

```output
233168
```

<details class="spoiler">
<summary>Hint for 04</summary>

The sum of the multiples of `d` up to `n` is `d · k(k + 1) / 2` with `k = n / d`. Add the sums for `a` and for `b`, then subtract the sum for `lcm(a, b)`, because those numbers were added twice. If the lcm is above `n`, there is nothing to subtract, so cap it instead of overflowing.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Overlap is empty because the lcm is above `n`

```input
10 4 6
```

```output
18
```

**Test 2** — Every number qualifies

```input
1000000000 1 1
```

```output
500000000500000000
```

**Test 3** — Huge `a` and `b` whose product exceeds the signed 64-bit limit

```input
1000000000 4294967296 4294967296
```

```output
0
```

**Test 4** — A small case with overlap

```input
100 6 4
```

```output
1684
```

</details>
