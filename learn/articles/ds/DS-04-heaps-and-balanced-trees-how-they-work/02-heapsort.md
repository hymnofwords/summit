---
id: DS-04.02
title: "Heapsort"
level: L3
hard: false
prereqs: [DS-04.01]
cues: ["heapsort", "sort with a heap", "in-place O(n log n) sort", "worst-case n log n sort", "partial_sort", "m smallest in order", "make_heap sort_heap", "top-k sorted", "heap sort not stable", "introsort fallback", "build then extract"]
---

> [!story] Unstacking a pyramid of fruit crates
> A grocer has a pyramid of crates at the back of the shop, stacked so that no crate sits on a lighter one. The heaviest crate is on top. A delivery van is parked at the door, with room for the crates in a row along its floor. She lifts the top crate and carries it to the **far end** of the van. That leaves a hole at the top of the pyramid, so she takes the crate at the end of the bottom row and puts it on top. It is probably too light for the place. She lets it sink, swapping it with the heavier of the two crates below, until nothing under it is heavier. The pyramid is a pyramid again, one crate smaller. She lifts the new top crate and puts it **next to** the last one in the van. Repeat. When the pyramid is gone, the van holds all the crates in order of weight.
>
> No second warehouse was needed. The pyramid shrinks from the right end of the floor plan, and the van fills from the same end.

Heapsort builds a max-heap inside the original array. It moves the largest remaining item to the back on each extraction. The iterative version uses `O(1)` extra space and takes `O(n log n)` time in the worst case. To report the `m` **smallest** values in order, reverse the priority. Build a min-heap and extract its root `m` times for a total cost of `O(n + m log n)`.

### The picture: crates into a van

> [!picture] The pyramid and the van
> The array has two parts that share one row of floor. The left part is the pyramid (the heap). The right part is the van (the sorted tail). A round of work does two things. It lifts the top crate over to the first free place of the van, which is the **last place of the heap**: so the move is a swap of place 1 with the last place. Then it lets the crate that arrived at the top sink, to restore the pyramid. The pyramid is now one place shorter and the van one place longer.
>
> | In the grocer's shop | In C++ |
> |---|---|
> | the pyramid of crates | the heap, `a[0..end)` |
> | the van floor | the sorted tail, `a[end..n)` |
> | the heaviest crate, on top | `a[0]` of a max-heap |
> | carrying it to the van | `swap(a[0], a[end])` |
> | letting the new top sink | `siftDown(a, 0, end)` |
> | building the first pyramid from loose crates | `buildHeap` in `O(n)` |
> | the van is full | `end` reaches 1, the array is sorted ascending |

![Three snapshots of an array of seven numbers. First a max-heap with 10 on the left. Then 10 swapped to the last place and the heap repaired with 8 on the left. Then 8 swapped into the place before 10. The sorted tail is shown in amber.](img/crates.svg)

### The idea in plain words

Heapsort has two phases.

1. **Build** a **max-heap** from the whole array, in place, with the bottom-up loop of [[DS-04.01]]. It costs `O(n)`.
2. **Extract** `n − 1` times. Each round swaps the root (the largest remaining) with the last place of the heap, shrinks the heap by one place, and sinks the new root. After round `r`, the last `r` places hold the `r` largest numbers, in ascending order, and they are never touched again.

Why a **max**-heap and not a min-heap? Because the largest should land at the **end** of the array, and the end is exactly where the heap shrinks from. With a min-heap you would get the array in descending order. (You can still use a min-heap and then reverse, or compare with `>`.)

The array is divided by a moving fence at index `end`. Left of the fence, a heap. Right of the fence, a finished sorted run. Nothing outside the original array is used apart from a few variables, so this is an **in-place** sort.

The "first free place of the van" being the same cell that the heap has given up is the trick that makes the whole thing work. The heap needs `n` cells at the start and `n − 1` after round 1. Each finished crate needs one cell. The numbers add up to `n` all the time.

### A tiny example by hand

Sort `4 10 3 5 1 8 7`. Seven numbers, places 0 to 6, and this time the places count from **0**: the children of `i` are `2i + 1` and `2i + 2`.

{{trace: DS-04/heapsort.trace.md}}

Row 1 builds the max-heap: the sinks go from place `n / 2 − 1 = 2` down to place 0. After the build, `10 5 8 4 1 3 7`: 10 is on top, and each parent is at least as large as its children (8 is above 3 and 7, 5 is above 4 and 1). The slash marks the fence.

Row 2 swaps `10` with the last place (the `7`), and the heap shrinks to six places, `0` to `5`. The `7` is now on top, with children 5 and 8. The larger child is 8, so 7 and 8 swap. At its new place the 7 has only one child left, the 3 at place 5. The 7 is larger, so it stays. The heap is `8 5 7 4 1 3`, and `10` waits in the van.

Each following row does the same. In row 5, the heap is `4 1 3` and the van holds `5 7 8 10`. In the last row, only `1` is left in the heap, and the array reads `1 3 4 5 7 8 10`: sorted.

### The precise version

**Sinking in a max-heap, 0-based.** The heap is the first `n` places. The children of `i` are `2i + 1` and `2i + 2`.

{{code: DS-04/snippets.cpp region=hs-sort}}

`siftDownMax` is `siftDown` of [[DS-04.01]] with two changes: the places count from 0, and the test is flipped to pick the **larger** child and stop when the parent is at least as large. The function `heapSort` first builds the heap with `i` from `n / 2 − 1` down to 0, then loops `end` from `n − 1` down to 1. It swaps `a[0]` with `a[end]` and sinks the new `a[0]` inside the shorter heap `a[0..end)`. The loop stops at 1, because a heap of one element is sorted already.

**The library version.** `make_heap` builds a max-heap and `sort_heap` runs the whole extraction loop.

{{code: DS-04/snippets.cpp region=hs-stl}}

`sort_heap` expects a heap built with the same comparison rule. With the default comparator, the max-heap becomes an ascending sequence in `O(n log n)` time. The wrapper here takes its vector by value, so calling it with an existing vector copies `n` elements. The in-place bound describes the iterative heap operations themselves. Standard `sort` also guarantees `O(n log n)` worst-case comparisons. Many implementations switch to heapsort if partitioning recurses too deeply.

**Counting comparisons.** A counter shows the cost for real.

{{code: DS-04/snippets.cpp region=hs-count}}

The function counts every comparison between two keys, both the "which child is larger" test and the "should I stop" test. Each round of the sink loop makes at most two.

### Why it works

**Invariant.** At the start of each round with the fence at `end` (so the heap is `a[0..end]`, which has `end + 1` elements):

- `a[0..end]` is a max-heap, and
- `a[end + 1..n)` holds the `n − end − 1` largest elements of the whole array, in ascending order, and each of them is at least as large as everything in the heap.

*Before the first round:* the heap is the whole array and the tail is empty. Both hold.

*One round:* the root `a[0]` is the maximum of the heap, so it is at least as large as every other element of the heap, and no larger than anything already in the tail. Swapping it into place `end` extends the tail by one place, and the sortedness and the "at least as large as the heap" claim hold. The element that came from place `end` to the root may break the heap property at the root only, and the sink repairs it exactly as in the pop of [[DS-04.01]]: both subtrees below the root are still heaps.

*After the last round:* the heap has one element, which is smaller than or equal to everything in the tail, and so the whole array is sorted.

**Cost.** The build is `O(n)`. The extraction does `n − 1` sinks, each at most `log2 n` levels deep, so `O(n log n)` in the worst case. The sum is `O(n log n)`. There is no input that makes it worse, because a sink never goes deeper than the height of the tree. A lower bound for comparison sorting is `n log2 n − O(n)` comparisons, so heapsort cannot be much better than that either [[book:PEARLS:168|(Programming Pearls, §14.4)]] and [[book:CLRS:240|(CLRS §6.4)]].

**Check on the tiny example.** The whole sort needed the build (3 sinks) and six extractions, and the array ended as `1 3 4 5 7 8 10`. The heap sizes went 7, 6, 5, 4, 3, 2, 1, the sinks got shorter with each round, and no round looked at a place at or beyond the fence.

### What it costs

| | Heapsort | `std::sort` | merge sort (with a buffer) |
|---|---|---|---|
| worst-case time | `O(n log n)` | `O(n log n)` | `O(n log n)` |
| extra memory | `O(1)` for the iterative algorithm | typically `O(log n)` stack | `O(n)` |
| stable (equal keys keep their order) | no | no | yes |
| typical use | tight workspace | general sorting | stable sorting with a buffer |
| cache behaviour | poor: a sink jumps between far-apart places | good | good |

On a million random integers, the comparison counter gave about 3.7·10^7 comparisons, which is roughly 1.85 times `n log2 n` (about 2·10^7). The same count for sorted, reversed and all-equal arrays was 3.8·10^7, 3.6·10^7 and 3·10^6. The count barely depends on the input order (the all-equal array is the exception, because a sink stops at once), which is the guarantee. On my PC, one run of `std::sort` on a million random integers took 54 ms, against 64 ms for `make_heap` plus `sort_heap`. The gap is small here, and a single timing is only a rough guide.

**Heapsort is not stable.** Take three records with keys 1, 1, 0 and labels a, b, c, in that order. Heapsort turns them into c, b, a: the two records with key 1 swap places. If you must keep the order of equal keys, sort pairs of `(key, original position)`, or use `stable_sort`.

### Example problem E1: the m smallest, in order

> **Problem.** You get `n` numbers and a number `m` (1 ≤ m ≤ n). Print the `m` smallest numbers, in increasing order, on one line. Equal numbers count separately.
>
> Limits: n up to 10^6, numbers between −10^9 and 10^9.

**Plan.**
1. Build a **min**-heap of all `n` numbers in `O(n)`.
2. Pop `m` times, writing each popped number to the output. The pops come out in increasing order.

This is heapsort cut short: the full sort would pop `n` times, and we stop after `m`. The cost is `O(n + m log n)`. If `m` is small (say 100) the `m log n` part is negligible, and the answer needs only one linear pass for the build and a few pops.

{{code: DS-04/smallestm.teach.cpp region=solve}}

`siftDown` takes the vector, a place and the heap size, and uses places from 0. `smallestM` takes the vector **by value**, so the caller's array is not changed. It builds the heap from `n / 2 − 1` down to 0. In each of the `m` steps it records `h[0]`, moves the last element `h[n − 1]` to the root, shrinks `n` and sinks the root.

The program was checked against a brute-force program that sorts the whole array and prints the first `m`, on 1,000 random small inputs and 6 hand-made ones. The random inputs have 1 to 12 numbers and `m` anywhere from 1 to `n`, in four kinds: only values 0 to 2 (many repeats), the whole range of ±10^9, increasing and decreasing. The hand-made ones cover one number, `m = n`, `m = 1`, six equal numbers, the extreme values ±10^9 with repeats, and a plain increasing run.

**Cost.** `O(n + m log n)` time and `O(n)` memory for the vector. For `m = n` it is a full heapsort with an extra pass for the output.

**Contest version.** `partial_sort` does exactly this and needs no code of your own.

{{code: DS-04/smallestm.contest.cpp region=snippet}}

`partial_sort(first, middle, last)` rearranges the range so that the elements before `middle` are the smallest ones in sorted order. The standard library does it with a heap of size `m` and costs `O(n log m)`. For `m` close to `n`, plain `sort` is as good. The contest version passed the same tests.

### Where the picture breaks

- **The van is a different place.** In the shop the sorted crates are carried out of the building. In the array the van is the same row of cells. That is why the sort is in place, and why the original order of equal items is lost.
- **A grocer could pick any heavy crate.** The pyramid only knows the heaviest. If you need the median or any other middle value, popping to reach it costs `O(n)` pops or a clever other method (see [[SRT-03]]).
- **A sorted van can be searched.** The tail of a heapsort is sorted, but the heap part in the middle of the process is not, so you cannot binary search the array until the sort is done.
- **A sink can jump far in memory.** Moving from index `i` to `2i + 1` can cross many cache lines near the bottom of a large heap. A partition scan usually reads neighbouring values. That difference can affect speed even when the comparison counts are similar.

### Mistakes and misconceptions

> [!watch] Using a min-heap and expecting an ascending result
> The classic loop moves the root to the end. With a min-heap the end collects the smallest elements first, so you get a descending array. For an ascending sort, use a max-heap.

> [!watch] Sinking inside the whole array instead of the shrunk heap
> The sink after each swap must be limited to the first `end` places. If it is allowed to run over the whole array, it may pull a finished element back into the heap and spoil the order.

> [!watch] Starting the build loop at the wrong place
> With places from 0, the last place that has a child is `n / 2 − 1`. Start there. Starting lower, for example at `n / 2 − 2`, leaves one parent unrepaired, and the final array is almost sorted but not quite.

> [!watch] Mixing 0-based and 1-based formulas
> The children are `2i + 1` and `2i + 2` from 0, and `2i` and `2i + 1` from 1. In heapsort code, a mistake here usually shows up as an array that is almost sorted.

> [!watch] Expecting heapsort to keep ties in order
> Two people with 80 points stand in the order Ada, Ben. After sorting it may be Ben, Ada, since the exchange with the last place jumps over others. If the order counts, compare the original index as the second key.

> [!watch] Choosing heapsort for speed
> It has the best guarantee, not the best average speed. The usual `std::sort` is faster on random data. Use heapsort when you have to write a sort by hand without recursion and without extra memory, or when you want only the first `m` elements.

> [!watch] Forgetting that sort_heap needs a heap
> `sort_heap` on an arbitrary range gives undefined results. Call `make_heap` first, with the same comparison.

### Check yourself

**1. Predict.**
After building the max-heap from `2 9 4 1 7` (places from 0), what is the array?

<details class="answer">
<summary>Show answer</summary>

`9 7 4 1 2`. The build sinks place `5 / 2 − 1 = 1` first: 9 has children 1 and 7 and is larger than both, so nothing moves. Then place 0: 2 has children 9 and 4, swap with 9; now at place 1, with children 1 and 7, swap with 7. The array is `9 7 4 1 2`.

</details>

**2. Find the bug.**
A heapsort loop is `for (int end = n - 1; end > 0; --end) { swap(a[0], a[end]); siftDownMax(a, 0, n); }`. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

The sink is given the full size `n` and may swap the new root with an element that is already in the sorted tail, which breaks both the order and the invariant. The size passed must be `end`.

</details>

**3. Which order comes out?**
You write the usual loop but with a **min**-heap and `<` in the sink. In which order does the array end up?

<details class="answer">
<summary>Show answer</summary>

Descending: the smallest number goes to the end first, then the next smallest before it, and so on.

</details>

**4. Complexity.**
You need the 10 smallest of 10^7 numbers, in order. How many operations, roughly, with a heap, and what is the standard function?

<details class="answer">
<summary>Show answer</summary>

About `n + m log n` = 10^7 + 10 · 23, so the build dominates. `partial_sort` does it in about `n log m` steps, which is also fast.

</details>

**5. Stability.**
You sort records by score with heapsort, and two students with equal scores swap places. Is this a bug in the code?

<details class="answer">
<summary>Show answer</summary>

No. Heapsort is not stable. To keep the original order, sort `(score, index)` pairs, or use `stable_sort`.

</details>

**6. Choose the tool.**
Needed: the 3 largest numbers of a stream, not sorted. Heapsort, or something else?

<details class="answer">
<summary>Show answer</summary>

Not heapsort. Keep a **min**-heap of size 3 ([[DS-04.01]]): `O(n log 3)`, and no sort is needed. Or, for a static array, `nth_element`.

</details>

### Variants and extensions

- **Bottom-up heapsort.** The sink first walks all the way down along the larger children, then climbs back up to find the right place. It saves about half the comparisons on average.
- **Smoothsort and other adaptive heapsorts.** They run in `O(n)` on nearly sorted input.
- **Top-m with a bounded heap.** For a huge stream, a max-heap of size `m` keeps the `m` smallest without storing the rest.
- **Selection by** `nth_element`. When you do not need the first `m` in order, `nth_element` places the `m`-th smallest in `O(n)` on average.
- **Heap as a building block.** The same loop is the engine of a priority queue that is drained in full (Dijkstra, merging sorted lists, event simulations in [[SRT-02]]).

### What to practise next

- **Drill 1:** by hand, heapsort `6 2 9 4 7 1` and write the array after each extraction.
- **Drill 2:** write `heapSort` with a template parameter for the comparison, and test it against `std::sort` on 100 random arrays, including all-equal ones.
- **Drill 3:** change the loop to stop after `m` rounds, then print the last `m` places in reverse order: the `m` largest, in decreasing order.

### Quick recap

- Heapsort = build a max-heap in `O(n)`, then `n − 1` times swap the root to the end, shrink, and sink.
- `O(n log n)` in the worst case, `O(1)` extra memory, not stable.
- Heapsort can be slower than `std::sort` on large arrays because a sink often visits distant elements.
- To output the smallest `m` in order, extract from a min-heap. For the largest, use a max-heap. Building first and then extracting costs `O(n + m log n)`. Another option for a sorted prefix is `partial_sort`.
- The invariant: heap on the left, finished sorted tail on the right, tail elements at least as large as the heap.
