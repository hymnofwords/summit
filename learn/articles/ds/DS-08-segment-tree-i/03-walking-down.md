---
id: DS-08.03
title: Walking down the tree
level: L4
hard: false
prereqs: [DS-08.01, DS-08.02, SRC-03]
cues: ["find the k-th one in a 0/1 array with updates", "position of the k-th free seat", "first element at least x at or after position p", "position of the minimum with a segment tree", "segment tree descent", "binary search on a segment tree in O(log n)", "where does the running total reach k", "first index with value >= x and updates"]
---
> [!story] The cinema booking desk
> A cinema row has n seats, numbered 0 to n − 1 from the aisle. Seats are booked and cancelled all evening. Now and then a customer phones and says: "give me the 4th free seat from the aisle", because they like that part of the row.
>
> Mark each seat 1 if it is free and 0 if it is booked. The 4th free seat is the first position where the running total of 1s reaches 4. Walking along the row and counting is O(n) per call.
>
> A sum tree from [[DS-08.01]] already counts the free seats in any range. So a first plan is binary search, as in [[SRC-03.03]]: the question "do seats 0 to r hold at least 4 free seats?" is monotone as r grows. Once it becomes yes, it stays yes. Search for its first yes, which may not exist. Each round asks the tree one sum question, O(log n), and there are about log₂ n rounds: O(log² n) per call. A program measured it on a row of 2·10^5 seats: on average 456 tree nodes visited per call.
>
> That works, but it is wasteful. The tree's boxes already split the row in half, then in quarters, and so on. The binary search ignores that and asks each sum question from the root again. This section walks **down** the tree instead, deciding at each box whether the answer is in its left or right half. That visits exactly one box per level. On the measured inputs it visited 19 boxes per call. For other row sizes and answers, the path can be one level shorter.

### The picture: asking the bosses from the top

> [!picture] Passing the question down the org chart
> Go back to the org chart of [[DS-08.01]], where every boss knows how many free seats their team holds. The chief gets the request "the 4th free seat". She does not walk the row. She asks her left director: "how many free seats in your team?" The answer is 3, which is not enough. So the 4th free seat is not in the left team. It must be in the right team, and since the left team used up 3 of the 4, it is the **1st** free seat of the right team. The chief passes the request "your 1st free seat" to the right director.
>
> The right director does the same with her own two reports, and so on down. Each boss asks one question, of the left report only, and passes a request down to exactly one report. The request reaches one person at the bottom: that is the seat.
>
> | In the office | In the segment tree |
> |---|---|
> | The request "the k-th free seat in your team" | Standing at a node with the number k |
> | "How many free seats in your team?", asked of the left report | Reading sum[left child] |
> | "Enough: it is in your team", passing the same request down | sum[left] ≥ k: go to the left child, k stays |
> | "Not enough: the right team gets the request, minus what the left team had" | sum[left] < k: k ← k − sum[left], go to the right child |
> | The person the request finally reaches | The leaf, whose index is the answer |
> | The chief checks first that the whole row has k free seats | The test sum[root] ≥ k |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

The tree already knows the answer to "how much is in my left half?" for every box. So instead of searching for the answer from outside, stand at the root and ask: is the answer in my left half or my right half? Go there, and ask again. Each step goes down one level, so the walk takes O(log n) steps. It is binary search, done inside the tree's own halves.

### A tiny example by hand: the 4th free seat

Eight seats, where 1 means free: 1 0 1 1 0 1 0 1. The free seats are 0, 2, 3, 5 and 7.

![The sum tree over 1 0 1 1 0 1 0 1 with the walk to the 4th free seat highlighted: root, node 3, node 6, leaf 13](img/kth-walk.svg)

The program logged each step of kth(4):

{{trace: DS-08/descend-kth.trace.md}}

Read it row by row.
1. At the root, the left half (seats 0 to 3) holds 3 free seats, fewer than 4. Skip it. Three of the four free seats we need are used up there, so we now want the 1st free seat of the right half.
2. At node 3 (seats 4 to 7), the left half (seats 4 and 5) holds 1 free seat, which is enough for k = 1. Go left; k stays 1.
3. At node 6 (seats 4 and 5), the left half (seat 4) holds 0, fewer than 1. Go right; k stays 1, because 1 − 0 = 1.
4. Leaf 13 is seat 5. The 4th free seat is seat 5.

> [!pause] Quick check
> Using the same tree, which boxes does kth(5) visit, and what does it return?
>
> <details class="answer">
> <summary>Answer</summary>
>
> At the root, 3 < 5: go right with k = 2. At node 3, its left half holds 1 < 2: go right with k = 1, to node 7 (seats 6 and 7). Its left half, seat 6, holds 0 < 1: go right to leaf 15, seat 7. The program returned 7, and the 5th free seat in 0, 2, 3, 5, 7 is indeed 7.
>
> </details>

### The precise version: the k-th one, or where a running total reaches k

**What it finds.** Let the non-empty array hold values that are all **at least 0**, and let k ≥ 1. The snippet assumes this positive rank; a caller that accepts arbitrary k should reject k ≤ 0 before using it. kth(k) is the smallest index i with a[0] + a[1] + … + a[i] ≥ k, or −1 if the whole array adds up to less than k. For an array of 0s and 1s, that is the position of the k-th 1. With bigger values, think of a[i] as the number of books on shelf i: kth(k) is the shelf that holds the k-th book.

**The walk.**
1. If sum[root] < k, return −1.
2. Stand at the root, which covers [0, n − 1].
3. While the current node is not a leaf, with children covering [lo, mid] and [mid + 1, hi]:
   - if sum[left child] ≥ k, go to the left child;
   - otherwise subtract sum[left child] from k and go to the right child.
4. Return the index of the leaf.

```pseudo
kth(k):
    if sum[1] < k: return −1
    node ← 1; lo ← 0; hi ← n − 1
    while lo < hi:
        mid ← lo + (hi − lo) / 2
        if sum[2·node] ≥ k: node ← 2·node; hi ← mid
        else: k ← k − sum[2·node]; node ← 2·node + 1; lo ← mid + 1
    return lo
```

There is no recursion and no backtracking: one box per level, then stop.

### Why the k-th walk is right

**The reason in one breath:** at every step the answer is still inside the current box, and k says how far into that box it is, so the box shrinks to a single element that must be the answer.

**What is being proved.** If all values are at least 0 and sum[root] ≥ k ≥ 1, the walk returns the smallest i whose running total from index 0 reaches k.

**The invariant.** At every node [lo, hi] the walk stands on, with the current k:
- the answer i lies in [lo, hi];
- 1 ≤ k ≤ sum of a[lo..hi];
- the answer is the first index in [lo, hi] where the running total **counted from lo** reaches k.

**At the start** this holds at the root: the range is everything, k ≥ 1, the test in step 1 gives k ≤ sum[root], and "counted from 0" is the original question.

**Each step keeps it.**
- If sum[left] ≥ k: the running total counted from lo grows, or stays level, as it moves right, because no value is negative. By the end of the left half it equals sum[left], which is at least k. So it first reaches k inside the left half. Going left keeps all three facts true, with the same k.
- If sum[left] < k: at the end of the left half the running total is only sum[left], so it has not reached k anywhere in the left half (it never went higher than its final value). The answer is in the right half. Counted from mid + 1, the running total there must reach k − sum[left], which is at least 1 and at most the right half's sum, because k ≤ sum[left] + sum[right]. So the invariant holds at the right child with the new k.

**At the end** the range is one index, which by the invariant is the answer.

**Where "at least 0" is used.** Twice: "the running total never falls, so it reaches sum[left] at the end" and "it never went higher than its final value". With negative values both fail. For the array {1, −1}, the running total is 1 at index 0, so kth(1) = 0, but the whole sum is 0 < 1 and the walk returns −1. The program's search found exactly this as the smallest breaking case.

**A check on the tiny example.** At the root k = 4 and the answer, seat 5, lies in [0, 7]. After the first step, k = 1 and the answer lies in [4, 7], where it is the first free seat. After the next two steps, the range is [5, 5] and k = 1 ≤ a[5] = 1.

### A second walk: where is the minimum?

Laaksonen's book shows the same kind of walk for a minimum tree [[book:CPH:102|(p. 92 printed)]], [[book:GCP:147|(p. 135 printed)]]: to find **where** the smallest value of the array is, start at the root and go to a child whose minimum equals the root's minimum. Prefer the left child when both qualify, and you get the first position of the minimum.

On the sales 4 7 2 9 5 1 8 3 from [[DS-08.01]], the program logged:

{{trace: DS-08/descend-minpos.trace.md}}

The root's minimum is 1. The left half's minimum is 2, so the 1 is on the right. In node 3, the left child's minimum equals 1: go left. In node 6, the left child holds 5: go right, to index 5. One box per level again.

### A third walk: the first value of at least x, from position p

**The question.** first(x, p) = the smallest index i ≥ p with a[i] ≥ x, or −1. This needs a maximum tree: a box can contain a value of at least x exactly when its maximum is at least x.

**Why this walk is different.** If the question were only "the first value of at least x" (p = 0), the walk would be like the minimum walk: go left if the left half's maximum is at least x, otherwise right. The starting position p spoils that. A left half may have a big enough value, but only **before** p, where it does not count. Then the walk must give up on it and try the right half after all.

**The walk, written recursively.** At a box covering [lo, hi]:
1. If the whole box lies before p (hi < p), or its maximum is below x, return −1. Nothing here can be the answer.
2. If the box is a leaf, it passed both tests, so return its index.
3. Otherwise try the left half. If it found something, return that: it is the smallest answer, because every index in the left half is smaller than every index in the right half.
4. Only if the left half found nothing, try the right half.

**A tiny example.** a = 26 18 21 19 17 24 20 25, and the question first(24, from 1).

![A maximum tree over 26 18 21 19 17 24 20 25. The search goes down the left side, rejects leaves 8 and 9 and node 5, then goes down the right side, rejects leaf 12 and finds leaf 13](img/first-walk.svg)

{{trace: DS-08/descend-first.trace.md}}

This is the step that surprises people, so follow the visits slowly. The root's maximum, 26, passes. So does node 2's, and node 4's. But that 26 is a[0], and a[0] lies before p = 1. Leaf 8 is rejected at once as "before p". Leaf 9 holds 18 < 24. So node 4 found nothing, and the walk comes back up. Node 5's maximum is 21 < 24, so it is rejected without going inside. The whole left half of the row found nothing. On the right side, node 3 and node 6 pass, leaf 12 (17) fails, and leaf 13 holds 24: found, index 5.

### Why the third walk is right, and why it is fast

**Correct.** By induction on the height of the box. For a leaf, the two tests say exactly whether its index is a valid answer. For a bigger box, every valid answer in it lies in the left half or the right half, and all left ones come before all right ones. So the smallest valid answer in the box is the smallest valid answer of the left half, if one exists, and otherwise the smallest of the right half. By the induction hypothesis, the two recursive calls return exactly those.

**Fast: O(log n).** The worry is the backtracking: the walk can go into a box, find nothing and come back. Here is why that cannot happen often.
1. A box that lies entirely at or after p and passes the maximum test really contains a valid answer. Inside it, the walk never comes back empty-handed: at each level it either goes left into a half that passes the test, or rejects the left half at once and goes right. So it costs at most two visits per level, and then the whole search ends.
2. So the only boxes the walk can enter and leave empty-handed are boxes that contain p together with indices before p. Their ranges all contain p, so there is at most one per level: they form the single path from the root down to p.
3. Every other box the walk touches is rejected at once by one of the tests, and each of those is a child of a box from points 1 or 2.

Putting it together, only a few boxes per level are touched, so the walk is O(log n). On a row of 2·10^5 random values with 2·10^5 random questions, the program measured at most 53 visits for any one question:

{{trace: DS-08/descend-visits.trace.md}}

The last two rows show what the maximum test is worth. Without it, the walk could only reject boxes by position, and when nothing after p is big enough it touches every box after p: 399,999 visits for one question, where the version with both tests rejected the root at once.

### What it costs

| Walk | Time | Tree needed |
|---|---|---|
| kth(k): where the running total reaches k | O(log n), one box per level | sum tree, values at least 0 |
| Position of the minimum | O(log n), one box per level | minimum tree |
| first(x, p): first value of at least x from p | O(log n), a few boxes per level | maximum tree |
| Binary search on r with a sum question each round | O(log² n) | sum tree |

Each walk adds nothing to the memory of the tree. The O(log² n) method is correct. At the measured average of 456 visits, 2·10^5 questions would make about 9·10^7 box visits. Whether that fits the time limit depends on the implementation and judge. But the walk is about 24 times less work on the measured row, and its code is no longer. When the tree is already there, walk down.

### The code

**Teaching version.** One tree keeps three numbers per box: the sum, the maximum and the minimum. Building and updating are as in [[DS-08.01]], with a small `pull` that recomputes all three. The k-th walk:

{{code: DS-08/descend.teach.cpp region=kth}}

- `node`, `lo` and `hi` together say where we stand; each step moves all three down one level.
- `k -= sum[2 * node];` is the line people forget. Without it, the walk looks for the k-th unit inside the right half, when only k − sum[left] are left to find there.

The minimum walk:

{{code: DS-08/descend.teach.cpp region=minpos}}

The first-from-p walk:

{{code: DS-08/descend.teach.cpp region=first}}

- The first line holds both tests. Removing the maximum test still gives right answers, but the walk can become O(n), as the measurements showed.
- The left call comes first and the right call runs only when the left one returned −1. That order is what makes the answer the **smallest** valid index.

**Contest version.** All three walks on one struct:

{{code: DS-08/descend.contest.cpp region=snippet}}

Both versions were checked on 1,000 random arrays of up to 30 elements with up to 40 mixed corrections and questions, and on 6 hand-made inputs, against a program that scans from the left. The arrays were of three kinds: 0s and 1s, small values with many ties, and values up to 10^9 with k up to 3.1·10^10.

### Example problem E1: The car park

**The statement.** A car park has one long row of n spots, numbered 0 to n − 1 along the driving lane. Pipes run under the ceiling, so spot i only fits cars up to height h[i] centimetres. Messages arrive in order, with n and q up to 2·10^5:
- "arrive x p": a car of height x enters the lane at spot p, so it can only use spots p, p + 1, and so on. It takes the first **free** spot from p onwards whose clearance is at least x. Print the spot, or −1 if there is none, in which case the car leaves.
- "leave i": the car in spot i leaves, and the spot is free again.

**First thought.** Scan from p for each car: O(n) per message, up to 4·10^10 steps for 2·10^5 messages.

**Second thought: what is being searched?** "The first spot at or after p that is free and tall enough." If a taken spot counted as clearance 0, "free and tall enough" would become "value at least x", because every car is at least 1 cm tall. That is exactly first(x, p) on a maximum tree.

**Third thought: what changes?** A car parking sets one spot's value to 0, and a car leaving sets it back to the original clearance. Both are point updates. Keep the original clearances in a separate vector so that "leave" knows what to restore.

**The solution.** A maximum tree with the third walk:

{{code: DS-08/parking.teach.cpp region=tree}}

and the message loop:

{{code: DS-08/parking.teach.cpp region=messages}}

**A run.** The program was given 8 spots with clearances 260 180 210 190 170 240 200 250 and these messages:

| Message | Answer | Why |
|---|---:|---|
| arrive 240 1 | 5 | spots 1 to 4 are too low; spot 0 is behind the car |
| arrive 240 1 | 7 | spot 5 is now taken; spot 7 has 250 |
| arrive 240 1 | −1 | no free spot from 1 on is 240 tall |
| arrive 175 0 | 0 | spot 0 has 260 |
| arrive 175 0 | 1 | spot 0 is taken; spot 1 has 180 |
| leave 5 | | spot 5 is free again |
| arrive 230 6 | −1 | spot 6 has 200, spot 7 is taken |
| arrive 230 0 | 5 | the first tall-enough free spot is 5 again |
| arrive 300 0 | −1 | no spot is that tall |

It was checked against a version that scans the spots, on 1,000 random car parks with up to 40 messages and on 3 hand-made ones.

**Cost.** Each message is one walk and at most one update, both O(log n). For 2·10^5 messages that is a few million steps.

**The lesson.** "Taken" became "a value that never passes the test". Many search problems become a walk once you choose the tree's values so that the yes/no question about one element becomes "is the value at least x?".

### Where the picture breaks

- **A real boss could ask both reports at once.** The walk asks only the left one, on purpose. For "the first" or "the k-th from the aisle", the left side must be settled before the right side is even considered.
- **A real request does not come back.** In the k-th walk it never does. But in the first-from-p walk, a box can say "my maximum is big enough", get the request, and later report "nothing after p here". The picture has no word for this backtracking, and it is the part that needs the extra proof above.
- **A real boss counts seats only.** The tree's walk works with any number that a box can report and that tells you which half to enter: a sum, a minimum, a maximum. The picture's "how many free seats" is only one of them.

### Mistakes and misconceptions

The program behind this table tried every small array, shortest first, with every question, until each wrong walk disagreed with a scan from the left. The control row runs the walks of the teaching code on every array of up to 6 values from 0 to 3, and finds nothing.

{{trace: DS-08/descend-mistakes.trace.md}}

> [!watch] Going right without subtracting the left half
> The walk then looks for the k-th unit of the right half, not the (k − sum[left])-th. Smallest breaking case, from the table: {0, 1, 1, 0} and kth(2), where the wrong walk says 3 and the answer is 2. Always `k -= sum[left]` before going right.

> [!watch] Not checking that the whole array reaches k
> Without the first test, the walk still ends at some leaf, usually the last one. Smallest breaking case: {0} and kth(1), where the walk says 0 instead of −1. Test sum[root] ≥ k first.

> [!watch] Walking for the k-th unit when values can be negative
> The walk needs a running total that never falls. Smallest breaking case: {1, −1} and kth(1): the answer is index 0, but the walk says −1 because the whole sum is 0. With negative values, store each range's total and its largest non-empty prefix sum, using the merge from [[DS-08.02]]. Given a target k, go left when the left maximum prefix reaches k. Otherwise subtract the entire left total and go right. Test the root's maximum prefix first to detect failure. This keeps point updates and searches logarithmic even with negative values. Another option is a maximum tree over the prefix sums themselves, with range updates (DS-09) when the original array changes.

> [!watch] Trying the right half first
> The walk then finds the **last** valid index, not the first. Smallest breaking case: {0, 0} and first(0, from 0), where it says 1 instead of 0. For "first", always left before right; for "last", the mirror image.

> [!watch] Rejecting a box whose maximum equals x
> Writing `mx[k] <= x` for "nothing big enough" turns "at least x" into "more than x". Smallest breaking case: {0} and first(0, from 0), where it says −1 instead of 0. Read the statement: "at least" is `<` in the rejection test, "more than" is `<=`.

> [!watch] Choosing one child and never coming back
> Going into the left half because its maximum passes, and returning whatever it finds, ignores that the big value may sit before p. Smallest breaking case: {1, 0, 1} and first(1, from 1). The left half's maximum, 1, is a[0], before p; the walk returns −1, but index 2 is the answer. When the left half returns −1, try the right half.

> [!watch] Leaving out the maximum test
> Rejecting boxes only by position still gives right answers, so tests pass on small inputs. But when nothing after p is big enough, the walk visits every box after p. On 2·10^5 elements one such question took 399,999 visits instead of 1. Keep both tests in the first line.

> [!watch] Going right on a tie in the minimum walk
> Going to the right child whenever its minimum equals the node's finds the **last** position of the minimum. Smallest breaking case: {0, 0}, where it says 1 instead of 0. Prefer the left child on a tie.

### Check yourself

**1. Predict the output.**
In the seat example 1 0 1 1 0 1 0 1, seat 4 is cancelled, so it becomes free (1). What does kth(4) return now?

<details class="answer">
<summary>Answer</summary>

4. The free seats are now 0, 2, 3, 4, 5, 7. The walk: the root's left half holds 3 < 4, so go right with k = 1; node 3's left half (seats 4 and 5) now holds 2 ≥ 1, go left; node 6's left half (seat 4) holds 1 ≥ 1, go left to seat 4. The program printed 4.

</details>

**2. Compute by hand.**
Five shelves hold 0, 3, 0, 1, 2 books. On which shelf is the 4th book, and on which the 7th?

<details class="answer">
<summary>Answer</summary>

The running totals are 0, 3, 3, 4, 6. The 4th book is on shelf 3, where the total first reaches 4. There are only 6 books, so kth(7) = −1. The program printed 3 and −1, and kth(6) gave shelf 4.

</details>

**3. True or false, with a reason.**
The k-th walk works on any array of integers.

<details class="answer">
<summary>Answer</summary>

False. It needs values of at least 0, so that the running total never falls. For {1, −1}, kth(1) should be 0, but the walk returns −1 because the whole sum is 0.

</details>

**4. Find the bug.**
A first-from-p walk goes left whenever the left half's maximum is at least x and the left half reaches p, and returns the left result directly. Find a small input where it fails.

<details class="answer">
<summary>Answer</summary>

{1, 0, 1} with first(1, from 1). The left half [0, 1] has maximum 1, from a[0], which is before p. The walk goes in, finds nothing, and returns −1, but a[2] = 1 is a valid answer. The fix: if the left half returns −1, try the right half.

</details>

**5. Which technique fits?**
A program keeps a multiset of whole numbers from 0 to 10^6. It gets 2·10^5 messages: "add v", "remove v" and "what is the median now?". Which walk answers the median, and on what tree?

<details class="answer">
<summary>Answer</summary>

Build a sum tree over the **values** 0 to 10^6, where position v holds how many copies of v are in the multiset. Adding or removing v is a point update. For a non-empty multiset, the lower median of s elements is the ((s + 1) / 2)-th smallest, using integer division. That is kth((s + 1) / 2) on this tree. For an even count, some problems require the upper median or the mean of the two middle values. Check the definition and handle an empty multiset separately. A tree whose positions are values is the subject of [[DS-08.04]].

</details>

**6. Explain it back.**
In three sentences, explain why the k-th walk never comes back up, but the first-from-p walk sometimes does.

<details class="answer">
<summary>Answer</summary>

In the k-th walk, sum[left] tells you for sure which half holds the answer, so one look decides and the walk never needs to come back. In the first-from-p walk, a big enough maximum only says that some value in the half is big enough, and that value may lie before p, so going in can turn out to be useless. That can only happen in boxes that contain p and indices before it, and there is one such box per level, so the coming back costs only O(log n) in total.

</details>

**7. What changes if …**
… you need the **last** index i ≤ p with a[i] ≥ x?

<details class="answer">
<summary>Answer</summary>

Mirror everything. Reject a box if it lies entirely after p (lo > p) or its maximum is below x, and try the right half first, going left only if the right half found nothing. The proof and the O(log n) cost carry over unchanged, with "after p" in place of "before p".

</details>

### Variants and next steps

- **The k-th zero, or the k-th of anything.** Store 1 where the property holds and 0 elsewhere, and walk for the k-th 1. "The k-th booked seat" is the k-th 1 of the reversed marks.
- **First in a window [l, r].** Add "or lo > r" to the rejection test of first(x, p). The cost stays O(log n) by the same argument, with one more path, the one down to r.
- **First value at most x.** Use a minimum tree and the test "minimum above x".
- **A tree over values.** When the positions of the tree are values instead of indices, kth(k) finds the k-th smallest value in a multiset. That is how [[DS-08.04]] counts with trees.
- **Walking in other trees.** The Fenwick tree (DS-07) has its own walk for the k-th unit, in O(log n) with a loop over powers of two. The bottom-up tree of [[DS-08.05]] can walk too, but its leaves are not always on one level when n is not a power of two, so the usual fix is to pad n up to a power of two first.
