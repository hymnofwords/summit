---
id: SRT-02.02
title: "stable_sort"
level: L3
hard: false
prereqs: [SRT-02.01]
cues: ["stable sort", "stable_sort", "std::sort is not stable", "keep the input order of equal elements", "sort by two keys in two passes", "multi-pass sorting", "radix sort needs a stable sort", "counting sort is stable", "add the index as a last key", "equal keys change order", "sort by class then grade", "equivalent elements order"]
---

> [!story] The class list that lost its grades
> A school secretary has the exam results of 300 students on one long list, best grade first. Now the head teacher asks for the same list **grouped by class**: class 1A first, then 1B, and so on. Inside each class the students should still appear best grade first. The secretary re-sorts the list by class. The groups appear. But inside every group the students are now in a jumble, and the grade order is gone. The sorting method she used did not promise to leave students of the same class where they were.
>
> What she needed was a **stable** sort: a method that puts items in order of the new key and, whenever two items have the same new key, keeps them in the order they had before.

In [[SRT-02.01]] you saw that a comparator cannot separate equal elements, and that `sort` is free to put them in any order. Sometimes you do not care. Often you do: sorting by several keys in several passes, producing a deterministic output, or matching the output of a reference solution. This section defines stability, shows the three ways to get it, and uses it to sort by two keys without a complicated comparator.

### The picture: laundry baskets

> [!picture] Sorting laundry into baskets
> A pile of garments lies on the floor. You pick up the garments one at a time, from the top of the pile, and drop each into the basket of its colour. When the pile is empty, each basket holds its garments in the order you picked them up. Two red shirts that were in the pile as "first one, then the other" are still in that order in the red basket. Nobody had to compare shirts with each other: the order inside a basket is the order of picking.
>
> | In the laundry room | In C++ |
> |---|---|
> | the pile on the floor | the input array |
> | picking up garments from the top, in order | scanning the array from the first element to the last |
> | the colour of a garment | the sort key |
> | one basket per colour | a block of the output with one key |
> | garments in a basket keep the picking order | **stability** |
> | emptying the baskets into one row, basket by basket | the sorted array |
> | someone digging out garments from the middle of the pile | an unstable sort: equal items may swap |

![A pile of five garments a, b, c, d, e with colours red, blue, red, red, blue. They are dropped into a red basket holding a, c, d and a blue basket holding b, e, each in pile order.](img/baskets.svg)

### The idea in plain words

A sort is **stable** when, for any two elements that the comparator calls equivalent, the one that came first in the input comes first in the output.

`std::stable_sort` has that promise. `std::sort` does not. It may keep the order of equivalent elements, and may not, and the answer can change with the compiler, the library version, or the size of the input. It can also be stable on small inputs (libraries usually finish short ranges with insertion sort, which is stable) and unstable on large ones, which is the worst kind of bug: the sample passes.

Why does stability matter? Three situations.

1. **Sorting by several keys in passes.** To order by key A first and key B second, sort by B, then **stably** sort by A. After the second pass, the records are in order of A. Records with equal A are still in the order the first pass gave them, which is the order of B. You can use a short comparator for each pass instead of one long one. Radix sort is exactly this idea with one pass per digit ([[book:CP4-1:91|(CP4-1 §2.2.2, radix sort)]]).
2. **Deterministic output.** When the problem says "print the items sorted by X, ties in input order", a stable sort is the direct translation.
3. **Reproducibility.** If you compare your output with a brute-force program's output, a stable sort gives one answer, and an unstable sort may give a different but also valid one.

There are three ways to make a sort stable.

- **Call** `stable_sort`. The same interface as `sort`, usually the best choice.
- **Make ties impossible.** Add the original position as the last key of the comparator. Now no two elements are equivalent, and any correct sort gives one answer.
- **Use a counting sort.** When the keys are small integers, count how many elements have each key, turn the counts into starting places, and place every element, scanning the input in order. This is the laundry-basket method, and it runs in `O(n + k)` for keys from `0` to `k − 1` ([[book:CP4-1:90|(CP4-1 §2.2.2, counting sort)]]).

### A tiny example by hand

Six records with keys and tags: `2a 2b 1c 2d 1e 2f`. We sort them by the key with two methods. The first is a **selection sort**: for each place, find the smallest remaining key and swap it into the place. It is a fine sort, and it is not stable. The second is `stable_sort`.

{{trace: SRT-02/stable.trace.md}}

Look at the records with key 2. The input order is `a b d f`. Selection sort gives `a d b f`: `b` and `d` changed places. Two swaps did it. The first swap exchanged `1c` with `2a`, so `2a` landed at place 2, behind `2b`. The second swap exchanged `1e` with `2b`, so `2b` landed at place 4, behind `2d`. A swap of two far-apart elements can carry an element over an equal one. `stable_sort` gives `a b d f`.

Now the two-pass idea. Six records with a class and a grade. We want them ordered by class, and by grade (largest first) inside each class, with remaining ties in input order.

{{trace: SRT-02/two-pass.trace.md}}

The first pass sorts by grade only. The second pass sorts by class only. Inside class 1, the records `r5 (8)`, `r2 (5)` and `r4 (5)` stay in the grade order from pass 1, and `r2` stays before `r4` because the input had it first. Class 2 shows the same: `r3 (9)`, then `r1` and `r6` (both 7) in input order.

### The precise version

`stable_sort`. The interface is the same as `sort`.

{{code: SRT-02/snippets.cpp region=stable-basic}}

For the rows `2a 1b 2c 1d 2e` the result is `1b 1d 2a 2c 2e`: within each key the tags `a c e` and `b d` keep the input order.

**Ties made impossible.** Sort the original positions instead of the records, and use the position as the last key.

{{code: SRT-02/snippets.cpp region=stable-index}}

This costs nothing extra in memory beyond the index array, works with any sorting algorithm, and is the safest choice when you sort with something other than `stable_sort`, for example `nth_element` or a sort of a `set`.

**Counting sort.** For keys `0` to `k − 1`.

{{code: SRT-02/snippets.cpp region=stable-counting}}

After the first loop, `count[key + 1]` holds how many elements have this key. The prefix-sum loop turns `count[key]` into the first free place of the block of `key`. Then each record, taken in input order, goes into the next free place of its block and moves the pointer on. Records with the same key fill their block from left to right in input order: stable.

### Why it works

**Two passes.** Let the first pass sort by the secondary key B and the second pass stably sort by the primary key A. Take any two records `x` and `y`.

- If `A(x) < A(y)`, the second pass puts `x` before `y`, whatever happened in the first pass.
- If `A(x) = A(y)`, the second pass keeps their relative order from the first pass. The first pass placed them in order of B. So `x` comes before `y` exactly when `B(x) < B(y)`.

So the output is ordered by A, and by B among equal A: the order we wanted. If the second pass were **not** stable, the second case would fail: equal A records could come out in any order, and the work of the first pass would be lost. That is the secretary's mistake.

**Order of the passes.** The least important key goes first and the most important key goes last. It feels backwards, and it is the whole trick. With three keys A (most important), B and C, sort by C, then B, then A, each stably.

**Counting sort.** Let the key `v` have `c[v]` records. The block of `v` starts at `s[v] = c[0] + ... + c[v − 1]`. The scan puts the records of key `v`, in input order, at `s[v]`, `s[v] + 1`, and so on, and no other key writes in that block. The blocks are in key order and, inside a block, the order is the input order: so the array is sorted and the sort is stable.

**Check on the tiny example.** The table above shows `stable_sort` returning `1c 1e 2a 2b 2d 2f`. The key-1 records keep the order `c e` and the key-2 records keep `a b d f`. Selection sort shows what happens without the promise.

### What it costs

| Method | Time | Extra memory | Stable | Notes |
|---|---|---|---|---|
| `std::sort` | `O(n log n)` comparisons | typically `O(log n)` stack space | no guarantee | rearranges the given range |
| `std::stable_sort` | `O(n log n)` with a buffer | `O(n)` | yes | libraries allocate the buffer; without it the cost is `O(n log² n)` |
| `sort` with the index as last key | `O(n log n)` | `O(n)` for the index array | yes (ties are impossible) | works with any algorithm |
| counting sort | `O(n + k)` | `O(n + k)` | yes | keys must be small integers |
| radix sort, `d` digits | `O(d (n + k))` | `O(n + k)` | yes | needs a stable pass per digit |
| selection sort | `O(n²)` | `O(1)` | no | for teaching only |

For a large input where you do not care about ties, `sort` is a little faster. When you do care, `stable_sort` costs a constant factor, and you pay it to get a guarantee.

### Example problem E1: the class list

> **Problem.** There are `n` records, each with a class number, a grade and a name. Print the records ordered by class (smallest first), and inside each class by grade (largest first). Records that tie on both keep their input order.
>
> Limits: n up to 2·10^5, class from 1 to 3, grades between 0 and 10^9.

**Plan.**
1. Sort stably by grade, largest first.
2. Sort stably by class, smallest first.
3. Print.

{{code: SRT-02/groups.teach.cpp region=solve}}

Each pass uses a comparator that compares only one key. The comment in the code states the rule: the **less important** key goes first.

The program was checked against a brute-force program that uses a different method: an insertion sort that puts each new record behind every record that is not strictly later than it. The random inputs have 1 to 12 records, and the names are `r1`, `r2`, and so on, so any change of order among ties is visible. There are three kinds: everything in class 1 with grades 0 to 2, classes 1 to 3 with grades 0 to 2, and grades up to 10^9. 1,000 random inputs and 5 hand-made inputs agreed. The hand-made ones cover a single record, four identical records, classes alternating with equal grades, an increasing run of grades in one class, and the largest grade repeated with a different one in between.

**Cost.** Two stable sorts: `O(n log n)` time and `O(n)` extra memory.

**Contest version.** One pass with a combined comparator, on an array of indices.

{{code: SRT-02/groups.contest.cpp region=snippet}}

The comparator checks the class first and then the grade. The sort is still `stable_sort`, so the records that tie on both keys keep their input order. It passed the same tests. Two passes and one pass give the same output. Choose the two-pass form when the keys are many or the comparators are long. Choose the one-pass form when it is shorter.

### Where the picture breaks

- **A laundry basket needs a colour.** The basket method works when you can name the key as a small number. For a general comparator (strings, pairs) you cannot make baskets: you need a comparison sort.
- **You pick up the garments one at a time.** A comparison sort does not pick garments in order. It compares and swaps pairs far apart in the array. That is why a fast sort is not stable unless it is built to be.
- **Stable is not the same as sorted by the tie.** A stable sort keeps the **input** order of ties. It does not sort them by some other key. If you need another order inside a tie, add the key.
- **A pile can be re-read.** The two-pass method reads the data twice. For `n` log `n` sorts that is fine. For streaming data you do not have a second pass.

### Mistakes and misconceptions

> [!watch] Assuming sort is stable because the sample looks stable
> `sort` often uses insertion sort for short ranges, which is stable, so small samples look right. The bug appears on a large test, and may appear only on the judge's library version.

> [!watch] Sorting the keys in the wrong order for two passes
> The most important key goes last. If you sort by class first and by grade last, the output is ordered by grade, with classes in input order inside each grade.

> [!watch] An unstable pass in between
> First by name, then by grade, and the second pass uses `sort`. Within a grade the names are mixed again. Each pass after the first must keep the order of equal elements: use `stable_sort`, or compare both keys at once.

> [!watch] Forgetting that stable_sort needs memory
> It allocates a buffer of up to `n` elements. For `n = 10^7` structs this can matter. If memory is tight, add the index as the last key and use `sort`.

> [!watch] Relying on stability inside a set or map
> A `set` keeps one element per equivalence class, so there is no order to keep. For equal keys, use a `multiset`, whose order among equal keys is the insertion order in the standard, or add a unique id to the key.

> [!watch] Counting sort with a huge key range
> The count array has `k` places. For keys up to 10^9 that is too much memory. Compress the keys first ([[SRT-02.04]]) or use a comparison sort.

> [!watch] Reversing a stable sort to sort descending
> `reverse` after an ascending stable sort reverses the order of ties too. To sort descending and keep ties in input order, use a descending comparator, as in pass 1 above.

### Check yourself

**1. Predict.**
`stable_sort` by key on `3a 1b 3c 2d 1e`. What is the result?

<details class="answer">
<summary>Show answer</summary>

`1b 1e 2d 3a 3c`. Within key 1 the order is `b`, `e` (input order), and within key 3 it is `a`, `c`.

</details>

**2. Find the bug.**
A program must sort by class and then by grade. It calls `sort` by class and then `stable_sort` by grade, and the output is grouped by grade. What is the mistake?

<details class="answer">
<summary>Show answer</summary>

The passes are in the wrong order. The last pass decides the main order, so it must be the class. Sort by grade first, then stably by class. (And the first pass may be any sort, but the second must be stable.)

</details>

**3. Why is it correct?**
Explain in two sentences why sorting by B and then stably by A gives "A first, then B".

<details class="answer">
<summary>Show answer</summary>

The second pass orders by A, so different A values are in the right order. For equal A, a stable pass keeps the order from the first pass, which was by B.

</details>

**4. Counting sort.**
The counts of keys 0, 1, 2 are 2, 0, 3. At which places do the blocks of the keys start?

<details class="answer">
<summary>Show answer</summary>

Key 0 starts at place 0, key 1 at place 2, and key 2 at place 2 (its block is empty for key 1, so key 2 also starts at place 2). The prefix sums are 0, 2, 2, and the total is 5.

</details>

**5. Make it stable without stable_sort.**
How do you get a stable result from `sort` on a vector of structs?

<details class="answer">
<summary>Show answer</summary>

Sort an array of indices and add the index as the last key of the comparator: `if (key[a] != key[b]) return key[a] < key[b]; return a < b;`. No two elements are equivalent, so the output is unique and equals the stable one.

</details>

**6. Cost.**
You sort `n = 10^6` pairs with `stable_sort` and are told that memory is almost full. What can happen, and what is the alternative?

<details class="answer">
<summary>Show answer</summary>

The library may fail to get its buffer. Many implementations then fall back to a slower method with `O(n log² n)` time, which is still correct. The alternative is `sort` with the original index as the last key, which needs only the index array.

</details>

### Variants and extensions

- **Radix sort** sorts numbers digit by digit with a stable counting sort for each digit, in `O(d (n + k))`. For `n` 32-bit numbers with base 256 it is four passes. It is rarely needed in contests, and it explains why stability matters ([[book:CP4-1:91|CP4-1 §2.2.2]]).
- **Stable partition.** `stable_partition` moves the elements that satisfy a test to the front and keeps the order inside both groups.
- **Merge sort** is naturally stable if its merge takes from the left half on ties. That is why `stable_sort` is usually a merge sort.
- **Sorting indices.** The idea in [[SRT-02.03]]: keep the data fixed, sort the positions by a key, and keep the original position to break ties.
- `inplace_merge` merges two sorted halves of an array stably.

### What to practise next

- **Drill 1:** sort `n = 10^5` records `(a, b)` with `a` in `0..9` using `sort`, `stable_sort`, and counting sort by `a`. Compare the three outputs on a case where `sort` differs, and note the sizes where `sort` is still stable.
- **Drill 2:** sort records by three keys, with three stable passes, then with one comparator. Check that the outputs are equal on 1,000 random inputs.
- **Drill 3:** implement a radix sort for numbers below `2^32` with four counting passes of 8 bits each, and check it against `sort`.

### Quick recap

- A sort is stable when equal elements keep their input order. `stable_sort` promises it. `sort` does not.
- To sort by several keys, sort by the least important key first and the most important last, each pass stable.
- A unique last key (the original index) gives a stable result from any sort.
- Counting sort is stable when the output is filled in input order. Radix sort is a chain of stable counting sorts.
- `stable_sort` uses `O(n)` extra memory and `O(n log n)` time, with a slower fallback when memory is short.
- If you need only "no two equal elements", add a unique key, and you do not need stability at all.
