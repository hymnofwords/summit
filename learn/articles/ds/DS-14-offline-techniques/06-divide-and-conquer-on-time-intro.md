---
id: DS-14.06
title: "Divide and conquer on time (intro)"
level: L6
hard: false
prereqs: [DS-14.05]
cues: ["divide and conquer on time", "answer for each item removed", "all but one", "recursion with rollback", "offline leave-one-out"]
---

> [!story] Dinner for all but one
> Eight friends cook together. Each of them is ill on one evening of the year, and on that evening the soup should contain the contributions of all the **other** seven. Nobody can take their carrots out of a finished soup again. Must they cook eight times from the beginning, with seven contributions each?
>
> They can cook more cleverly. One pot with the contributions of the friends 5 to 8 serves for all evenings on which one of the first four is ill. So a large part of the work is shared.

### The picture: pots that are divided

> [!picture] Half of the contributions into the pot
> Each call is responsible for a range of absent friends. Everybody outside this range is already in the pot.
>
> | When cooking | In the program |
> |---|---|
> | the friends | the edges 0 to `m − 1` |
> | "one of 1 to 4 is ill" | the call `solve(l, r)` |
> | the contributions of all others are in the pot | the edges outside `[l, r]` are united |
> | adding the second half and looking at the first half | `unite` for `m + 1 … r`, then `solve(l, m)` |
> | a copy of the pot before that | the mark, and `undo` afterwards |
> | only one is absent | `l = r`: read the answer |

![Total work grows as n log n unions, not as n squared.](img/divide.svg)

### The idea in plain words

You want the result without the element `i`, for every `i`. Work with ranges: "the missing one lies in `[l, r]`, and everything outside is already included". Divide the range. If the missing one lies in the left half, the whole right half may be included. So include it, solve the left half, take everything back, and do the opposite for the other side.

### A tiny example by hand

{{trace: DS-14/divide.trace.md}}

At `[0, 0]`, everything except `e0` is included.

> [!pause] Predict first
> How many edges have been united at the leaf for `e2`, if there are four?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Three: all but `e2`.
>
> </details>

Before the walk enters one half, it adds all edges of the **other** half. To enter `[0,1]`, it adds `e2` and `e3`. To enter `[0,0]`, only `e1` is still missing. After the answer, `e1` is undone, `e0` is added, and the leaf for `e1` is ready.

The edges `e2` and `e3` were added once and served two leaves. That is the whole saving.

### The precise version

`solve(l, r)` with the condition: exactly the elements outside `[l, r]` are included.

- `l = r`: the answer for `l` is the present result.
- Otherwise, with the middle `m`:
  1. include `m + 1 … r`, call `solve(l, m)`, undo;
  2. include `l … m`, call `solve(m + 1, r)`, undo.

{{code: DS-14/divide.teach.cpp region=solve}}

### Why it works

**The condition is passed on.** Before the call `solve(l, m)`, everything outside `[l, r]` is included, and additionally `m + 1 … r`. Together that is everything outside `[l, m]`. The same holds for the other side.

**At the leaf** only the element `l` is missing. That is exactly the question.

**The number of steps.** On each level of the recursion, each element is included once: when its brother half is being solved. With `log2 m` levels, this is about `m·log2 m`.

**In one breath.** Whoever is not being asked about may already be in the pot.

**Check on the tiny example.** The leaf `[0, 0]`: `e2, e3` from the first level, `e1` from the second ✓.

### What it costs

For 8 elements, 24 inclusions in place of `8·7 = 56`. For 100,000 there are 1,668,928 in place of 10^10. Each costs `O(log n)` with a DSU. In a local run with 100,000 edges, it took 0.03 seconds.

### Example problem E1: one edge is missing

> **Problem.** For every edge, print the number of groups when that edge is missing and all others present.
>
> Limits: `n ≤ 7`, `m ≤ 10` in the tests.
>
> Example: a bridge raises the count by one.

**From first reading to a plan.** "For each `i`: everything without `i`", and nothing can be taken out. Recursion with rollback. (For this special question, finding bridges in `O(n + m)` would be even faster: [[GR-08.03]]. The recursion shows the pattern, which works for many other questions.)

**Testing.** Compared with rebuilding without each edge.

{{code: DS-14/divide.contest.cpp region=snippet}}

### All calls of a small example

Four vertices, the edges `e0` = 0–1, `e1` = 1–2, `e2` = 2–0, `e3` = 2–3.

| call | newly included | in the pot | result |
|---|---|---|---|
| `[0, 3]` | — | nothing | — |
| `[0, 1]` | e2, e3 | e2, e3 | — |
| `[0, 0]` | e1 | e1, e2, e3 | without e0: 1 group |
| `[1, 1]` | e0 | e0, e2, e3 | without e1: 1 group |
| `[2, 3]` | e0, e1 | e0, e1 | — |
| `[2, 2]` | e3 | e0, e1, e3 | without e2: 1 group |
| `[3, 3]` | e2 | e0, e1, e2 | without e3: 2 groups |

`e3` is the only bridge ✓. There are 8 inclusions in place of 12.

> [!pause] Quick check
> How many leaves has the recursion, and how many calls in total for `m` elements?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `m` leaves and `2m − 1` calls.
>
> </details>

### Leave one out: other examples

The pattern needs only "include" and "go back". It does not need the opposite operation.

**Knapsack.** "For each item: in how many ways can the sum `W` be reached without it?" Including an item changes a row with `W + 1` entries. Going back: keep a copy per level. Cost `O(n·W·log n)`, with `log n` rows of memory. Example: the weights 1, 2, 3 and `W = 3`. With all items there are two ways, {3} and {1, 2}. Without 1: {3}. Without 2: {3}. Without 3: {1, 2}. So one way each.

For **counting**, one could also subtract an item from the row. But for "the largest value", that is impossible: a maximum forgets what it was made of. The recursion works for both.

**Products modulo a number that is not prime.** Dividing is not allowed. For a mere product, prefix and suffix products are even simpler ([[DS-02]]). These work whenever two finished parts can be combined quickly. A knapsack row or a DSU cannot be combined quickly. Then the recursion pays.

**Shortest ways without one vertex.** "For each vertex `v`: the sum of all distances if `v` is missing." Floyd–Warshall can include the vertices one by one as intermediate stops. With this recursion it costs `O(n³·log n)` in place of `O(n⁴)`.

| Situation | Method |
|---|---|
| there is an opposite operation | total minus one |
| parts can be combined quickly | prefix and suffix |
| only "include" | this recursion |

**A check on the size.** A knapsack with 200 items and `W = 10,000`: from the beginning for each missing item, that is `200·199·10,000 ≈ 4·10^8` steps. The recursion needs about `200·8·10,000 = 1.6·10^7`, since `log2 200` is a little less than 8. The rows for the eight levels take `8·10,000` numbers, less than one megabyte even with `long long`. So neither the time nor the memory is a reason to look for a cleverer method.

### The larger pattern: halving the time

The recursion over the missing element is a special case of an idea that appears in several forms: **divide the time into halves, and treat the influence of one half on the other in one go.**

**Form 1: intervals of life.** The element `i` lives at all times except `i`. That is two intervals, `0 … i − 1` and `i + 1 … m − 1`. Put them into the tree of [[DS-14.03]], and you get exactly the same unions. So this section is a special case of that one.

**Form 2: earlier changes, later questions.** There are changes and questions in a sequence, and the influence of a change on a question can be calculated independently of all other changes. Then:

1. Solve the left half.
2. Calculate the influence of all changes on the **left** upon all questions on the **right**, in one go. Sort both, as in [[DS-14.01]].
3. Solve the right half.

Each pair (change, later question) is treated exactly once: in the call in which the two are separated.

**An example.** Time 1: insert 5. Time 2: how many are at most 6? Time 3: insert 3. Time 4: how many are at most 4? The call `[1, 4]` separates 1, 2 from 3, 4. The change 5 acts on the question of time 4: `5 ≤ 4` no, so 0. In `[1, 2]`: 5 acts on the question of time 2: 1. In `[3, 4]`: 3 acts on the question of time 4: 1. The answers: 1 and `0 + 1 = 1` ✓.

The cost is `O(q·log² q)` with sorting, or `O(q·log q)` if the halves are merged on the way as in merge sort. This form is called CDQ and is treated in detail in [[SRC-10.02]]. You know it already: counting inversions with merge sort is exactly this, with the place in the array as time ([[DS-07.03]]).

**When is the order "left, middle, right" necessary?** If a change itself depends on earlier results, as in a DP. Then the left half must be finished before it acts. If the changes are given from the beginning, the order does not matter.

### Where the picture breaks

> [!picture] Where the soup differs
> You can cook with as many pots as you like. The program has only one structure.
>
> | The picture suggests | What is true |
> |---|---|
> | the pots stand side by side | one after another: include, solve, undo, then the other half |
> | each friend cooks once | each one is included about `log2 m` times |
> | the absent one must be known | the recursion answers for all of them |
> | soup cannot be divided again | rollback makes exactly this possible: the state before the last ingredients |

### Mistakes and misconceptions

> [!watch] Including the wrong half
> Before you go into the **left** half, all elements of the right half must be in the structure. The other way round, the element asked about is inside, and the elements of the other side are missing. Test with two elements: the answer for 0 must be the value of 1.

> [!watch] Not undoing between the two halves
> For the left half you have included the right one. If you do not take it out again before you go right, the right leaf contains **everything**, the missing element too. The answer is then the same for all of them. Undo to the mark between the two calls.

> [!watch] Undoing to 0 instead of to the mark
> On the way down, everything outside `[l, r]` was included by the callers. Undoing to 0 removes that as well, and deeper leaves miss half of the elements. Each call returns exactly to the state in which it began.

> [!watch] `m = 0`
> `solve(0, -1)` has no element. The middle is 0 or -1, and the calls go on without end. Test before the first call whether there is anything to do.

> [!watch] Using it where subtracting is enough
> For "the sum without element `i`", `total - a[i]` is one step. The method costs `n log n` and 30 lines. You need it when adding is easy and taking away is not, as with a maximum, a knapsack or a union of groups.

> [!watch] A row per call in place of per level
> A copy in each of the `2m − 1` calls that stay alive would be too much. Only one copy per level is alive at the same time: `log2 m` rows.

> [!watch] For Form 2, influences that are not independent
> "What is the median of the inserted numbers?" cannot be added up from two halves of the changes. Then the form does not work directly.

### Check yourself

**1. Compute by hand.** How many inclusions for `m = 4`?

<details class="answer">
<summary>Answer</summary>

8: four on each of two levels.

</details>

**2. Compute by hand.** The path 0–1–2 with its two edges: the answers?

<details class="answer">
<summary>Answer</summary>

2 and 2. Both are bridges.

</details>

**3. Predict.** The depth of the recursion for 10^5 elements?

<details class="answer">
<summary>Answer</summary>

17, because `2^17 > 10^5`. Each level halves the range. A recursion this shallow is no danger for the stack.

</details>

**4. True or false.** At a leaf, the included elements are the same in any order of the calls.

<details class="answer">
<summary>Answer</summary>

True. On the way to the leaf of `i`, the other half is included at every level. Together these halves contain every element except `i`, in whichever order the calls are made.

</details>

**5. Find the bug.** A program sets the mark once at the beginning of `solve`, but undoes only at the end.

<details class="answer">
<summary>Answer</summary>

The second half then still sees the elements of the first inclusion. Undo after each half.

</details>

**6. What changes if.** **two** elements are to be missing, for all pairs?

<details class="answer">
<summary>Answer</summary>

Then there are `m²/2` answers. One can use the recursion inside the recursion: for each leaf, a second one over the remaining elements, `O(m²·log m)`.

</details>

**7. Explain it back.** Why is no "taking out" needed?

<details class="answer">
<summary>Answer</summary>

An element is only included when it is certain that it is not the missing one within this call. When the call is finished, one goes back to the mark. That is not the same as taking out an arbitrary element.

</details>

### Change one thing

You want, for each block of `k` consecutive elements, the result without this block. Predict a plan.

Give each element its lifetimes: it lives for all blocks that do not contain it, and these are at most two intervals of block numbers. Then use the tree over time from [[DS-14.03]]. For blocks that do not overlap, the recursion over the blocks works directly.

### Quick recap

- "All but one" with an operation that cannot be reversed.
- Include one half, solve the other, go back to the mark, exchange the roles.
- `m·log2 m` inclusions.
- Prefix and suffix are simpler if parts can be combined.
- General form: halve the time, and calculate the influence of the left on the right in one go.
