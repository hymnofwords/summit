## The 60-second version

**If a process takes the same linear step again and again,** `n` **steps are one matrix raised to the power** `n`**.** Squaring turns `10^18` steps into sixty.

- **The product.** Row meets column; it composes two sets of relations and is associative ([[ALG-01.01]]).
- **Recurrences.** The state holds the last few terms; a companion matrix advances it ([[ALG-01.02]]).
- **Walks.** The `k`-th power of the adjacency matrix counts walks of `k` edges ([[ALG-01.03]]).
- **Cheapest walks.** Swap multiply for add and add for minimum ([[ALG-01.04]]).
- **Dice sums.** The sum of the previous six terms ([[ALG-01.05]]).
- **Big DP.** A fixed transition with few states is a matrix ([[ALG-01.06]]).

## Use this when

`n` **or** `k` **is far too large to loop over** ([[ALG-01.02]]).

**The state is small,** perhaps up to a few hundred.

**Each step is the same** and depends linearly on the previous step.

**Count walks, or find the best walk with exactly** `k` **edges** ([[ALG-01.03]], [[ALG-01.04]]).

**Not this article:**
- A loop up to `10^7` is simpler than any matrix.
- Very large state spaces: use other methods, such as [[DS-07]] or optimised DP.
- Shortest paths without a fixed number of edges: [[GR-04]].

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Write the slow DP.** What is the state, and what does one step do?
2. **Is every step identical?** If it repeats with a period, multiply one period together.
3. **Is the step linear?** Sums and constant multiples yes; products of state entries no.
4. **Add missing pieces to the state:** a constant, a counter, a running total ([[ALG-01.02]]).
5. **Is it a best rather than a count?** Use min-plus or max-plus ([[ALG-01.04]]).
6. **Check the size.** `d^3 * 60` must be fast.
7. **Compare with the slow DP** on small `n`.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Product | `c[i][j] += a[i][t] * b[t][j]` |
| Power | start with `I`; square while halving the exponent |
| Recurrence | top row = coefficients, ones below the diagonal |
| Constant term | extra state that stays 1 |
| Sum of powers | `[[T, I], [0, I]]` |
| Walks of `k` edges | entry of `T^k` |
| Cheapest walk | min-plus power, infinity for no edge |
| At most `k` (cheapest) | zeros on the diagonal |
| Forbidden pairs | walks in the allowed-pair graph, exponent `n - 1` |

**Numbers to remember.** `10^18` needs 60 squarings. Side 100 costs a million per product. `f(n)` for dice is `1, 1, 2, 4, 8, 16, 32, 63`.

**Before you submit.** Test `n = 0` and `n = 1`, since exponents off by one are the usual failure. Confirm the start vector order against the matrix rows. Check that every input value is reduced before it enters the matrix, and that "no route" values cannot be added into overflow. If the answer is a difference, add the modulus before taking the remainder. Finally, print one entry of the power for a tiny case and compare it with the value you worked out on paper. It takes a minute and it catches a swapped row and column, which no amount of staring at the code tends to find.

**The three most common bugs.** The exponent off by one. The identity replaced by a zero matrix. A modulus forgotten inside the inner loop.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/ALG-01/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · A recurrence with rent

A sequence obeys `f(n) = a f(n-1) + b f(n-2) + c` with given `f(0)` and `f(1)`. Print `f(n)` modulo `10^9 + 7` (`0 ≤ a, b, c, f0, f1 ≤ 9`, `n ≤ 10^18`).

One line: `a b c f0 f1 n`.

**Sample input**

```input
1 1 0 0 1 10

```

**Sample output**

```output
55
```

<details class="spoiler">
<summary>Hint for 01</summary>

Keep a constant 1 in the state so that the rent `c` can be added linearly.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
2 0 3 1 1 3

```

```output
13
```

**Test 2** — An edge case

```input
1 1 1 5 7 0

```

```output
5
```

**Test 3** — A small random case

```input
7 8 7 7 8 54

```

```output
299076690
```

**Test 4** — A larger case

```input
1 1 0 0 1 1000000000000000000

```

```output
209783453
```

**Test 5** — Another large case

```input
3 5 7 2 4 999999999999

```

```output
114818024
```

</details>

<details class="spoiler">
<summary>Task 02 · The geometric tower</summary>

#### 02 · The geometric tower

Print `(1 + x + x^2 + ... + x^n) mod m` for `x, m ≤ 10^9`, `n ≤ 10^18`. The modulus may be composite, so division is not available.

One line: `x n m`.

**Sample input**

```input
2 4 1000

```

**Sample output**

```output
31
```

<details class="spoiler">
<summary>Hint for 02</summary>

`S(n) = x S(n-1) + 1` is a two-state step. Compose the step with itself by squaring.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1 10 7

```

```output
4
```

**Test 2** — An edge case

```input
5 0 1

```

```output
0
```

**Test 3** — A small random case

```input
32 30 1

```

```output
0
```

**Test 4** — A larger case

```input
10 1000000000000000000 999999937

```

```output
569805257
```

**Test 5** — Another large case

```input
1000000000 123456789012345 1000000000

```

```output
1
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · At most k hops</summary>

#### 03 · At most k hops

In a directed graph (`n ≤ 40`, edges may repeat), count walks from `a` to `b` using **at most** `k ≤ 10^18` edges, modulo `10^9 + 7`.

The first line holds `n m a b k`, then `m` edges.

**Sample input**

```input
3 4 1 3 3
1 2
1 3
2 3
3 1

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 03</summary>

Use a matrix of double size, `[[T, I], [0, I]]`, whose powers collect the running sum of the powers of `T`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1 0 1 1 5

```

```output
1
```

**Test 2** — An edge case

```input
2 2 1 2 4
1 2
1 2

```

```output
2
```

**Test 3** — A small random case

```input
4 4 2 1 34
4 4
2 1
1 1
1 2

```

```output
14930351
```

**Test 4** — A larger case

```input
8 0 8 6 28

```

```output
0
```

**Test 5** — Another large case

```input
3 4 1 1 1000000000000000000
1 2
1 3
2 3
3 1

```

```output
41823
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The most scenic drive</summary>

#### 04 · The most scenic drive

Each directed road has a scenery score. Over walks from `a` to `b` with **exactly** `k ≤ 10^9` roads, print the largest total score, or `-1` if there is none (`n ≤ 60`, scores up to `10^9`).

The first line holds `n m a b k`, then `m` lines `x y w`.

**Sample input**

```input
3 4 1 3 2
1 2 4
1 3 9
2 3 3
3 1 1

```

**Sample output**

```output
7
```

<details class="spoiler">
<summary>Hint for 04</summary>

The same product as for cheapest walks, with maximum in place of minimum and a very negative value for "no route".

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
3 4 1 2 0
1 2 4
1 3 9
2 3 3
3 1 1

```

```output
-1
```

**Test 2** — An edge case

```input
2 1 1 2 2
1 2 5

```

```output
-1
```

**Test 3** — A small random case

```input
5 7 3 4 0
4 3 436775341
5 1 760004800
3 3 813885617
2 5 310354285
1 1 604669396
1 4 115752698
3 4 71754411

```

```output
-1
```

**Test 4** — A larger case

```input
2 2 1 2 1
1 2 9
1 2 3

```

```output
9
```

**Test 5** — Another large case

```input
2 2 1 1 1000000000
1 2 1000000000
2 1 1000000000

```

```output
1000000000000000000
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Odd dice</summary>

#### 05 · Odd dice

A die has `f ≤ 6` faces showing values between 1 and 10 (values may repeat). Count the sequences of rolls whose total is exactly `n ≤ 10^18`, modulo `10^9 + 7`.

The first line holds `f n`, the second the face values.

**Sample input**

```input
6 7
1 2 3 4 5 6

```

**Sample output**

```output
63
```

<details class="spoiler">
<summary>Hint for 05</summary>

The coefficient of `f(n-v)` is the number of faces showing `v`.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
1 9
10

```

```output
0
```

**Test 2** — An edge case

```input
2 5
1 1

```

```output
32
```

**Test 3** — A small random case

```input
1 54
4

```

```output
0
```

**Test 4** — A larger case

```input
3 1000000000000000000
1 3 4

```

```output
649991130
```

**Test 5** — Another large case

```input
6 987654321012
10 9 8 1 2 2

```

```output
864723271
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Passwords that break the rule</summary>

#### 06 · Passwords that break the rule

Over the first `k ≤ 10` letters, some ordered pairs are banned. Count strings of length `n ≤ 10^15` that contain **at least one** banned adjacent pair, modulo `10^9 + 7`.

The first line holds `k m n`, then `m` two-letter strings.

**Sample input**

```input
2 1 6
bb

```

**Sample output**

```output
43
```

<details class="spoiler">
<summary>Hint for 06</summary>

Count everything, then subtract the clean strings.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1 1 5
aa

```

```output
1
```

**Test 2** — An edge case

```input
3 0 0

```

```output
0
```

**Test 3** — A small random case

```input
1 1 799150868127145
aa

```

```output
1
```

**Test 4** — A larger case

```input
2 1 41
bb

```

```output
589745729
```

**Test 5** — Another large case

```input
10 3 1000000000000000
ab
bc
ca

```

```output
244613239
```

</details>

</details>

### Where to return if you get stuck

- Task 01: constant terms in [[ALG-01.02]].
- Task 02: sums of powers in [[ALG-01.02]].
- Task 03: walks of length at most `k` in [[ALG-01.03]].
- Task 04: other semirings in [[ALG-01.04]].
- Task 05: changing the dice in [[ALG-01.05]].
- Task 06: forbidden pairs in [[ALG-01.06]].
