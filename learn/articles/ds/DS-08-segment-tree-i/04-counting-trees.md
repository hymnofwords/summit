---
id: DS-08.04
title: A tree over values
level: L4
hard: false
prereqs: [DS-08.01, DS-08.03, LNG-10]
cues: ["count inversions in O(n log n)", "number of pairs i < j with a[i] > a[j]", "how many earlier elements are bigger", "index compression, coordinate compression", "values up to 10^9 in a segment tree", "count nested segments", "k-th largest score with updates", "segment tree indexed by value"]
---
> [!story] The class photo
> A class of n students has lined up for a photo in the order they arrived. The photographer wants them sorted by height, shortest on the left, and can only ask two neighbours to swap places. How many swaps are needed?
>
> Swapping adjacent students of different heights changes the order of just that pair. If the taller one was on the left, the swap removes one wrong pair. A single adjacent swap can remove at most one, so no sorting strategy can use fewer swaps than the initial number of wrong pairs. While the line is unsorted, some neighbouring pair is out of height order. Repeatedly swapping such pairs removes exactly one each time until the line is sorted. So the minimum number of swaps equals the number of **wrong pairs**: pairs of students where the taller one stands somewhere to the left of the shorter one. Mathematicians call such a pair an **inversion**: positions i < j with a[i] > a[j]. Students of equal height are not a wrong pair.
>
> Checking every pair is O(n²). For a school-wide photo with n = 2·10^5, that is about 2·10^10 pairs, minutes of work.
>
> The segment trees so far had one leaf per **position**. This section builds one with a leaf per **value**. Then "how many students to my left are taller than me?" becomes a range sum, and the whole count takes O(n log n).

### The picture: a tally board, read before you add your mark

> [!picture] The photographer's tally board
> Remember the tally sheet of [[LNG-10.04]]: one box per possible value, and a tally mark in box v each time v is seen. The photographer walks along the line from the left with such a board, one box per height. At each student she does two things, in this order:
> 1. She counts the marks in all the boxes **above** this student's height. Those marks belong to students she has already passed, so they stand to the left, and they are taller. Each one is a wrong pair with this student.
> 2. Then she adds this student's own mark to their box.
>
> Adding up the counts of step 1 over the whole line gives the number of wrong pairs. A sum tree laid over the boxes makes each count O(log V), where V is the number of boxes.
>
> | On the photographer's board | In the algorithm |
> |---|---|
> | One box per height | One leaf per value: position v of the tree stands for the value v |
> | A tally mark in box v | +1 at position v: a point update |
> | "How many marks in the boxes above h?" | The range sum over positions h + 1 to V − 1 |
> | Walking along the line from the left | Going through the array from index 0 to n − 1 |
> | Counting before adding your own mark | Query first, then update, so a student is never compared with themselves |
> | The marks on the board at any moment | The students already passed: the elements to the left of the current one |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

Turn the tree sideways in your head: its positions no longer stand for places in the array, but for **values**. Each leaf counts how many times its value has been seen so far. Then "how many earlier elements are bigger than x?" is the sum of the leaves above x, a range sum, and "I have now seen x" is +1 at leaf x, a point update. Going once through the array, asking before marking, counts every inversion exactly once.

### A tiny example by hand

Six students with heights, in height classes 0 to 4: 3 1 4 0 2 1. The tally board has five boxes, 0 to 4.

![Step j = 3: the line 3 1 4 0 2 1 with position 3 current; the board holds marks in boxes 1, 3 and 4; boxes 1 to 4 hold 3 marks](img/tally-board.svg)

The program printed the board and the count at every step:

{{trace: DS-08/values-inversions.trace.md}}

Follow it step by step.
- **Step 0**, height 3: the board is empty, so nobody to the left is taller. Mark box 3.
- **Step 1**, height 1: box 3 holds 1 mark, from the student of height 3 at position 0. One wrong pair. Mark box 1.
- **Step 2**, height 4: no marks above 4. Mark box 4.
- **Step 3**, height 0: the boxes above 0 hold 1 + 0 + 1 + 1 = 3 marks: heights 1, 3 and 4 all stand to the left and are taller. That is the moment in the picture.
- **Step 4**, height 2: boxes 3 and 4 hold 2 marks.
- **Step 5**, height 1: boxes 2, 3 and 4 hold 3 marks. The other student of height 1, in box 1, is **not** counted, because equal heights are not a wrong pair.

The total is 0 + 1 + 0 + 3 + 2 + 3 = 9, and listing the pairs by hand agrees.

> [!pause] Quick check
> The student of height 1 at the end of the line leaves. How many wrong pairs are left?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 6. The last student was in 3 wrong pairs (with the taller students of heights 3, 4 and 2 to their left), and they are in no other pair, because nobody stands to their right. 9 − 3 = 6. The running total after step 4 says the same.
>
> </details>

### The precise version

**Values must be small whole numbers first.** The tree has one leaf per value, so the values must be 0, 1, …, V − 1 for a V the memory allows. Real heights in millimetres, or values up to 10^9, are not. The fix, **index compression**, comes right after this.

**Counting inversions.** For an array a of values in 0..V − 1:
1. Make a sum tree over positions 0..V − 1, all zero. Set count = 0.
2. For j from 0 to n − 1:
   - add the sum of positions a[j] + 1 to V − 1 to count (zero when a[j] = V − 1);
   - add 1 at position a[j].
3. count is the number of inversions.

```pseudo
inversions(a):
    board ← sum tree over 0..V − 1, all zero
    count ← 0
    for j from 0 to n − 1:
        count ← count + board.sum(a[j] + 1, V − 1)
        board.add(a[j], 1)
    return count
```

### Index compression: making the values small

Only the **order** of the values matters for counting inversions, not their size. So replace every value by its **rank**: the smallest value becomes 0, the next different value 1, and so on. Equal values get equal ranks. Comparisons between ranks then come out exactly as comparisons between the original values, and the ranks are at most n − 1.

The recipe takes three standard tools:
1. copy the array and sort the copy;
2. remove repeated values from the sorted copy with `unique` and `erase`;
3. the rank of a value is its position in the cleaned copy, found with `lower_bound` from [[SRC-03.02]].

The program compressed 700 20 300 20 1000000000:

{{trace: DS-08/values-compress.trace.md}}

The two 20s got the same rank, 0, and 10^9 became 3. A tree over 4 positions now does the job of a tree over 10^9 + 1.

> [!booknote] Index compression in the books
> Laaksonen describes the same idea as a function c that maps each index to a small one while keeping the order: if a < b then c(a) < c(b) [[book:CPH:103|(p. 93 printed)]], [[book:GCP:148|(p. 136 printed)]]. A query threshold need not itself occur among the stored values: use `lower_bound` or `upper_bound` to locate the first eligible rank. The books point out the condition that makes it possible: you must know all the values in advance. The leaderboard in Example problem E1 shows what to do when values arrive later. Compression gets its own, deeper treatment in the article on custom orders and compression (SRT-02).

### Why it works

**The reason in one breath:** every wrong pair (i, j) is counted at step j and only there, because at that moment the board holds exactly the elements to the left of j, and the query counts exactly those that are bigger.

**What is being proved.** The method returns the number of pairs i < j with a[i] > a[j].

**The steps.**
1. **What the board holds.** Just before step j's query, the board holds one mark for each of a[0], …, a[j − 1], and nothing else. This is true at j = 0, when the board is empty. Each step adds exactly a[j] after its query, so it stays true.
2. **What step j counts.** The query adds the marks in boxes a[j] + 1 to V − 1, which is the number of indices i < j with a[i] > a[j]. Those are exactly the inversions whose **right** member is j.
3. **Every inversion once.** Each inversion (i, j) has one right member, j. So it is counted at step j, and at no other step. Adding up over all j counts every inversion exactly once.
4. **Compression changes nothing.** Ranks keep order and equality, so a[i] > a[j] exactly when rank[i] > rank[j]. The inversions of the ranks are the inversions of the values.

**A check on the tiny example.** Step 5 counted 3, and the inversions with right member 5 are (3, 1), (4, 1) and (2, 1), from positions 0, 2 and 4. The other 1, at position 1, is equal, not bigger.

### What it costs

| Part | Time | Memory |
|---|---|---|
| Compression: sort, unique, n binary searches | O(n log n) | n values |
| n queries and n updates on a tree of V ≤ n leaves | O(n log n) | 4V counts |
| Checking every pair | O(n²) | none |

**The answer can be big.** A line in decreasing order has every pair wrong:

{{trace: DS-08/values-facts.trace.md}}

19,999,900,000 is about nine times the `int` limit, so the counter must be a `long long`.

> [!booknote] Other ways to count inversions
> A modified merge sort also counts inversions in O(n log n): when an element of the right half is merged before elements of the left half, it forms an inversion with each of them. CLRS asks for this method as an exercise [[book:CLRS:81|(Problem 2-4)]]. Kleinberg and Tardos also develop the merge-based count in §5.3 [[book:KT:247|(pp. 221–224 printed)]], where inversions measure disagreements between two rankings of the same objects. For that application, replace the object names in one ranking by their positions in the other, then count inversions of the resulting positions. The sorting articles teach the merge method. An augmented balanced search tree is another alternative, developed in CLRS §17.1 [[book:CLRS:633|(order-statistic trees)]] and revisited in DS-15, an L6 topic. The Fenwick tree of DS-07 is the most common tool in contests for the tally-board count, because it is shorter to write than a segment tree.

### The code

**Teaching version.** The tally board is a sum tree that starts empty and gets +1 updates:

{{code: DS-08/inversions.teach.cpp region=board}}

- `node(4 * boxes, 0)` starts every count at 0: an empty board.
- `count(l, r)` returns 0 for an empty range. That happens for the largest value, whose "boxes above" are none: `r + 1` is past the end.

Compression:

{{code: DS-08/inversions.teach.cpp region=compress}}

- `std::unique` compacts the distinct consecutive values into the front of the sorted copy and returns where that clean part ends. Values beyond the returned iterator are unspecified for this use. `erase` removes them. It needs the copy to be sorted first, so that equal values are neighbours.
- `lower_bound` finds the first position holding a value of at least a[i], which is a[i]'s own position in the clean copy.

The count:

{{code: DS-08/inversions.teach.cpp region=count}}

The order inside the loop is the picture's order: count the taller ones already on the board, then add your own mark.

It was checked against a program that tries every pair, on 1,000 random arrays of up to 40 values (small values with many ties, values up to ±10^9, sorted, reverse sorted) and 6 hand-made ones.

### A second example: nested segments

**The question.** A collection of scheduled events has n time intervals [l, r], with l < r and all 2n endpoints different. The events can overlap. How many pairs (A, B) are there where B runs completely inside A, that is, l_A < l_B and r_B < r_A?

**The key observation.** Sort the programmes by start time. Then any programme that contains B must start before B, so it comes **earlier** in the sorted list. An earlier programme A contains B exactly when it also **ends later** than B. So the count is: for each programme in start order, how many earlier programmes end later? That is the number of inversions of the list of end times, taken in start order.

**A tiny example.** Four programmes: [9, 20], [11, 14], [10, 16], [13, 18].

![Four intervals sorted by start, with earlier container counts 0, 1, 2 and 1, totalling four strict nested pairs. The intervals 10–16 and 13–18 overlap without containment.](img/nested-segments.svg)

{{trace: DS-08/values-nested.trace.md}}

In start order, the end times are 20, 16, 14, 18. Their inversions are (20, 16), (20, 14), (20, 18) and (16, 14): four nested pairs. The pair [10, 16] and [13, 18] is not nested: the second starts later but also ends later, so the two programmes cross.

**The code.** Sorting, then the tally board over the compressed end times:

{{code: DS-08/nested.teach.cpp region=nested}}

All 2n end points are different, so the compressed end times are exactly 0 to n − 1, and `unique` is not needed. It was checked against a program that tries every ordered pair, on 1,000 random schedules of up to 25 programmes and 5 hand-made ones.

> [!watch] When ends can be equal
> This code assumes every start and every end is different. If two programmes can share a start or an end, decide first what "inside" means for them (is [3, 5] inside [3, 8]?), then adjust both the sort order and the strictness of the query. For strict containment (l_A < l_B and r_B < r_A), process events that have the same start time as a batch. Query every event in the batch first, then add all their endpoints to the tree. Otherwise an event could count another event with the same start. The query for strictly larger ends still excludes ties. If equal starts are allowed to count as containment, the tie rule changes; sorting equal starts by decreasing end is useful in that version. The per-programme version of this count ("for each programme, how many does it contain?") is a well-known practice problem, so it is left for you.

### Example problem E1: The leaderboard

**The statement.** An online game has n players with integer scores, |score| ≤ 10^9. Then q messages arrive, with n and q up to 2·10^5:
- "set p s": player p's score becomes s;
- "above s": how many players have a score strictly greater than s?
- "top k": what is the k-th highest score? Equal scores count separately, so for the scores 90, 75, 75 the 2nd and the 3rd highest are both 75.

**First thought.** Keep the scores in a vector. "above" is a scan, O(n), and "top" a sort, O(n log n). With 2·10^5 messages, far too slow.

**Second thought: a tally board of scores.** Put one box per score value and a mark for each player. "above s" is a range sum over the boxes above s. "top k" is the walk from [[DS-08.03]]: the k-th highest of n marks is the (n − k + 1)-th lowest, which is kth(n − k + 1). And "set p s" moves one mark: −1 in the old score's box, +1 in the new one's.

**Third thought: the scores are up to 10^9.** Compress them. But a "set" message can bring a score nobody had at the start, and it needs a box too. The trick is to read **all** the messages before answering any. Collect every score that will ever be on the board, the starting ones and every s from a "set", and compress that whole list. Solving the questions after reading the whole input like this is called working **offline**. Values in an "above" question do not need boxes: `upper_bound` finds the first box holding a bigger score, even when s itself is not on the board.

**The solution.** Reading ahead and compressing:

{{code: DS-08/leaderboard.teach.cpp region=offline}}

Answering the messages:

{{code: DS-08/leaderboard.teach.cpp region=answer}}

The tree is the tally board from the inversion code with the kth walk of [[DS-08.03]] added.

**A run.** Five players start with 40 75 40 90 60. The program answered:

| Message | Answer | Why |
|---|---:|---|
| above 50 | 3 | 75, 90 and 60 |
| top 1 | 90 | |
| top 3 | 60 | 90, 75, 60 |
| top 4 | 40 | the two 40s are the 4th and the 5th |
| set 3 10 | | the 90 becomes 10 |
| above 50 | 2 | 75 and 60 |
| top 1 | 75 | |
| set 1 85 | | the 75 becomes 85, a score nobody had at the start |
| above 84 | 1 | only the 85 |

It was checked against a version that counts and sorts the scores for every question, on 1,000 random leaderboards with up to 40 messages and 4 hand-made ones.

**A related query: the smallest score at least x.** Find the first compressed score at least x with `lower_bound`. Let c be the sum of the counts at all smaller ranks. The next occupied value is the (c + 1)-th smallest, found by the same kth walk. If c equals the total number of marks, there is no such value. This uses one prefix sum and one walk, each logarithmic. For example, before any leaderboard updates, the values are 40, 40, 60, 75, 90 in sorted order. A request for the smallest score at least 61 skips the first three marks and returns 75. At threshold 40, c = 0, so it returns 40. At threshold 91, c = 5, so it returns no value.

**Cost.** Reading and compressing is O((n + q) log(n + q)). Each message is O(log(n + q)). The tree has at most n + q leaves.

**The lesson.** A tree over values needs a manageable set of coordinate positions. Compression works when all values that can appear are known in advance. When input messages contain those values, read the messages first, then process them in their original order. If messages depend on earlier answers and cannot be known in advance, consider dynamic order-statistic structures instead (DS-15, an L6 idea).

### Where the picture breaks

- **A real tally board can have a box for every height.** The tree can only have boxes for values that fit in memory, so values must be compressed, and compression needs to know every value in advance.
- **A real photographer can look back at the line.** The board does not remember **who** made each mark or where they stood, only how many marks each box has. That is enough for counting, and it is why the order "count, then mark" matters: the board cannot undo a mark it should not have counted.
- **A real board can be read box by box.** The tree reads a whole block of boxes at once in O(log V). Reading the boxes one by one would bring back the O(n²).

### Mistakes and misconceptions

The program behind this table tried every small array and every small schedule, smallest first. For the leaderboard it tried 200,000 random small inputs per mistake and kept the smallest failing one.

{{trace: DS-08/values-mistakes.trace.md}}

> [!watch] Counting equal values as inversions
> Querying boxes a[j] to V − 1 instead of a[j] + 1 to V − 1 counts earlier elements that are bigger **or equal**. Smallest breaking case: {0, 0}, where it counts 1 instead of 0. An inversion needs a strictly bigger value on the left.

> [!watch] Counting in an int
> A line in decreasing order of 2·10^5 values has 19,999,900,000 inversions. A copy of the program with an `int` counter printed −1474936480 in a build without checks, and the checking build stopped it with "Illegal instruction". Use `long long`.

> [!watch] A tree with one leaf per raw value
> Building the tree over raw values of up to 10^9 needs 4·10^9 counts, which no memory limit allows, and a tree sized by n instead runs off its end. Compress first, and size the tree by the number of distinct values.

> [!watch] Counting earlier segments that end earlier
> After sorting by start, an earlier segment that also ends earlier can overlap the current one or be completely separate. It cannot contain it. Smallest breaking case: [0, 1] and [2, 3], which share nothing, but the wrong count says 1. Count the earlier segments that end **later**.

> [!watch] Forgetting to remove the old score
> Adding a mark for the new score without removing the old one leaves a ghost player on the board. Smallest breaking case: one player with score 1, then "set 0 2" and "top 1": the board holds marks for 1 and 2, and the walk returns 1 instead of 2.

> [!watch] Walking for the k-th lowest when you need the k-th highest
> kth(k) counts marks from the low end. Smallest breaking case: scores {1, 0} and "top 1", where kth(1) gives 0 instead of 1. The k-th highest of n is kth(n − k + 1).

> [!watch] Compressing only the values you have at the start
> A score that first appears in a "set" message has no box, and `lower_bound` silently puts its mark in the box of the next bigger value, or past the end. Smallest breaking case: score {0}, then "set 0 2" and "above 1": the mark for 2 fell off the board, and the answer was 0 instead of 1. Read all messages first and compress every score that will ever appear.

> [!watch] "above x" starting at the first box ≥ x
> `lower_bound` finds the first box holding x or more, so it counts scores equal to x as "above". Smallest breaking case: score {1} and "above 1", answered 1 instead of 0. Use `upper_bound` for "strictly greater".

### Check yourself

**1. Compute by hand.**
How many inversions does 2 4 1 3 have? Which step of the tally-board method counts which ones?

<details class="answer">
<summary>Answer</summary>

3. Step 0 (value 2) and step 1 (value 4) count 0. Step 2 (value 1) finds marks for 2 and 4 above it: 2 inversions. Step 3 (value 3) finds the mark for 4: 1 inversion. The pairs are (2, 1), (4, 1) and (4, 3).

</details>

**2. Predict the output.**
What ranks does compression give to 50 −7 50 8 −7?

<details class="answer">
<summary>Answer</summary>

The distinct values in order are −7, 8, 50, so the ranks are 2 0 2 1 0. Equal values share a rank, and the order is kept: 50 is the biggest, so it gets the biggest rank.

</details>

**3. True or false, with a reason.**
After compression, the ranks are always 0, 1, …, n − 1 in some order.

<details class="answer">
<summary>Answer</summary>

False when values repeat: equal values get the same rank, so there are fewer than n different ranks. For 700 20 300 20 1000000000 the ranks are 2 0 1 0 3. It is true when all n values are different, as with the end times in the nested-segments example.

</details>

**4. Find the bug.**
A student compresses by sorting the indices by value and giving the i-th index in that order the rank i. Inversions still come out right on every test with different values. When can it go wrong?

<details class="answer">
<summary>Answer</summary>

When values repeat: two equal values get **different** ranks, so the code may think one is bigger than the other. Whether that adds false inversions depends on how ties are ordered by the sort; with a sort that puts equal values in some other order than their positions, {7, 7} can get ranks 1 and 0 and one false inversion. Use sort, unique and `lower_bound`, which give equal values equal ranks.

</details>

**5. Which technique fits?**
For each element of an array, print how many elements to its **right** are smaller than it.

<details class="answer">
<summary>Answer</summary>

The tally board, walked from the right: go from index n − 1 down to 0, and at each element count the marks in the boxes below its value, then add its mark. The marks on the board are always the elements to the right. Each count is one answer, and the sum of all the answers is the number of inversions. For a permutation, these per-position counts form its inversion table, also called the Lehmer code [[book:ARN:244|(10.1.1)]]. Its use for ranking permutations is covered in CMB-03.

</details>

**6. Explain it back.**
In three sentences, explain why reading all the messages first makes the leaderboard possible.

<details class="answer">
<summary>Answer</summary>

The tree needs one box per score, and the boxes must be numbered 0, 1, 2, … in score order before the first mark goes in. A score that first appears in a later "set" message would have no box if we compressed only the starting scores. Reading everything first lets us compress every score that will ever appear, so every mark has a box from the beginning.

</details>

### Variants and next steps

- **Counting smaller elements to the right**, or bigger ones to the left, for each element separately: the same walk, with the per-step counts printed instead of added up.
- **Distinct values in a range**, and other questions about the values inside a range [l, r] of positions, can use an offline sweep over positions, processing the questions by their right end. A tree over positions can mark the latest occurrence of each distinct value. That is part of the segment tree tricks article (DS-10).
- **A tree over values with a walk** answers "the k-th smallest value in the whole multiset" in O(log V), as the leaderboard did. For "the k-th smallest value in a[l..r]" you need more, such as a persistent tree (DS-13).
- **A shorter tree for the same counts**: the Fenwick tree (DS-07), and the loop-based segment tree of [[DS-08.05]].
