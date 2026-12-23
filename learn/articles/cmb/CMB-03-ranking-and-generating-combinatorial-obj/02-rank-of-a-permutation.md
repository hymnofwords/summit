---
id: CMB-03.02
title: "Rank of a permutation"
level: L4
hard: false
prereqs: [CMB-03.01]
cues: ["rank of a permutation"]
---

> [!story]
> A delivery company plans five stops. Every possible sequence has been given a number in lexicographic order. A driver reports the route 4, 2, 5, 1, 3, and you need the route number to locate a record. You could enumerate routes until finding it. With twenty stops that creates an impossible search. Instead count how many routes would precede it without constructing those routes.

### The picture

> [!picture] Counting doors you walk past
> Imagine walking through the corridor from the preceding lesson, already knowing which doors your route uses. At each fork count the doors earlier than yours and multiply by the number of rooms behind each of those earlier doors. Add those skipped rooms on the way to your destination.
>
> | In the situation | In the method |
> |---|---|
> | door labels | unused values |
> | doors passed at each fork | unused values smaller than current value |
> | rooms behind one door | factorial block size |
> | total rooms passed | zero-based rank |

![The permutation 4,2,5,1,3 passes three blocks of 24, one block of six, and two blocks of two.](img/02.svg)

### The idea in plain words

Read the permutation from left to right. At each position count the unused values smaller than the current one. Every such value starts a block of arrangements that would come before your arrangement. Add the size of those blocks. Remove the current value and continue. The sum is the number of permutations that precede yours.

### A tiny example by hand

For p = 4, 2, 5, 1, 3, the initial unused values are 1, 2, 3, 4, 5. There are three smaller alternatives to 4. Each has four positions left, so each supplies 24 earlier arrangements.

| Current item | Unused values | Smaller unused | Weight | Added |
|---|---|---:|---:|---:|
| 4 | 1,2,3,4,5 | 3 | 24 | 72 |
| 2 | 1,2,3,5 | 1 | 6 | 6 |
| 5 | 1,3,5 | 2 | 2 | 4 |
| 1 | 1,3 | 0 | 1 | 0 |
| 3 | 3 | 0 | 1 | 0 |

> [!pause] What is the result?
> Add the contributions. Then convert it to a one-based route number only if the company uses that convention.

The rank is 82. The one-based number is 83. The factorial digits are 3,1,2,0,0. They describe the number of smaller unused choices at each step. They also describe the number of later permutation elements smaller than the current element, since all unused values eventually occur to its right.

### The precise version

Given a permutation of 1 through n, initialise a sorted vector of those labels. At position i, find the current value in the vector. The index of that value is precisely the count of unused values strictly smaller than it. Multiply by (n-i-1)! and add to the answer. Remove the value so subsequent positions count only unused items.

{{code: CMB-03/generation.hpp region=rank}}

The code assumes that the input is a valid permutation. If you may receive invalid input, validate the range and each value's occurrence count. Otherwise find can return the end iterator and erase would be invalid. The rank is a uint64_t, so the factorial limit from [[CMB-03.01]] still applies.

To invert the rank, use the same count as a choice index. The two operations should satisfy rank(unrank(n,r)) = r for every valid r and unrank(n,rank(p)) = p for every valid permutation p.

{{code: CMB-03/generation.hpp region=factorial}}

These identities make good tests, but testing a function only against its inverse can miss a shared bug. Imagine both functions use reverse lexicographic order. They would still be inverses. Compare against the actual sequence produced by next_permutation on small n. The stress suite does that. It tests both the position and the arrangement.

### Why it works

For any permutation q that precedes p, there is exactly one first position where q differs from p. At that position q has a strictly smaller value, and all earlier positions agree. Conversely, any permutation sharing the earlier prefix and choosing a smaller unused value at the first differing position precedes p. This partitions the set of preceding permutations into disjoint groups, one group for each possible first differing position and smaller unused choice.

After fixing the earlier prefix of length i and the next value, there are n-i-1 distinct elements left. Any arrangement of them is permitted. The size of each group is therefore (n-i-1)!. At position i the number of eligible smaller choices is exactly the index in our sorted unused vector. Multiplying gives the number of permutations whose first difference is at i. Summing over i counts every preceding permutation once.

No preceding permutation is counted twice because its first differing position is unique. No preceding permutation is missed because at that position its value comes from the unused set and is smaller. That proves the formula.

You can derive the inverse property from the same argument. At the first position, all later contributions are less than (n-1)! because they represent a rank inside a single prefix block. Dividing the total rank by (n-1)! recovers the first digit. Taking the remainder recovers the suffix rank. Continue inductively. Ranking and unranking use two directions of exactly the same division.

### What it costs

In the simple vector implementation each find and erase can take O(n) time. Across n steps the worst-case work is O(n^2). It needs O(n) additional storage for remaining values and factorials. Since 64-bit exact factorial ranks limit n to 20, this cost is generally small.

A larger ranking problem might ask for the rank modulo a prime. Then n can be very large, because only the modular result is needed. The count of smaller unused values is still exact and never exceeds n. Compute it using a Fenwick tree indexed by sorted label ranks. Initially every label has count one. For label x, query the sum over labels 1 through x-1 to count unused smaller labels. Then add negative one at x to mark it used.

Each update and prefix query takes O(log n), so ranking takes O(n log n). Factorial weights can be precomputed modulo the required modulus. Multiply the exact smaller count by the modular factorial using an integer type wide enough for the product before reducing. For moduli near 10^9 and n around 200,000, the product fits signed 64-bit. For larger moduli, calculate the largest possible product first.

Unranking with a large n and a small exact rank can use the same tree. To select the d-th unused label, find the first prefix with count greater than d, using binary lifting on a Fenwick tree or a binary search of prefix sums. The simpler binary search calls a logarithmic prefix query each time and costs O(log^2 n) per chosen value. Binary lifting achieves O(log n) when implemented correctly. The tree lesson [[DS-07]] provides the underlying data structure. Until that lesson is available, understand the vector method first.

### Example problem E1: Next task in a schedule

A team orders four distinct jobs lexicographically. The current order is 2, 4, 1, 3. They want the task arrangement seven positions after this one.

Compute its rank. At the first position, 1 is smaller than 2, so add 1 times 3!=6. Remove 2. At the second position, 1 and 3 are smaller than 4, adding 2 times 2!=4. The remaining pair 1,3 is increasing, so it contributes zero. Rank is 10. The desired rank is 17, which is valid because there are 24 arrangements.

Unrank 17. Divide by six to pick index two, value 3. Remainder is five. Divide by two to pick index two from 1,2,4, value 4. Remainder is one. Pick index one from 1,2, value 2, then append 1. The answer is 3,4,2,1.

For a request that wraps around the end of the ordering, reduce the destination rank modulo n!, if the problem explicitly permits wraparound. When wraparound is forbidden, a destination outside 0 through n!-1 means there is no such arrangement. Be careful adding a potentially huge offset to a 64-bit rank. Reduce first or test before adding.

### Example problem E2: Ranking reversed order

For a racing event, the organiser lists permutations in descending lexicographic order. Suppose p = 3, 1, 2 and n=3. Its ascending rank is four. There are six permutations. Its descending rank is 6-1-4=1. The answer is the second object in descending order.

This conversion works because the new ordering is the exact reverse of the original. If ties or custom rules alter some positions, you must verify that the ordering truly reverses. For arbitrary distinct keys sorted by a custom comparison, first map those keys to consecutive ranks in that ordering. Then apply the same formula.

The factorial digits are closely linked to inversions. An inversion is a pair of positions i and j with i less than j and p[i] greater than p[j]. The digit at i counts inversions starting at i. The sum of these digits gives the inversion count. The weighted sum of the same digits gives the lexicographic rank. For p=3,1,2, the digits are 2,0,0, inversion count is two, and rank is four. Do not confuse these quantities.

### Where the picture breaks

The imagined corridors have visible doors. In the implementation a label can have a large value or a sparse key, so its raw value minus one does not describe the number of smaller unused labels. The comparison order and the unused set determine the position.

### Mistakes and misconceptions

> [!watch] Counting all smaller labels
> For 2,3,1, the digit for 3 is one, because 2 has already been used. Counting 1 and 2 would overcount.

> [!watch] Adding the digits without weights
> For `3 1 2` the numbers of smaller unused values are 2, 0 and 0. Their sum is 2, but the rank from zero is 4. Each of the two smaller first values stands before a whole block of `2! = 2` permutations. Multiply each digit by the size of its block.

> [!watch] Using a one-based rank midway
> The formula counts the permutations **before** this one, so `1 2 3` has the rank 0. If you add 1 at every place because the statement counts from 1, the errors add up: three places give 3 instead of 1. Work with ranks from 0, and add 1 once, when printing.

> [!watch] Assuming inverse tests prove ordering
> `unrank(rank(p)) == p` holds for all 24 permutations of 4 items, and you feel safe. But if both functions sort in the wrong order, for example from large to small, they still undo each other. Write down the six permutations of 3 items by hand, and compare the ranks 0 to 5.

> [!watch] Using raw labels as positions
> Sparse keys 10,20,90 have rank positions 0,1,2, irrespective of their values.

> [!watch] Not checking the input
> For `1 1 2` the value 1 is removed in the first step and cannot be found in the second. The search returns the end of the list, and the program reads or erases there. Test first that every value from 1 to `n` occurs exactly once.

> [!watch] Reducing before validating a requested exact rank
> For 25 items, `25!` does not fit in 64 bits, and you reduce the rank modulo a prime. That is fine if only the remainder is asked for. But from the remainder nobody can find the permutation again: many ranks share it. For unranking you need the exact rank, with `__int128` or with factorials that stop at a limit.

### Check yourself

Rank of 1,2,3?

<details class="answer">
<summary>No skipped rooms</summary>

Zero. At each place, no smaller unused value exists, so nothing comes before it.

</details>

Rank of 3,2,1?

<details class="answer">
<summary>Every largest choice</summary>

Five, counted from zero: it is the last of the six permutations. `2·2! + 1·1! = 5`.

</details>

Rank of 2,1,3?

<details class="answer">
<summary>One first block</summary>

2. The first item is 2, and one smaller item could stand there: `1 · 2! = 2`. The rest `1 3` is in order and adds 0.

</details>

Why are earlier blocks disjoint?

<details class="answer">
<summary>First differing position</summary>

A preceding permutation has a unique first position where it chooses a smaller value.

</details>

Does the sum of factorial digits equal rank?

<details class="answer">
<summary>Compare weights</summary>

No. The plain sum is the number of inversions. For the rank, each digit is multiplied by its factorial first.

</details>

What does removing an item do to a Fenwick tree?

<details class="answer">
<summary>Unused indicator</summary>

Add -1 at that label's position, so future prefix counts exclude it.

</details>

### Change one thing

Change the first two elements of 4,2,5,1,3 to 2,4,5,1,3. The first digit becomes one, the second digit is two among the remaining labels, and the third is two. Rank = 24+12+4 = 40.

### Variants and extensions

The same first-difference proof ranks combinations, multiset words and constrained sequences when you can count the continuations under each earlier choice. Combinatorial ranking is therefore a useful interface between counting and constructing a particular object.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: CMB-03/02.trace.md}}

### Quick recap

Count unused smaller choices at each position, multiply by the number of suffix arrangements, and add. The first-difference argument gives an exact rank and proves why the inverse uses division and remainder.
