---
id: DS-09.01
title: "Delaying updates until they are needed"
level: L5
hard: false
prereqs: [DS-08]
cues: ["add a value to every element in a range", "range update and range query", "updates on whole segments", "lazy propagation", "why is updating each element too slow"]
---

> [!story] The bonus season
> The sales office from the segment tree lesson is back. Eight salespeople sit at desks 0 to 7, with sales of 4, 7, 2, 9, 5, 1, 8 and 3. A new kind of message arrives: "add 5 to everyone from desk 2 to desk 6". Another might say "add 1 to desks 0 to 99,999".
>
> Your segment tree from [[DS-08.01]] can change one desk in O(log n). So the first attempt is to call it once per desk. A message covering n desks now costs n updates, about n·log n steps. That is worse than a plain array, which costs n.
>
> With 200,000 desks and 200,000 messages, even the plain array may need 4·10^10 steps. A test on this machine ran 20,000 mixed messages with the plain loops in 0.32 seconds, and the method of this lesson in 0.015 seconds. Ten times more messages would take the plain loops about three seconds.

The question is where the time goes. A range message touches many desks, but you rarely ask about all of them straight away. Most of that work is done for answers nobody reads. This lesson stops doing it early. It does the work when a question forces you to.

### The picture: sticky notes on the org chart

> [!picture] A manager's sticky note
> In the segment tree the office is an org chart. Every boss looks after a block of neighbouring desks. Now head office says: "add 5 to desks 2 to 6". You could visit each of the five desks. Instead, you find the few bosses whose whole teams are inside that block, and you stick a note on each boss's door: "+5 for everyone under me". Then you leave.
>
> Nobody under them is told. If a question later walks into that team, the boss hands copies of the note to the two people directly below, then tears the note up. The news travels down one step, only when someone needs to look inside.
>
> | In the office | In the lazy tree |
> |---|---|
> | A boss whose whole team is inside the block | A node whose range is fully covered by the update |
> | The sticky note "+5" | A lazy tag (also called a pending update) stored on the node |
> | Leaving without telling the team | Stopping the recursion at that node |
> | A question that must look inside the team | A query or update that only partly overlaps the node |
> | Handing copies to the two direct reports | The `push` operation: move the tag to the two children |
> | Tearing up the note | Resetting the tag to "nothing" |
> | Two notes on the same door, "+5" and "+2" | Combined into one note "+7" |

**Where the picture breaks.** A real note is read once and forgotten. A tag is also a promise about numbers: the node that holds it must already report the right total, even though its team has not heard. A real office would not keep its boss's notebook correct while the workers are wrong. The tree does, and most of the lesson is about keeping that promise.

### Three steps to the idea

This is the part most people find confusing the first time, so take it in three small stages.

### Stage 1: a range is a few nodes

In a segment tree, any range [l, r] splits into at most about two whole nodes per level. You saw this in [[DS-08.01]]. For desks 2 to 6 the whole nodes are three: the node for desks 2 to 3, the node for desks 4 to 5, and the leaf for desk 6. Their blocks sit side by side with no gap and no overlap.

So a range update can be written down on three nodes instead of five desks. On 200,000 desks, a range of 100,000 desks still needs only about 30 nodes.

> [!pause] Recap: a range is the union of a few disjoint nodes
> Which nodes cover desks 0 to 5 in the same tree?

<details class="answer">
<summary>Answer</summary>

The node for desks 0 to 3 and the node for desks 4 to 5. Two nodes.

</details>

### Stage 2: write the note and read it on the way down

For now, ask only about single desks. Each node gets one extra number, its note, starting at 0. To add v to [l, r], walk as a range query walks. At a node fully inside the range, add v to its note and stop. At a node partly inside, go to both children. At a node outside, stop.

To read desk i, walk from the root to its leaf. Add up every note you pass. The desk's starting value plus that total is the current value. No note ever moves.

![Adding 5 to desks 2 to 6 leaves a +5 note on three nodes: desks 2..3, desks 4..5 and desk 6.](img/01.svg)

The program below is exactly that. It was run on the eight sales with the message add 5 to [2, 6].

{{code: DS-09/lazy_point.hpp region=tags}}

{{trace: DS-09/01.trace.md}}

Look at desk 6. It starts with 8 and passes one note, the one on its own leaf, so it now holds 13. Desk 7 passes no note and stays at 3. Desk 3 picks up the note from the node above it and becomes 14.

This version is short and fast. It costs O(log n) per message and per read. But it only answers single desks. The next stage asks for the total of a range.

### Stage 3: keep the totals right, and push before you look

A range question uses the stored sums. After add(2, 6, 5), the node for desks 2 to 3 must report 2 + 9 + 10 = 21, not 11. A note sitting beside an old sum is useless to it.

So we make a rule. **A node's own total already includes its own note.** When you write a note of +v on a node covering len desks, you also add v·len to its total at once. The note means "my children still owe this". Ancestors of the node recompute their totals from their children on the way back up, so they stay right too.

Now any question that only needs a node's total can use it directly. A question that needs to go **inside** a node must first hand the note to the two children. This step is called `push`.

> [!pause] Recap: sum is current, note is owed to the children
> A node covering 4 desks has sum 22 and receives +3. What are its new sum and note?

<details class="answer">
<summary>Answer</summary>

Sum 22 + 3·4 = 34, and note 3 (added to any old note).

</details>

### The precise version

Name the parts first. Node k covers the desks [lo, hi]. It has children 2k and 2k + 1, covering the left and right halves. `sum[k]` is the true total of its desks. `pend[k]` is the amount still to be given to each desk in its children. The tag changes nothing for the node's own total, because that was updated when the tag arrived.

Three operations are enough.

1. **apply(k, len, v).** Add v·len to `sum[k]`. Add v to `pend[k]`. The node has len desks.
2. **push(k).** If `pend[k]` is not zero, call apply on both children with that amount, then set `pend[k]` to zero.
3. **walk.** Outside the range: stop. Fully inside: answer or apply, then stop. Partly inside: push, then visit both children. After an update, recompute `sum[k]` from the children.

```pseudo
add(k, lo, hi, l, r, v):
    if r < lo or hi < l: return
    if l ≤ lo and hi ≤ r: apply(k, hi - lo + 1, v); return
    push(k)
    add(left child, l, r, v); add(right child, l, r, v)
    sum[k] ← sum[2k] + sum[2k+1]
```

Notice where `push` sits. It comes before the recursive calls, never after. A child must hear the old news before it gets new news, and before anyone reads it.

### Why it works

The whole method rests on one sentence that is true between any two operations:

> For every node, `sum[k]` equals the real total of its desks, as long as you count the notes above it too.

More exactly, `sum[k]` is right if every ancestor's note is added to each desk below. Here is why that stays true.

- **At the start** there are no notes, and each sum is the sum of its desks. True.
- **apply** adds v to each of len desks in real terms, adds v·len to the sum, and records that the children still owe v. The node's own sum is right. Its descendants are now short by exactly v, and `pend[k]` says so.
- **push** gives the children their v·(their length) and notes that their children owe it. It moves the debt down one level without changing any desk's real value. Afterwards the parent owes nothing, so it must be reset to zero.
- **recompute on return** adds two child sums that are both right, because their parent's note was pushed before we went down. So the parent is right again.

A query returns the sum over whole nodes that sit inside [l, r] and do not overlap. Each node is read only after every ancestor has pushed, so its sum counts every earlier update. Summing disjoint right totals gives the right total for [l, r].

Termination is the usual one: each call goes down one level, and a leaf is either inside or outside.

### What it costs

A walk visits at most about four nodes per level, the same bound as in [[DS-08.01]]. `push` is two constant-time applies, so it does not change the order. Each range update and range query costs **O(log n)**.

Memory is two arrays of 4n numbers, one for sums and one for notes, plus the input. For n = 200,000 that is 1.6 million 64-bit numbers, about 12.8 MB. A limit of 256 MB is comfortable.

Sizes matter too. Values up to 10^9 added 200,000 times reach 2·10^14 per desk, and a block of 200,000 desks reaches 4·10^19. That does not fit in a signed 64-bit integer, which stops at about 9.2·10^18. Check the statement's limits. In most tasks the real bound is far smaller, but you should do the multiplication by hand once.

### Code: the same walk for sums

{{code: DS-09/lazy_sum.hpp region=push}}

The range update follows the walk described above. Read the two lines around the recursion: push before, recompute after.

{{code: DS-09/lazy_sum.hpp region=update}}

The class, the build step and the query are in [[DS-09.02]], along with the minimum version.

### Example problem E1 · Nightly surcharges

A hotel has n rooms in a row, numbered 0 to n − 1, each with a base price. The manager sends two kinds of message: "add v to the price of every room from l to r", and "what is the price of room i now?". There are up to 200,000 of each, and v may be negative.

**First look.** The questions are about single rooms. A full lazy tree works, but it does more than we need. We never ask for a total.

**The simplest fit.** Stage 2 is exactly this problem. Leave the note on the covering nodes. To read room i, walk down and add the notes. No `push`, no sums, two short functions.

**Check by hand.** Base prices 50, 60, 70, 80. Add 10 to rooms 1..3, then subtract 5 from rooms 0..1. Room 1 should be 60 + 10 − 5 = 65. In the tree, the leaf path for room 1 passes notes that total +5, so it reads 65.

**What would change if the manager asked for the cheapest room in a range?** Single reads would no longer be enough. A node would need to know its own minimum, so the note must raise the stored minimum too, and questions must push. That is [[DS-09.02]].

> [!booknote] Notation in the books
> Laaksonen's two books store a pair on each node, written s/z: the sum s and the pending addition z. In *Competitive Programmer's Handbook* (PDF pages 268–271) and *Guide to Competitive Programming* (pages 278–281), the walk adds to a partly covered node's sum on the way down, using the size of the overlap. Our version recomputes the sum from the children on the way back. Both give the same numbers.

### Mistakes and misconceptions

> [!watch] Updating each element one by one
> Calling the point update for every desk is slower than a plain array. The point of a range update is to stop at whole nodes.

> [!watch] Stopping at a node but not changing its sum
> Writing only the note leaves the parent with a stale total. After `add(0, 3, 1)` on four desks holding 0, asking for [0, 3] would still say 0.

> [!watch] Adding v instead of v·length to the sum
> A node with four desks gets 4v, not v. Test it: add 1 to all of 4 zeros, ask for the total. It must be 4.

> [!watch] Pushing after the calls
> The question goes down to the children while the note +5 is still waiting above. They answer with old values, and the sum is 5 too small for each element. First push, then go down.

> [!watch] Not clearing the note
> After the push, +5 is still in the parent. The next question pushes it again, and the children have +10. Two equal questions in a row then give different answers: a sure sign of this mistake. Set it to 0.

> [!watch] Forgetting to recompute after an update
> The parent keeps its old sum, so a later query that stops at the parent is wrong. A one-desk update followed by a full-range query shows it.

> [!watch] Recursing from a node that is outside the range
> Every call must first handle "no overlap" and return. Without that line, the walk visits the whole tree and may read past a leaf.

### Check yourself

In stage 2, how many notes does `add(0, 7, 2)` write?

<details class="answer">
<summary>Think about the root</summary>

One. The root covers the whole range, so it takes the note and stops.

</details>

A node covers desks 4 to 7 with sum 17. It receives +2. What happens to sum and note?

<details class="answer">
<summary>Use the length</summary>

The node has 4 desks, so the sum becomes 17 + 8 = 25. Its note becomes 2 more than before.

</details>

Why must `push` come before looking at a child?

<details class="answer">
<summary>Debt</summary>

Until the push, the child's sum is missing the parent's note. Reading it would give an answer that is too small or too large.

</details>

True or false: after a query, every note in the tree is zero.

<details class="answer">
<summary>Only the path</summary>

False. Only nodes the walk went below are cleared. Notes elsewhere stay until someone needs them.

</details>

A query touches a fully covered node with a non-zero note. Must it push?

<details class="answer">
<summary>Is the sum already right?</summary>

No. The node's sum already includes its own note, so it can be returned directly. Pushing is only needed to go below it.

</details>

What is the cost of one range update on n desks?

<details class="answer">
<summary>Levels and nodes per level</summary>

O(log n): at most about four nodes per level, each with constant work.

</details>

**Change one thing.** In `lazy_point.hpp`, replace the line `total += note[k];` with `total = base[i] + note[k];`. Only the last note on the path would count. Run the trace on desks 2 and 3 and predict which rows would now be wrong.

### Variants

**Difference array for point reads.** If the only questions are single desks, you can also keep a difference array in a Fenwick tree: add v at l, subtract v at r + 1, and read the prefix sum at i. It is shorter than a lazy tree. Use the lazy tree when questions are about ranges, or when the update is not an addition.

**Where this leads.** The same "stop and remember" rule supports assigning a value, flipping bits and adding progressions. The hard part is always deciding what the note must say, and how two notes combine.

### Quick recap

A range update is written on a few covering nodes. Their sums change at once. Their children hear later, through `push`, only when a walk goes below them.
