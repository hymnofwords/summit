## The 60-second version

**Two tools for honest running times.** Amortised analysis bounds a whole sequence of operations. Recurrences describe the cost of a function that calls itself.

- **Aggregate.** Count what each unit of work consumes; each element is pushed once and removed at most once ([[CPX-02.01]]).
- **Accounting and potential.** Charge cheap steps a little more and spend the savings; the balance must never go negative ([[CPX-02.02]]).
- **Dynamic arrays.** Growing by a factor keeps total copies linear; shrink only at a quarter full ([[CPX-02.03]]).
- **Two pointers.** A pointer that only moves right moves at most `n` times, however the loops nest ([[CPX-02.04]]).
- **Recurrences.** Level `i` has `a^i` calls of size `n / b^i`; compare `a` with `b^d` ([[CPX-02.05]]).
- **Divide and conquer.** Left pairs, right pairs and cross pairs; the combine step decides the order ([[CPX-02.06]]).

## Use this when

**A loop sits inside a loop, but the inner one consumes something** ([[CPX-02.01]], [[CPX-02.04]]).

**One operation is sometimes expensive and you must bound thousands of them** ([[CPX-02.02]]).

**You are designing a container that resizes, or wondering whether** `push_back` **is safe in a loop** ([[CPX-02.03]]).

**A function calls itself and you need its order before coding it** ([[CPX-02.05]]).

**A pair-counting question has** `n` **too large for a double loop, and sorting order helps** ([[CPX-02.06]]).

**Not this article:**
- Big-O itself and reading constraints: [[CPX-01]].
- Expected running time of randomised algorithms: the probability articles.
- Union-find and splay-tree amortised proofs: the data structure articles.
- Linear recurrences by matrices: a later article.

## When you're stuck on a problem like this

Walk down these questions in order. Stop at the first one that gives you something to do.

1. **Is there an inner loop that removes things?** Count removals over the whole run ([[CPX-02.01]]).
2. **Does a pointer ever move backwards?** If never, it moves at most `n` times ([[CPX-02.04]]).
3. **Can you attach a coin to each element when it arrives?** That is the accounting method ([[CPX-02.02]]).
4. **Is something resized?** Check the growth factor and the shrink threshold ([[CPX-02.03]]).
5. **Does the function call itself?** Write `T(n)` from the code, including copies ([[CPX-02.05]]).
6. **Are the children equal in size?** Use the three cases; otherwise draw the tree.
7. **Can the answer be split into left, right and crossing parts?** Then divide and conquer ([[CPX-02.06]]).
8. **Still unsure?** Add an operation counter and run sizes 1000, 2000, 4000. Watch how it grows.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Binary counter flips | `n + n/2 + n/4 + ...`, below `2n` |
| Two-stack queue | pour `in` into `out` only when `out` is empty |
| Doubling array | `if (size == cap) grow(2 * cap)` |
| Shrinking | `if (size <= cap / 4) shrink(cap / 2)` |
| Window | `for r: add; while invalid: remove a[l++]` |
| Next greater | pop while `a[top] < a[i]`, then push `i` |
| Master theorem | `a > b^d`: `n^(log_b a)`; equal: `n^d log n`; less: `n^d` |
| Inversions | take right element: add `mid - i` |

**Numbers to remember.** Doubling copies fewer than `2n` elements in total. A halving recursion has depth about 20 for a million items. `n log n` for `10^6` is about `2 * 10^7`. `3T(n/2)` gives exponent `1.585`.

**The three most common bugs.** Resetting the left pointer inside the outer loop. Shrinking an array at half full. Matching a recurrence by its shape instead of comparing `a` with `b^d`.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded, one fold each.

**Run your code locally.** Open `learn/work/CPX-02/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Digit wheels

A counter written in base `k` starts at zero and is advanced `n` times (`0 ≤ n ≤ 10^18`, `2 ≤ k ≤ 10^9`). A digit that rolls over counts as a change, and so does the digit that goes up. Print the total number of digit changes.

The only line holds `n k`.

**Sample input**

```input
8 2

```

**Sample output**

```output
15
```

<details class="spoiler">
<summary>Hint for 01</summary>

Count column by column. The lowest digit changes on every step. How often does the next one change?

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Decimal counter

```input
1000 10

```

```output
1111
```

**Test 2** — No steps

```input
0 5

```

```output
0
```

**Test 3** — One full wheel

```input
7 7

```

```output
8
```

**Test 4** — Binary, huge

```input
1000000000000000000 2

```

```output
1999999999999999976
```

**Test 5** — Huge base

```input
1000000000000000000 1000000000

```

```output
1000000001000000001
```

**Test 6** — Base three

```input
999999999999999999 3

```

```output
1499999999999999979
```

</details>

<details class="spoiler">
<summary>Task 02 · Unstacking</summary>

#### 02 · Unstacking

A stack receives `q` operations (`1 ≤ q ≤ 2 * 10^5`). `1 v` pushes `v` (`1 ≤ v ≤ 10^9`). `2 k` pops up to `k` items (`1 ≤ k ≤ 10^18`) and prints the sum of the popped values, or 0 if the stack is empty.

The first line holds `q`, then one operation per line.

**Sample input**

```input
6
1 5
1 7
1 2
2 2
1 4
2 5

```

**Sample output**

```output
9
9
```

<details class="spoiler">
<summary>Hint for 02</summary>

Pop one at a time, stopping when empty. The total number of pops over the whole run is at most the number of pushes. Use 64-bit sums.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Pop from empty

```input
1
2 3

```

```output
0
```

**Test 2** — Large values

```input
3
1 1000000000
1 1000000000
2 2

```

```output
2000000000
```

**Test 3** — Sum past 32 bits

```input
4
1 1000000000
1 1000000000
1 1000000000
2 3

```

```output
3000000000
```

**Test 4** — Pushes and pops mixed

```input
5
1 9
2 1
1 8
1 6
2 1

```

```output
9
6
```

**Test 5** — A long random run

This case is too long to print here. The local checker runs it as test 5 of this task.

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Growing shelf</summary>

#### 03 · Growing shelf

An array starts with capacity `c`. You push `n` elements (`0 ≤ n ≤ 10^18`, `1 ≤ c ≤ 100`, `2 ≤ g ≤ 7`). Before a push into a full array, its capacity is multiplied by `g` and every element is copied. Print the total copies and the final capacity.

The only line holds `n c g`.

**Sample input**

```input
9 1 2

```

**Sample output**

```output
15 16
```

<details class="spoiler">
<summary>Hint for 03</summary>

Do not simulate pushes. Each time the array fills, it holds exactly `cap` elements. Loop while `cap < n`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Nothing pushed

```input
0 4 2

```

```output
0 4
```

**Test 2** — Exactly full

```input
8 1 2

```

```output
7 8
```

**Test 3** — Factor three

```input
100 3 3

```

```output
120 243
```

**Test 4** — Larger start

```input
1000000 16 2

```

```output
1048560 1048576
```

**Test 5** — Enormous `n`

```input
1000000000000000000 1 2

```

```output
1152921504606846975 1152921504606846976
```

**Test 6** — Start large enough

```input
5 5 7

```

```output
0 5
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Affordable stretches</summary>

#### 04 · Affordable stretches

Given `n` non-negative numbers (`1 ≤ n ≤ 2 * 10^5`, values up to `10^9`) and a limit `S` (`0 ≤ S ≤ 10^18`), count the contiguous blocks with sum at most `S`.

The first line holds `n S`, the second the numbers.

**Sample input**

```input
5 7
2 1 3 4 1

```

**Sample output**

```output
10
```

<details class="spoiler">
<summary>Hint for 04</summary>

For each right end, find the leftmost valid start. All starts from there to the right end are valid.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A single large value

```input
1 0
1

```

```output
0
```

**Test 2** — All zeros

```input
4 0
0 0 0 0

```

```output
10
```

**Test 3** — One spike

```input
6 3
1 1 1 9 1 1

```

```output
9
```

**Test 4** — A hundred values

```input
100 5000
331 608 474 372 590 397 637 62 730 152 703 67 671 851 831 115 95 535 106 327 915 535 845 56 806 275 348 87 392 151 814 845 56 43 282 749 508 415 342 760 344 792 277 263 551 171 691 443 76 743 299 100 5 791 399 914 110 602 9 607 863 305 9 625 749 992 647 655 386 550 493 91 117 468 720 183 117 440 692 224 989 243 572 978 747 625 251 276 617 446 753 163 610 742 694 920 289 678 416 675

```

```output
980
```

**Test 5** — A big input

This case is too long to print here. The local checker runs it as test 5 of this task.

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Merge bill</summary>

#### 05 · Merge bill

Let `T(1) = 0` and `T(n) = T(floor(n/2)) + T(ceil(n/2)) + n`. Print `T(n)` for `1 ≤ n ≤ 10^15`.

The only line holds `n`.

**Sample input**

```input
8

```

**Sample output**

```output
24
```

<details class="spoiler">
<summary>Hint for 05</summary>

Only about two different sizes appear at each depth, so memoise on `n`.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — One item

```input
1

```

```output
0
```

**Test 2** — Two items

```input
2

```

```output
2
```

**Test 3** — Seven items

```input
7

```

```output
20
```

**Test 4** — A million

```input
1000000

```

```output
19951424
```

**Test 5** — Very large

```input
1000000000000000

```

```output
49874100093157376
```

**Test 6** — An odd large value

```input
123456789012345

```

```output
5785188384237232
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Twice as heavy</summary>

#### 06 · Twice as heavy

Given `n` numbers (`1 ≤ n ≤ 2 * 10^5`, `|a_i| ≤ 10^9`), count pairs `i < j` with `a_i > 2 * a_j`.

The first line holds `n`, the second the numbers.

**Sample input**

```input
5
5 2 1 0 9

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 06</summary>

Merge sort. Before merging two sorted halves, walk a second pointer through the right half for each left element. Then merge. Compare in 64 bits and count in 64 bits.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — Two items

```input
2
2 1

```

```output
0
```

**Test 2** — Negative values

```input
3
-5 -5 -5

```

```output
3
```

**Test 3** — Powers of two

```input
4
8 4 2 1

```

```output
3
```

**Test 4** — Extreme values

```input
6
1000000000 -1000000000 500000000 0 1000000000 -1

```

```output
7
```

**Test 5** — Three thousand values

This case is too long to print here. The local checker runs it as test 5 of this task.

**Test 6** — The largest size

This case is too long to print here. The local checker runs it as test 6 of this task.

</details>

</details>

### Where to return if you get stuck

- Task 01: the column-by-column count in [[CPX-02.01]].
- Task 02: paying for pops at push time in [[CPX-02.02]].
- Task 03: the doubling argument in [[CPX-02.03]].
- Task 04: counting blocks with two pointers in [[CPX-02.04]].
- Task 05: the merge recurrence in [[CPX-02.05]].
- Task 06: the separate counting pass in [[CPX-02.06]].
- If a program passes the sample but fails a large case, check the type of every total.
