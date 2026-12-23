---
id: DS-10.03
title: "Offline queries sorted by right end (distinct values in a range)"
level: L5
hard: false
prereqs: [DS-07.02, DS-10.01]
cues: ["number of distinct values in a range", "queries known in advance", "answer queries offline sorted by right endpoint", "sum of distinct values in a subarray", "count each value once per range"]
---
> [!story] The museum door
> A museum logs the ticket type of every visitor, in order of arrival: adult, child, student, adult, and so on. At the end of the month the director sends 200,000 questions: "between visitor l and visitor r, how many **different** ticket types came in?"
>
> A range tree seems natural. Yet two nodes that report "3 types" and "2 types" may share types or not. Their union could be 3, 4 or 5. No small card can fix this.

Here is a second idea. Notice that all the questions are known before you answer the first one. Nobody is waiting. You may answer them in **any order** you like and print the answers in the original order afterwards. A method that uses this freedom is called **offline**.

Which order helps? Answer the questions with the smallest right end r first. Then you can read the log from left to right, once, and stop at each r.

### The picture: a single sticker per name

> [!picture] A guest book where only the newest signature counts
> Guests sign a long book, and some return many times. You keep one sticker for each person, and you move it to their newest signature each time they sign. Later, someone asks: "how many different people signed between line l and today?" Count the stickers from line l onwards. A person who signed in that stretch has their sticker there, because their newest signature is at least as recent. A person who signed only earlier has it before l.
>
> | In the guest book | In the method |
> |---|---|
> | A line of the book | An index i of the array |
> | A person | A value |
> | The sticker | A 1 stored at index i |
> | Moving the sticker | −1 at the old index, +1 at the new one |
> | "Today" | The current right end r |
> | Counting stickers from line l | A range sum over [l, r] |
>
> The picture has limits. They are listed under "Where the picture breaks".

![The array 5 2 5 7 2 5 with marks on the newest copy of each value after reading r = 2, 4 and 5](img/03.svg)

### The idea in plain words

Read the array one element at a time. Keep a 1 at the **latest** place each value has appeared, and 0 everywhere else. When you have just read position r, the number of different values in [l, r] is the number of 1s in [l, r]. Marks move forward, so a tree that handles point changes and range sums does all the work. A Fenwick tree from [[DS-07.02]] is the shortest choice.

### A tiny example by hand

The array is 5, 2, 5, 7, 2, 5 at indices 0 to 5. Five questions are asked: [0, 2], [1, 3], [0, 4], [2, 5] and [0, 5].

{{trace: DS-10/03.trace.md}}

Follow index 2. The value 5 appears there, so the mark at index 0 is removed and one is placed at index 2. The question [0, 2] now counts the marks at indices 1 and 2, giving 2. Indeed the values are 5, 2, 5.

> [!pause] Predict the row
> After reading index 4, which indices are marked, and what is the answer for [2, 4]?
>
> <details class="answer">
> <summary>Which copy of 2 is newest?</summary>
>
> Indices 2, 3 and 4 carry marks. Index 1, the older 2, lost its mark when index 4 was read. The answer for [2, 4] is 3: values 5, 7, 2.
>
> </details>

### The precise version

The input is an array a of n values and q inclusive ranges [l, r] with 0 ≤ l ≤ r < n.

1. Sort the question **numbers** by their r. Keep the questions themselves in place.
2. Keep a Fenwick tree `marks` of size n, a map `last` from value to its latest index, and a pointer `next` to the first unread index.
3. For each question in sorted order: while `next ≤ r`, read a[next]. If the value was seen before, add −1 at `last[value]`. Add +1 at `next`, record it in `last`, and advance.
4. The answer is the sum of marks on [l, r]. Store it at the question's original number.
5. Print the stored answers in the original order.

```pseudo
sort question ids by r
next ← 0
for id in sorted order:
    (l, r) ← query[id]
    while next ≤ r:
        if a[next] in last: add(last[a[next]], −1)
        add(next, +1)
        last[a[next]] ← next
        next ← next + 1
    answer[id] ← sum(l, r)
```

### Why it works

**The reason in one breath:** after reading up to r, each value present in [0, r] has exactly one mark, at its latest position, and that position is at least l exactly when the value occurs in [l, r].

**Invariant.** After `next` elements have been read, the marked positions are exactly the last occurrences among a[0..next − 1], one for each distinct value. It holds at the start, when nothing is read. Reading a[next] = v changes only v's last occurrence: the old one, if any, loses its mark, and position `next` gains one. Other values are untouched.

**The answer.** Take a value v that appears somewhere in [l, r]. Its last occurrence in [0, r] is at or after that appearance, so it is in [l, r], and it is marked. Take a value that does not appear in [l, r]. Its last occurrence in [0, r], if any, is before l. So each value in [l, r] is counted once, and no other value is counted.

**Why sorting is allowed.** The array never changes, so the true answer to a question does not depend on which other questions were answered before it.

### What it costs

Sorting takes O(q log q). Each of the n elements causes at most two Fenwick updates and one map operation, O(n log n). Each question costs one range sum, O(log n). The total is O((n + q) log n), and memory is O(n + q). For n = q = 2·10^5 that is a few million basic steps.

The count never exceeds n, so `int` would do. The code uses `long long` so the same tree can sum large weights.

### The code

{{code: DS-10/distinct.hpp region=bit}}

{{code: DS-10/distinct.hpp region=offline}}

{{code: DS-10/03.cpp region=main}}

The program was checked against building a `std::set` of each range, on 1,000 random arrays of up to 25 values with 25 questions each, plus 3 hand-made inputs.

The structure binding `auto [l, r] = queries[id]` copies the pair into two named variables. Sorting `order` rather than `queries` means each answer lands in the right slot with no extra bookkeeping.

### Example problem E1: the flavour bill

**The statement.** A sweet shop sells pieces in a long row. Piece i has flavour code f[i], and a tasting of a flavour costs that code's value, a positive integer. A customer who takes the stretch [l, r] tastes each flavour present **once**. Print the total cost for each of q stretches.

**Reading it.** The array is fixed and all questions are given. We need "sum of the distinct values in [l, r]".

**The change.** Put the value itself in the tree instead of 1. When the newest copy moves, remove f at the old index and add f at the new index. The invariant now says: the marked positions hold the weights of the distinct values, once each. The proof is the same word for word.

With values up to 10^9 and 2·10^5 pieces, a total reaches 2·10^14. The Fenwick tree already uses `long long`.

**Checking.** For the stretch 5, 2, 5, 7, the distinct values are 5, 2 and 7, total 14. The count version would answer 3.

### The general pattern

Offline by right end works when the answer for [l, r] can be read from a structure that describes **all left ends at once** for one fixed r. Sweep r forward, update that structure, and answer each question as you pass its r. Some other questions of this shape:

- **How many values appear at least twice in [l, r]?** For each value keep a +1 at the **second** latest copy. A value appears twice in [l, r] exactly when that copy is at least l.
- **Is there any repeat in [l, r]?** Keep prev(i), the previous position of a[i]. Track the maximum prev over indices up to r. There is a repeat iff the largest prev among i ≤ r is at least l.
- **Largest sum of distinct values over subarrays ending at r.** Now moving a mark changes a whole block of left ends, which needs lazy range updates. That belongs to the lazy segment tree (DS-09).

There is a second way to see the basic problem. Let prev(i) be the previous position of the value at i, or −1. A value's first appearance inside [l, r] is the unique i in [l, r] with prev(i) < l. So the answer counts indices with l ≤ i ≤ r and prev(i) < l. That is a counting question about points (i, prev(i)) in a plane, which [[DS-10.06]] handles.

### Where the picture breaks

- **The sticker only looks backwards.** It describes questions ending "today". A question ending yesterday must have been asked yesterday, which is why the order of answering matters.
- **Corrections break it.** If a signature can be erased or changed between questions, the fixed reading order no longer matches time. Methods for that are later topics.
- **Online questions break it too.** If question 2 depends on the answer to question 1, you cannot sort them. The answer must use a structure such as the merge sort tree of [[DS-10.04]] or persistence (DS-13).
- **A real guest book would let you count by eye.** The tree counts the stickers in O(log n) instead.

### Mistakes and misconceptions

> [!watch] Marking the first copy
> Keeping the mark on the oldest copy loses values whose first appearance is before l. Smallest breaking case: 1, 1 and the range [1, 1], which answers 0.

> [!watch] Never removing the old mark
> Then the count is the number of elements. Smallest breaking case: 1, 1 and [0, 1], which answers 2.

> [!watch] Answering in input order with one forward sweep
> The pointer cannot go back. Smallest breaking case: 1, 1 with questions [1, 1] then [0, 0]. The second finds the mark already moved and answers 0.

> [!watch] Printing in the order of the sweep
> The input asks [0, 5] first and [0, 2] second. After sorting by the right end, [0, 2] is answered first. If you print at once, the two answers are exchanged. Every number is right, but the verdict is wrong. Store them under the number of the question.

> [!watch] Sum of marks that stops short
> With a half-open prefix, the range [l, r] is `prefix(r + 1) − prefix(l)`. Using `prefix(r)` drops the element at r.

> [!watch] Trusting the map's default
> `last[v]` on a new value inserts 0, and removing a mark "at index 0" then corrupts index 0. Smallest breaking case: 1, 2 and [0, 1], which answers 0. Use `find` first.

> [!watch] Using it although values change
> Between two questions, place 3 gets a new value. The sweep has long passed it, and the marks belong to the old array. Sorting the questions mixes times that do not fit together. Look for "update" in the statement first ([[DS-16.01]]).

### Check yourself

**1. Compute by hand.**
For 3, 3, 4, 3, which indices are marked after reading all four?

<details class="answer">
<summary>One mark per different value</summary>

Index 2 (the only 4) and index 3 (the newest 3).

</details>

**2. Why is the right end chosen as the sort key, not the left?**

<details class="answer">
<summary>Think about which way the sweep reads</summary>

The sweep reads forward, so it can stop exactly when it has seen a[0..r]. Sorting by left end works too, if you read backwards and keep the mark on the **earliest** copy. Either direction is fine as long as the sweep and the mark rule match.

</details>

**3. True or false, with a reason.**
The method needs the values to be small.

<details class="answer">
<summary>Where are values used?</summary>

False. Values are only keys in the map. The Fenwick tree is indexed by position, not by value.

</details>

**4. What does the map cost?**

<details class="answer">
<summary>Count operations per element</summary>

Each element does one search and one assignment, O(log d) each, where d is the number of distinct values. A hash map gives expected constant time but needs care against chosen inputs.

</details>

**5. Which technique fits?**
"For each range, count the values that appear exactly once", queries known in advance.

<details class="answer">
<summary>Track more than one copy per value</summary>

Offline by right end. Put +1 on the latest copy and −1 on the second latest copy. Then a value appearing once in [l, r] contributes 1, and a value appearing twice or more contributes 0.

</details>

**6. Explain it back.**
In three sentences, why is each value in [l, r] counted exactly once?

<details class="answer">
<summary>Start from the newest copy</summary>

Only the latest copy up to r is marked. A value present in [l, r] has its latest copy at or after that appearance, so inside the range. A value absent from [l, r] has its latest copy before l.

</details>

### Change one thing

Ask instead for the number of distinct values in [l, r] that are **at most x**. The questions are still known. Sweep r as before, but now you must count marks in a position range **and** a value range. That is two conditions, so one Fenwick tree over positions is not enough. Think of each mark as a point, position against value. You have just met a two-dimensional count, the subject of [[DS-10.06]].
