---
id: DS-09.02
title: "Range add with range sum or min"
level: L5
hard: false
prereqs: [DS-09.01]
cues: ["add v to all elements from l to r and ask the sum", "range add range minimum", "range add range maximum", "seats left on every leg", "lazy sum tree"]
---

> [!story] Two different questions about the same updates
> A warehouse has a row of shelves. Lorries deliver to whole stretches of shelving at once: "add 5 boxes to every shelf from 2 to 6". The clerk asks two kinds of question. "How many boxes are on shelves 3 to 4?" needs a **sum**. "What is the emptiest shelf between 2 and 6?" needs a **minimum**.
>
> Recomputing from the array takes up to n steps per question. The note-passing tree from [[DS-09.01]] answers both in O(log n). What changes between sum and minimum is small, but it trips people up: one of them needs to know how many shelves a node covers, and the other does not.

### The picture: the same note, two kinds of notebook

> [!picture] Two notebooks on every manager's desk
> Think of the org chart again. One manager keeps the **total** number of boxes in the team's shelves. Another manager, sitting beside the first, keeps the **smallest** number on any one shelf. A note "+5 to everyone" arrives.
>
> The first manager must work out 5 times the number of shelves and add that. The second manager adds exactly 5, because every shelf rose by 5, so the smallest one did too.
>
> | In the warehouse | In the tree |
> |---|---|
> | A shelf | A leaf, one array element |
> | "Total in my stretch" | `sum[k]` |
> | "Emptiest shelf in my stretch" | `low[k]` |
> | "+5 boxes per shelf" | The pending addition on a node |
> | Multiply by the number of shelves | Sum tags scale with node length |
> | Add 5 once | Minimum tags do not scale |

**Where the picture breaks.** A real warehouse can hold only so many boxes, and a delivery of −5 to an empty shelf makes no sense. The tree happily stores negative numbers. Only the problem statement can tell you whether negative values are allowed.

### The idea in plain words

Both trees use the same walk and the same `push`. The only difference is the answer to one question: *if every element of a node grows by v, how does the node's summary change?* For a sum it grows by v times the length. For a minimum it grows by v. Everything else follows from that.

### A tiny example by hand

The eight shelves hold 4, 7, 2, 9, 5, 1, 8 and 3 boxes. Add 5 to shelves 2 to 6. The walk stops at three nodes: desks 2..3, desks 4..5 and desk 6. Each receives the note, and each ancestor is recomputed on the way back.

![After adding 5 to desks 2 to 6, every node shows its current total, while the children of two tagged nodes are still stale.](img/02.svg)

{{trace: DS-09/02.trace.md}}

Read the first table. The root says 64, which is 39 plus five additions of 5. Node 5 says 21 and carries a pending 5. Its children, nodes 10 and 11, still hold 2 and 9. That is deliberate. Their true values are 7 and 14, but nobody has asked yet.

Then comes query(3, 4). Predict which nodes will push before reading the second table. The walk must go inside node 5, because it only needs desk 3. So node 5 pushes. It also goes inside node 6, so node 6 pushes. Node 7 is outside the range and is never touched.

The answer is 14 + 10 = 24, and the last table shows nodes 10 to 13 updated. The note on node 14 is still sitting on a leaf, where it does no harm: a leaf has no children to tell.

> [!pause] Recap: a leaf may keep a pend value forever
> Why is that safe?

<details class="answer">
<summary>Answer</summary>

Its sum already includes the addition, and there is no child to pass it to. Nothing ever pushes from a leaf, because a walk never needs to go below it.

</details>

Here is the class behind the trace, without the parts already shown in [[DS-09.01]].

{{code: DS-09/lazy_sum.hpp region=core}}

{{code: DS-09/lazy_sum.hpp region=query}}

### The minimum version

Now change the notebook. `low[k]` is the smallest element under node k. Combining two children means taking the smaller of the two. And applying +v to a node is `low[k] += v`, with no length anywhere.

{{code: DS-09/lazy_min.hpp region=core}}

{{code: DS-09/lazy_min.hpp region=ops}}

{{trace: DS-09/02b.trace.md}}

Note the first row against the third. The minimum of [2, 6] was 1, from desk 5. After adding 5 to all of [2, 6], it is 6, which is that same desk. Then adding −10 to desk 0 makes the whole-array minimum −6.

The "nothing here" answer matters. A node outside the range must return a value that never wins. For a sum that is 0. For a minimum it is a huge number. This is the **identity** of the operation: combining it with anything leaves that thing unchanged.

| Operation on summaries | Identity | Effect of adding v to every element |
|---|---|---|
| Sum | 0 | +v × length |
| Minimum | a huge value | +v |
| Maximum | a tiny (very negative) value | +v |

Maximum is the mirror image of minimum. You can copy the class and flip `std::min` to `std::max` and the identity to the smallest value. Or negate all inputs and use the minimum tree.

### The precise version

The invariant is the one from [[DS-09.01]], written for any summary. Between operations, `val[k]` equals the true summary of node k's elements, after adding every note on proper ancestors of k. In other words, the node's own pending value is already counted, and the ancestors' pending values are not.

The walk is:

1. If the node does not overlap [l, r], return the identity.
2. If it lies fully inside, apply or read and stop.
3. Otherwise push, recurse on both halves, then combine (and store the result, for updates).

For updates, step 2 calls apply. For queries, step 2 returns the stored value. These are the only two differences between the two walks.

### Why it works

**The reason in one breath:** adding v to every element of a block changes its sum by v·len and its minimum by v, and both rules agree whether you apply them to a whole block or to its two halves and then combine.

Check the second claim, because it is the one that makes lazy notes legal.

- **Sum.** The left block has length a and sum S, the right block has length b and sum T. Adding v gives (S + va) + (T + vb) = (S + T) + v(a + b). The parent's rule, sum plus v times its own length, matches.
- **Minimum.** min(x + v, y + v) = min(x, y) + v. Shifting everything by v shifts the smallest by v.

So the parent can update its own number without asking the children. When the children are updated later, they will agree with it.

Now the rest of the proof. Updates keep the invariant by the three cases: an outside node is unchanged, an inside node has every element raised and its summary shifted to match, and a partly covered node is pushed and then recomputed from correct children. Queries read a node only after all its ancestors have pushed, so the stored value is exact. The pieces used are disjoint and cover [l, r], so combining them gives the answer.

### What it costs

Each update or query takes **O(log n)** time. Each tree uses two arrays of 4n 64-bit numbers. For n = 200,000 that is 12.8 MB per tree.

The sum of a block can be much larger than any element. With elements up to 10^9 in size and n = 200,000, the root sum starts near 2·10^14. With q = 200,000 additions of up to 10^9 each over the whole array, the root can reach about 4·10^19, which overflows signed 64-bit. Tasks that intend a 64-bit answer keep the real total smaller. Read the limits, then multiply.

The minimum needs much less head room. One element can grow to about 2·10^14 under the same limits, which is safe. Your identity value must be larger than any reachable minimum.

### Example problem E1 · The ferry booking desk

A ferry sails a route with n legs, numbered 0 to n − 1, and has `cap` seats on each. A booking asks for k seats from port a to port b, which means legs a to b − 1. Accept it only if every one of those legs has at least k free seats. An accepted booking takes the seats. A cancellation gives them back. Up to 200,000 requests.

**Spot the shape.** "Every leg has at least k free" is the same as "the smallest free count on the stretch is at least k". So we need a range minimum. "Take the seats" is a range add of −k. "Give them back" is a range add of +k.

**Model.** Start a minimum tree with every leg at `cap`. For a booking on legs [a, b − 1]: if query(a, b − 1) ≥ k, call add(a, b − 1, −k). Otherwise reject.

**Hand check.** cap = 10, legs 0..3. Book 6 seats on legs 0..1: minimum is 10, accept; free becomes 4, 4, 10, 10. Book 5 on legs 1..2: minimum of 4 and 10 is 4, reject. Book 5 on legs 2..3: minimum 10, accept, free becomes 4, 4, 5, 5.

**Why not a sum?** The total free seats across legs could be large while one leg is full. The full leg would block the booking, and a sum cannot see it. Choose the summary that answers the question the problem asks.

**Edge case.** A booking from port a to port a uses no legs. Handle it before calling the tree, since the range [a, a − 1] is empty.

### Sum or minimum? A quick test

Ask what one sentence in the statement needs. "How much in total" means sum. "Is there enough on every stretch" or "the worst leg" means minimum. "The busiest hour" means maximum. If a task needs both, store both fields in each node, and keep one pending value that serves both. [[DS-09.03]] does exactly that.

### Where the books differ

> [!booknote] Halim's version
> *Competitive Programming 4*, Book 1, describes the same idea as a "lazy update flag" on a minimum tree. Watch the names: some books write the flag as `lazy`, some as `z`, and ACL calls it the mapping. The code in Laaksonen's books is for sums only, so the minimum version above is an extension of their walk.

### Where the picture breaks

A manager with a notebook of totals seems to need the headcount for every message. In code, you do not store it: the length is `hi − lo + 1`, known from the walk. The note itself carries no length, so the same note means different amounts to nodes of different size.

### Mistakes and misconceptions

> [!watch] Multiplying the minimum by the length
> `low[k] += v * len` turns +5 into +20 on a four-shelf node. Test a full-range add then ask the minimum.

> [!watch] Forgetting the length on sums
> `sum[k] += v` adds 5 once for four shelves. The right total is 20 more.

> [!watch] Returning 0 for a part outside the range
> In a tree for minima, all values are at least 7, and the answer is 0. It comes from the part outside, which must not have a say. Return a value that is larger than every possible one.

> [!watch] Using the sum identity in a maximum tree
> With all-negative values, returning 0 for an outside node gives 0, a value that is not in the array.

> [!watch] Pushing with the parent's length
> Each child gets v times its **own** length. With an odd length the halves differ: 5 elements split into 3 and 2.

> [!watch] Using a huge value that overflows on add
> If `none` is the largest 64-bit number and you add to it, you overflow. Only real nodes receive additions. The identity is returned, never updated.

> [!watch] Keeping only one tree for two questions
> A note that raises a sum does not tell a minimum what happened unless you update both fields. If you use two trees, send every update to both.

### Check yourself

Elements 2, 2, 2. Add 3 to all. What are the new sum and minimum?

<details class="answer">
<summary>Length matters once</summary>

Sum 6 + 9 = 15. Minimum 5.

</details>

A node has five elements. How are its halves sized with `mid = lo + (hi − lo) / 2`?

<details class="answer">
<summary>Left is bigger</summary>

The left half has three and the right half two.

</details>

Why can a parent update its minimum without reading its children?

<details class="answer">
<summary>Shift rule</summary>

Adding v to every element shifts the minimum by exactly v.

</details>

Which summary answers "can every leg take k more?"

<details class="answer">
<summary>Worst leg</summary>

The minimum of the free seats over the legs. If the leg with the fewest free seats can take `k`, all others can too. The largest number of used seats says the same.

</details>

What should the maximum tree return for a node outside the range?

<details class="answer">
<summary>Identity</summary>

A value smaller than any element, such as the smallest 64-bit number.

</details>

After `add(2, 6, 5)` on the example, does node 3 (desks 4..7) carry a pending value?

<details class="answer">
<summary>Look at the trace</summary>

No. Node 3 is only partly covered, so it was pushed (nothing to push) and recomputed. The note sits on node 6 below it and on leaf 14.

</details>

**Change one thing.** In `lazy_min.hpp`, delete the line `push(k);` inside the query. The first query after an update still works when it stops at the tagged node. Find a range whose answer becomes wrong, then explain why.

### Variants

**Both at once.** Store `sum` and `low` in one node and apply one tag to both: `sum += v·len; low += v`. That is the approach in [[DS-09.03]].

**Count of the minimum.** Add a count field and change how two children combine. [[DS-09.04]] shows why range add keeps that count correct.

**Point update in a range-add tree.** Setting a single element to x is an assignment, not an add. Read the current value with a one-element query, then add the difference x − old to that one-element range.

### Quick recap

Same walk, same push. Sum tags scale by length; minimum and maximum tags do not. The identity must never win.
