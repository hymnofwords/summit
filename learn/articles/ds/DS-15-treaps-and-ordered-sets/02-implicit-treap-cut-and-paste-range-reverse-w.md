---
id: DS-15.02
title: "Implicit treap (cut and paste, range reverse with a lazy flag, range sums)"
level: L6
hard: true
prereqs: [DS-15.01, DS-09.01]
cues: ["implicit treap", "reverse a subarray many times", "cut a block and paste it elsewhere", "insert and delete in the middle of an array", "range sum with reversals", "sequence treap", "split by size", "lazy reverse flag", "rope"]
---

> [!story] The dance line
> A choreographer has 200,000 dancers in one line, each with a number on their shirt. She shouts orders such as "positions 3,000 to 90,000, turn the block around" or "move that block to the front". Between orders she asks for the total of the numbers from one position to another.
>
> In a `vector`, turning a block of 87,000 dancers moves 87,000 people. With 200,000 orders that is around 10^10 moves. A segment tree from [[DS-08.01]] is no help, because its positions are fixed when you build it.

What if no dancer ever stored a position, so that nothing needs renumbering?

### The picture: carriages on a train

> [!picture] A train you uncouple and recouple
> Think of a goods train. To move five carriages to the front, you uncouple before them and after them, then couple the three lengths in a new order. You never repaint a carriage number, because carriages have no numbers. "The 40th carriage" is found by counting.
>
> | On the siding | In the implicit treap |
> |---|---|
> | a carriage and its load | a node and its value |
> | its place from the engine | the number of nodes before it, never stored |
> | uncoupling after `k` carriages | `split(root, k)` |
> | coupling two lengths | `merge(a, b)` |
> | the painted count on a group of carriages | `size` of a subtree |
>
> **Where the picture breaks:** a real train is a chain, so finding carriage 40 means walking 40 couplings. The treap arranges the carriages as a tree, so counting takes about `log n` steps.

The treap of [[DS-15.01]] ordered nodes by key. Now the order is **the sequence itself**. A node's position is implied by what lies to its left. That is why it is called an **implicit** treap: the key exists only as a count.

> [!picture] A second note on the org chart
> Remember the sticky notes of [[DS-09.01]]: a manager writes "+5 to everyone under me" and passes it down later. Here the note says "swap your two teams, and tell them to do the same".
>
> | In the office | In the program |
> |---|---|
> | a manager's team, left and right | the two subtrees |
> | the note on the door | the `flip` flag |
> | passing the note down before looking inside | `push(v)` |
> | two notes on one door cancel | toggling the flag twice |
> | the team total | `sum`, which reversing cannot change |
>
> **Where the picture breaks:** an org chart never changes its shape. A treap is cut and re-joined, so a note must be passed down **before** a node changes parents or children.

![A row cut into three pieces, the middle piece flagged, then glued so that positions 1 to 4 read backwards.](img/02.svg)

### The idea in plain words

Split by **how many** items you want on the left, not by a key. To act on a block, cut it out with two splits, do the work on its root, and glue the three pieces back. Reversal is a flag on that root. A range sum is a number already stored there.

### A tiny example by hand

> [!pause] Predict first
> The line is `5 8 2 9 4 7`. After reversing positions 1 to 4 (counting from 0), what does it read?
>
> <details class="answer">
> <summary>Keep the ends still</summary>
>
> Positions 1 to 4 hold `8 2 9 4`. Backwards that is `4 9 2 8`, so the line is `5 4 9 2 8 7`.
>
> </details>

{{trace: DS-15/02.trace.md}}

The first table finds the 5th item. At the root, three items lie on the left, so four items come before the right side. We skip them and reduce the count. The second table is a whole reversal. The sum of the middle piece stays 23 before and after.

### The precise version

The sequence is the in-order walk of the tree: left side, node, right side. Positions are 0-indexed, and ranges `[l, r]` include both ends.

```pseudo
split(v, k):                    returns (first k items, the rest)
    if v is empty: return (empty, empty)
    push(v)
    if size(left(v)) < k:       v belongs to the first part
        (a, b) = split(right(v), k - size(left(v)) - 1)
        right(v) = a; recompute v; return (v, b)
    else:
        (a, b) = split(left(v), k)
        left(v) = b; recompute v; return (a, v)

act on [l, r]:
    (A, rest) = split(root, l)
    (M, C)    = split(rest, r - l + 1)
    work on the root of M
    root = merge(merge(A, M), C)
```

`merge` is the same as before, plus a `push` on whichever root wins. Note the second split: it works on `rest`, so it takes the **length** of the block, not `r`.

### Why it works

> [!why] A flag describes the whole subtree without touching it
> Reversing a sequence means: reverse the left part, reverse the right part, and swap them. The flag stores that sentence for later.

**What must stay true.** For every node, `size` and `sum` describe its subtree correctly. Its true sequence is what you get after applying all flags on the path from the root.

**Push keeps it true.** `push(v)` swaps the two children and toggles the flag on each. The meaning is the same sentence, moved one level down. The sum and size of `v` do not depend on order, so they stay right.

**Split is safe.** It pushes `v` before reading `size(left(v))`. After the push, "left" really means earlier in the sequence. Counting is then the same as in [[DS-15.01]], with sizes in place of keys.

**Merge is safe.** It pushes a root before hanging something under it. Without that, the new child would later be reversed with the old ones, although it was never part of the block.

**Check.** In the trace, the middle piece was flagged and then read as `4 9 2 8`. Its sum stayed 23.

> [!pause] One quick question
> A node has a pending flag. Is its stored `sum` wrong?
>
> <details class="answer">
> <summary>Does order change a total?</summary>
>
> No. Reversing moves values around inside the subtree. The total is the same, so no update is owed.
>
> </details>

### What it costs

Each operation is two splits and two merges along paths of expected length `O(log n)`. Building by repeated `merge` is `O(n log n)`. A node holds a value, a sum, a priority, a size, two links and a flag: 40 bytes here. For 200,000 items that is 8 MB.

The values can be large. A sum of 200,000 values of size 10^9 is 2 · 10^14, so `sum` must be a 64-bit integer.

### The code

{{code: DS-15/seq.hpp region=node}}

{{code: DS-15/seq.hpp region=push}}

`push` does nothing to an empty node or an unflagged one. It never changes `sum` or `size`.

{{code: DS-15/seq.hpp region=split-merge}}

{{code: DS-15/seq.hpp region=ops}}

`with_range` cuts out a block, hands its root to a small function, and glues the pieces back. `reverse` toggles the flag. `sum` reads one field. `move` cuts the block, joins what is left, then splits again at the target. The target index counts in the sequence **without** the block.

### Example problem E1: the music queue

> A player holds `n` songs with lengths in seconds. Commands: move the block of songs `l..r` to start at position `p` of the remaining list; reverse a block; print the total length of a block. Up to 200,000 commands.

Positions change with every command, so an index into an array goes stale at once. An implicit treap holds the songs in order.

Songs `30 45 20 60 15`. Move positions 3 to 4, the songs `60 15`, to the front: `60 15 30 45 20`. Reverse positions 1 to 3: `60 45 30 15 20`. The total of positions 0 to 2 is 135. Each command is a few splits and merges, each along a path of a few dozen nodes. The whole run stays well within a second.

### A second example: cutting a deck

Cutting a deck of `n` cards at `k` sends the top `k` cards to the bottom. With a treap it is `split(root, k)`, then `merge(second, first)`. No card moves. The same two lines rotate any array.

### Variant: adding to a whole block

To add `d` to every value in a block, keep a second lazy value, exactly as in [[DS-09.01]]. The node's own value, sum and minimum change at once, and `d` is owed to the children. [[DS-15.06]] shows the finished structure with both notes.

### Variant: walking to one item

Reading item `k` needs no split. Walk down as in the first table, pushing flags as you go. It is the same walk as `kth` in [[DS-15.05]].

### Where the picture breaks

A train keeps its carriages in one physical line. In the treap, neighbours in the sequence may be far apart in memory and in the tree. And the reverse note is passed down only when someone visits. A carriage deep inside can be "backwards" for a long time.

### Mistakes and misconceptions

> [!watch] No push in split
> Values 1 to 5, reverse everything, then ask for the sum of positions 0 to 1. The answer is 9, and the line reads `5 4 3 2 1`. Without the push in `split`, the program printed 3 and the line `1 2 5 4 3`.

> [!watch] No push in merge
> Values 1 to 6, reverse positions 1 to 2. The answer reads `132456`. Without the pushes in `merge` it read `321456`. A child was hung under a flagged node and got reversed with it.

> [!watch] Push forgets the children
> Reversing `1 2 3 4 5` then gives `5 4 1 2 3`. The swap happened at one level only. The note must travel down.

> [!watch] Using r where a length is needed
> Ask for the sum of positions 1 to 3 of `1 2 3 4 5`. Right: 9. Splitting the rest at `r + 1` gives 14. Splitting it at `r - l` gives 5.

> [!watch] Gluing in the wrong order
> Ask for a sum, then delete position 0. Merging the block before the front part leaves `3 1 4 5` instead of `2 3 4 5`. The sum was right, but the sequence had silently changed.

> [!watch] Sum without the node's own value
> With `1 2 3`, the sum printed 0 instead of 6. Recompute `sum` as own value plus both sides.

> [!watch] Printing without push
> After reversing `1 2 3 4 5`, a print that walks left, node, right without pushing shows `1 2 3 4 5`. The reversal is only recorded in flags.

> [!booknote] Setting the flag or toggling it
> Writing `flip = true` in place of toggling is a real mistake in general. In this code it happens not to show. Every root that `split` returns has just been pushed, so its flag is false. Reversing an unsplit root twice with `= true` does leave the line backwards. Toggle anyway.

> [!booknote] The book's version
> [[book:GCP:284|GCP §15.3.3]] describes reversal by a lazy swap, and keeps sums or minima per node. Its `split` returns the two parts through reference arguments. This article returns a pair instead.

### Check yourself

**1. Compute.** After `split(root, 0)`, what are the two parts?

<details class="answer">
<summary>Take nothing</summary>

An empty first part, and the whole sequence as the second.

</details>

**2. What changes if** you flag a root twice?

<details class="answer">
<summary>Two backwards make?</summary>

The flag returns to false. The sequence is unchanged, and no work was done below.

</details>

**3. Find the bug.** `sum(l, r)` splits, reads the sum and returns at once.

<details class="answer">
<summary>Where did the pieces go?</summary>

The three pieces are never merged. `root` still points to one of the old nodes, so most of the sequence is lost.

</details>

**4. Predict.** Values `4 1 3`. Move positions 0 to 0 so that the block starts at position 2 of the rest.

<details class="answer">
<summary>The rest has two items</summary>

The rest is `1 3`. Position 2 is its end, so the result is `1 3 4`.

</details>

**5. Explain it back.** Why does reversal never change `size`?

<details class="answer">
<summary>Same members</summary>

It reorders the items of a subtree. The set of nodes in the subtree is the same.

</details>

**6. Which technique?** Range sums and point updates on a fixed array.

<details class="answer">
<summary>Does anything move?</summary>

No. A Fenwick tree ([[DS-07.02]]) or a segment tree is smaller and faster.

</details>

**7. True or false.** The treap's priorities must change when a block moves.

<details class="answer">
<summary>Tickets belong to nodes</summary>

False. Each node keeps its ticket for life. `merge` uses the tickets to decide who goes on top.

</details>

### Change one thing

Ask for the **minimum** of a block in place of its sum. Add a field `low` and recompute it in `pull` from the value and both children. Set the empty node's `low` to the largest possible number. Reversal still costs nothing. Now ask for "the sum of values at even positions". Reversal can swap even and odd positions, so each node must keep both sums, and `push` must swap them when the subtree's size is even.

**Book shelf for this lesson.** [[book:GCP:284|GCP §15.3, additional techniques (p. 281 printed)]] · [[book:CLRS:640|CLRS §17.2, how to augment (PDF 640)]].
