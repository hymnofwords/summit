---
id: ALG-03.10
title: "Products that are squares: numbers as rows of parities"
level: L7
hard: false
prereqs: [ALG-03.03, NT-02.07]
cues: ["product is a perfect square", "number of subsets with a square product", "values up to 70", "values up to 5000", "at most one large prime factor", "squarefree part"]
---

> [!story] The tile factory
> A factory has a list of numbers. A customer wants to choose some of them so that their product is a perfect square, because then the tiles can be laid as one big square. In how many ways can that be done?
>
> With 5,000 numbers there are `2^5000` choices. The products have thousands of digits. But whether a number is a square does not depend on its size. It depends only on whether every prime appears **an even number of times**.

### The picture

> [!picture] Light switches for primes
> On the wall there is one switch per prime. Multiplying by a number presses the switches of its primes, once per factor. A product is a square exactly when all lamps are off at the end.
>
> | On the wall | In the program |
> |---|---|
> | the switch of the prime `p` | one bit of the row |
> | a number, for example 12 = 2·2·3 | the row in which only the bit for 3 is set |
> | multiplying two numbers | XOR of their rows |
> | all lamps off | the row 0, a square |

![6, 10 and 15 as rows of parities: together they cancel](img/squares.svg)

### The idea in plain words

Write each number as a row of bits: 1 if the prime appears an odd number of times, 0 if even. Then "multiply" becomes "XOR", and "square" becomes "zero". The question "how many choices give a square?" turns into "how many choices of rows XOR to 0?", and that is a solved problem: with `n` rows of rank `r` there are `2^(n - r)` choices, including the empty one ([[ALG-03.03]]).

What makes contest versions interesting is the number of primes. For values up to 70 there are 19 primes, and a row fits into an `int`. For values up to 5,000 there are 669 primes. Then one more observation saves the day.

### A tiny example by hand

The numbers 6, 10 and 15.

| number | 2 | 3 | 5 |
|:---:|:---:|:---:|:---:|
| 6 | 1 | 1 | 0 |
| 10 | 1 | 0 | 1 |
| 15 | 0 | 1 | 1 |

The XOR of the first two rows is the third. So the rank is 2, and there are `2^(3-2) = 2` choices: the empty one, and all three. Indeed `6 · 10 · 15 = 900 = 30²` ✓.

> [!pause] What does a 4 in the list change?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Its row is 0. The rank stays the same, but `n` grows by one. So the number of choices doubles: 4 can be added to every choice or left out.
>
> </details>

### One large prime per number

Let the values be at most 5,000. The smallest prime above 70 is 71, and `71 · 71 = 5041` is already too large. So **a number up to 5,000 contains at most one prime above 70.**

That splits the primes into two kinds:

- 19 **small** primes, 2 to 67. They fit into the bits of an `int`.
- **Large** primes. At most one per number.

Now do the elimination in a clever order. For each large prime, keep the first number that contains it as the "owner". When another number with the same large prime arrives, XOR it with the owner. The large prime cancels, and what remains is a row of small primes. That goes into the ordinary basis with 19 places.

Each owner raises the rank by 1, since nobody else can represent its large prime. So the total rank is "number of owners plus size of the small basis".

{{code: ALG-03/squares.main.cpp region=squares}}

### Why it works

**The translation.** The exponent of a prime in a product is the sum of the exponents in the factors. For the parity only the sum modulo 2 matters, which is XOR. A number is a square exactly when all exponents are even.

**The rank.** Think of the full rows, with all 669 primes. Gaussian elimination may choose its pivots in any order ([[ALG-03.01]]). We choose the large primes first. The owner is the pivot row of its large prime. All other rows with this prime are reduced by it and lose the entry. After that no row other than the owners contains a large prime. The rest is an elimination in 19 columns.

**In one breath.** Every row has at most one entry in the wide part, so one pivot per large prime removes the wide part completely.

### What it costs

Each number costs one factorisation over 19 primes and at most 19 XOR steps. So the total is about `40 n`. A general elimination with 669 columns and bitsets would also work for `n = 5000`, but it costs about `n · 669 · 11` word operations and more code.

### Example problem E1: count the squares

> **Problem.** Given `n ≤ 5000` numbers up to 5,000, print the number of non-empty choices of positions whose product is a square, modulo `10^9 + 7`.
>
> Example: `142 71 2 8` gives 3.

**By hand.** `142 = 2 · 71`, so the large prime is 71 and the small part is 2. 142 becomes the owner. `71` has the same large prime; its row XOR the owner's row gives `{2}`. This goes into the basis. `2` gives `{2}`, which reduces to 0. `8 = 2·2·2` gives `{2}` as well, which reduces to 0. So the rank is 2, `n = 4`, and there are `2^2 - 1 = 3` choices: `{2, 8}`, `{142, 71, 2}` and `{142, 71, 8}` ✓.

For the first one: `2 · 8 = 16`. For the second one: `142 · 71 · 2 = 142²` ✓.

> [!pause] Why does the answer not depend on which number becomes the owner?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The rank of a set of rows is a property of the set, not of the order of elimination. A different owner changes the reduced rows but not how many of them are independent.
>
> </details>

### What else the rows can do

**A single square.** "Find a non-empty choice with a square product." If there are more numbers than primes, one exists, because the rank is at most the number of primes. To print it, carry a second mask with each row that records which original numbers it contains ([[ALG-06.02]] does this with bitsets).

**Not a square but `k`.** "How many choices have a product that is `k` times a square?" Test whether the row of `k` can be represented. If yes, there are `2^(n - r)` choices, otherwise none.

**Ranges.** "Can a square be formed from positions `l` to `r`?" Use the basis with the newest owners from [[ALG-03.02]]. For values up to 70 it needs 19 places per position.

**Cubes.** For the exponents modulo 3 the rows are not bits but digits 0, 1, 2. Then use elimination modulo 3 ([[ALG-06.01]]). The number of choices, where each number may be used at most once, is no longer a simple power, because a coefficient of 2 is not allowed. That one needs a DP over the small primes.

**Pairs.** "How many pairs have a square product?" No linear algebra is needed. Divide out all square factors. Two numbers form a square product exactly when what remains is equal ([[NT-02.07]]). Count equal values.

### The same split in a DP

The idea "small primes in a mask, one large prime per number" is useful far beyond squares.

> **Problem: two dinners.** There are dishes with the numbers 2 to `n`, `n ≤ 500`. Two people each choose a set of dishes. The sets may be empty. No number of one may share a prime factor with a number of the other. How many pairs of sets are there?

A direct DP would remember for each prime who uses it. Up to 500 there are 95 primes. But the primes from 23 on are large in the same sense: `23 · 23 = 529 > 500`. So each number has at most one of them, and only 8 primes are small: 2 to 19.

**Plan.** Sort the dishes by their large prime. The state is a pair of masks, "small primes used by person 1" and "used by person 2". Inside a group with the same large prime, only **one** of the two people may eat. So copy the table at the start of a group, let only person 1 eat in the first copy, only person 2 in the second, and combine at the end: `one + two - both`. The subtraction is needed since "nobody eats from this group" is contained in both copies.

{{code: ALG-03/squares.main.cpp region=dinner}}

For `n = 4` the result is 21. Let us check: the dishes are 2, 3 and 4. 2 and 4 share a prime and must not be split. For `{2, 4}` there are 3 choices for person 1 alone, 3 for person 2 alone, 1 for nobody, together 7. For `{3}` there are 3. `7 · 3 = 21` ✓.

### A third example: values up to 30

"Choose a subset in which all products of two elements are free of squares" or "count subsets whose product has no square factor" often comes with values up to 30. There are only 10 primes, so a mask with 1,024 states is enough, and there is no large part. Count how often each value appears, drop values such as 4 or 12 with a square factor, and run a knapsack over masks. The value 1 is special: it has no primes, so each 1 doubles the result.

So the limit on the **values**, not on `n`, tells you the method:

| Values up to | Small primes | Method |
|---:|---:|---|
| 30 | 10 | DP over masks |
| 70 | 19 | mask DP with few values, or basis |
| 500 | 8 up to 19 | mask plus one large prime |
| 5,000 | 19 up to 67 | basis plus one large prime |
| `10^6` | 168 up to 997 | bitset elimination, or graph with one or two primes |

### Where the picture breaks

> [!picture] Where the switches mislead
>
> | The picture suggests | What is true |
> |---|---|
> | the rows tell you the numbers | 2 and 8 and 18 have the same row; the size is lost |
> | one large prime per number holds for any border | only if the border is above the square root of the largest value |
> | every counting question is a rank question | conditions such as "pairwise coprime" need masks and a DP |

### Mistakes and misconceptions

> [!watch] The wrong border
> With small primes up to 61 only, `67 · 67 = 4489` slips through as a number with two large factors. The border must be above `√5000 ≈ 70.7`.

> [!watch] Counting the empty choice
> For 6, 10, 15 the formula gives 2: all three, and the choice of nothing. The empty product is 1, a square. If the task asks for non-empty choices, subtract 1.

> [!watch] Counting different values instead of places
> The list `2 2` has the subsets {first, second} with the product 4, a square. If you remove repeats first, only one 2 is left, and the answer is 0. Equal numbers at different places are different elements.

> [!watch] Putting the owner into the small basis too
> The number `2 · 53` stands for the large prime 53. It has used up its freedom there. If its small part 2 is inserted into the common basis as well, the rank becomes one too large, and the number of squares is halved. Insert only the **others** of the group, mixed with the owner.

> [!watch] Storing exponents instead of parities
> `8 = 2³` has the exponent 3, but for squares only "odd" matters. With `+=` the entry becomes 3, and XOR of 3 and 1 is 2 instead of 0, so `8 · 2 = 16` is not recognised as a square. Flip the bit for each prime factor: `^= 1`.

> [!watch] Forgetting the subtraction in the two dinners
> Each count contains the case "nobody is invited". If you add both, this case is there twice. The same goes for guests who belong to both groups. Subtract what both counts have in common.

> [!watch] A knapsack loop in the wrong direction
> In the dinner table each dish is used at most once, so the masks run downwards. Since `x | mask` can be equal to `x`, the value is doubled in place, and that is right.

### Check yourself

**1. Compute by hand.** The rows of 12, 18 and 50 with the primes 2, 3 and 5.

<details class="answer">
<summary>Answer</summary>

`12 = 2²·3`: only 3. `18 = 2·3²`: only 2. `50 = 2·5²`: only 2. So 18 and 50 have the same row, and `18 · 50 = 900` is a square.

</details>

**2. Predict.** 20 numbers, all at most 70. Is there always a choice with a square product?

<details class="answer">
<summary>Answer</summary>

Yes. There are 19 primes up to 70, so the rank is at most 19, and 20 rows are dependent.

</details>

**3. True or false.** If all numbers are different primes, there is no non-empty choice.

<details class="answer">
<summary>Answer</summary>

True. The rank equals `n`, so only the empty choice remains.

</details>

**4. Find the bug.** For `71 142` a program prints 1.

<details class="answer">
<summary>Answer</summary>

The rows are {71} and {2, 71}. They are independent, so the answer is 0. The program probably ignored the small part after the large primes cancelled.

</details>

**5. Explain it back.** Why does each large prime cost only one rank?

<details class="answer">
<summary>Answer</summary>

After the owner has been subtracted from the others, no other row contains the prime. So the owner is the only pivot for this column.

</details>

**6. What changes if.** the values go up to `10^6`?

<details class="answer">
<summary>Answer</summary>

There are 168 primes below 1,000, and again at most one larger one per number. The rows become bitsets of 168 bits, and owners are stored in a map or array.

</details>

**7. Estimate.** The two dinners for `n = 500`: how many steps?

<details class="answer">
<summary>Answer</summary>

499 dishes times 65,536 pairs of masks is 33 million, and only pairs without a common bit do real work: `3^8 = 6,561` of them.

</details>

### Change one thing

The product must be **twice** a square. Predict the change for the list `142 71 2 8`.

Now the row {2} must be represented. It can: 2 itself is in the list. So there are `2^(4-2) = 4` choices: `{2}`, `{8}`, `{142, 71}` and `{142, 71, 2, 8}`. The empty choice does not count here, since its product is 1.

### Quick recap

- A number becomes a row of parities, one bit per prime. Product is XOR, square is 0.
- Number of choices with a square product: `2^(n - rank)`, with the empty one.
- Above the square root of the largest value, each number has at most one prime. Give each such prime an owner.
- The same split, small primes in a mask and one large prime as a group, also drives counting DPs.
- Read the limit on the values first. It chooses the method.
