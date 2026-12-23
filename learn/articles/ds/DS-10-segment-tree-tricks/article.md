## The 60-second version

**A segment tree is a frame. The trick is what you hang on it.** This article collects eight ways to use that frame beyond a single number per node.

- Put **several fields** on each card, enough that a parent can be rebuilt from its two children. That answers longest-block and matched-bracket questions with updates.
- **Walk down** the tree when the question is "where is the first place that ...". The card must be able to say "it is inside my left child".
- When all questions are known and the array is fixed, answer them **offline**, sorted by right end, and move marks as you sweep.
- When questions arrive one at a time on a fixed array, keep a **sorted list** in each node.
- Make the **values** the leaves when you need ranks, k-th smallest or sums of the cheapest.
- For two conditions at once, **sweep** one coordinate and keep a tree over the other.
- With updates, keep a **map** in each node. For rectangles with updates, nest one tree inside another.

The price of each step up is usually one more logarithm, or a factor of memory. Pick the weakest tool that answers the question. Lazy propagation, for changing whole ranges, is a separate article (DS-09).

## Use this when

| The statement says | Reach for | Section |
|---|---|---|
| longest run, best block, unmatched items, with point changes | multi-field card | [[DS-10.01]] |
| first position or k-th position where something happens | walk down | [[DS-10.02]] |
| distinct values in a range, fixed array, all questions known | offline by right end | [[DS-10.03]] |
| count at most x in a range, questions online, no updates | merge sort tree | [[DS-10.04]] |
| insert, erase, k-th smallest, sum of the k cheapest | tree by value | [[DS-10.05]] |
| points in rectangles, pairs smaller in both coordinates | sweep and tree | [[DS-10.06]] |
| count or successor in a range, with updates | structures in nodes | [[DS-10.07]] |
| minimum of a changing rectangle | two-dimensional tree | [[DS-10.08]] |

Do not use these when something simpler answers. A fixed array with range sums needs prefix sums. A changing array with sums needs a Fenwick tree. Counting x in a fixed array needs only a list of positions for each value.

## When you're stuck on a problem like this

1. Write down the **three facts** of the question: does the array change, are all questions known in advance, and what exactly is asked about a range?
2. If the answer for two halves can be combined with a few extra numbers, design a card. Name each field, then write its merge line. If some field cannot be rebuilt, add the fact it needs.
3. If the question asks for a **position**, ask what the left child must report so that you can decide in one look.
4. If the answer cannot be combined, such as a count of different values, ask whether the questions can be **reordered**. Sorting by right end often turns a hard range into a simple prefix.
5. If two conditions appear, turn one of them into time. Sweep it and give the tree the other.
6. Still stuck, and updates are present? Put a container in the node and count the memory: about n log n entries.
7. Estimate before coding. For n = q = 2·10^5: O(log n) per query is easy, O(log² n) is usually fine, O(log³ n) needs care. Arrays beat maps by a large constant factor.
8. Test with a slow program on tiny random inputs. Every structure here has an obvious slow version.

Practise the design step on paper. Take any range question, write what a parent needs, then what that needs, until nothing new appears. Do it before touching code.

## Cheat card

| Tool | Node holds | Time per query | Memory | Updates |
|---|---|---|---|---|
| run card | len, pre, suf, best | O(log n) | O(n) | point |
| walk | sum, top or run card | O(log n) | O(n) | point |
| offline right end | Fenwick marks | O(log n) after sorting | O(n + q) | none |
| merge sort tree | sorted list | O(log² n) | O(n log n) | none |
| value tree | count, sum | O(log d) | O(d) | insert, erase |
| sweep | Fenwick over y | O(log n) | O(n + q) | offline |
| maps in nodes | value to count | O(log² n) | O(n log n) | point |
| 2D tree | min over block | O(log n log m) | 4nm | point |

**Three bugs to check first.** A merge that uses the two children in the wrong order. A field the parent cannot rebuild. A walk that goes right without reducing what is still needed.

**Snippet names.** `CardTree`, `Run`, `Prefix`, `countDistinct`, `MergeSortTree`, `ValueTree`, `countCorners`, `MapTree`, `MinGrid`.

### Book shelf

- [[book:GCP:147|Guide to Competitive Programming, additional segment tree techniques]] (p. 135 printed): compression, difference arrays and descent.
- [[book:GCP:283|Guide to Competitive Programming, data structures in nodes and 2D trees]] (p. 275 printed).
- [[book:CPH:102|Competitive Programmer's Handbook, ch. 9]] (p. 92 printed): descent, compression, range updates.
- [[book:CPH:273|Competitive Programmer's Handbook, ch. 28]] (p. 263 printed): maps in nodes and two-dimensional trees.

### Practice assignment

Five tasks. Task 01 is open; the others are folded. Write your own programs in the Practice folder and check them with `node check.mjs 01`.

#### Task 01 · A bench for the group

**Task.** A row of n seats is written as a string of 1 (free) and 0 (taken). Command 1 i flips seat i. Command 2 l r k asks for the smallest start s of k consecutive free seats lying entirely inside [l, r], that is l <= s and s + k - 1 <= r. Print -1 if there is none. Seats are numbered from 0.

**Input.** Line 1: n q. Line 2: the string. Then q commands.

**Output.** One line for each command 2.

**Constraints.** 1 <= n, q <= 200000; 0 <= l <= r < n; 1 <= k <= n.

**Sample input**

```input
8 3
11011101
2 0 7 3
1 2
2 0 7 3
```

**Sample output**

```output
3
0
```

In 11011101 the whole row has its first three free seats starting at 3. After flipping seat 2 the row is 11111101, so the start becomes 0.

<details class="spoiler">
<summary>A hint for task 01</summary>

Visit the tiles of [l, r] from left to right and keep one merged card for the tiles already passed.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 3
1
2 0 0 1
1 0
2 0 0 1
```

```output
0
-1
```

```input
4 3
0111
2 0 3 3
2 0 2 3
2 2 3 2
```

```output
1
-1
2
```

```input
16 4
0110100111000000
2 0 15 2
2 2 9 3
2 3 4 3
2 0 15 5
```

```output
1
7
-1
-1
```

```input
10 4
1101110111
2 1 9 3
2 4 9 3
2 4 8 3
2 2 6 3
```

```output
3
7
-1
3
```

</details>

<details class="spoiler">
<summary>Task 02 · Lonely weights</summary>

**Task.** An array of n positive weights is fixed. For each of q ranges [l, r], print the sum of the values that occur exactly once inside the range.

**Input.** Line 1: n q. Line 2: the weights. Then q lines l r.

**Output.** One sum per range, in the order given.

**Constraints.** 1 <= n, q <= 200000; 1 <= weight <= 1000000000; 0 <= l <= r < n.

**Sample input**

```input
6 2
4 7 4 2 7 9
0 5
1 3
```

**Sample output**

```output
11
13
```

In 4 7 4 2 7 9 the whole array has 2 and 9 once, so the sum is 11. The range [1, 3] holds 7, 4 and 2, each once, so the sum is 13.

<details class="spoiler">
<summary>A hint for task 02</summary>

Answer by right end. Give the newest copy of a value +v and the copy before it -v.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 1
5
0 0
```

```output
5
```

```input
3 3
3 3 3
0 2
1 1
0 1
```

```output
0
3
0
```

```input
3 2
1000000000 999999999 1000000000
0 2
1 2
```

```output
999999999
1999999999
```

```input
5 4
2 5 2 5 2
0 4
1 3
2 4
3 4
```

```output
0
2
5
7
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Spending at the crate yard</summary>

**Task.** A yard starts empty. Command 1 v adds a crate of price v. Command 2 v removes one crate of price v, doing nothing if there is none. Command 3 B asks for the largest number of crates that can be bought with total price at most B.

**Input.** Line 1: q. Then q commands.

**Output.** One count for each command 3.

**Constraints.** 1 <= q <= 200000; 1 <= v <= 1000000000; 0 <= B <= 1000000000000000.

**Sample input**

```input
6
1 5
1 3
1 5
3 8
2 3
3 8
```

**Sample output**

```output
2
1
```

With crates 5, 3, 5 and a budget of 8, the cheapest two cost 3 + 5 = 8, so the answer is 2. After removing one 3, the budget 8 buys only one crate.

<details class="spoiler">
<summary>A hint for task 03</summary>

Build a tree over the compressed prices with a count and a sum. Read all commands first.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
2
3 0
3 100
```

```output
0
0
```

```input
4
1 4
2 9
3 3
3 4
```

```output
0
1
```

```input
7
1 2
1 2
1 2
1 2
3 5
3 8
3 1000000000000000
```

```output
2
4
4
```

```input
9
1 10
1 1
1 7
3 7
3 8
3 18
2 1
2 1
3 17
```

```output
1
2
3
2
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The sealed archive</summary>

**Task.** An array of n integers is fixed. Each of q questions asks how many indices i in [l, r] have x <= a[i] <= y. The four numbers of a question arrive encoded: each given number is the true one XOR the previous answer. The previous answer is 0 before the first question.

**Input.** Line 1: n q. Line 2: the array. Then q lines with the four encoded numbers for l r x y.

**Output.** One answer per question.

**Constraints.** 1 <= n, q <= 100000; 0 <= a[i] <= 1000000000; decoded values satisfy 0 <= l <= r < n and 0 <= x <= y <= 1000000000.

**Sample input**

```input
5 2
5 1 4 2 3
0 4 2 4
2 0 2 1
```

**Sample output**

```output
3
2
```

For 5 1 4 2 3 and the true question l=0 r=4 x=2 y=4 the answer is 3. The next question, l=1 r=3 x=1 y=2, is written as 2 0 2 1.

<details class="spoiler">
<summary>A hint for task 04</summary>

The questions cannot be reordered. Keep a sorted list in every node.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 2
7
0 0 7 7
1 1 9 8
```

```output
1
0
```

```input
4 3
3 3 3 3
0 3 3 3
5 6 4 6
2 3 3 9
```

```output
4
0
2
```

```input
2 2
0 1000000000
0 1 0 1000000000
3 3 1000000002 1000000002
```

```output
2
1
```

```input
6 3
9 2 8 2 9 1
0 5 2 8
3 1 10 10
2 4 1 0
```

```output
3
1
1
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Largest label under a cap</summary>

**Task.** An array of n labels changes. Command 1 i v sets a[i] = v. Command 2 l r x asks for the largest label at most x among a[l..r]. Print -1 if every label there is larger than x.

**Input.** Line 1: n q. Line 2: the labels. Then q commands.

**Output.** One line for each command 2.

**Constraints.** 1 <= n, q <= 100000; 0 <= labels and x <= 1000000000; 0 <= l <= r < n.

**Sample input**

```input
5 3
8 3 6 9 1
2 0 3 7
1 2 7
2 0 3 7
```

**Sample output**

```output
6
7
```

In 8 3 6 9 1 the range [0, 3] with cap 7 gives 6. After setting index 2 to 7 it gives 7.

<details class="spoiler">
<summary>A hint for task 05</summary>

Put a map of counts in each node, and step back from upper_bound.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 4
4
2 0 0 3
2 0 0 4
1 0 0
2 0 0 0
```

```output
-1
4
0
```

```input
3 4
5 5 2
1 0 9
2 0 1 5
1 1 9
2 0 1 5
```

```output
5
-1
```

```input
3 2
1000000000 1000000000 1000000000
2 0 2 999999999
2 0 2 1000000000
```

```output
-1
1000000000
```

```input
5 4
1 2 3 4 5
2 0 4 0
2 1 3 3
1 2 1
2 1 3 3
```

```output
-1
3
2
```

</details>

</details>

### Where to return if you get stuck

Task 01: revisit [[DS-10.01]] for the card and [[DS-10.02]] for the walk.

Task 02: revisit [[DS-10.03]].

Task 03: revisit [[DS-10.05]].

Task 04: revisit [[DS-10.04]] and, for the offline alternative, [[DS-10.06]].

Task 05: revisit [[DS-10.07]].
