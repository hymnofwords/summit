---
id: CMB-01.05
title: Counting one thing by counting another
level: L3
hard: false
prereqs: [CMB-01.03]
cues: ["count something easier with the same number", "one-to-one correspondence", "number of subsets is 2^n", "ways to write n as an ordered sum", "sum over all subarrays", "contribution of each element", "count in two ways", "sum of degrees", "handshake lemma", "how many times is each element counted"]
---
> [!story] Counting sheep by their legs
> A shepherd who wants to count sheep in a dark barn can count legs and divide by 4. A theatre manager counts the tickets sold instead of the people in the seats. Neither counts the thing itself. Each counts something **else** that matches it exactly, or matches it a known number of times.
>
> Two tricks of this kind do much of the hard work in counting. The first: if the things you want are hard to count, find easier things that pair up with them one to one, and count those. The second: if a total is hard to add up one way, add it up the other way round. In programming, the second trick turns "add up the totals of all n(n + 1)/2 stretches of an array", which takes O(n²) time, into one pass over the array.

### The picture: coat-check tickets and a mark sheet

> [!picture] A cloakroom, and a teacher's mark sheet
> **The cloakroom.** At a theatre, every coat gets a numbered ticket, and every ticket belongs to one coat. To know how many coats hang in the cloakroom, the attendant counts the tickets handed out. This works only because the pairing is perfect: no coat has two tickets, no two coats share a ticket, and no ticket is without a coat.
>
> **The mark sheet.** A teacher has a sheet with one row per student and one column per question. There is a tick wherever a student answered a question correctly. The total number of ticks can be found in two ways: add up each student's score (the row totals), or add up how many students got each question right (the column totals). The two totals must be equal, because they count the same ticks.
>
> | In the picture | In counting |
> |---|---|
> | Coats | The things you want to count (set A) |
> | Tickets | Things that are easier to count (set B) |
> | One ticket per coat, one coat per ticket | A bijection between A and B: then the two sets have the same size |
> | The ticks on the mark sheet | Pairs (row, column) that belong together |
> | Adding up row totals | Counting the pairs row by row |
> | Adding up column totals | Counting the same pairs column by column |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

**Bijection.** A bijection is a perfect pairing between two sets: every element of A has exactly one partner in B, and every element of B has exactly one partner in A. If you find one, the sets have the same size, and you may count whichever is easier.

**Double counting.** If you count the same collection of things in two different ways, the two answers are equal. Often one way is easy to compute, and the other is the sum you were asked for.

### A tiny example by hand

**Subsets and bit strings.** How many subsets does {a, b, c} have? Give each subset a "ticket": a string of three bits, where the first bit says whether a is in, the second whether b is in, the third whether c is in. The program listed all of them:

{{trace: CMB-01/count-subsets.trace.md}}

Every subset has one bit string, and every bit string describes one subset. Bit strings of length 3 are easy to count by the product rule: 2 · 2 · 2 = 8. So there are 8 subsets, and an n-element set has 2^n subsets.

**A mark sheet.** The 10 stretches (blocks of consecutive positions) of an array of length 4, against the positions each one covers:

{{trace: CMB-01/count-sheet.trace.md}}

![A grid of the ten intervals of a four-element array, with column counts 4, 6, 6, 4, giving 20 marks.](img/contribution-matrix.svg)

Counted by rows, the 20 marks are the lengths of the stretches. Counted by columns, position i is covered by (i + 1)(n − i) stretches. Both ways give 20.

### The precise version

**The bijection rule.** If there is a bijection f: A → B, then |A| = |B|. A function f is a bijection if it is
- **one-to-one** (injective): different elements of A go to different elements of B, and
- **onto** (surjective): every element of B is the image of some element of A.

To show that f is a bijection, the easiest way is often to give the **reverse rule**: a function g: B → A with g(f(a)) = a and f(g(b)) = b. Decoding a ticket must always give back the coat.

**Three bijections to know.**
- **Subsets ↔ bit strings.** Subsets of an n-set match bit strings of length n. Both have 2^n elements. Subsets of size k match strings with k ones: C(n, k).
- **Compositions ↔ cuts.** For n ≥ 1, a composition of n is a way to write n as an ordered sum of positive whole numbers: 4 = 1 + 3 and 4 = 3 + 1 are different. Write n as a row of n dots. There are n − 1 gaps between neighbouring dots, and a composition is the same as a choice of which gaps to cut. So there are 2^(n−1) compositions, and C(n − 1, k − 1) of them have exactly k parts. For n = 0, the empty sum is the unique composition and has zero parts.

{{trace: CMB-01/count-compositions.trace.md}}

- **Grid paths ↔ words.** Shortest paths from (0, 0) to (a, b), stepping right or up, match words of a letters R and b letters U, so there are C(a + b, a) of them.

{{trace: CMB-01/count-paths.trace.md}}

**Double counting.** Let S be a set of pairs (x, y), with x from a set X and y from a set Y. Then

$$\sum_{x \in X} (\text{number of pairs in } S \text{ with first part } x) = |S| = \sum_{y \in Y} (\text{number of pairs in } S \text{ with second part } y).$$

**The handshake rule.** At a party, the **degree** of a person is the number of hands they shook. The sum of all degrees is twice the number of handshakes, because every handshake has two hands. So the number of people with an odd degree is always even.

{{trace: CMB-01/count-handshakes.trace.md}}

> [!booknote] Where the books use these tricks
> Lehman, Leighton and Meyer start their counting chapter with the bijection rule, and use it to turn selections of doughnuts into bit strings [[book:MCS:663|(p. 655 printed)]]. Zeitz calls the same idea "encoding": you count a set of choices by writing each choice as a word in a code that is easier to count [[book:ZTZ:213|(p. 197 printed)]], [[book:ZTZ:214|(p. 198 printed)]]. Laaksonen counts compositions of n with exactly the "cuts between dots" picture [[book:CPH:217|(p. 207 printed)]]. Engel uses the same table idea to reconcile two families of interval sums [[book:ENG:99|(p. 85 printed)]], [[book:ENG:100|(p. 86 printed)]]. Try the original shorter example below before reading the argument.

### Why it works

**The bijection rule.** Pair every element a of A with f(a). Because f is one-to-one, no element of B is used twice, and because f is onto, every element of B is used. So the pairs use up both sets completely, and they have the same number of elements.

**Double counting.** Sort the pairs of S into piles by their first part. Every pair is in exactly one pile, so the pile sizes add up to |S|. The same is true for piles sorted by the second part. Both sums equal |S|, so they are equal to each other.

**Check on a small example.** In the handshake trace, the 7 handshakes give degrees 3, 3, 3, 2, 3, 0, and 3 + 3 + 3 + 2 + 3 + 0 = 14 = 2 · 7. Four people have an odd degree, an even number.

**A proof by a table: conflicting window sums.** Imagine a sequence in which every three consecutive entries add to a negative number and every five consecutive entries add to a positive number. How long can it be?

Suppose it has seven entries, a₁ to a₇. Write a table with five rows and three columns. Entry (i, j) is a_(i+j−1). Row i then contains a_i through a_(i+2), while column j contains a_j through a_(j+4).
- Each row is negative by the three-entry rule, so adding all five row totals gives a negative number.
- Each column is positive by the five-entry rule, so adding all three column totals gives a positive number.

Both sums count the exact same table cells, which is impossible. A sequence of seven or more entries cannot work. Six entries can work: −3, 5, −3, −3, 5, −3. Its four three-entry sums are all −1, and its two five-entry sums are both 1. A small independent calculation verified these values. The maximum length is six.

The method generalises: if every length-u window has negative sum and every length-v window has positive sum, a v-by-u table of shifted windows proves that length u + v − 1 is impossible. Showing that the bound can be attained is a separate task.

### What it costs

A bijection or a double count is a proof, not an algorithm, so its cost is in what it lets you skip. "Add up all stretch totals" done directly costs O(n²) even with a running sum: there are n(n + 1)/2 stretches, about 2 · 10^10 for n = 2 · 10^5. Counted by columns instead, it is one multiplication per position: O(n).

When you search for a bijection, test it on small cases with a program before you trust it. List both sets for n up to 5 or 6 and compare the counts. A wrong bijection usually fails already at n = 2 or 3.

### Example problem E1: Sum of all stretch totals

> **Problem.** You are given n numbers a[0], …, a[n − 1]. A stretch is a block a[l..r] of consecutive numbers, with 0 ≤ l ≤ r < n. There are n(n + 1)/2 stretches. Print the sum of the totals of all stretches, modulo 10^9 + 7, as a number from 0 to 10^9 + 6.
>
> Limits: 1 ≤ n ≤ 2 · 10^5, |a[i]| ≤ 10^9.

**Plan.** Use the mark sheet: one row per stretch, one column per position, a mark where the stretch covers the position.
1. The answer is the sum, over all rows, of the numbers marked in that row.
2. Count by columns instead. Column i contributes a[i] once for each stretch that covers position i.
3. A stretch covers i when l ≤ i ≤ r. There are i + 1 choices for l (0 to i) and n − i choices for r (i to n − 1), so (i + 1)(n − i) stretches.
4. Answer: the sum over i of a[i] · (i + 1) · (n − i), modulo 10^9 + 7.

**Small check by hand.** For a = [1, 2, 3, 4], the sheet above gives column counts 4, 6, 6, 4, so the answer is 1 · 4 + 2 · 6 + 3 · 6 + 4 · 4 = 50. The program prints 50.

{{code: CMB-01/contrib.teach.cpp region=contribution}}

**Does it fit?** (i + 1)(n − i) is at most about 10^10. Multiplied by a[i] up to 10^9 it would be 10^19, more than a `long long` holds. So both factors are reduced modulo p first, and every product of two remainders stays below 10^18. Negative a[i] are turned into remainders from 0 to p − 1 with the "+ MOD" fix of [[CMB-01.04]].

**Contest version.**

{{code: CMB-01/contrib.contest.cpp region=snippet}}

The code was checked against a program that adds up every stretch with a running sum in 128-bit integers, on 1,000 random arrays of up to 300 numbers (small values, large values, and only ±10^9), and on 7 hand-made inputs, including a single negative number and 2000 copies of 10^9.

### Where the picture breaks

- **Some tickets have no coat.** A function that is one-to-one but not onto only shows |A| ≤ |B|. Counting tickets printed instead of tickets handed out gives too many.
- **Some coats share a ticket.** A map that is onto but not one-to-one only shows |A| ≥ |B|. If every ticket serves exactly k coats, that is the division rule of [[CMB-01.02]], not a bijection.
- **The mark sheet needs a full description of the marks.** Double counting works only if you can say exactly which (row, column) pairs are marked. In E1 that was "l ≤ i ≤ r". With a fuzzy rule, the two counts can quietly count different things.
- **Ordered and unordered.** A ticket for "a, then b" and a ticket for "b, then a" are two tickets, but the subset {a, b} is one coat. Writing a subset as a list of its elements is not a bijection unless the list is in a fixed order, such as sorted.

### Mistakes and misconceptions

> [!watch] Forgetting that a handshake has two ends
> The sum of degrees counts every handshake twice. Smallest breaking case: 2 people, 1 handshake: the degree sum is 2, not 1. Divide by 2.

> [!watch] Encoding a set as a list in any order
> Writing the subset {a, b} as "ab" or "ba" gives two codes for one subset, so counting codes counts it twice. Smallest breaking case: subsets of size 2 of {a, b}: the lists "ab" and "ba" are 2, but there is 1 subset. Use a fixed order or bit strings.

> [!watch] Off by one in "how many stretches cover i"
> With positions from 0, the count is (i + 1)(n − i). Writing i · (n − i) gives 0 for i = 0. Smallest breaking case: n = 1, a = [5]: the answer is 5, but i · (n − i) = 0 gives 0. Check the count on the sheet for n = 4: 4, 6, 6, 4.

> [!watch] Counting the stretches that start at i instead of those that cover i
> Only n − i stretches start at i, but (i + 1)(n − i) contain it. Smallest breaking case: a = [0, 1]: the stretch totals are 0, 1 and 1, so the answer is 2. Counting stretches that start at position 1 gives 1 · 1 = 1.

> [!watch] Multiplying before reducing
> The number of covering stretches can be about 10^10, and a[i] up to 10^9. The program computed one such product for n = 2 · 10^5, i = 10^5 and a[i] = 10^9:
>
> {{trace: CMB-01/count-overflow.trace.md}}
>
> The unreduced product went past 64 bits and gave a wrong remainder. Reduce both factors modulo p first.

> [!watch] Negative numbers and `%`
> For a = [−7], the true answer is −7, which is 10^9 modulo 10^9 + 7 (the program prints 1000000000). Taking `a[i] % MOD` alone leaves −7, and the sum can come out negative. Use `(a[i] % MOD + MOD) % MOD`.

> [!watch] Checking a bijection in only one direction
> A rule that gives every object a code is not yet a bijection. Every code must also come from exactly one object. The cut picture for compositions assumes that every part is at least 1. Smallest breaking case: if parts may be 0, then 2 + 0, 0 + 2 and 2 + 0 + 0 are new compositions of 2 with no cut pattern at all, and there is no end to them. Before you trust a code, decode it: does every code give back exactly one object?

### Check yourself

**1. Predict the output.**
How many subsets does a 10-element set have? How many of them are not empty?

<details class="answer">
<summary>Answer</summary>

2^10 = 1024 bit strings, so 1024 subsets. Only one of them, 0000000000, is empty, so 1023 are not.

</details>

**2. Predict the output.**
How many ways are there to write 5 as an ordered sum of positive whole numbers? How many with exactly 3 parts?

<details class="answer">
<summary>Answer</summary>

5 dots have 4 gaps, so 2^4 = 16 compositions. Exactly 3 parts means exactly 2 cuts among the 4 gaps: C(4, 2) = 6. They are 1+1+3, 1+3+1, 3+1+1, 1+2+2, 2+1+2, 2+2+1.

</details>

**3. True or false, with a reason.**
At any party, the number of people who shook an odd number of hands is even.

<details class="answer">
<summary>Answer</summary>

True. The sum of all degrees is twice the number of handshakes, so it is even. The people with an even degree add an even amount, so the odd degrees must also add up to an even amount, which needs an even number of them. In the handshake trace, there are 4 such people.

</details>

**4. Find the bug.**
```text
for (long long i = 0; i < n; i++)
    ans = (ans + a[i] * i * (n - i)) % MOD;
```

<details class="answer">
<summary>Answer</summary>

Three bugs. The count should be (i + 1)(n − i), so a[0] is never counted. The product a[i] · i · (n − i) can reach about 10^19 and overflow. And a negative a[i] makes `ans` negative. Use the teaching code above.

</details>

**5. What changes if …**
… every a[i] is 1?

<details class="answer">
<summary>Answer</summary>

Then the answer is the number of marks on the sheet, which is the sum of all stretch lengths: 20 for n = 4. There is a neat bijection for it: a stretch [l..r] with a marked position i matches the 3 different numbers l < i + 1 < r + 2 chosen from 0, 1, …, n + 1. So the sum is C(n + 2, 3), and C(6, 3) = 20 for n = 4.

</details>

**6. Explain to a friend.**
Why does the window-sum proof need a table of shifted entries?

<details class="answer">
<summary>Answer</summary>

The table specifies which sums are included and proves that they weight the entries equally. For exactly seven entries all five length-three windows and all three length-five windows correspond to the rows and columns. Both totals count each table cell once, although some sequence entries occur in several cells. This gives the contradiction. For a longer sequence you can apply the argument to its first seven entries.

</details>

### Variants and next steps

- **Doughnuts and bit strings.** Choosing k items from n kinds with repeats matches strings of dots and bars: stars and bars, CMB-02.
- **The contribution technique.** "Sum over all subsets / stretches / pairs" becomes "sum over elements of value times number of times counted". It is the main tool for expected values with linearity of expectation (PRB-02), and for sums over pairs (each pair counted from both ends).
- **Catalan numbers.** Bracket sequences, mountain paths and binary trees are all in bijection with each other; finding the count once counts all of them (CMB-02).
- **Proving identities.** Counting one set in two ways is the standard way to prove the identities of [[CMB-01.06]].
- **Pigeonhole.** A one-to-one map from A to B shows |A| ≤ |B|. Turned around, if |A| > |B| no map can be one-to-one: [[CMB-01.07]].
