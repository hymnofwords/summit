---
id: CPX-02.06
title: "Divide-and-conquer recurrences"
level: L4
hard: false
prereqs: [CPX-02.05]
cues: ["divide and conquer", "merge sort complexity", "count inversions", "Karatsuba", "quickselect expected linear", "tower of Hanoi moves", "halve and combine", "O(n log^2 n)"]
---

> [!story] The two ranking lists
> A judge asks how much two friends disagree about ten films. The count wanted is the number of pairs of films they order differently. Checking all 45 pairs is easy. For a million films there are half a trillion pairs.
>
> Sort one list the way merge sort does, and count pairs **while merging**. Each time a film jumps ahead of several others, all those pairs are counted in one addition. The whole job takes about twenty million steps.

Divide and conquer splits a problem, solves the parts and combines them. Its cost is a recurrence, and the previous section solves it. This section uses that on the algorithms you will meet, and shows how the combine step decides everything.

### The picture: two queues merging into one

> [!picture] Count who gets overtaken
> Two sorted queues merge at a gate. When someone from the right queue goes through first, everyone still waiting in the left queue has been overtaken. Add that many at once.
>
> | At the gate | In the program |
> |---|---|
> | left queue | left half, already sorted |
> | right queue | right half, already sorted |
> | the person who goes through | the smaller front element |
> | people overtaken | `m - i`, the left elements still waiting |
> | each half sorted earlier | the two recursive calls |

![Merging 2 4 5 with 1 3 6: taking 1 adds three inversions, taking 3 adds two.](img/merge.svg)

### The idea in plain words

**Every pair is split by exactly one call.** A pair of positions is either inside the left half, inside the right half, or one in each. The first two are handled by recursion, the third by the combine step. So a divide-and-conquer count is complete and never double.

### A tiny example by hand

> [!pause] Before the table: predict
> Merging `2 4 5` with `1 3 6`, how many pairs cross the middle out of order?

{{trace: CPX-02/inv.trace.md}}

Five cross pairs, found with two additions. Note that the pairs inside each half are not counted here: they were counted when those halves were sorted.

### The precise version

**Count inversions.** `count(l, r) = count(l, m) + count(m, r) + cross(l, m, r)`, where `cross` merges the sorted halves and adds `m - i` whenever it takes from the right.

**Cost.** `T(n) = 2 T(n/2) + Θ(n) = Θ(n log n)`.

{{code: CPX-02/inv.teach.cpp region=solve}}

Rules to remember:

1. **Take from the left on ties,** so equal values are not counted as inversions.
2. **The combine step must leave the range sorted** for the parent.
3. **The count can reach** `n(n-1)/2`**:** use 64 bits.
4. **Base case: fewer than two elements,** cost zero.

### Why it works

**In one breath.** When the right element is taken, it is smaller than every left element still waiting, and it stands after all of them.

**Proof.** Suppose `a[j]` from the right is taken while left positions `i..m-1` wait. The left half is sorted, so all of them are at least `a[i]`, which is larger than `a[j]`. Each forms an inversion with `a[j]`. Left elements already taken were at most `a[j]`, so they form none. Hence exactly `m - i` pairs for this `a[j]`, and each cross pair is counted once, when its right element is taken.

**Sorting a half does not disturb the other counts,** because it changes order only inside a half, and pairs inside it were counted before. Which half each element belongs to is unchanged.

**Check on the tiny example.** `3 + 2 = 5`, the pairs listed under the table. ✓

### What it costs

`O(n log n)` time and `O(n)` extra memory. The bottom-up version has no recursion at all: it merges blocks of width 1, 2, 4 and so on, one pass per width, `log2 n` passes of `n` work.

{{code: CPX-02/inv.contest.cpp region=snippet}}

### Example problem E1: the two critics

> **Problem.** Given `a`, count the pairs `i < j` with `a[i] > a[j]`.
>
> Limits: `1 ≤ n ≤ 2 x 10^5`.
>
> Example: `2 4 1 3 5 0` gives `8`.

**Plan.** Merge sort with counting.

**Testing.** Compared with the double loop over all pairs, including many equal values.

### A gallery of recurrences

**Binary search and fast power.** `T(n) = T(n/2) + 1 = log n`. Fast power must compute the half once and square it. Calling `power(a, e/2)` twice gives `T(n) = 2T(n/2) + 1 = n`, throwing the whole gain away.

**Karatsuba multiplication.** Splitting two `n`-digit numbers into halves needs four half-size products, `T = 4T(n/2) + n = n^2`. A rearrangement gets the middle term from `(a1 + a0)(b1 + b0)` minus the other two, leaving three products: `3T(n/2) + n = n^1.585`. One saved call changes the exponent.

**Quickselect.** To find the `k`-th smallest, partition around a random value and recurse into one side. A balanced split gives `T(n) = T(n/2) + n = O(n)`. The worst split gives `T(n-1) + n = O(n^2)`. With a random pivot the expected time is linear: the chance of a split between a quarter and three quarters is one half, so on average two rounds shrink the size by a quarter, and the costs form a geometric series.

**Closest pair of points.** Split by the x coordinate, solve both sides, check a narrow strip. If the strip is sorted afresh each time, `T = 2T(n/2) + n log n = n log^2 n`. Passing sorted lists up, as merge sort does, restores `n log n`.

**Tower of Hanoi.** Move `n - 1` discs aside, move the largest, move them back: `T(n) = 2T(n-1) + 1`, so `T(n) = 2^n - 1`. Subtracting recurrences with two calls grow exponentially. For 3 discs that is 7 moves. The argument also shows 7 is needed: the largest disc can move only when the other two are stacked on one peg, both before and after.

**Lines cutting a plane.** The `n`-th line meets the `n - 1` earlier ones and adds `n` regions: `L(n) = L(n-1) + n`, so `L(n) = 1 + n(n+1)/2`. A subtracting recurrence with one call is a sum.

**The counting circle.** `n` people stand in a circle and every second one leaves. The survivor satisfies `J(1) = 1`, `J(2n) = 2J(n) - 1`, `J(2n+1) = 2J(n) + 1`. Writing `n = 2^m + l` gives `J(n) = 2l + 1`. One recursive call on half the size: `O(log n)` time.

### From recurrence to code limit

| recurrence | fine up to about |
|:---|:---|
| `n log n` | `10^6` to `10^7` |
| `n log^2 n` | a few times `10^5` |
| `n^1.585` | `10^5` |
| `2^n` | 20 to 25 |

### Worked example: many answers, little work

A list of 8 numbers in falling order has 28 inversions. The top merge finds `4 · 4 = 16`, the two below it `2 · 4 = 8`, and the last four `4 · 1 = 4`. Together 28. ✓ The number of pairs is quadratic, but they are added in bunches, up to four at a time here. That is where the time is saved.

### Where the picture breaks

> [!picture] Where the gate stops helping
> Merging works because the condition respects sorted order.
>
> | The picture says | What to remember |
> |---|---|
> | pairs can be counted during the merge | conditions such as `a[i] > 2 a[j]` need a separate pass before merging |
> | halves are independent | if the left influences the right's answers, order the calls carefully |
> | the data stays put | updates between queries call for a tree structure instead |
> | splitting is free | copying sub-arrays in every call adds hidden linear work |

### Mistakes and misconceptions

> [!watch] Taking from the right on ties
> With `a[i] <= a[j]` written as `<`, the array `3 3 3` reports 3 inversions instead of 0.

> [!watch] Adding only 1 for each element from the right
> For `2 4 5 | 1` the 1 jumps over three waiting numbers, and all three are larger. If you add 1, you get 1 instead of 3. Add the number of elements that still **wait on the left**: `mid - i`.

> [!watch] Making the same call twice
> `half(n/2) * half(n/2)` computes the same value two times. The levels then have 1, 2, 4 … calls, and in total there are about `n`, not `log n`. For `n = 10^9` that decides everything. Store the result once: `x = half(n/2)`, then `x * x`.

> [!watch] Allocating a new buffer in every call
> Harmless asymptotically for merge sort, but a buffer of size `n` in every call costs `O(n^2)`.

> [!watch] Counting pairs in an `int`
> 200,000 falling values have 19,999,900,000 inversions, about nine times the limit of `int`. The small samples never show it. Both the return value and the counter must be `long long`.

> [!watch] Forgetting to copy the merged part back
> The merged row stands in the buffer, and the array still holds the old order. The parent call expects two sorted halves and counts wrongly. For `2 3 1` the right half stays `3 1`, the merge begins with the 3, and you get 1 inversion instead of 2. Copy the range back at the end of every merge.

> [!watch] Returning only the crossing pairs
> For `4 2 3 1` three pairs cross the middle: (4,3), (4,1) and (2,1). Two more lie inside the halves: (4,2) and (3,1). If the function returns only its own merge count, you print 3 instead of 5. Return left + right + crossing.

### Check yourself

**1. Predict.** Inversions of `5 4 3 2 1`?

<details class="answer">
<summary>Every pair</summary>

`10`. Every pair is in the wrong order, and there are `5 · 4 / 2` pairs.

</details>

**2. True or false.** Counting inversions changes the input array.

<details class="answer">
<summary>Merge sort sorts</summary>

True. Copy it first if the order is needed later.

</details>

**3. Find the bug.** `found += j - m`.

<details class="answer">
<summary>Which side is being overtaken?</summary>

It counts right elements already taken. The pairs are with the left elements still waiting: `m - i`.

</details>

**4. What changes if...** you want pairs with `a[i] > 2 a[j]`?

<details class="answer">
<summary>Separate the passes</summary>

Before merging, walk two pointers over the sorted halves and count; then merge as usual. Still `O(n log n)`.

</details>

**5. Compute by hand.** `J(13)`.

<details class="answer">
<summary>13 = 8 + 5</summary>

11. For an odd number, `J(13) = 2 · J(6) + 1`, and `J(6) = 5`.

</details>

**6. Explain it back.** Why is every pair counted exactly once?

<details class="answer">
<summary>Where are the two positions separated?</summary>

There is one call whose two halves hold them apart, and only that call counts the pair.

</details>

### Worked example: the whole count, not only the last merge

Count inversions of `2 4 1 3`.

| call | halves | cross pairs added |
|:---|:---|:---:|
| sort `2 4` | `2` and `4` | 0 |
| sort `1 3` | `1` and `3` | 0 |
| merge | `2 4` and `1 3` | taking 1 adds 2, taking 3 adds 1 |

The total is 3: the pairs `(2,1)`, `(4,1)`, `(4,3)`. The double loop over six pairs finds the same three.

Now the recursion tree for `n = 8`. There is one call of size 8, two of size 4, four of size 2. Each level merges eight elements in all, so three levels cost about 24 units. For `n = 2^20` there are 20 levels of about a million each.

### Worked example: maximum subarray by halving

The best block of an array lies in the left half, in the right half, or crosses the middle. The crossing case is the best suffix of the left half plus the best prefix of the right half, found by two scans. That gives `T(n) = 2 T(n/2) + n = n log n`.

Now let each call also return its total, best prefix and best suffix. The combine step takes constant time: the new prefix is the larger of the left prefix and the left total plus the right prefix, and the suffix is symmetric. The recurrence becomes `T(n) = 2 T(n/2) + 1 = n`. The same split became faster because the children return more information. Segment trees are built on exactly this combine step.

### Designing the combine step

Ask three questions.

1. **Which pairs or blocks cross the middle?** Only those need new work.
2. **What would make that work easy?** Sorted halves, running totals, or a few summary numbers.
3. **Can the children hand it up for free?** If so the combine cost drops, and the order may drop with it.

### Depth and memory

The recursion depth of a halving algorithm is `log2 n`, about 20 for a million elements, so the stack is never a problem. A decreasing recursion such as `T(n-1)` has depth `n` and can overflow near `10^5` or `10^6` levels. Memory for merge sort is one buffer of `n` elements shared by all calls, plus the stack.

### Change one thing

Split into the first element and the rest instead of two halves. Predict the cost. `T(n) = T(n-1) + n = Θ(n^2)`: this is insertion sort. The same combine idea with a bad split loses all the speed.

### Variants and extensions

- **Divide and conquer over queries** processes offline updates.
- **Centroid decomposition** splits trees in halves.
- **Fast Fourier transform** has the merge-sort recurrence.
- **A Fenwick tree** counts inversions too, in `O(n log n)`.

### What to practise next

- Code inversions both ways and compare on random arrays.
- Solve the `a[i] > 2 a[j]` variant.
- Try the practice pack.

### Quick recap

- Left pairs, right pairs, cross pairs.
- Take from the left on ties; add `m - i` from the right.
- The number of calls and the combine cost decide the order.
- One fewer call can change the exponent.
