---
id: CMB-03.01
title: "The k-th permutation (factorial number system)"
level: L4
hard: false
prereqs: [LNG-18]
cues: ["the k-th permutation (factorial number system)"]
---

> [!story]
> An automated bakery makes gift boxes from four distinct flavours. The boxes contain all four flavours, arranged in a row according to an order number. A customer wants zero-based order number 13 when the arrangements are listed alphabetically. The baker could make a list of every possible arrangement. Four flavours give 24 possibilities. With fifteen flavours there are 1,307,674,368,000, so generating them all is no longer an option.
> Can you jump straight to one arrangement using the order number?

### The picture

> [!picture] A corridor of labelled doors
> The first door says which flavour comes first. Behind each door there are smaller corridors for the remaining flavours. All arrangements starting with the same first flavour are consecutive in alphabetical order. Each door therefore hides the same number of arrangements, and you can skip whole corridors at a time.
>
> | In the situation | In the method |
> |---|---|
> | the labelled doors | remaining values in increasing order |
> | a corridor | one block of permutations |
> | number of rooms behind a door | factorial of remaining positions |
> | your room number inside a corridor | residual zero-based rank |

![The first choices 1, 2, 3, 4 each lead to a block of six arrangements. Rank 13 lies in the third block.](img/01.svg)

### The idea in plain words

At any position, each choice of the next unused value leaves the same number of ways to arrange the remaining values. Divide the requested position by that block size to choose the next value. Keep the remainder as the requested position inside that block. Remove the chosen value and repeat.

This process is **unranking**. It takes a position in an agreed ordering and constructs the object at that position. The related process of finding the position of a given object is ranking, covered in [[CMB-03.02]]. Throughout this article, distinct values are labelled from 1 to n. Ranks are zero-based.

### A tiny example by hand

Let n be four and rank be 13. There are 24 permutations of 1, 2, 3, 4. Start by counting possible first positions.

| First item | Ranks | Remaining permutations |
|---|---|---:|
| 1 | 0 through 5 | 6 |
| 2 | 6 through 11 | 6 |
| 3 | 12 through 17 | 6 |
| 4 | 18 through 23 | 6 |

> [!pause] Which door contains rank 13?
> Count the blocks from zero before reading on.

The third door starts at rank 12, so the first value is 3. Inside it, our new rank is 1. The remaining values are 1, 2, 4. Each second-position block has two permutations.

| Remaining values | Block size | Rank | Quotient | New rank | Pick |
|---|---:|---:|---:|---:|---:|
| 1, 2, 3, 4 | 6 | 13 | 2 | 1 | 3 |
| 1, 2, 4 | 2 | 1 | 0 | 1 | 1 |
| 2, 4 | 1 | 1 | 1 | 0 | 4 |
| 2 | 1 | 0 | 0 | 0 | 2 |

The requested permutation is 3, 1, 4, 2. Its first value is at index two of the initial list. Its next value is at index zero of the list that remains. Notice how the indices refer to a changing list. They do not name the value itself.

### The precise version

A factorial n! counts the arrangements of n distinct items. For n=0 the empty arrangement counts once, giving 0!=1. If m values remain, fixing one of those values leaves (m-1)! possible suffixes. Every possible first value therefore has a block of exactly that size.

Precompute factorials from zero to n. Keep a sorted vector of unused elements. At a step with m unused values, compute digit = rank / factorial[m-1] and rank = rank % factorial[m-1]. Append the element at index digit. Erase it from the vector. Repeat until the vector is empty.

{{code: CMB-03/generation.hpp region=factorial}}

The function expects 0 <= n <= 20 and rank < n!. It assumes the rank is valid. In a problem where the input might request an unavailable permutation, compare the rank with factorial[n] before calling the function. A one-based request numbered K converts to rank K-1, provided K is positive.

The sequence of digits forms a factorial number representation. The first digit may range from zero to n-1 because there are n choices. The next digit may range from zero to n-2. The final digit must be zero. The changing bases arise from the shrinking set of unused values.

For the example above the digits are 2, 0, 1, 0. Their weighted sum is 2 times 3! plus 0 times 2! plus 1 times 1! plus 0 times 0!, which equals 13. This representation is useful because each digit directly tells you a choice index.

### Why it works

We prove that the method always produces the desired lexicographic permutation among the distinct values remaining at a step. Lexicographic order compares two permutations at their first differing position. Hence all permutations beginning with the smallest remaining item precede all permutations beginning with the second smallest, and so forth.

When m elements remain, there are m blocks of (m-1)! permutations each. The rank is valid, meaning it is between zero and m!-1. Integer division by (m-1)! yields an integer between zero and m-1 inclusive. Consequently the selected vector index is inside the remaining list. Every block before that index has exactly the block size, so their total count is digit times the block size.

Subtracting the skipped blocks leaves the residue modulo (m-1)!. It lies between zero and (m-1)!-1 inclusive. This is exactly the rank of the suffix within the selected block. The unused items remain sorted after erasing one entry. The same argument applies to the next step.

At m=0 there is exactly one empty continuation with rank zero. At each previous step the chosen block contains the target. Induction on m establishes that the complete answer is the unique permutation at the original rank. Termination follows because each step erases one unused item.

This is also a proof of the factorial number representation. The division and remainder give a unique quotient and residue. Repeating the operation yields one and only one admissible digit sequence for every rank in the range. Conversely, any admissible digit sequence specifies exactly one distinct permutation.

### What it costs

Preparing the factorial table costs O(n) time and storage. Each vector erase may move all later elements. Across n erases this costs O(n^2) time in the worst case, with O(n) storage. The arithmetic on ranks uses fixed-width integers under the stated bound.

The important improvement is that the work depends on n rather than n!. For n=15, the vector method needs at most 14+13+...+1 = 105 element shifts. It avoids traversing more than a trillion permutations. When ranks are represented by a 64-bit integer, n is small enough that the straightforward vector method is attractive.

Signed 64-bit integers hold values through 9,223,372,036,854,775,807. The value 20! is 2,432,902,008,176,640,000 and fits. The value 21! is 51,090,942,171,709,440,000, which exceeds even unsigned 64-bit capacity. The multiplication to obtain 21! would wrap in the unsigned type. Check n before computing factorials.

Sometimes n is large but the requested rank is at most 10^18. You may saturate factorials at a safe cap strictly greater than all possible queries. If a block size is larger than the remaining rank, digit is zero and the rank stays unchanged. This means exact enormous factorial values are unnecessary. Avoid multiplying before testing whether the product would exceed the cap. If you also want O(n log n) time, use an order-statistics structure, as described in the next lesson.

### Tested input and output driver

{{code: CMB-03/task01.cpp}}

### Example problem E1: Numbered workshop arrangements

Five workstations have labels 1 through 5. A schedule is a permutation indicating the order in which a technician visits them. The workshop asks for schedule number 73, counted from one.

Convert the request to rank 72. The first block size is 4!=24. The quotient is three and the remainder is zero. Pick index three from 1, 2, 3, 4, 5, which is 4. The residual rank is zero, so all further digits are zero. The remaining values are appended in increasing order. The result is 4, 1, 2, 3, 5.

You can confirm this without listing 120 arrangements. There are three preceding first-position blocks, each containing 24 schedules. Their total is 72. The requested arrangement is the first one of the next block. The one-based number is therefore 73.

If the workshop labels were 10, 22, 31, 44 and 120 instead, sorting them and replacing each abstract label with its corresponding actual label preserves the ordering. This translation works because the order of distinct values matters. Their numerical distances have no effect on lexicographic order.

### Example problem E2: Repeated symbols

Suppose a label contains letters A, A, B, C. There are twelve distinct strings, not 24, because swapping the two indistinguishable As creates the same string. The factorial-block method for distinct elements cannot be applied directly.

Count suffix arrangements after choosing a letter by dividing the factorial of the remaining total length by the factorial of each remaining multiplicity. A first A leaves A, B, C, giving six suffix strings. A first B leaves A, A, C, giving three. A first C leaves A, A, B, giving three. For rank seven, skip the six A-block strings. The new rank is one, so start with B and select rank one among the suffixes A, A, C. These suffixes are AAC, ACA, CAA. The answer is BACA.

Notice that the blocks are unequal. Therefore division by one universal block size cannot pick the next letter. Instead iterate over candidate letters in sorted order. Compute each candidate's actual block size. Subtract a whole block if the remaining rank lies beyond it. Otherwise choose that letter, update the counts and continue. This is the same counting principle as unranking distinct permutations, but the block-count formula changes.

When the counts can be large, compute combinations carefully and cap counts above the largest rank of interest. An overflowed block size may cause the program to skip a valid block and output a wrong arrangement. Do not use floating-point approximations to decide exact boundaries.

### Where the picture breaks

The corridors have physical labels that never change. The program uses positions in a shrinking vector. After a value is removed, later values move left. The next quotient selects an index of the new vector. The metaphor also assumes equal-size corridors, which only holds for distinct values with no extra constraints.

### Mistakes and misconceptions

> [!watch] Wrong rank base
> With n=3 the first arrangement is 1,2,3 at rank zero. Passing one selects the second arrangement.

> [!watch] Using n! as the first block size
> Choosing one first item leaves n-1 items. For n=3 each block contains two arrangements, not six.

> [!watch] Leaving the chosen value in the list
> After choosing 2 from {1,2,3}, keeping it available can choose it again. Remove it once.

> [!watch] Interpreting digits as values
> Digit zero selects the smallest remaining value. If 1 was removed, that value may be 2 or 3.

> [!watch] Losing the remainder
> Rank 13 leaves rank one after skipping twelve arrangements. Resetting it to zero yields 3,1,2,4.

> [!watch] Accepting rank n!
> For `n = 3` the ranks go from 0 to 5. Rank 6 gives the first digit `6 / 2! = 3`, but the list has only the indices 0, 1 and 2. The program reads behind the list. This often happens when the statement counts from 1 and you forget to subtract 1. Test `0 <= rank < n!`.

> [!watch] Factorials that no longer fit
> `20!` is the last one that fits in 64 bits. An unsigned type gives 14197454024290336768 for `21!`, which looks like a sensible number and leads to the wrong first element. For larger `n`, stop at a cap: once the block is larger than the rank, its exact size does not matter.

### Check yourself

What is the first block size for five distinct items?

<details class="answer">
<summary>Count the suffix</summary>

`4! = 24`. When the first item is fixed, the four others can be arranged in 24 ways, and these form one block.

</details>

What is rank zero of any sorted distinct list?

<details class="answer">
<summary>Every quotient</summary>

Every digit is zero. The result is the increasing arrangement.

</details>

Which first value does rank 17 select for n=4?

<details class="answer">
<summary>Divide by six</summary>

`17 / 3! = 2`, so the item with index 2 is taken, the 3. The new rank is the rest, 5.

</details>

Why does the last digit have to be zero?

<details class="answer">
<summary>One remaining choice</summary>

There is only one value. The valid remaining rank is zero.

</details>

What is the maximum valid rank for n=6?

<details class="answer">
<summary>Subtract one</summary>

6! is 720, so the maximum zero-based rank is 719.

</details>

Can we use equal-size blocks for A,A,B?

<details class="answer">
<summary>Count the actual suffixes</summary>

No. Beginning with A leaves A,B and two strings. Beginning with B leaves A,A and one string.

</details>

### Change one thing

Change rank 13 to rank 14 in the four-item example. The first choice remains 3, but the residual rank becomes two. The next quotient is one, so choose 2. The remaining suffix at rank zero is 1,4. The answer is 3,2,1,4.

### Digits with different bases

The factorial system is one case of a more general idea. In a **mixed-radix** number each digit has its own base. You use one every day: 100,000 seconds are 1 day, 3 hours, 46 minutes and 40 seconds. The bases are 60, 60 and 24, from right to left.

Suppose an object is built from independent choices with `b₁, b₂, …, bₘ` options. Then it has a rank from 0 to `b₁·b₂·…·bₘ − 1`:

- **Rank from choices:** start with 0. For each choice from left to right, multiply by its base and add the digit.
- **Choices from rank:** from right to left, the digit is `rank mod b`, and then divide by `b`.

That turns a loop nest of unknown depth into one loop over ranks. It also packs a small DP state such as "0 to 4 cups, 0 to 2 plates, 0 to 6 spoons" into one array index below `5 · 3 · 7 = 105`. The factorial system uses the bases `n, n − 1, …, 1`.

### Variants and extensions

For arrangements with forbidden neighbours or required prefixes, count only the valid continuations behind a choice. The count may come from dynamic programming or a combinatorial formula. The unranking loop remains the same. Its correctness depends on accurate counts and a deterministic ordering of choices.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: CMB-03/01.trace.md}}

### Quick recap

A lexicographic rank identifies one block at each position. Divide by the factorial block size, select the indicated unused value, and carry the remainder forward. Preserve the zero-based convention and the numeric range.
