## The 60-second version

**Number theory III is a set of ways to avoid doing the same arithmetic one number at a time.** Each tool replaces a huge loop by structure.

- **Congruences.** Merge two at a time into one modulo the lcm; solvable only if the gcd divides the difference ([[NT-05.01]]).
- **Binomials modulo a small prime.** Multiply small binomials of the base-`p` digits ([[NT-05.02]]).
- **A value for every number.** A linear sieve fills any multiplicative function ([[NT-05.03]]).
- **Coprime pairs.** The Möbius function carries the signs of inclusion–exclusion ([[NT-05.04]]).
- **Exact gcd.** Count multiples of each `d`, subtract larger ones ([[NT-05.05]]).
- **Counting-out games.** Renumber after one removal ([[NT-05.06]]).
- **Repeated shuffles.** Split into cycles; the order is the lcm ([[NT-05.07]]).

## Use this when

**Several remainders are given for one unknown** ([[NT-05.01]]).

`n` **is huge and the modulus is a small prime** ([[NT-05.02]]).

**You need phi, mu or divisor counts for all numbers up to** `10^7` ([[NT-05.03]]).

**The condition says coprime, or gcd equals something** ([[NT-05.04]], [[NT-05.05]]).

**People leave a circle in turn** ([[NT-05.06]]).

**The same rearrangement is applied again and again** ([[NT-05.07]]).

**Not this article:**
- Primes, gcd, fast powers and inverses: [[NT-02]] and [[NT-03]].
- Binomials with `n` below a large prime: [[CMB-02]].
- Functional graphs with tails: [[TR-03.06]].

## When you're stuck on a problem like this

Ask in order and stop at the first that gives a next step.

1. **Are there remainders?** Write them as congruences and merge ([[NT-05.01]]).
2. **Is the modulus smaller than** `n`**?** Factorials fail; use digits ([[NT-05.02]]).
3. **Is a function of every number needed?** Check what it does on coprime products, then sieve ([[NT-05.03]]).
4. **Does the condition mention gcd?** Count the multiples first, then remove ([[NT-05.05]]).
5. **Is it gcd exactly 1 over two ranges?** Use `mu` ([[NT-05.04]]).
6. **Does removing one item leave the same problem, renamed?** Write the recurrence ([[NT-05.06]]).
7. **Is it a one-to-one map applied many times?** Cycles ([[NT-05.07]]).
8. **Verify with brute force** on small values; number theory formulas are easy to get subtly wrong.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Merge congruences | check `g` divides `s - r`; step is `n / g`; modulus is `lcm` |
| Lucas | product of `C(n_i, k_i)`; 0 if `k_i > n_i` |
| Entries of row `n` not divisible by `p` | product of `n_i + 1` |
| Linear sieve | visit `p * i` with `p` at most the smallest prime of `i` |
| Coprime pairs | `sum mu(d) * (n/d) * (m/d)` |
| Exact gcd | count multiples, descend, subtract |
| Josephus | `w = (w + k) mod size`, 0-based |
| `k = 2` survivor | `2 (n - 2^a) + 1` |
| Order of a permutation | lcm of cycle lengths, by prime maxima |
| Power of a permutation | rotate each cycle by `k mod length` |

**Numbers to remember.** The divisor-multiple loops cost about `N ln N`. The fraction of coprime pairs approaches `0.608`. A number up to `10^12` has at most 6,720 divisors.

**Before you submit.** Read the limits and decide which tool they allow. A modulus of `7` with `n = 10^18` points to digits, not factorials. A bound of `10^6` on values points to loops over divisors and their multiples. A count of pairs near `10^10` needs 64-bit integers, and a product of two such counts needs care as well. Then test the smallest inputs by hand: `n = 1`, `k = 1`, one congruence, a permutation that is already sorted. These four cases break more programs than any large test, because the loops they use may run zero times. Finally, compare against a brute force for a few hundred random small inputs before you trust a formula.

**The three most common bugs.** Multiplying `m * n` before dividing by the gcd. Using factorials larger than the prime. Reducing an lcm modulo something while still taking gcds of it.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/NT-05/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · First meeting after a date

Merge `k ≤ 10` congruences `x = r (mod m)` and print the smallest solution that is **at least** `L`. Print `-1` if they contradict. The lcm of the moduli is at most `10^18`, `L ≤ 10^12`.

The first line holds `k L`, then `k` lines `r m`.

**Sample input**

```input
3 0
2 3
3 5
2 7

```

**Sample output**

```output
23
```

<details class="spoiler">
<summary>Hint for 01</summary>

Merge two at a time. Then add whole periods until you pass `L`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
2 100
4 6
8 10

```

```output
118
```

**Test 2** — An edge case

```input
2 0
1 4
2 6

```

```output
-1
```

**Test 3** — A small random case

```input
1 1000000000000
0 1

```

```output
1000000000000
```

**Test 4** — A larger case

```input
4 50
1 2
2 3
3 4
4 5

```

```output
59
```

**Test 5** — Another large case

```input
3 7
5 12
5 18
17 24

```

```output
41
```

</details>

<details class="spoiler">
<summary>Task 02 · Survivors in a row of Pascal</summary>

#### 02 · Survivors in a row of Pascal

For each of `q ≤ 1000` queries, count the entries of row `n` of Pascal's triangle that are not divisible by the prime `p` (`n ≤ 10^18`), modulo `10^9 + 7`.

The first line holds `q`, then `q` lines `n p`.

**Sample input**

```input
3
4 2
10 7
5 2

```

**Sample output**

```output
2
8
4
```

<details class="spoiler">
<summary>Hint for 02</summary>

By Lucas, each base-`p` digit of `k` may be anything from 0 to the digit of `n`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
2
0 3
1 3

```

```output
1
2
```

**Test 2** — An edge case

```input
1
1000000000000000000 2

```

```output
16777216
```

**Test 3** — A small random case

```input
8
1146 7
925 11
1202 3
378 11
974 13
1257 3
192 7
621 3

```

```output
216
128
432
40
780
72
112
18
```

**Test 4** — A larger case

```input
2
999999999999999999 13
123456789012345678 7

```

```output
906630369
721893120
```

**Test 5** — Another large case

```input
2
1103 13
1299 2

```

```output
588
32
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Who leaves m-th</summary>

#### 03 · Who leaves m-th

`n ≤ 10^6` people stand in a circle and every `k`-th leaves. Print the number of the `m`-th person to leave.

One line with `n k m`.

**Sample input**

```input
7 3 1

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 03</summary>

At that moment the circle has `n - m + 1` people and the leaving chair is known. Map it up to size `n`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
7 3 7

```

```output
4
```

**Test 2** — An edge case

```input
1 1 1

```

```output
1
```

**Test 3** — A small random case

```input
10 3 4

```

```output
2
```

**Test 4** — A larger case

```input
500 7 321

```

```output
337
```

**Test 5** — Another large case

```input
3000 1000 2999

```

```output
1686
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Pairs with a given gcd</summary>

#### 04 · Pairs with a given gcd

For each of `q ≤ 100` queries, count pairs with `1 ≤ i ≤ n`, `1 ≤ j ≤ m` and `gcd(i, j) = g` (`n, m ≤ 10^5`).

The first line holds `q`, then `q` lines `n m g`.

**Sample input**

```input
2
4 4 1
6 6 2

```

**Sample output**

```output
11
7
```

<details class="spoiler">
<summary>Hint for 04</summary>

Divide both ranges by `g`, then count coprime pairs with `mu`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
1
1 1 1

```

```output
1
```

**Test 2** — An edge case

```input
2
10 10 1
3 9 5

```

```output
63
0
```

**Test 3** — A small random case

```input
7
116 168 6
158 167 2
160 4 5
17 16 1
49 62 5
8 200 4
84 113 5

```

```output
340
4070
0
175
71
75
218
```

**Test 4** — A larger case

```input
2
100000 100000 1
100000 60000 3

```

```output
6079301507
405296877
```

**Test 5** — Another large case

```input
4
266 120 6
151 256 1
340 44 4
336 143 4

```

```output
555
23647
610
1824
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Coprime teams</summary>

#### 05 · Coprime teams

You have `n ≤ 10^5` numbers up to `10^5`. Count non-empty selections whose gcd is 1, modulo `10^9 + 7`. Equal numbers at different positions are different choices.

The first line holds `n`, the second the numbers.

**Sample input**

```input
4
2 4 6 3

```

**Sample output**

```output
6
```

<details class="spoiler">
<summary>Hint for 05</summary>

For each `d`, count selections made only of multiples of `d`, then subtract the ones with larger gcd.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
3
2 4 6

```

```output
0
```

**Test 2** — An edge case

```input
1
1

```

```output
1
```

**Test 3** — A small random case

```input
36
11 91 33 41 98 30 66 37 4 9 73 99 14 52 14 38 50 9 3 88 1 28 27 7 61 49 91 51 54 10 73 81 26 100 87 35

```

```output
719438856
```

**Test 4** — A larger case

```input
5
6 10 15 7 1

```

```output
24
```

**Test 5** — Another large case

```input
87
179 638 682 32 1975 840 1553 1890 242 276 505 1448 207 23 123 953 1633 998 364 1397 1146 386 917 1043 391 1499 1576 269 859 1319 786 239 809 862 436 1 553 1771 1989 1997 1646 1214 623 1813 41 432 384 808 1750 1233 1315 1182 206 87 300 437 905 529 20 1583 1250 674 1701 607 791 151 153 185 428 1194 1304 498 32 1232 756 762 1275 929 261 1965 1203 991 1705 1177 278 1775 791

```

```output
114278039
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The repeated shuffle</summary>

#### 06 · The repeated shuffle

A shuffle is a permutation `p` of `n ≤ 2 x 10^5` positions. After `k ≤ 10^18` rounds, position `i` leads to `p(p(...p(i)))`. Print the result for every `i`.

The first line holds `n k`, the second `p_1 ... p_n`.

**Sample input**

```input
5 100
2 3 1 5 4

```

**Sample output**

```output
2 3 1 4 5
```

<details class="spoiler">
<summary>Hint for 06</summary>

Split into cycles and rotate each by `k` modulo its length.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1 1000000000000000000
1

```

```output
1
```

**Test 2** — An edge case

```input
5 6
2 3 1 5 4

```

```output
1 2 3 4 5
```

**Test 3** — A small random case

```input
3 19
2 1 3

```

```output
2 1 3
```

**Test 4** — A larger case

```input
186 17
23 52 152 89 129 38 113 182 31 37 42 104 35 30 135 39 117 63 68 109 120 107 87 149 111 174 164 7 99 178 183 25 14 133 173 47 79 26 177 145 165 29 56 22 71 139 175 119 103 148 20 138 1 105 163 86 154 127 32 8 161 65 81 125 121 83 118 96 167 67 84 112 60 57 158 180 50 43 97 159 15 157 156 168 98 78 137 75 90 186 184 128 2 74 146 4 54 114 61 88 11 143 44 102 17 91 166 110 6 141 48 70 58 147 130 150 185 40 94 171 169 172 82 77 3 131 179 80 92 122 151 9 140 85 116 36 93 24 34 136 95 73 46 12 16 64 115 106 69 160 5 53 55 72 19 144 123 59 33 18 45 134 76 126 153 181 170 101 62 66 132 10 28 27 13 108 21 155 124 100 176 51 142 162 41 49

```

```output
12 139 83 64 186 30 147 128 126 88 45 7 134 181 135 109 111 63 141 33 26 87 104 140 177 155 68 114 84 176 131 39 166 77 85 91 75 178 6 51 94 71 56 23 42 179 184 120 53 79 159 34 144 32 154 86 31 130 16 92 101 65 81 170 121 13 8 95 36 60 29 142 129 9 40 112 37 43 158 22 15 123 35 99 41 78 102 118 125 3 105 103 46 132 69 146 59 165 168 67 161 58 1 113 25 54 137 138 14 24 21 73 115 153 163 150 48 182 171 174 169 180 157 10 66 4 122 44 49 76 89 164 50 185 116 106 143 133 124 148 149 5 127 28 20 167 55 97 136 160 90 156 57 183 110 173 82 145 107 18 11 117 72 96 74 93 47 61 62 175 27 100 98 19 162 52 38 108 172 70 2 80 151 17 119 152
```

**Test 5** — Another large case

```input
7 999999999999999999
2 3 4 5 6 7 1

```

```output
1 2 3 4 5 6 7
```

</details>

</details>

### Where to return if you get stuck

- Task 01: merging in [[NT-05.01]].
- Task 02: digit rule in [[NT-05.02]].
- Task 03: the order of removal in [[NT-05.06]].
- Task 04: the Möbius sum in [[NT-05.04]].
- Task 05: counting by divisors in [[NT-05.05]].
- Task 06: cycle rotation in [[NT-05.07]].
