---
id: SRT-01.01
title: "Bubble sort and inversions"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["bubble sort", "swap neighbours", "inversion", "number of inversions", "n squared sorting", "adjacent swaps", "sorted check", "early exit when no swap", "after k rounds the k largest are in place", "why neighbour swaps are slow", "reverse order is the worst case", "sorting by hand"]
---

### The sort that you can write without thinking

Every program that sorts has to answer one question: *how do the values end up in the right places?* The simplest answer is the one a child would give. Look at two neighbours. If they are in the wrong order, swap them. Keep doing that until nothing needs swapping. This is **bubble sort**.

Nobody uses bubble sort for a large input, and you will almost never write it in a contest. It is in this article for three reasons. It shows what "sorting" means in the plainest possible way. It gives us the idea of an **inversion**, which measures how far an array is from sorted and which comes back in merge sort, insertion sort and in many contest problems. And it explains why the sorts that *are* fast must do something different: they cannot be limited to swapping neighbours.

If you only want to sort in a program, call `std::sort` ([[LNG-15.01]]). This article, and the seven after it, explain what happens inside.

> [!picture]
> **Everyday picture: bubbles in a fizzy drink.** Look at a glass of lemonade. The big bubbles rise faster than the small ones. A bubble that meets a slower one directly above it passes it, and keeps on rising. After a while, the biggest bubble has reached the top, then the next biggest sits directly below it, and so on. Nobody planned the order. It came from many small passes of *a faster one overtakes a slower one*.
>
> | In the glass | In the sort |
> |---|---|
> | the column of bubbles from bottom to top | the array from left to right |
> | a bubble's size | the value |
> | a big bubble overtaking a small one | swapping two neighbours that are in the wrong order |
> | one whole rise | one **round**: a walk along the row from left to right |
> | the biggest bubble reaching the top | the largest value arriving at the right end after round one |
> | the glass becoming still | a round in which no swap happens: the array is sorted |

![Two rows of seven numbers. The top row is 4 7 1 9 3 5 2. The bottom row is the same row after one round: 4 1 7 3 5 2 9. The value 9 has moved to the end.](img/fizz.svg)

### The idea in plain words

One **round** of bubble sort walks along the row from the left end to the right end. At each step it compares the value at position `j` with the value at `j + 1`. If the left one is larger, it swaps them. Then it moves on to the next pair.

Look at what one round does to the largest value. When the walk reaches it, it is larger than its right neighbour, so it is swapped one place to the right. Then the walk moves one step on, and the largest value is again the left member of the pair. It is swapped again. The largest value is carried all the way to the right end. After round one, **the largest value is in its final place**.

After round two, the second largest is in its final place. In general, after `k` rounds, the `k` largest values are in their places at the right end. So after `n − 1` rounds the whole array is sorted (the last value must then be right by itself). Two small improvements follow from this:

1. Each round can stop one place earlier than the last, because the end of the row is already final.
2. If a whole round makes **no swap**, every neighbouring pair is in order, so the array is sorted. We can stop at once.

### The precise version

Here is the algorithm. The function returns the number of swaps, which we will need in a moment. With `show` set, it also prints the row after every round.

{{code: SRT-01/bubble.cpp region=bubble}}

The outer loop counts rounds. The inner loop stops at `n − round − 1`, since the last `round` values are final. The flag `swapped` implements the early exit.

Run it on the row `4 7 1 9 3 5 2`:

{{trace: SRT-01/bubble.trace.md}}

Check the first round by hand. Compare `4, 7`: in order. Compare `7, 1`: swap, so the row is `4 1 7 9 3 5 2`. Compare `7, 9`: in order. Compare `9, 3`: swap. Compare `9, 5`: swap. Compare `9, 2`: swap. The row is `4 1 7 3 5 2 9`, and there were four swaps. The trace shows exactly this, with `9` now at the end.

The sort takes five rounds with swaps and one more round to find nothing to do. The total number of swaps is 12. Keep that number in mind.

### Example 1 · What an inversion is

An **inversion** is a pair of positions `i < j` with `a[i] > a[j]`: two values that are in the wrong order relative to each other. The array `4 7 1 9 3 5 2` has these inversions:

- `4` with `1`, `3`, `2` (three of them)
- `7` with `1`, `3`, `5`, `2` (four)
- `1` with nothing
- `9` with `3`, `5`, `2` (three)
- `3` with `2` (one)
- `5` with `2` (one)

That is `3 + 4 + 0 + 3 + 1 + 1 = 12` inversions, and bubble sort made 12 swaps. This is not a coincidence:

{{code: SRT-01/bubble.cpp region=inversions}}

A sorted array has **no** inversions, and an array in reverse order, with all different values, has **every** pair inverted, which is `n(n − 1)/2`. The number of inversions says how far the array is from sorted.

The key fact is that **swapping two neighbours that are in the wrong order removes exactly one inversion**. The pair you swap is fixed. The relative order of the swapped value and every other value does not change, because the two values still lie on the same side of every other position. So each swap lowers the inversion count by one, and the sort ends when the count reaches zero. So bubble sort makes **exactly as many swaps as there are inversions**. The program checks this on 500 random small arrays, which include repeated values.

The same argument gives a **lower bound for every sort that swaps only neighbours**. If the array has `n(n − 1)/2` inversions, such a sort needs that many swaps, and it needs at least that many steps.

### Example 2 · Best case, worst case, typical case

How many swaps does bubble sort need, as a function of the input? The count equals the inversions, so look at three kinds of input. The program ran each for three sizes:

| n | input | swaps | most swaps possible, n(n−1)/2 |
|---:|---|---:|---:|
| 100 | sorted | 0 | 4,950 |
| 100 | reversed | 4,950 | 4,950 |
| 100 | shuffled | 2,658 | 4,950 |
| 1,000 | sorted | 0 | 499,500 |
| 1,000 | reversed | 499,500 | 499,500 |
| 1,000 | shuffled | 251,251 | 499,500 |

A sorted array needs no swaps, and with the early exit the sort finishes after one pass of `n − 1` comparisons. A reversed array is the worst case: every pair is inverted. A **random shuffle** has about half of all pairs inverted, since for any two positions the larger value is on the left with probability one half. That is why the shuffled rows are close to `n(n − 1)/4`.

All three are of order `n²` in the worst and typical cases. That is `10⁶` steps for `n = 1,000`, which is quick. It is `10¹⁰` for `n = 10⁵`, which is far too slow ([[CPX-01.03]]). So bubble sort is out of the question for the sizes that contest problems use, and the next sections give the sorts that are fast.

### Example 3 · What "rounds" tell you

Bubble sort has a structure that sometimes helps in a problem about *the state of an array after some number of passes*. Two facts are safe to use, and both follow from the argument above.

- After `k` rounds, the `k` largest values are at the end, in sorted order.
- In one round, a value that has a larger value somewhere to its left moves **exactly one place left**, because the walk carries each larger value past it once.

You can test any such claim by running the program on a small array and printing the row after each round, as the trace does. For the row `4 7 1 9 3 5 2` the trace shows `1` ending in front after one round and moving no further, because nothing smaller is to its left. A habit that serves well beyond sorting: when a statement describes a process step by step, run it by hand on three or four values and look at the pattern.

> [!why]
> **Why neighbour swaps cannot be fast.** A neighbour swap changes the order of exactly one pair, so it can remove at most one inversion. An array can hold up to `n(n − 1)/2` inversions, so any method that only swaps neighbours needs a number of swaps of order `n²` in the worst case. This is the reason that the fast sorts do not work this way. Merge sort and quick sort **move values over long distances**: one step can fix many inversions at once. That is where the factor `n` is saved.

### What it costs

Bubble sort does about `n²/2` comparisons in the worst case and in the average case, and `n − 1` comparisons on an already sorted input (with the early exit). It uses no extra memory beyond the array, since it works in place. It is **stable**: it only swaps when the left value is *strictly* larger, so equal values never pass each other and keep their original order. That property matters later ([[SRT-01.07]], [[LNG-15.05]]).

| Input size n | Comparisons, worst case | Fits one second? |
|---:|---:|:---:|
| 1,000 | 500,000 | yes |
| 10,000 | 50 million | yes |
| 100,000 | 5 billion | no |
| 1,000,000 | 500 billion | no |

### Where the picture breaks

The fizzy drink is a good picture of how order grows out of local swaps. It differs from the program in four ways:

- **Bubbles rise all at once.** Bubble sort does one comparison at a time, and a small value moves left only one place in each round. The slowest values, the small ones far to the right, take many rounds to arrive. That is why the algorithm is slow.
- **Bubbles never tie.** Real values can be equal, and the rule *swap only if strictly larger* is what keeps equal values in order.
- **A glass has a top.** The array has two ends, and the right end grows a sorted block. Smaller values do not collect at the left in the same tidy way.
- **Bubbles pass each other freely.** Neighbour swaps are local, so a value can only travel one place per swap.

### Common mistakes

> [!watch]
> **Using** `>=` **in the swap test.** Symptom: the sort works, but equal values change their order, and a later step that relies on a stable sort fails. Cause: swapping equal neighbours. Fix: swap only when `a[j] > a[j + 1]`.

> [!watch]
> **Running the inner loop to** `n − 1` **every round.** Symptom: reading `a[j + 1]` past the end on the last pair of a full round, or extra wasted work. Cause: the bound `j < n - 1` is right only for the first round, and it is wasteful afterwards. Fix: stop at `n − round − 1`, and make sure `j + 1` is always in range.

> [!watch]
> **Forgetting the early exit.** Symptom: a nearly sorted input still takes `n²` steps. Cause: the sort always does `n − 1` rounds. Fix: keep a `swapped` flag and break when a round made none.

> [!watch]
> **Counting inversions as** `i <= j`. Symptom: the count is too large by `n`, or by the number of equal pairs. Cause: using `>=` or starting `j` at `i`. Fix: `j` starts at `i + 1`, and only `a[i] > a[j]` counts ([[SRC-01.03]]).

> [!watch]
> **Storing the swap count in an** `int`. Symptom: negative or small answers on large arrays. Cause: an array of `2·10⁵` values can have `2·10¹⁰` inversions. Fix: `long long` for any inversion count ([[LNG-04.03]]).

> [!watch]
> **Using bubble sort on a large input.** Symptom: *Time limit exceeded* for `n = 10⁵`. Cause: `n²/2` steps. Fix: call `std::sort`, and count inversions with merge sort ([[SRT-01.03]]).

> [!watch]
> **Ending the round at the first pair in order.** Symptom: `1 3 2` stays unsorted. Cause: `else break;` inside the inner loop, because "this pair is fine". Fix: one pair in order says nothing about the next one. Only a **complete** round without a swap proves that the row is sorted.

### Check yourself

1. **Q1:** After two rounds of bubble sort on a row of `n` values, which values are certain to be in their final places?

<details class="answer">
<summary>Show answer</summary>

The two largest values, at the last two positions of the row, in order.

</details>

2. **Q2:** How many inversions does the array `3 1 2` have, and how many swaps does bubble sort make on it?

<details class="answer">
<summary>Show answer</summary>

Two inversions: `(3, 1)` and `(3, 2)`. Bubble sort makes two swaps, since each swap removes one inversion.

</details>

3. **Q3:** What is the largest possible number of inversions in an array of 50 different values?

<details class="answer">
<summary>Show answer</summary>

`50 · 49 / 2 = 1,225`, when the array is in reverse order.

</details>

4. **Q4:** Why can a sort that only swaps neighbours not run faster than about `n²` in the worst case?

<details class="answer">
<summary>Show answer</summary>

Each neighbour swap removes at most one inversion, and an array can have about `n²/2` inversions, so at least that many swaps are needed in the worst case.

</details>

5. **Q5:** Why does the swap test use `>` and not `>=`?

<details class="answer">
<summary>Show answer</summary>

With `>`, equal values are never swapped, so they keep their original order and the sort is stable. With `>=`, equal values would swap places, and the extra swaps do no good.

</details>

6. **Q6:** With the early exit, how many rounds does bubble sort need for `2 1 4 3`, and how many swaps does it make?

<details class="answer">
<summary>Answer</summary>

Two rounds and two swaps. The first round swaps both pairs. The second one makes no swap, and that is how the program knows that it is finished.

</details>

### Variants and extensions

- **Cocktail shaker sort.** Walk right, then left, then right again. It carries small values left faster, but it is still `n²`.
- **Odd-even transposition sort.** Compare pairs at odd places, then pairs at even places, in turns. It suits parallel hardware, and it is still `n²` in total work.
- **Counting inversions fast.** A merge-based method counts them in `n log n` ([[SRT-01.03]]), and a Fenwick tree does it as well (a later topic).
- **Inversions as a distance.** The number of inversions between two orderings measures how different they are, and it appears in ranking problems.
- **Selection sort.** Find the minimum, put it first, repeat. It does at most `n − 1` swaps, though always about `n²/2` comparisons.
- **Tracing a process.** Many contest statements describe an algorithm in rounds. Simulate it on a small input first and look for the pattern.

### What to practise next

- **Drill 1:** run bubble sort by hand on `5 1 4 2 8`, write the row after each round, and count the swaps. Then count the inversions and compare.
- **Drill 2:** write `countInversions` and bubble sort side by side, and check that they agree on 1,000 random arrays that have repeated values.
- **Drill 3:** for `n = 10, 100, 1000`, count the comparisons made by bubble sort with and without the early exit on a sorted input.

### Quick recap

- Bubble sort swaps neighbours that are out of order, in rounds, until a round makes no swap.
- After `k` rounds the `k` largest values are in their final places.
- An inversion is a pair `i < j` with `a[i] > a[j]`. Each neighbour swap removes exactly one inversion.
- So the number of swaps equals the number of inversions, which is up to `n(n − 1)/2`.
- A reversed array of distinct values forces any neighbour-swap sort to make at least `n(n − 1)/2` swaps. This gives a worst-case lower bound of `Ω(n²)`.
- Use `>` for stability, `long long` for counts, and `std::sort` for real work.
