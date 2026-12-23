## The 60-second version

**Write out the first few terms and the last one.** A constant difference suggests an arithmetic sum. A constant ratio suggests a geometric sum. If each term subtracts something a later term adds back, look for cancellation. Keep the endpoints visible until you know which terms survive.

- **Arithmetic and geometric series** ([[MTH-03.01]]). An arithmetic sum is `n · (first + last) / 2`. For a nonzero step `d`, the term count is `(last − first) / d + 1`. The sum `1 + r + … + r^(n−1)` is `n` if `r = 1`, otherwise `(r^n − 1) / (r − 1)`. Under a modulus, the halving method works even when `r − 1` has no inverse.
- **Power sums** ([[MTH-03.02]]). `Σi = n(n + 1)/2`, `Σi² = n(n + 1)(2n + 1)/6`, `Σi³ = (n(n + 1)/2)²`. A range is `F(r) − F(l − 1)`. The product in the formula can overflow while the answer still fits, so divide early or use `__int128`.
- **Telescoping** ([[MTH-03.03]]). If every term is `g(i + 1) − g(i)`, the sum is `g(last + 1) − g(first)`. Partial fractions, `i · i! = (i + 1)! − i!` and products of consecutive numbers all telescope. A prefix-sum range is a telescoped difference.
- **Harmonic sums** ([[MTH-03.04]]). The gap between `1 + 1/2 + … + 1/n` and `ln n` approaches `0.5772…`. Visiting the multiples of every `d ≤ n` takes about `n ln n` steps.
- **Finite calculus** ([[MTH-03.05]]). A forward difference is `Δf(x) = f(x + 1) − f(x)`. Summation by parts helps with weighted sums. For example, `Σ i · 2^i` over `0 ≤ i < n` equals `(n − 2) · 2^n + 2`. The last index is `n − 1`.

## Use this when

**No Ladder days are assigned to this topic.** Use it as a toolbox after the number-basics block ([[NT-01]]). Whenever a solution has a loop whose cost you need to know, or an answer that is a sum over a huge range, come back to the five tools above.

**A loop adds a pattern and the range is huge.** Work out the closed form first ([[MTH-03.01]], [[MTH-03.02]]).

**A statement asks for "the smallest number of steps so that the total reaches S".** The total grows steadily, so binary search on the number of terms with an exact formula ([[MTH-03.01]], [[SRC-03]]).

**A statement asks for a geometric sum modulo any number, with a huge count.** Use the halving recurrence, which needs no inverse ([[MTH-03.01]]).

**A loop visits multiples, or a sieve fills a table.** The total work is `n ln n` ([[MTH-03.04]]).

**A sum looks hard and has a pattern in its small cases.** Write the terms as differences, then try telescoping, then summation by parts ([[MTH-03.03]], [[MTH-03.05]]).

**Not this article:**
- Counting arrangements and choices with binomials: [[CMB-01]].
- Proof by induction and invariants: [[MTH-02]].
- Divisor sums and prime-based formulas: [[NT-01]] and the later number-theory articles.

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that explains the failure.

1. **Is the count of terms right?** For first, last and step `d`, the count is `(last − first) / d + 1`. Test it on a three-term example.
2. **Does an intermediate product overflow?** Check `n · (n + 1) · (2n + 1)`, `n · (2a + (n − 1) d)` and `r^n`. Use `__int128`, divide first, or reduce modulo `m` ([[LNG-04.03]]).
3. **Did you divide by something that has no inverse?** Modulo a composite, `r − 1` or `4` may not be invertible. Use the halving recurrence, or divide the exact multiple first.
4. **Are the range ends right?** A range `l … r` is `F(r) − F(l − 1)`. Check `l = r` and `l = 1`.
5. **Does the closed form match a loop?** Run both for `n = 0, 1, 2, 3` and for a random `n`. A shift or a boundary slip shows up at once ([[CON-03.07]]).
6. **Is the loop really quadratic?** A loop over multiples is `n ln n`. A halving loop is linear. Count the inner steps as a sum before you judge.
7. **Did the telescoping terms cancel the way you expect?** Write the first two and the last two terms in full and see which values survive.
8. **Is the right edge half-open?** The fundamental theorem of finite calculus sums to `b − 1`. Check `n = 1` by hand.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| sum `1 … n` | `n * (n + 1) / 2` |
| sum of squares `1 … n` | halve the even factor, divide one factor by 3, then multiply, or use `__int128` |
| sum of cubes | `t = n * (n + 1) / 2; t * t` in `__int128` |
| range of squares | `F(r) - F(l - 1)` |
| arithmetic sum, `n` terms | `n * (2 * a + (n - 1) * d) / 2` in `__int128` |
| number of terms | `(last - first) / d + 1` |
| geometric sum, small case | `(r^n - 1) / (r - 1)`, and `n` if `r == 1` |
| geometric sum modulo `m` | halving: `S(2k) = S(k) * (1 + r^k)`, `S(2k + 1) = 1 + r * S(2k)` |
| pairs `i < j` / triples | `n(n - 1) / 2` / `n(n - 1)(n - 2) / 6` |
| range sum of an array | `P[r + 1] - P[l]` |
| `H_n` for large `n` | `ln n + 0.5772156649` |
| `Σ i · 2^i`, `i < n` | `(n - 2) * 2^n + 2` |
| `Σ i(i + 1)(i + 2)`, `i ≤ n` | `n(n + 1)(n + 2)(n + 3) / 4` |

**Sizes to remember.** `Σi² ≤ 9.2 · 10¹⁸` holds up to `n = 3,024,616`, but the plain product overflows at `n = 1,664,511`. `Σi³` fits up to `n = 77,935`. `H_n` is about 14.4 at one million and 19 at one hundred million. A loop over multiples with `n = 10⁷` does about `1.6 · 10⁸` steps.

**Three checks.** Will the product fit before you divide? Does the denominator have an inverse under the modulus? For a range starting at `l`, did you subtract `F(l − 1)`?

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a count of terms with a binary search on an exact sum (01), a geometric sum modulo any `m` (02), range sums of numbers and squares (03), and a telescoping closed form under a modulus (04). Plan about an hour and a half for all four. Before you write code, write the formula you will use as a comment.

**Run your code locally.** Open `learn/work/MTH-03/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Fewest rows

A hall has rows of seats. The first row has `a` seats, and every next row has `d` seats more than the one before. Read three integers `a`, `d` and `S` (`1 ≤ a ≤ 10^9`, `0 ≤ d ≤ 10^9`, `1 ≤ S ≤ 10^18`). Print the smallest number of rows whose seats add up to at least `S`.

**Sample input**

```input
3 4 55
```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 01</summary>

The total grows with the number of rows, so binary search on the number of rows ([[SRC-03]]). The total of `n` rows is `n · (2a + (n − 1) d) / 2` ([[MTH-03.01]]), and that product can reach `10^27`, so compute it in `__int128`. With `d = 0` the answer can be as large as `S`, so the search range is `1 … S`. With `d ≥ 1` it is at most about `1.5 · 10^9`. In the sample, five rows hold `3 + 7 + 11 + 15 + 19 = 55` seats, and the total must reach 55 exactly, so use `≥`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One row is enough

```input
5 2 1
```

```output
1
```

**Test 2** — One seat more than an exact total

```input
3 4 56
```

```output
6
```

**Test 3** — A huge step and a huge target

```input
1000000000 1000000000 1000000000000000000
```

```output
44721
```

**Test 4** — The same number of seats in every row

```input
7 0 1000000000000000000
```

```output
142857142857142858
```

</details>

#### 02 · Geometric sum modulo m

Read three integers `r`, `n` and `m` (`1 ≤ r ≤ 10^18`, `1 ≤ n ≤ 10^18`, `2 ≤ m ≤ 10^18`). Print `(1 + r + r² + … + r^(n−1)) mod m`. The modulus `m` is not necessarily a prime.

**Sample input**

```input
2 10 1000
```

**Sample output**

```output
23
```

<details class="spoiler">
<summary>Hint for 02</summary>

The formula `(r^n − 1) / (r − 1)` needs a division, and modulo a composite `m` the number `r − 1` may have no inverse ([[MTH-03.01]]). Split the sum in halves instead: the sum of `2k` terms is the sum of `k` terms times `1 + r^k`, and the sum of `2k + 1` terms is `1 + r` times the sum of `2k` terms. Carry the power `r^k` along with the sum. Products of two residues below `10^18` reach `10^36`, so multiply in `__int128`. In the sample, `1 + 2 + … + 512 = 1023`, and `1023 mod 1000 = 23`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Ratio ten, a modulus that shares its factors

```input
10 1000000000000000000 1000000
```

```output
111111
```

**Test 2** — Ratio one

```input
1 1000000000000000000 7
```

```output
1
```

**Test 3** — Huge numbers everywhere

```input
123456789123456789 987654321987654321 999999999999999989
```

```output
615238352050417622
```

**Test 4** — A single term

```input
5 1 2
```

```output
1
```

</details>

#### 03 · Sums of numbers and squares

Read `q` (`1 ≤ q ≤ 2 · 10^4`), then `q` lines each holding two integers `l` and `r` (`1 ≤ l ≤ r ≤ 2 · 10^6`). For each line print two numbers separated by a space: the sum of the integers from `l` to `r`, and the sum of their squares.

**Sample input**

```input
3
1 3
4 6
10 10
```

**Sample output**

```output
6 14
15 77
10 100
```

<details class="spoiler">
<summary>Hint for 03</summary>

Use the prefix forms `F1(n) = n(n + 1)/2` and `F2(n) = n(n + 1)(2n + 1)/6`, and subtract: `F(r) − F(l − 1)` ([[MTH-03.02]]). The sum of squares up to `2 · 10^6` is about `2.7 · 10^18`, which fits in `long long`, but the product `n(n + 1)(2n + 1)` is about `1.6 · 10^19`, which does not. Compute the product in `__int128`, or divide the factors early. In the sample, the squares from 4 to 6 are `16 + 25 + 36 = 77`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — The whole range

```input
1
1 2000000
```

```output
2000001000000 2666668666667000000
```

**Test 2** — Single numbers

```input
2
1 1
2000000 2000000
```

```output
1 1
2000000 4000000000000
```

**Test 3** — A range in the middle

```input
1
1000000 1999999
```

```output
1499999500000 2333331833333500000
```

**Test 4** — Short ranges and the top end

```input
3
5 5
1 100
1999999 2000000
```

```output
5 25
5050 338350
3999999 7999996000001
```

</details>

#### 04 · Sum of i(i+1)(i+2)

Read `T` (`1 ≤ T ≤ 2 · 10^4`), then `T` values of `n` (`1 ≤ n ≤ 10^18`), one per line. For each `n` print `1·2·3 + 2·3·4 + … + n(n + 1)(n + 2)` modulo `1 000 000 007`.

**Sample input**

```input
4
1
2
3
10
```

**Sample output**

```output
6
30
90
4290
```

<details class="spoiler">
<summary>Hint for 04</summary>

Find a telescoping form ([[MTH-03.03]]): `i(i + 1)(i + 2) = [i(i + 1)(i + 2)(i + 3) − (i − 1)i(i + 1)(i + 2)] / 4`, so the sum is `n(n + 1)(n + 2)(n + 3) / 4`. Among four consecutive numbers one is a multiple of 4. Divide that one by 4 **before** reducing modulo `10^9 + 7`, then multiply the four factors modulo the prime, reducing each factor first. In the sample, `n = 2` gives `6 + 24 = 30`, and `2 · 3 · 4 · 5 / 4 = 30`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — The largest n

```input
1
1000000000000000000
```

```output
1624350
```

**Test 2** — Values next to the modulus

```input
3
999999999 1000000007 1000000006
```

```output
420
0
0
```

**Test 3** — Two small values

```input
2
4 5
```

```output
210
420
```

**Test 4** — Two values near the modulus

```input
2
1000000006 1000000003
```

```output
0
6
```

</details>
