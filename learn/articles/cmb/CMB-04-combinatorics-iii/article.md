## The 60-second version

**This article is about counting when the obvious count is wrong: overlaps, symmetry, constraints and long sums.** Each section gives one repair.

- **Overlaps.** Count "all of this set" and alternate the signs ([[CMB-04.01]]).
- **Symmetry.** Average the number of objects each symmetry leaves unchanged ([[CMB-04.02]]).
- **Constraints along a string.** Count all walks and remove the reflected bad ones ([[CMB-04.03]]).
- **Boards.** A symmetry fixes `k` to the number of its cell cycles ([[CMB-04.04]]).
- **Long sums.** The hockey stick and Vandermonde collapse them ([[CMB-04.05]]).
- **Local restrictions.** A bitmask over a small window of values ([[CMB-04.06]]).
- **Exactly `k`.** Count "`j` fixed, the rest free", then invert with alternating binomials. Min-max turns the last arrival into first arrivals ([[CMB-04.07]]).

## Use this when

**The statement says "divisible by none", "at least one", or "no box empty"** ([[CMB-04.01]]).

**Objects that differ only by a turn or flip count once** ([[CMB-04.02]], [[CMB-04.04]]).

**You count bracket strings or walks that may not cross a line** ([[CMB-04.03]]).

**Your solution ends in a sum of binomials over many queries** ([[CMB-04.05]]).

**Each position may only take values near it** ([[CMB-04.06]]).

**The task asks for exactly `k` of something, or for the expected time until all have arrived** ([[CMB-04.07]]).

**Not this article:**
- Basic binomials and stars and bars: [[CMB-02]].
- Ranking permutations and Gray codes: [[CMB-03]].
- Probability and expected values: [[PRB-01]].

## When you're stuck on a problem like this

Take these questions in order and stop at the first that gives you a next step.

1. **Can you write a brute force for tiny sizes?** Do it first; print the small answers.
2. **Do the small answers look familiar?** Catalan, Fibonacci and factorial patterns point to a method.
3. **Is the difficulty that two conditions overlap?** Use inclusion–exclusion ([[CMB-04.01]]).
4. **Is the difficulty that the same object appears several times?** List the symmetries ([[CMB-04.02]]).
5. **Is there a rule that must hold at every prefix?** Think of a walk ([[CMB-04.03]]).
6. **Is there a sum you cannot afford to loop over?** Look for a column, a convolution or an absorption ([[CMB-04.05]]).
7. **Is the restriction local?** Find the smallest state that decides what remains legal ([[CMB-04.06]]).
8. **Check parity and empty cases,** then compare with the brute force again.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Objects with no property | sum over subsets of `(-1)^size` times joint count |
| Exactly one property | weight each subset by `size` with alternating sign |
| Up to rotation | average of `k^gcd(r, n)` |
| Bracelets | turns and flips, divided by `2n` |
| Brackets from balance `d`, `m` left | `C(m,u) - C(m,u-1)` with `u = (m-d)/2` |
| Square board, turns | `(k^c + k^ceil(c/2) + 2k^ceil(c/4)) / 4` |
| Column of binomials | `C(r+1,k+1) - C(l,k+1)` |
| Two groups | Vandermonde: `C(a+b, k)` |
| Permutations near identity | window mask of `2d+1` bits |

**Numbers to remember.** Catalan: `1, 1, 2, 5, 14, 42`. Derangements: `1, 0, 1, 2, 9, 44`. Subsets for `k = 18`: about 262,000.

**Before you submit.** Run your program on the smallest inputs the limits allow: no conditions at all, a single bead, an empty prefix, a one by one board, a range of length one and a window of width zero. Then compare with a brute force that enumerates every object for sizes up to about eight. Counting bugs rarely crash; they print a number that looks reasonable, so only an independent count will tell you it is wrong. Keep that brute force until the answer is accepted, and rerun it after every change you make.

**The three most common bugs.** Product used where lcm is needed. Division by the group size without a modular inverse. A start mask that forgets the values below 1.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/CMB-04/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Exactly one bell

A factory rings a bell for every number on a conveyor that is divisible by one of its `k ≤ 12` magic numbers. Count the numbers in `[lo, hi]` (`hi ≤ 10^18`) that ring **exactly one** bell.

The first line holds `lo hi k`, the second the `k` numbers.

**Sample input**

```input
1 30 3
2 3 5

```

**Sample output**

```output
14
```

<details class="spoiler">
<summary>Hint for 01</summary>

With inclusion–exclusion, a subset of size `s` gets weight `s` times the usual sign.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
10 10 2
5 10

```

```output
0
```

**Test 2** — An edge case

```input
1 100 3
4 6 10

```

```output
22
```

**Test 3** — A small case

```input
927 1880 4
8 9 14 10

```

```output
247
```

**Test 4** — A larger case

```input
1 1000000000000000000 3
1000000 999999 7

```

```output
142856857142857143
```

**Test 5** — Another large case

```input
24891 49094 6
17 16 20 6 4 15

```

```output
5457
```

</details>

<details class="spoiler">
<summary>Task 02 · Bracelets</summary>

#### 02 · Bracelets

A bracelet has `n ≤ 10^9` beads in `k ≤ 10^9` colours. It can be turned and also flipped over. Count the different bracelets modulo `10^9 + 7`.

One line with `n` and `k`.

**Sample input**

```input
4 2

```

**Sample output**

```output
6
```

<details class="spoiler">
<summary>Hint for 02</summary>

Average over `n` turns and `n` flips. Odd and even `n` have different flips.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
6 2

```

```output
13
```

**Test 2** — An edge case

```input
1 5

```

```output
5
```

**Test 3** — A small case

```input
5 3

```

```output
39
```

**Test 4** — A larger case

```input
1000 4

```

```output
955326511
```

**Test 5** — Another large case

```input
997 26

```

```output
338833313
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Finish at a height</summary>

#### 03 · Finish at a height

Count bracket strings of total length `len ≤ 10^6` that begin with a given prefix, never close more than they open, and end with exactly `e` brackets still open. Modulo `10^9 + 7`.

One line: `len e prefix`, with `-` for an empty prefix.

**Sample input**

```input
8 0 ((

```

**Sample output**

```output
9
```

<details class="spoiler">
<summary>Hint for 03</summary>

Reflect the bad walks in the line at height -1. The end height changes which binomial is removed.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
6 2 -

```

```output
9
```

**Test 2** — An edge case

```input
4 0 )

```

```output
0
```

**Test 3** — A small case

```input
14 4 (())(

```

```output
75
```

**Test 4** — A larger case

```input
2000 4 ((()

```

```output
292760445
```

**Test 5** — Another large case

```input
1500 2 ()(()(()(()())()))()(((())()()())))(()()

```

```output
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Glass tiles</summary>

#### 04 · Glass tiles

A square glass tile holds an `n x n` pattern (`n ≤ 10^9`) in `k` colours. It may be turned or turned over. Count the different tiles modulo `10^9 + 7`.

One line with `n` and `k`.

**Sample input**

```input
2 2

```

**Sample output**

```output
6
```

<details class="spoiler">
<summary>Hint for 04</summary>

Eight symmetries: four turns, two flips through the middle of the sides, two through the diagonals.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
1 7

```

```output
7
```

**Test 2** — An edge case

```input
3 2

```

```output
102
```

**Test 3** — A small case

```input
4 3

```

```output
5398083
```

**Test 4** — A larger case

```input
37 5

```

```output
972787177
```

**Test 5** — Another large case

```input
1000 12

```

```output
531747608
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · A block of path counts</summary>

#### 05 · A block of path counts

For each of `q ≤ 10^5` rectangles, print the sum of `C(x+y, x)` for `x1 ≤ x ≤ x2` and `y1 ≤ y ≤ y2`, modulo `10^9 + 7`. Coordinates are at most `10^6`.

The first line holds `q`, then `q` lines `x1 x2 y1 y2`.

**Sample input**

```input
1
0 1 0 1

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 05</summary>

The sum over the corner rectangle from `(0,0)` to `(a,b)` is one binomial minus 1. Then use four corners.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
2
0 0 0 0
2 2 3 3

```

```output
1
10
```

**Test 2** — An edge case

```input
1
1 3 2 4

```

```output
108
```

**Test 3** — A small case

```input
4
10 16 9 10
2 8 2 20
20 20 7 16
11 20 11 18

```

```output
18089292
14306848
875478576
99461135
```

**Test 4** — A larger case

```input
3
65 188 300 300
197 277 93 132
159 222 116 164

```

```output
48575528
131475433
375171281
```

**Test 5** — Another large case

```input
2
162 806 757 898
201 598 703 826

```

```output
13822260
66776528
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Nobody in their own chair</summary>

#### 06 · Nobody in their own chair

At a bench of `n ≤ 10^4` chairs, guest `i` may sit at most `d ≤ 3` chairs from chair `i`, but **not** in chair `i`. Count the seatings modulo `10^9 + 7`.

One line with `n` and `d`.

**Sample input**

```input
4 1

```

**Sample output**

```output
1
```

<details class="spoiler">
<summary>Hint for 06</summary>

Keep a mask of used values in the window, and skip the value equal to the chair number.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
3 2

```

```output
2
```

**Test 2** — An edge case

```input
5 0

```

```output
0
```

**Test 3** — A small case

```input
8 3

```

```output
376
```

**Test 4** — A larger case

```input
60 2

```

```output
649519614
```

**Test 5** — Another large case

```input
40 3

```

```output
996873615
```

</details>

</details>

### Where to return if you get stuck

- Task 01: signed subsets in [[CMB-04.01]].
- Task 02: turns and flips in [[CMB-04.02]].
- Task 03: reflection in [[CMB-04.03]].
- Task 04: cell cycles in [[CMB-04.04]].
- Task 05: column sums in [[CMB-04.05]].
- Task 06: window masks in [[CMB-04.06]].
