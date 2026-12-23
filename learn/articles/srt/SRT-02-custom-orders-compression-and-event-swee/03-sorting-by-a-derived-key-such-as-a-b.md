---
id: SRT-02.03
title: "Sorting by a derived key (such as a − b)"
level: L3
hard: false
prereqs: [SRT-02.02]
cues: ["derived key", "sort by a - b", "sort by a + b", "sort indices by a key", "choose exactly k items", "give k items to one person", "compare fractions without division", "cross multiplication comparator", "exchange argument", "sort by ratio", "key function", "difference of two costs", "greedy sort key", "comparator overflow"]
---

> [!story] Two vans and a pile of boxes
> A moving company has two vans, A and B, and a pile of boxes. Each box costs a different amount to carry in each van, because the vans differ in height, stairs, and distance. Exactly `k` boxes must go in van A. The rest go in van B. Which boxes should go in van A, to make the total cost as small as possible?
>
> The foreman tries to look at the cost in van A, and at the cost in van B, and gets nowhere: a box that is cheap in A may be cheaper still in B. Then she writes one number on a sticky note for each box: **the cost in A minus the cost in B**. A very negative note means "much cheaper in A". A positive note means "cheaper in B". She sorts the notes and gives the `k` smallest to van A. Done.

The sticky note is a **derived key**: a single number, computed from the item, that carries exactly the information the decision needs. Sorting by it turns a problem with two columns into a problem with one. This section shows how to find such keys, how to sort by them in code, and how to compare fractions without dividing.

### The picture: sticky notes on the boxes

> [!picture] Sticky notes with the saving
> Start with every box in van B. The total is the sum of the B costs. Moving one box to van A changes the total by the number on its note: `a − b`. We need to move exactly `k` boxes, and each move changes the total independently of the others. To make the total as small as possible, we choose the `k` smallest notes. Nothing else about the boxes matters.
>
> | In the moving company | In C++ |
> |---|---|
> | a box | an item `i` with two numbers `a[i]`, `b[i]` |
> | the sticky note on the box | the derived key `a[i] - b[i]` |
> | sorting the notes | sorting by the key |
> | "everything starts in van B" | `total = sum of b` |
> | moving a box to van A | adding its note to the total |
> | exactly `k` boxes in van A | take the first `k` after sorting |
> | the boxes keep their identity while the notes move | sort indices, or sort the keys when only their sum is needed |

![Five boxes with their costs in van A and van B and a sticky note a minus b. The notes are minus six, minus four, zero, three and four. The two smallest notes send boxes 4 and 2 to van A.](img/vans.svg)

### The idea in plain words

A **derived key** is a function `key(x)` of one item. You sort the items by `key(x)` and read the answer off the sorted order. The art is to find the function.

Here is the method for the most common case, a choice between two options per item.

1. Write the total cost of a **complete decision** as a formula in the choices.
2. Rearrange the formula into "a constant" plus "a sum over the chosen items of some term that depends only on that item".
3. That term is the key. If you must choose `k` items to minimise the total, choose the `k` smallest keys. If you may choose any number, choose all items with a negative key.

For the vans: total = `Σ b[i]` + `Σ over boxes in van A of (a[i] − b[i])`. The first sum is a constant, and the second depends only on which boxes are in van A. So the key is `a[i] − b[i]`.

A second kind of derived key comes from an **exchange argument**: take two neighbours in some order, swap them, and work out when the swap improves the total. If the answer is "when `f(x) > f(y)`", then `f` is the key and the best order is sorted by `f`. [[SRT-02.07]] uses this for tasks with deadlines and weights.

Other everyday derived keys:

- the **absolute value**, or the squared distance from a point (`x*x + y*y`, an integer, no square root);
- the **number of set bits** of a number, or its remainder modulo `m`;
- a **string reversed**, or its length;
- the **sum** `a + b`, in games where two players alternately pick items and each wants to maximise their own total minus the other's;
- a **fraction** such as `t / w`, compared without division (below).

Two implementation patterns:

- **Sort the keys.** If only the sum of the best `k` keys is needed, build a vector of keys and sort it. The items do not matter after the keys are computed.
- **Sort indices by the key.** If you need to know **which** items were chosen, sort an array of indices `0..n−1` with a comparator that looks the key up. The data stays where it is, and each index stays attached to its item.

### A tiny example by hand

Five chores, `k = 2` of them go to Alice. The times (in minutes) are in the table. Everything on Bob costs `5 + 7 + 9 + 10 + 2 = 33`.

{{trace: SRT-02/derived-key.trace.md}}

Sort the chores by `a − b`: chore 4 (−6), chore 2 (−4), chore 3 (0), chore 1 (3), chore 5 (4). The first two go to Alice. The first move changes the total from 33 to 27. The second brings it to 23. After that, each further move would add a note that is zero or positive, so we stop at `k`.

Check by brute force on the example: if Alice takes chores 4 and 2, she spends `4 + 3 = 7` and Bob spends `5 + 9 + 2 = 16`. The total is 23. Any other pair gives at least 23: for example chores 4 and 3 give `4 + 9 + 5 + 7 + 2 = 27`.

### The precise version

**Sort indices by a key.** The comparator compares the keys of two indices and breaks ties by the index, so the order is fully determined ([[SRT-02.02]]).

{{code: SRT-02/snippets.cpp region=key-index}}

For `key = {5, 3, 5, 1}` the order is `3 1 0 2`: the key 1 is at position 3, the key 3 at position 1, and the two 5s in index order.

**The two-van problem.**

{{code: SRT-02/snippets.cpp region=key-difference}}

`splitCost` builds `d[i] = a[i] - b[i]`, adds up the `b` values, sorts `d`, and adds the first `k` entries. With `a = {1, 9, 4}`, `b = {5, 2, 4}` and `k = 1` the notes are `−4, 7, 0`. The total starts at 11, and the best single move is `−4`, so the answer is 7.

**Comparing fractions with no division.** To order items by a ratio `p / q` with positive `q`, replace the comparison `p/q < r/s` by the equivalent `p·s < r·q`.

{{code: SRT-02/snippets.cpp region=key-fraction}}

The cross-multiplication is exact. With `p, q, r, s` up to 10^9, each product is at most 10^18, which fits in `long long`. If the values are larger, use `__int128` ([[LNG-19.08]]).

Why not divide? Two different fractions can be extremely close, and a `double` cannot always tell them apart. A test compared `p/q` with `(p+1)/(q+1)` for a million random pairs, with `q` between 9·10^8 and 10^9 and `p` a little below `q`.

{{code: SRT-02/ratio-precision.run.md}}

The two fractions differ by about 10^-18, and a `double` has only about 16 digits. Division gave the wrong answer in nearly every pair: it says the two numbers are equal, so `<` is false. `long double` happened to pass this test, and cross-multiplication is exact for any inputs whose products fit.

### Why it works

**The key for "exactly k".** Let `S` be the set of boxes in van A, with `|S| = k`. The total is `Σ_{i∈S} a[i] + Σ_{i∉S} b[i] = Σ b[i] + Σ_{i∈S} (a[i] − b[i])`. The first sum is a constant. So we want the set `S` of size `k` with the smallest sum of `d[i] = a[i] − b[i]`.

Claim: the `k` smallest values of `d` give the smallest sum. Take any set `T` of size `k` that is not the `k` smallest. Then `T` contains some `j` and leaves out some `i` with `d[i] < d[j]`. Replace `j` by `i`: the sum drops by `d[j] − d[i] > 0`. Repeat until no such pair remains. The set at the end is the `k` smallest, and its sum is not larger than the sum of `T`.

**Why the key must depend on the item alone.** The argument above needs the effect of moving a box to be the same number whatever else was moved. That is the case when costs add up independently. If moving a box changes the cost of another box (a shared stair, a weight limit), the notes would change as boxes move, and a one-time sort is no longer enough.

**Why cross-multiplication is right.** For `q > 0` and `s > 0`, multiplying both sides of `p/q < r/s` by the positive number `q·s` does not change the direction: `p·s < r·q`. The comparison is a strict weak order, because it is the order of the real numbers `p/q`.

**Check on the tiny example.** The best total is 23. We reached it by taking the notes −6 and −4. If we had also taken the note 0, the total would have stayed at 23, but then Alice would do three chores, and the problem asks for exactly two.

### What it costs

| Part | Cost |
|---|---|
| computing the keys | `O(n)` |
| sorting the keys or the indices | `O(n log n)` |
| picking the best `k` without a full sort (`nth_element`) | `O(n)` on average |
| memory | `O(n)` for the key or index array |
| cross-multiplication | one or two multiplications per comparison; stays exact if the products fit |
| overflow limit | products of two `long long` values up to about 3·10^9 each fit; beyond that use `__int128` |

Sorting indices costs one extra lookup per comparison (`key[i]`), which is usually unnoticeable. Sorting the keys alone is a little faster and uses less memory, when you do not need the identities.

### Example problem E1: the chores

> **Problem.** There are `n` chores. Chore `i` takes Alice `a[i]` minutes and Bob `b[i]` minutes. Exactly `k` chores (0 ≤ k ≤ n) are given to Alice, and the rest to Bob. Print the smallest possible total of minutes.
>
> Limits: n up to 2·10^5, each time between 1 and 10^9.

A brute force looks at all `C(n, k)` ways. With `n = 2·10^5` that is out of the question. The key `a − b` gives the answer after one sort.

**Plan.**
1. Compute `d[i] = a[i] − b[i]` for every chore, and the total if all chores go to Bob.
2. Sort the chores by `d` (here, indices sorted with a comparator that reads `a[i] − b[i]`).
3. Add the first `k` values of `d` to the total.

{{code: SRT-02/chores.teach.cpp region=solve}}

The total can reach `2·10^5 · 10^9 = 2·10^14`, so the sums use `long long`. The differences are also `long long`: `a − b` can be −10^9 + 1 or 10^9 − 1, which fits in `int`, but the habit of using `long long` is cheap.

The program was checked against a brute-force program that tries every subset of chores with exactly `k` members (bit masks, `n ≤ 10`). The random inputs have 1 to 10 chores and every `k` from 0 to `n`, with times from three ranges: 1 to 3 (many ties), 1 to 20, and 1 to 10^9. 1,000 random inputs and 6 hand-made inputs agreed. The hand-made ones cover one chore with `k = 0` and with `k = 1`, `k = n`, `k = 0`, extreme values alternating between the two columns, and a table where every value is equal.

**Cost.** `O(n log n)` time, `O(n)` memory.

**Contest version.** Only the sum is needed, so `nth_element` is enough: it moves the `k` smallest differences to the front without sorting them.

{{code: SRT-02/chores.contest.cpp region=snippet}}

`nth_element(d.begin(), d.begin() + k, d.end())` puts the `k` smallest values into the first `k` places, in any order, in `O(n)` average time. When `k = n`, the call `d.begin() + k` equals `d.end()`, which is allowed. It passed the same tests.

### Where the picture breaks

- **A sticky note is written once.** The note must not depend on which other boxes go in the van. When the cost of a box changes with the load (weight limits, stairs shared by neighbours), the one-note picture fails and you need dynamic programming or flows.
- **Two columns are easy.** With three vans, a note `a − b` is not enough. You need a note per pair, and the choice becomes a matching problem.
- **The notes can be all positive.** For "exactly k" you still move the `k` smallest, even if all are positive. For "any number", you move only the negative ones. Read the statement: the two cases are different.
- **Exact ratios.** Keep numerator and denominator together. For positive denominators, cross-multiplication compares two fractions exactly if both products fit. A single floating-point key can round distinct fractions to the same value. Widen before multiplying when the input bounds require it.

### Mistakes and misconceptions

> [!watch] Writing a comparator like the C qsort
> `sort(v.begin(), v.end(), [](int a, int b) { return a - b; });` returns `true` for **any** unequal pair, because a non-zero `int` converts to `true`. It is not a valid order, and it can also overflow. Write `return a < b;`.

> [!watch] Subtracting in int
> `a[i] - b[i]` with values up to 2·10^9 overflows `int`. Keep the arrays in `long long` when the values are large.

> [!watch] Dividing instead of cross-multiplying
> `(double)p / q < (double)r / s` is wrong for close fractions, as the test above shows. Use `p * s < r * q`, and watch the size of the products.

> [!watch] Mixing the order of the notes with the original order
> After sorting the notes you have lost which chore each came from. If you need the chores, sort **indices** (or pairs of key and index).

> [!watch] Using the key when costs interact
> The sticky-note argument needs costs that add up on their own. Before you sort, check that moving one item does not change the cost of another.

> [!watch] Forgetting the tie-break
> Notes that are equal can be taken in either order. For the sum it does not matter. If you print **which** items you chose, add the index as the last key so the output does not depend on the library ([[SRT-02.02]]).

> [!watch] Negating a key to sort downwards
> `-key` is fine for small numbers. For `long long` values near the limits (`LLONG_MIN`), the negation overflows. Swap the sides of the comparison instead.

### Check yourself

**1. Predict.**
`a = {5, 1, 8}`, `b = {2, 4, 3}`, `k = 2`. What is the minimum total?

<details class="answer">
<summary>Show answer</summary>

The notes are `3, −3, 5`. The sum of `b` is 9. The two smallest notes are −3 and 3, so the total is `9 − 3 + 3 = 9`. (Chore 2 goes to Alice at cost 1, chore 1 at cost 5, chore 3 stays with Bob at cost 3: `1 + 5 + 3 = 9`.)

</details>

**2. Find the bug.**
A comparator is written as `[&](int i, int j) { return d[i] - d[j]; }` with `d` an `int` vector. What can go wrong?

<details class="answer">
<summary>Show answer</summary>

It returns `true` for any two different values (non-zero converts to `true`), so the order is not valid and `sort` may misbehave. The subtraction can also overflow. Write `return d[i] < d[j];`.

</details>

**3. Which is smaller?**
Without dividing, decide whether `7/12` or `9/16` is smaller.

<details class="answer">
<summary>Show answer</summary>

Both denominators are positive, so multiplying by `12 · 16` preserves order. The left product is `7 · 16 = 112`, the right is `9 · 12 = 108`. The smaller fraction is `9/16`. As a check, the two fractions differ by `4/192 = 1/48`.

</details>

**4. Is the key valid?**
You choose items to put in a box, and the cost of an item depends on how many items are already in the box. Can you sort by a one-time key?

<details class="answer">
<summary>Show answer</summary>

Not directly. The cost of an item changes with the others, so there is no single number per item. You need another method (for example dynamic programming).

</details>

**5. Any number of boxes.**
In the vans problem, you may now give **any** number of boxes to van A. Which boxes?

<details class="answer">
<summary>Show answer</summary>

All the boxes with a negative note `a − b`, since each such move lowers the total. Boxes with a note of zero or more are left in van B.

</details>

**6. Overflow.**
The values are up to 10^18 and you compare `p/q` with `r/s` by cross-multiplication. Why is this unsafe in `long long`, and what is the fix?

<details class="answer">
<summary>Show answer</summary>

The products can reach 10^36, far above 9.2·10^18. Use `__int128` for the products, or reduce the fractions first with the gcd.

</details>

### Variants and extensions

- **Sort by** `a + b` in games where two players take turns picking items, each wanting the biggest own total minus the other's. Each pick takes the item with the largest sum of the two players' values.
- **Choose at most k, or at least k.** Sort the notes the same way and stop when the notes turn positive.
- **Ratio keys.** Sorting by `t / w` is the heart of weighted scheduling, and it needs the cross product ([[SRT-02.07]]).
- **Sort by a string key.** Compare `a + b` with `b + a` to build the largest concatenation, which is a derived order that is not a simple key.
- **Keys with several parts.** A pair or tuple of derived numbers compared in turn is again a valid derived key ([[SRT-02.01]]).

### What to practise next

- **Drill 1:** solve the chores problem with `k` chosen at random, once with a full sort and once with `nth_element`, and check the outputs against the brute force on small inputs.
- **Drill 2:** sort 10^5 random fractions with `p, q` up to 10^9 using doubles and using cross-multiplication. Count the pairs where the two orders disagree.
- **Drill 3:** write the greedy for "each of two players picks items in turn, maximising own total minus the other's" using the key `a + b`, and test it against a minimax brute force for `n ≤ 8`.

### Quick recap

- A derived key is one number per item that carries the whole decision. Find it by writing the total as a constant plus a sum over the choices.
- For "exactly `k` items", sort by the key and take the `k` smallest (or largest).
- Sort indices when you need to know which items were chosen. Sort the keys alone when you need only their sum.
- Compare fractions by cross-multiplication, not division. Mind the size of the products.
- A comparator must return `a < b`, never `a - b`.
- The one-note picture needs costs that add up independently.
