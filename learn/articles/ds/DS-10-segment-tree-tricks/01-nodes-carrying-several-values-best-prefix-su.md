---
id: DS-10.01
title: "Nodes carrying several values (best prefix, suffix, inside)"
level: L5
hard: false
prereqs: [DS-08.01, DS-08.02]
cues: ["longest run of free seats with updates", "longest block of equal values in a range", "best prefix, suffix and inside of a segment", "count matched brackets in a substring with updates", "what should a segment tree node store", "segment tree node with several fields"]
---
> [!story] The theatre row
> A theatre has one very long row of n seats. All evening, people book seats and cancel them. In between, the box office asks: "between seat l and seat r, what is the longest block of free seats next to each other?" A family wants to sit together, so only an unbroken block counts.
>
> Walking from l to r and counting the current block is easy. It costs up to n steps per question. With n = 2·10^5 seats and 2·10^5 messages, that can reach 4·10^10 steps.
>
> A segment tree from [[DS-08.01]] looks promising. But what number should a node hold? If each node holds "the longest free block inside me", can the parent work out its own number from its two children?

Try it before reading on. Take the seats `1101` on the left and `1101` on the right, where 1 means free. Each half says its longest block is 2. The whole row is `11011101`, and its longest block is 3. The parent cannot get 3 from 2 and 2. Something is missing from what the children report.

### The picture: two train carriages coupled together

> [!picture] Counting empty seats across a coupling
> Picture two train carriages that are about to be coupled. Each conductor has a small card about their own carriage. When the carriages join, a new conductor writes one card for the pair, looking only at the two old cards.
>
> What must a card say? The longest empty stretch **inside** the carriage must be there. But a stretch can also run through the coupling. To measure that one, the new conductor needs the empty stretch at the **back end** of the first carriage and at the **front end** of the second.
>
> | On the train | In the tree |
> |---|---|
> | A carriage | A node and its range of seats |
> | The conductor's card | The fields stored in the node |
> | Empty stretch at the front | `pre`, the free block starting at the left end |
> | Empty stretch at the back | `suf`, the free block ending at the right end |
> | Longest empty stretch anywhere | `best` |
> | Number of seats in the carriage | `len` |
> | Coupling two carriages and writing a new card | `merge(left, right)` |
>
> The picture has limits. They are listed under "Where the picture breaks".

![Two cards for the halves 1101 and 1101 join into one card; the block across the middle is 1 + 2 = 3](img/01.svg)

### The idea in plain words

Ask what the parent needs in order to answer. Put those things on the child's card. Then ask again, because the parent must now produce the same things for its own parent. Keep adding fields until the card can rebuild every one of its fields from two child cards. That is the whole design method.

For the theatre row, the walk goes like this.

1. The answer wanted is `best`.
2. A block may cross the middle. That needs `suf` of the left card and `pre` of the right card.
3. So cards need `pre` and `suf` too. Can a parent build its own `pre`? It is the left child's `pre`, unless the left child is completely free. Then the block carries on into the right child.
4. To test "completely free", compare `pre` with the number of seats. So the card needs `len`.
5. Can a parent build `len`? Yes, by adding. The card is closed.

A design is **closed** when every field on the parent card comes from fields on the two child cards. If one field needs something that no card has, add it and check again.

### A tiny example by hand

Take the eight seats `11011101`. A program built the tree and printed the top seven cards.

{{trace: DS-10/01.trace.md}}

Look at node 2, the left half `1101`. Its `pre` is 2, the two free seats at the front. Its `suf` is 1, the single free seat at the back. Its `best` is 2. Node 3 reads the same.

> [!pause] Predict the root
> Using only the rows for node 2 and node 3, write down the root's four fields. Then check the first row.
>
> <details class="answer">
> <summary>Which block runs through the middle?</summary>
>
> `len` = 4 + 4 = 8. `pre`: node 2 is not all free (2 is less than 4), so it stays 2. `suf`: node 3 is not all free, so it stays 1. `best`: the largest of 2, 2, and node 2's `suf` plus node 3's `pre`, which is 1 + 2 = 3. So the root reads 8, 2, 1, 3.
>
> </details>

### The precise version

Each node covers a block of neighbouring seats. Its card has four numbers. `len` is how many seats the block has. `pre` is the length of the longest all-free stretch that starts at the first seat. `suf` is the same for stretches that end at the last seat. `best` is the longest all-free stretch anywhere in the block.

A free seat has the card (1, 1, 1, 1). A booked seat has (1, 0, 0, 0). For a left card A and a right card B:

```pseudo
merge(A, B):
    C.len  ← A.len + B.len
    C.pre  ← A.len + B.pre   if A.pre = A.len   else A.pre
    C.suf  ← B.len + A.suf   if B.suf = B.len   else B.suf
    C.best ← max(A.best, B.best, A.suf + B.pre)
    return C
```

The card (0, 0, 0, 0) means "no seats". It is called the **identity**, because merging it with any card gives that card back. Check the `pre` line with A empty: `A.pre = A.len` holds, so `C.pre = 0 + B.pre`. With B empty, `C.pre` is either `A.len + 0` or `A.pre`, and both equal `A.pre`. The query below starts its two running cards at the identity.

### Why it works

**The reason in one breath:** every free block in a joined range lies in the left part, in the right part, or crosses the join, and a crossing block is a suffix of the left followed by a prefix of the right.

`best`**.** A free block inside the parent either stays left of the join, stays right, or uses seats on both sides. The first kind is at most `A.best`, the second at most `B.best`. The third kind splits at the join into a free stretch ending A and a free stretch starting B. They are at most `A.suf` and `B.pre`. All three candidates are real blocks, so their maximum is exactly right.

`pre`**.** A free stretch that starts at the parent's first seat either stops inside A, or uses all of A and continues into B. The second is possible only if every seat of A is free, which is the test `A.pre = A.len`. Then the longest one has `A.len + B.pre` seats. Otherwise it stops inside A, and its length is `A.pre`. `suf` is the mirror image.

**The whole tree.** Leaves are right by definition. Each inner node is right because its children are, by the three arguments above. So by going up one level at a time, every node is right. A question is answered by merging the few nodes that tile [l, r], from left to right. Merging is **associative**: gluing (A with B) then C describes the same stretch of seats as gluing A with (B then C). So the grouping the tree happens to use does not matter.

The order does matter. A must be the left piece. Seats are not reversible.

### What it costs

A merge does a fixed amount of work, so building takes O(n), and each update or question takes O(log n). The card has four integers, 16 bytes. The bottom-up tree below uses fewer than 4n cards, so for n = 2·10^5 it needs about 8 MB. All fields are at most n, so `int` is enough.

The general rule: the cost of the tree is the cost of one merge times what you already paid. Four fields or ten fields change the constant, not the shape.

### The code

This tree is the loop-based one from [[DS-08.05]], written so that any card type fits. It keeps separate left and right running cards because the order matters.

{{code: DS-10/tree.hpp region=tree}}

The card itself:

{{code: DS-10/cards.hpp region=run}}

And the program that handles the box office:

{{code: DS-10/01.cpp region=main}}

It was compared with a program that tries every block of every question, on 1,000 random rows of up to 20 seats and 4 hand-made inputs.

### Example problem E1: matched brackets in a stretch

**The statement.** A string of n brackets, each `(` or `)`. Messages either replace one bracket, or ask: in the substring from l to r, how many matched pairs can be formed? A pair is an opening bracket matched with a later closing bracket, and each bracket is used once. n and q are up to 2·10^5.

**First attempt.** Scan the substring with a counter of unclosed openers. That is O(n) per question.

**Design the card.** The answer wanted is the number of pairs. Can two pair counts be added? Not quite: an unmatched `(` on the left can pair with an unmatched `)` on the right. So the card needs to know what is left over on each side.

After matching everything possible inside a piece, what remains always looks like `)))((`. Some closers come first, then some openers. No `(` can stand before a `)` in the leftovers, or they would have matched. So two numbers describe the leftovers: `close` and `open`.

When A meets B, the openers of A pair with the closers of B. The number of new pairs is the smaller of `A.open` and `B.close`. The pair count itself need not be stored, because it equals (length − open − close) / 2.

{{code: DS-10/cards.hpp region=bracket}}

{{code: DS-10/01br.cpp region=main}}

**Trace one question.** For `(()` followed by `))(`: the left card has open 1, close 0. The right card has open 1, close 2. The join pairs min(1, 2) = 1. The result has open 0 + 1 = 1 and close 0 + 1 = 1. The length is 6, so the pairs are (6 − 1 − 1) / 2 = 2. You can confirm by hand: inside `(()` there is one pair, inside `))(` none, and one pair crosses the join.

This solution passed 1,000 random strings with replacements against a stack-based check.

**The same shape elsewhere.** The best-run sum of [[DS-08.02]] has the card total, prefix, suffix, best. The free-seat card has len, pre, suf, best. They are the same design: an answer inside, two answers touching the ends, and a fact about the whole piece.

### Where the picture breaks

- **A conductor could walk into the next carriage and look.** A merge may not. It sees two cards and nothing else. If a fact is not on a card, it is gone.
- **Carriages can be coupled either way round.** Cards cannot. The left piece must be passed first.
- **Some facts cannot be put on a small card.** "How many different values are in this range" needs to know which values. Two counts of 3 could mean 3, 4, 5 or 6 different values together. That question needs another method, shown in [[DS-10.03]].

### Mistakes and misconceptions

> [!watch] Keeping only the best block
> `max(A.best, B.best)` misses every crossing block. Smallest breaking row: `11`, where it answers 1 and the truth is 2.

> [!watch] Keeping only the crossing block
> Writing `best = A.suf + B.pre` forgets blocks that stay on one side. Smallest breaking row: `1000`, where the root answers 0 and the truth is 1.

> [!watch] A prefix that never crosses
> `pre = A.pre` always is wrong when A is all free. Smallest breaking row: `1111`, where the answer comes out 3 instead of 4.

> [!watch] Gluing the right-hand pieces backwards
> In the query, `right = merge(node, right)` is correct, because the new node lies to the **left** of what was gathered. Writing `merge(right, node)` mirrors part of the row. The loop walks inwards from both ends, so the two sides grow in opposite directions.

> [!watch] Pairing the wrong brackets
> `min(A.close, B.open)` matches a `)` with a later `(`. Smallest breaking string: `)(`, which then reports one pair instead of none.

> [!watch] Forgetting to halve
> length − open − close counts matched **letters**. For `()` that is 2, and the number of pairs is 1.

> [!watch] Adding fields without checking the merge
> A new field such as "number of longest blocks" is only useful if the parent can rebuild it. Write its merge line before you write any other code.

### Check yourself

**1. Compute a card.**
Write (len, pre, suf, best) for the seats `110111`.

<details class="answer">
<summary>Look at both ends first</summary>

(6, 2, 3, 3). The row starts with two free seats, ends with three, and no longer block exists.

</details>

**2. Merge by hand.**
A = (3, 3, 3, 3) and B = (5, 1, 0, 2). What is merge(A, B)?

<details class="answer">
<summary>Is the left piece completely free?</summary>

`len` 8. A is all free, so `pre` = 3 + 1 = 4. B is not all free, so `suf` = 0. `best` = max(3, 2, 3 + 1) = 4. The card is (8, 4, 0, 4).

</details>

**3. Find the missing field.**
You want the longest block of **equal** values in a range, not of free seats. What extra facts must a card hold?

<details class="answer">
<summary>When may two end blocks join?</summary>

A crossing block exists only when the last value of the left piece equals the first value of the right piece. The card must also hold its first value and its last value. `pre` extends across the join only if the left piece is one single block and those two values match.

</details>

**4. True or false, with a reason.**
Because `max` ignores order, merge(A, B) and merge(B, A) give the same `best`.

<details class="answer">
<summary>Which end of each card touches the other?</summary>

False. `best` includes `A.suf + B.pre`, which changes when the pieces are swapped. For A = `01` and B = `10`, merge(A, B) is `0110` with best 2, while merge(B, A) is `1001` with best 1.

</details>

**5. Explain the identity.**
Why does the card (0, 0, 0, 0) change nothing?

<details class="answer">
<summary>Try the test pre = len on it</summary>

It has length 0, so the "all free" test is true and the other piece's `pre` passes through unchanged. All its other fields are 0, so it adds nothing to `suf` or `best`.

</details>

**6. Design question.**
You want the number of positions i in [l, r − 1] with a[i] < a[i + 1]. What goes on the card?

<details class="answer">
<summary>One pair can straddle the join</summary>

The count inside, the first value and the last value. The parent's count is the two child counts, plus 1 if the left piece's last value is smaller than the right piece's first value. An empty card needs a flag, so that it adds no pair.

</details>

### Change one thing

Suppose the question is now "the longest block with **at most one** booked seat". Before reading on, try to list the fields. You need each of `pre`, `suf` and `best` twice: once with no booked seat and once with one. A crossing block then splits in two ways: the booked seat lies left of the join or right of it. The method is the same. Only the card grows.

Next, the same cards will steer a walk down the tree, to find **where** a block is rather than how long it is: [[DS-10.02]].
