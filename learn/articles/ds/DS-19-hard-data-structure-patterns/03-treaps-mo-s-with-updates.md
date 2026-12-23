---
id: DS-19.03
title: "Treaps with order-dependent sums, and Mo's algorithm with updates"
level: L8
hard: true
prereqs: [DS-19.01, DS-15.02, DS-16.01]
cues: ["treaps", "Mo's with updates", "reverse a segment with non-commutative summary", "cut and paste with composition", "three pointers l r time", "which tool when there is no merge"]
---

> [!story] The relay desk
> A sorting office has a row of 100,000 rule cards. Each card changes a parcel code: `x → a·x + b`. The clerk may **reverse** a stretch of cards. The clerk may **lift** a stretch out and slide it in elsewhere. The clerk may replace one card. Then asks: "what comes out after cards `l` to `r`?"

An array makes a reversal cost 100,000 moves. A segment tree cannot move items at all. The treap of [[DS-15.01]] can. The implicit treap of [[DS-15.02]] already reverses by setting a flag. There is one new problem. These cards do not commute, so reversing changes the answer.

The second half of this lesson meets the opposite problem. Sometimes you can add or remove one item from a window in a moment, but you can never join two windows. That is where Mo's algorithm with updates ([[DS-16.01]]) takes over.

### The trouble with reversing

Take three cards: A3 adds 3, D doubles, A1 adds 1. Sending 5 through in order gives `(5 + 3)·2 + 1 = 17`. Reversed, the order is A1, D, A3, which gives `(5 + 1)·2 + 3 = 15`.

A node's combined card describes one direction. After a reversal you need the other. It cannot be worked out from the first, because composition forgets the order of its parts.

The fix is to store both.

{{code: DS-19/seq.hpp region=node}}

`fwd` is the combined card read left to right. `bwd` is the combined card read right to left. Reversing a node's whole subtree swaps the two. It costs nothing to compute.

### The picture: a tape with two sides

> [!picture] A two-sided label
> Imagine each stretch of cards carries a label with two sides. One side says what the stretch does forwards, the other backwards. Turning the stretch over flips the label.
>
> | In the office | In the treap |
> |---|---|
> | a stretch of cards | a subtree |
> | the label's front | `fwd` |
> | the label's back | `bwd` |
> | turning it over | swap `fwd` and `bwd`, swap children |
> | "turn the insides later" | the `flipped` flag |

**Where the picture breaks.** A label is one object for one stretch. The treap regroups stretches all the time. Labels of new groups must be computed by composing the parts in order.

![A block stores one combined booth for each direction; reversing swaps them.](img/03.svg)

{{code: DS-19/seq.hpp region=flip}}

{{code: DS-19/seq.hpp region=pull}}

`fwd` of a node is left part, then own card, then right part. `bwd` is the right part's backward card, then own, then the left part's backward card. Read the two lines aloud until they match.

> [!pause] First sub-idea
> A node's left part holds A3, its own card is D, and its right part holds A1. Write `bwd` as a list in order.
>
> <details class="answer">
> <summary>Right part first</summary>
>
> The backward card of the right part (A1), then D, then the backward card of the left part (A3).
>
> </details>

### A worked example by hand

{{trace: DS-19/03.trace.md}}

The "send 5 through" column follows the order column. The right-to-left column is the answer you would get if you reversed right now. After "reverse all", the two columns have swapped places. That was the whole cost of the step.

### Moving a stretch

Cutting and pasting is three splits and three merges. The treap does not care what the cards do.

{{code: DS-19/seq.hpp region=ops}}

### Why it works

> [!why] One sentence
> Every node's `fwd` and `bwd` are composed from its children and its own card, and a flag promises that the children are still to be swapped.

**Claim.** For every node, `fwd` equals the composition of its subtree's cards in current order, and `bwd` in reverse order.

**Base.** A new node holds one card, so both equal it.

**Pull.** In current order, the subtree reads left part, own card, right part. Reverse order reads the right part backwards, own card, left part backwards. Those are exactly the two lines.

**Flip.** Reversing the subtree turns "current order" into "reverse order". So swapping the two fields keeps the claim true at once. The children are only marked, and `push` hands them the same swap before anyone reads them.

**Split and merge** change children only after a push, and pull on the way back. So the claim holds after every operation.

The expected depth is `O(log n)` for random tickets ([[DS-15.01]]), so each operation costs expected `O(log n)`.

### The second half: when there is no merge

Now a different question. An array of 100,000 numbers. You change single values. You ask how many pairs `i < j` in `[l, r]` hold equal values.

A node summary would need the whole count table of its range. Merging two tables costs as much as rebuilding them. A tree has no cheap merge here.

But one step at a window's edge is cheap. A new value `v` creates as many new pairs as there were copies of `v` already. Removing it destroys as many pairs as remain afterwards.

{{code: DS-19/mopairs.hpp region=moves}}

The window has three edges: `l`, `r` and `t`, the number of changes applied. Sort the questions by block of `l`, then block of `r`, then `t`. With blocks of `n^(2/3)`, the total movement is `O(n^(5/3))` when `q` and the number of changes are about `n` ([[DS-16.01]] proves it). For `n = 100,000` that is around 2·10^8 cheap steps.

> [!pause] Second sub-idea
> A window holds 3, 3 and 8. You remove one 3. How many equal pairs disappear?
>
> <details class="answer">
> <summary>Count the partners left</summary>
>
> One, because one other 3 remains in the window.
>
> </details>

### A second picture: a photo slider

> [!picture] A viewer with three sliders
> A museum screen shows a stretch of a wall as it looked at a chosen date. One slider moves the left edge, one the right edge, and one the date.
>
> | On the screen | In Mo's |
> |---|---|
> | left and right sliders | `l` and `r` |
> | date slider | `t`, changes applied |
> | a repaint inside the frame | remove the old value, add the new one |
> | a repaint outside the frame | change the array only |

**Where the picture breaks.** A screen can jump to any date. Mo's can only replay or undo changes one at a time, so each change must remember the old value.

### Picking between the two halves

| Question to ask | If yes |
|---|---|
| Can two halves be merged cheaply? | a tree: segment tree or treap |
| Do items move around? | a treap |
| Only add and remove are cheap, and all queries known? | Mo's order |
| Mo's, plus point changes? | Mo's with time |

### Example problem E1: the mirrored assembly line

**Statement.** A line has stations in order, each `x → a·x + b`. Orders reverse a stretch, move a stretch, or replace a station. Ask where a value ends after stations `l` to `r`.

**First thought.** Keep an array and recompute. Too slow.

**Key observation.** Each stretch has a combined station, but its value depends on direction.

**Solution.** The `Seq` above. `get(l, r)` cuts out the stretch, reads `fwd`, and glues it back. Every operation is `O(log n)` expected.

**Check on a tiny case.** Stations A3, D, A1. Reverse all, then send 5. It becomes 6, then 12, then 15, as in the trace.

### A second example: equal pairs after a repaint

Values 7 9 7, and position 1 changes from 9 to 7. Before the change, the range holds one pair. After it, three 7s hold 3 pairs. The add step added 2 pairs, the number of 7s already there.

### A third example: a variant that keeps one side

If all stretches are reversed an even number of times, or the cards commute, `bwd` is not needed. Addition-only cards commute. Then keep one total and a flag, as in [[DS-15.02]]. Do not store two fields by habit.

### A final check of both halves

Test the treap with cards that do **not** commute, such as "double" and "add 1". With pure additions a wrong direction stays invisible. And test the sliders with many changes at the same place, because that is where the order of undoing matters. In both cases compare with a plain array after every single operation.

### Where the picture breaks

- **Treap labels are not addresses.** After a split, a position means something new. Always count from the current front.
- **The window is not sorted.** Mo's only counts what is inside. It cannot answer "the k-th smallest" without extra structure.
- **Time is a list, not a map.** A change to position `i` must remember the old value at that moment.

### Mistakes and misconceptions

> [!watch] Flipping without swapping the labels
> Cards `2x`, `2x+2`, `x+2`, `2x+2`. Reverse positions 1 to 3, then send 2 through 0 to 3. The answer is 26. Swapping only the children prints 30.

> [!watch] Composing the backward label in forward order
> The same input gives 30 again. `bwd` must start with the right part.

> [!watch] Splitting without push
> Cards add 1, double, add 7. Reverse everything and send 5 through the first card. The answer is 12, from the add-7 card. The program that splits before pushing prints 10.

> [!watch] Repainting outside the window as if inside
> Values 1 2, set the first to 2, ask about the second alone. The answer is 0. Removing and adding the value anyway prints 2.

> [!watch] Counting after adding
> There is one value in the window and one question. No pair exists, but `pairs += ++count` prints 1: the new item is counted as its own partner. Add the old count first, and raise it afterwards: `pairs += count++`. When removing, it is the other way round: `pairs -= --count`.

> [!watch] Undoing with the new value
> Values 1 2. Ask about positions 0..1, change the first to 2, then ask about the first alone. The right answers are 0 and 0. Rewinding with `after` prints 1 first.

> [!watch] Ignoring the time slider
> Values 1 2, change the second to 1, ask about both. The answer is 1. Recording every question at time 0 prints 0.

### Check yourself

**1. Predict.** `n = 1,000,000`, all cards commute. Which fields do you drop?

<details class="answer">
<summary>Order does not matter</summary>

`bwd`. If the cards commute, both directions give the same result, so a total and a flag are enough.

</details>

**2. True or false, with a reason.** A treap node can get `bwd` from `fwd` by inverting it.

<details class="answer">
<summary>Composition forgets order</summary>

False. `x → 0` is a legal card with no inverse, and even invertible cards do not determine the reverse order.

</details>

**3. Compute.** Values `4 4 4` in the window. You add one more 4. How many new pairs?

<details class="answer">
<summary>One per existing copy</summary>

3. The new 4 forms one pair with each of the three that are already there.

</details>

**4. What changes if** there are no updates?

<details class="answer">
<summary>Two pointers only</summary>

Drop `t`. Use blocks near `n / √q` and sort by block of `l`, then `r` ([[DS-11.04]]).

</details>

**5. Which technique?** "Cut a substring and paste it elsewhere, then compare two substrings."

<details class="answer">
<summary>Order-sensitive merge</summary>

A treap holding rolling hashes. Each node keeps the hash of its string and the power of the base. Reversals need the reversed hash too.

</details>

**6. Find the bug.** `add` and `drop` run before the changes are rolled to the question's time.

<details class="answer">
<summary>Order of pointers</summary>

It is not a bug. Each move is exact on its own. Any order gives the same window, as long as `rewrite` uses the current window.

</details>

**7. Explain it back.** Why can `add` and `drop` run in any order?

<details class="answer">
<summary>Exact inverses</summary>

Each updates the counts and the pair total consistently. A count may go below zero for a moment, and the formula still cancels. The vector must hold signed numbers.

</details>

### Change one thing

Ask for the number of distinct values instead of equal pairs. `add` increases the answer when a count rises from 0 to 1. `drop` decreases it when a count falls to 0. Now `drop` must not run before its item was added, so keep the grow-first order.

### Variants and extensions

- **Treap with memos.** Combine this node with the affine memo of [[DS-19.01]]. A memo changes each card, so `fwd` and `bwd` both need an update rule.
- **Block lists.** A sqrt-decomposed list also reverses and moves, at `O(√n)` per operation, with less code.
- **Mo's on trees.** Flatten the tree with entry and exit times ([[DS-16.02]]), then use the same three pointers.

### Book shelf for this lesson

| Book | Where | What to read |
|---|---|---|
| CLRS | [[book:CLRS:640\|§17.2]] | Which fields survive rotations: the ones a node can recompute from its children |
