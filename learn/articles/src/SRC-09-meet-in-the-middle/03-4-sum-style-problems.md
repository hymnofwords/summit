---
id: SRC-09.03
title: "4-sum style problems"
level: L5
hard: false
prereqs: [SRC-09.02]
cues: ["4-sum style problems"]
---

> [!story]
> Four departments supply lists of possible project costs. A project must choose exactly one offer from each department, and the total must equal a fixed budget. Each list has one thousand entries. Trying all four choices directly creates a trillion candidate tuples. The choices are independent between departments. Combine the first two offers into a subtotal, combine the last two into another subtotal, and match complementary values.

### The picture

> [!picture] Two receipts for one bill
> The first cashier combines two department purchases and prints a subtotal. A second cashier does the same with the other departments. The two receipts can be added to make the complete bill. Keep a searchable collection of possible second receipts; for each first receipt, look for the amount that completes the budget.
>
> | In the situation | In the method |
> |---|---|
> | department offer | choice from a list |
> | first receipt | sum of an A and B entry |
> | second receipt | sum of C and D entries |
> | budget match | complementary pair sums |

![Four independent lists combine into two pair-sum lists which are searched for complementary totals.](img/03.svg)

### The idea in plain words

A four-choice problem has four separate parameters. Fix half of them by constructing pair sums. This reduces the remaining compatibility question to a two-sum style lookup. Store a sorted list of sums from C and D, then iterate through A and B choices and look for target-a-b. If counting, use the full equal-value run in the right list.

The same broad idea can solve certain problems with four distinct positions in one array, but distinctness must be enforced. The four-list version has disjoint groups by construction. A single-array version can accidentally reuse an index when pair sums are matched without extra information.

### A tiny example by hand

Let A=[1,3], B=[2,4], C=[-1,2], D=[0,1]. Target is six.

| A choice | B choice | Sum |
|---:|---:|---:|
| 1 | 2 | 3 |
| 1 | 4 | 5 |
| 3 | 2 | 5 |
| 3 | 4 | 7 |

The right list consists of C+D sums -1,0,2,3, already sorted.

| Left sum | Target complement | Count |
|---:|---:|---:|
| 3 | 3 | 1 |
| 5 | 1 | 0 |
| 5 | 1 | 0 |
| 7 | -1 | 1 |

> [!pause] Recover the two compatible tuples
> Match the actual choices giving the first and final left sums.

For left sum three, select A=1, B=2, C=2, D=1. For left sum seven, select A=3, B=4, C=-1, D=0. They both total six. The equal left sums of five are different choices, but neither has a compatible partner at this target.

### The precise version

Generate every c+d into a vector. Sort that vector. For each a and b from the first two lists, compute target-a-b. Use equal_range to find its occurrences in the stored pair sums. Add their count. If the task asks only whether a tuple exists, use binary_search and stop when a match is found.

{{code: SRC-09/meet.hpp region=four}}

The function assumes that every pair sum and complement fits signed 64-bit arithmetic, and that multiplying list sizes to reserve storage is safe. Check the product of lengths before allocating. If input arrays contain values up to absolute 10^9 and the target is also within 10^9, signed 64-bit addition and subtraction suffice.

For returning one witness, store the pair indices alongside the right sum. Sort by sum, then find a matching pair. Together with left indices this determines a complete tuple. For counting, storing only sums reduces memory because individual identities need not be printed. Their multiplicities still matter.

{{code: SRC-09/meet.hpp region=count}}

The exact-subset-count method is structurally similar: every left choice queries the frequency of a complementary right choice. The enumeration differs because the four-list problem chooses one item per department, while the subset problem allows each item to be chosen or excluded.

### Why it works

Every legal tuple has exactly one choice from A,B,C,D. Its left subtotal a+b and right subtotal c+d satisfy (a+b)+(c+d)=target exactly when the tuple reaches the budget. Therefore finding complementary pair sums is necessary for every valid tuple.

It is also sufficient. Each stored left sum came from a real pair of entries from A and B. Each right sum came from real entries of C and D. Their choices are independent and from different lists. Combining the pairs produces a legal tuple. If their sums are complementary, their total equals the target.

To count, note that every tuple determines a unique pair of choices on each side. A matching right list entry corresponds to exactly one choice of its two indices. When processing one particular left pair, the algorithm counts all compatible right pair entries, including equal sums. Summing over all left pairs counts every full tuple once. Sorting retains every entry and changes only order, so the multiplicities are unchanged.

Now consider a single array and four distinct selected indices. Suppose we precompute all unordered index pairs and look for sums s and target-s. Two matching pairs might overlap. For array [1,2,8,20] and target six, the pair of indices for values 1 and 2 has sum three. Matching it with itself would give total six by using each index twice. No legal selection of four distinct indices sums to six. Therefore equality of pair totals alone does not establish a valid answer.

A robust single-array method for four-sum existence is to enforce sorted index order i < j < k < l. Sweep the third index k from left to right. Before considering that k, insert into a map all pairs (i,j) with j is less than k that have become newly eligible. Then for each l is greater than k, query target-a[k]-a[l]. Any stored pair is disjoint and strictly earlier than k, so a returned witness is legal.

The invariant is that the map contains exactly all pairs whose larger index is less than the current k. Before advancing k, insert all pairs whose second index equals k-1. This adds every newly permitted pair exactly once. When a valid four-index selection exists, it has a unique ordered split into the first two and last two indices. At its third index, its first pair is present and its final index is among the queries. This establishes completeness.

For counting distinct quadruples ordered by increasing index, store a frequency per pair sum rather than a single pair witness. Every quadruple then has exactly one third index and one first-pair entry. There is no factor of three for alternative pairings, because the index order fixes the split.

### What it costs

If all four independent lists have length n, the right list contains n^2 sums. Sorting costs O(n^2 log n) comparisons and O(n^2) storage for values. The left enumeration also has n^2 pairs and each performs an O(log n) lookup. Total work is O(n^2 log n), a large improvement over O(n^4) direct enumeration.

For n=1000 the right pair list contains one million 64-bit integers, occupying roughly eight million bytes. A full array of all four choices would involve a trillion tuples. If list sizes differ, choose the pairing and stored side with care. Keeping the smaller pair product reduces memory while the other pair product determines the number of lookup queries.

The maximum count for independent lists is the product of their lengths. With four lists of one thousand entries, the maximum is 10^12. It fits signed 64-bit but exceeds 32-bit. For single-array quadruples, the maximum count of distinct increasing-index tuples is C(n,4). Use a type large enough for the maximum stated n. Even if each individual pair frequency fits an integer, the total count may not.

For the single-array sweep, each pair is inserted at most once, and each final pair (k,l) is queried once. An ordered map costs O(log(n^2)) per operation, giving O(n^2 log n) worst-case time and O(n^2) possible distinct-sum storage. A hash table gives expected O(n^2) time under its hashing assumptions. For a witness only, you can keep one qualifying earlier pair per sum.

### Example problem E1: Mixed manufacturing offers

Four departments offer quantities A=[5,8], B=[2,7], C=[-3,4], D=[1,6]. The target is ten.
Left sums are 7,12,10,15.
Right sums are -2,3,5,10.

For left sum seven, need three, which corresponds to -3+6. For twelve, need -2, which corresponds to -3+1. For ten, need zero, absent. For fifteen, need -5, absent. There are two actual tuples. They are (5,2,-3,6) and (5,7,-3,1). Notice that the negative offer is handled without changing the algorithm.

If all four lists contained n copies of zero and the target were zero, every tuple would be valid. The sorted right list would contain n^2 zero sums. Each left pair would match all n^2 entries. The result would be n^4. This is a strong test for duplicate handling and count arithmetic.

### Example problem E2: Four distinct inspection days

Suppose one array has values 4,1,8,2,6 and the target is 21. We seek four different indices. The legal selection 4+1+8+x requires eight, but there is no second eight among the remaining values. Instead 4+x+8+y may be checked by the sweep. Let's trace increasing indices.

Use zero-based indices. At k=2, the stored earlier pair is (0,1), sum five. For l=3, need 21-8-2=11, absent. For l=4, need 21-8-6=7, absent. At k=3, insert pairs with second index two: sums 4+8=12 and 1+8=9. For l=4, need 21-2-6=13, absent. Thus there is no solution for target 21.

Change target to twenty. At k=2, l=4 needs 20-8-6=6, absent. At k=3, l=4 needs 20-2-6=12, which is stored via indices (0,2). The selected indices are (0,2,3,4), values 4,8,2,6, summing to twenty. They are all distinct because the earlier pair was inserted before the current third index.

This trace highlights a correct technique for enforcing an ordering constraint at the join. The pair-sum equation itself does not encode distinctness. The sweep provides precisely the missing information.

### Example problem E3: Best pairs under a limit

If four independent lists ask for the largest total not exceeding target, sort right pair sums and use upper_bound(target-left) for every left pair. If the iterator is at the beginning, no right sum is small enough for that left choice. Otherwise its predecessor is the largest compatible right sum. Compare the resulting total with the best so far.

This changes the matching condition from equality to an upper bound. The proof follows from sorted order: every earlier right candidate is no larger than the predecessor, so none can improve the chosen total for that fixed left pair. If no left pair has any compatible right candidate, the problem may have no feasible solution. Preserve a separate indication of feasibility rather than treating an arbitrary numeric sentinel as an attained total.

### Where the picture breaks

The two cashiers independently choose from separate lists. In a single-array problem, they might accidentally choose the same indexed item. Matching subtotals does not prevent that. Enforce disjointness through an index-ordered sweep or record a richer compatible state.

### Mistakes and misconceptions

> [!watch] A set where multiplicities count
> If two pairs from C and D have the same sum 3, there are two solutions for each fitting left pair. A `set` holds the 3 only once, and you count one. Use a sorted list with repeats, or a map with frequencies.

> [!watch] Comparing every pair sum with every other one
> For `n = 1000` there are 10^6 pair sums on each side, and 10^12 pairs of them. That is the four nested loops again. Sort one side and search, or walk through both lists with two pointers.

> [!watch] Using the same place twice
> In a single array with one 2, the target 4 seems to have the solution `2 + 2`. But there is only one 2. Demand rising indices `i < j < k < l`, not different values.

> [!watch] Counting each group of four several times
> The places 1, 2, 3, 4 can be split into two pairs in three ways: 12|34, 13|24, 14|23. If you count all of them, the result is three times too large. Fix the split: the first pair lies entirely before the second.

> [!watch] A list of pairs that is too long
> For `n = 20,000` there are 4 · 10^8 pairs, as `long long` 3.2 GB. The number of entries still fits into an `int`, so nothing warns you. Compute the memory first. The method is made for `n` up to about 4,000.

> [!watch] Overflow while adding
> Four values of 10^9 give 4 · 10^9, and already two exceed `int`. `long long s = a + b` does not help if `a` and `b` are `int`, because the sum is computed first. Convert one of them.

> [!watch] Stepping back from the beginning
> "The largest partner of at most 5": `upper_bound(5)` in the list 7, 9 points to the beginning. One step back leads out of the list. Test for `begin()` first; then there is no partner.

### Check yourself

Four lists of n entries: stored pair sums?

<details class="answer">
<summary>Two choices</summary>

`n²`, one for each pair of entries.

</details>

What right sum matches a+b=12 for target 7?

<details class="answer">
<summary>Complement</summary>

-5, since `12 + (-5) = 7`.

</details>

Why can duplicates remain in a sorted right list?

<details class="answer">
<summary>Each entry is a choice</summary>

Each entry stands for another pair of positions. If you remove equal sums, solutions with the same values at different places are lost from the count.

</details>

What ensures four distinct positions in the sweep?

<details class="answer">
<summary>Ordered split</summary>

A pair is stored only when its second index is smaller than the current third one. So the order is `a < b < c < d`, and no position occurs twice.

</details>

What is the deterministic complexity for four lists?

<details class="answer">
<summary>Sort and query n squared</summary>

`O(n² log n)` time: `n²` sums of the first two lists are sorted, and each of the `n²` other sums is searched for in them. The list needs `O(n²)` memory.

</details>

For a <= target join, which iterator gives the best right partner?

<details class="answer">
<summary>First greater then step back</summary>

The predecessor of upper_bound, if it exists.

</details>

### Change one thing

Return to the tiny example and change target six to target eight. Left sum five needs three, and it occurs twice on the left. Right sum three occurs once. The other left values have no compatible complement. The answer is two.

### Variants and extensions

For three independent lists, one can sort or hash one list and query the complement for each pair from the other two. For six lists, grouping into triples may reduce the exponent in the same way, but storage of n^3 summaries can be prohibitive. Estimate the size of every stored list before choosing a split.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: SRC-09/03.trace.md}}

### Quick recap

Pair the independent choices, then join their subtotals by a complementary search. Count repeated entries separately. For four distinct indices from one array, enforce the index order at the join instead of matching arbitrary pair sums.
