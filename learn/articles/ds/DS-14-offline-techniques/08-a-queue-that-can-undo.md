---
id: DS-14.08
title: "A queue that can undo: remove the oldest with a structure that only undoes the newest"
level: L8
hard: false
prereqs: [DS-14.02, DS-06.05]
cues: ["queue undo trick", "sliding window with DSU", "remove the oldest edge", "two pointers but no removal", "longest range of edges without an odd cycle", "rollback but first in first out"]
---

> [!story] The pile of plates
> In a canteen, clean plates are put on top of a pile, and people take them from the top. One day the health inspector arrives. The **oldest** plate must always be used first. It lies at the very bottom.
>
> You could lift off the entire pile for each guest. For 1,000 plates and 1,000 guests that is a million plates carried. Or you could turn the pile over once, and then the oldest plate lies on top. But while you serve, new plates arrive, and they are put on top again. Where do you go from here?

### The picture

> [!picture] Marked and unmarked plates
> The kitchen marks plates that are already in serving order. From top to bottom, the marked ones go from old to new.
>
> | In the canteen | In the program |
> |---|---|
> | the pile | `pile`, the updates in the order in which they were applied |
> | lifting off the top plate | `take`: undo the newest update |
> | putting a plate down | `put`: apply an update |
> | a marked plate | an entry with `true`, ready to be removed |
> | an unmarked plate | an entry with `false`, a newcomer |
> | turning over the whole pile | the case `ready == 0` |

![Marked plates lie in serving order; newcomers cover them until a small part of the pile is sorted again](img/undoqueue.svg)

### The idea in plain words

A structure with rollback ([[DS-14.02]]) can apply an update and undo the **newest** one. A sliding window needs something else: it adds at the right and removes the **oldest** at the left. Is that possible without a new structure?

It is, if the order of the updates does not matter for the state. The edges of a graph can be added in any order, and the connected parts are the same. So we may lift off some updates and put them back in a different order. The only question is how to do this rarely.

The rule: if the top is marked, take it. If newcomers lie on top, lift plates off until you hold **as many marked ones as newcomers**. Then put the newcomers back first, and the marked ones on top of them. Now several marked plates lie on top, and the next removals are cheap.

### A tiny example by hand

The star means "marked". The top of the pile is on the right.

| Step | Pile afterwards | What happened |
|---|---|---|
| push 1, 2, 3, 4 | `1 2 3 4` | four newcomers |
| pop | `4* 3* 2*` | nothing marked: turn over, then remove 1 |
| push 5 | `4* 3* 2* 5` | a newcomer on top |
| pop | `4* 3* 5` | lift 5 and 2; put 5 back, then 2 on top; remove 2 |
| push 6, 7 | `4* 3* 5 6 7` | two more newcomers |
| pop | `5 6 7 4*` | lift 7, 6, 5, 3, 4; put back 5, 6, 7, then 4, 3; remove 3 |
| pop | `5 6 7` | 4 lies on top: one step |

The plates leave in the order 1, 2, 3, 4 ✓.

> [!pause] In the fourth step only two plates were lifted, and in the sixth step all five. Who decides this?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The number of newcomers on top. In the fourth step it was one, so one marked plate was enough. In the sixth step there were three, and only two marked plates were left, so the search went down to the bottom.
>
> </details>

### The precise version

The pile keeps this order at all times: from top to bottom, the marked entries go from the oldest to the newest, and every marked entry is older than every unmarked one.

`pop` has three cases:

1. **No marked entry.** Take off everything and put it back in reverse, all marked.
2. **The top is marked.** Nothing to prepare.
3. **The top is unmarked.** Take off entries until the number of marked ones equals the number of unmarked ones, or until no marked one is left. Put back the unmarked ones in their old order, then the marked ones in their old order.

At the end the top is the oldest entry. Undo it.

{{code: DS-14/undoqueue.main.cpp region=queue}}

The structure below the pile needs two functions, `apply` and `undo`. It does not know anything about queues.

### Why it works

**The order is kept.** In case 3 the marked entries keep their order among themselves, and so do the newcomers. Only their position relative to each other changes. So the topmost marked entry is still the oldest of all.

**The state is right.** After the exchange the same updates are applied as before, in a different order. For edges in a DSU the groups are the same, although the trees inside may look different.

**It is cheap.** Think of a marked pile with `m` entries. Case 3 with `k` newcomers on top moves about `2k` entries, and it brings `k` marked ones to the top. So the following `k` removals are free. If more newcomers come in between, they are paid for by their own pushes. A more careful count looks at the marked entries as blocks whose sizes are powers of two: the block of size `2^i` is touched once per `2^i` removals. That gives `O(log q)` moves per entry on average.

**In one breath.** Lift as many as you need, and bring up equally many good ones.

### What it costs

`O(log q)` calls of `apply` and `undo` per removal on average, and each costs `O(log n)` for a DSU without path compression. So `O(q log q log n)` in the worst case.

I counted the moves in three experiments with `n` pushes and `n` pops:

| Pattern | `n = 1,000` | `n = 10,000` | `n = 100,000` |
|---|:---:|:---:|:---:|
| push all, then pop all | 2.0 | 2.0 | 2.0 |
| half in, then push and pop in turn | 6.5 | 8.3 | 10.0 |
| push or pop at random | 5.8 | 6.1 | 8.9 |

The numbers are moves per pop. A single pop can be expensive: up to 100,001 moves in the first pattern. The bound is about the total, not about each step. With a DSU, the largest test ran in 33 milliseconds.

### Example problem E1: friendly weeks

> **Problem.** A club notes `m` quarrels, one per day: on day `i` the people `a_i` and `b_i` fell out. For each day `r` find the earliest day `l` such that the club can be split into two groups with all quarrels of the days `l … r` between the groups.
>
> Limits: `n, m ≤ 10^5`.
>
> Example: the quarrels 0-1, 1-2, 2-3, 3-1, 3-4, 4-1, 0-2 give `0 0 0 2 2 4 4`.

**From first reading to a plan.** "Two groups with all quarrels between them" means a graph without an odd cycle. The DSU with parities tests that ([[DS-06.05]]). If `l … r` works, each shorter period inside works too. So `l` never moves back when `r` grows: two pointers ([[SRC-02.02]]).

The window adds the newest quarrel and drops the oldest. The parity DSU cannot drop the oldest. That is the pattern of this section.

{{code: DS-14/undoqueue.main.cpp region=window}}

The structure counts bad edges instead of refusing them. This is needed because the edges are applied in changing orders. "The edge that closed the odd cycle" can be a different one after a re-ordering, but "there is a bad edge" stays true or false.

{{code: DS-14/undoqueue.main.cpp region=parity}}

### A second example: which updates may be re-ordered?

| Structure and update | May it be re-ordered? |
|---|---|
| union in a DSU | yes, the groups depend only on the set of edges |
| inserting a vector into a linear basis | yes, the span is the same |
| adding an item to a knapsack table | yes, as sums or maxima do not depend on the order |
| adding a line to a Li Chao tree | yes, the lower envelope is the same |
| "set this cell to 5" | **no**, the last one wins |
| "multiply, then add" on a range | **no** in general |

Look at the knapsack: a window of items, and for each window the best value for the weight `W`. One update costs `O(W)`, and so does saving the old table. With `n log n` updates that is fine for `W` around 1,000.

> [!pause] For a knapsack window, there is an older trick with two stacks ([[DS-12.04]]). What does it need that this one does not?
>
> <details class="answer">
> <summary>Answer</summary>
>
> It needs a fast way to **combine** the two halves: the answer of the left stack and the answer of the right stack. For the knapsack at one weight `W` that is a loop over the split, `O(W)`. For a DSU there is no fast combination. The trick here works with one single structure and no combination.
>
> </details>

### Example: which tool for which removal?

| Removal order | Tool |
|---|---|
| the newest first | rollback alone |
| the oldest first | this section |
| any order, all times known | lifetimes in a tree over time ([[DS-14.03]]) |
| any order, each removal announces a priority | the same idea with sorted marks, one `log` more |
| only questions "are they connected in `l … r`?" | a spanning forest of the newest edges ([[DS-18]]) |

If everything is known in advance, the tree over time does the job as well, with the same bound. Its advantage: it is better known, and it does not need a re-ordering. The advantage of the queue: it works **online**. In a two-pointer window the moment of a removal depends on the state itself, so you do not know the lifetimes in advance. That is where the queue is the natural choice.

### Where the picture breaks

> [!picture] Where the canteen misleads
>
> | The picture suggests | What is true |
> |---|---|
> | a plate is the same wherever it lies | an update writes other cells when it is applied at another time, so it must be applied anew, not copied |
> | the pile is the whole kitchen | the structure below has a log of its own, and both must have the same height |
> | turning over is a rare event | it happens each time the marked ones run out |

### Mistakes and misconceptions

> [!watch] Updates whose order matters
> "Set to 5" and "set to 7" give another result in another order, and the method does change the order. For uniting groups, adding, or "add an item to a knapsack" the order plays no role. Ask this question first.

> [!watch] Path compression in the structure below
> The queue turns the pile over and undoes many steps. With compression, `find` has changed parents that are in no log entry, and after undoing some vertices point to the wrong root. Union by size alone keeps each step at `log n`.

> [!watch] A union without an entry in the log
> Edge 4 joins two vertices that are already together, and nothing is logged. When edge 4 is removed later, `undo` takes back edge 3. Write an entry in **every** case, "nothing changed" too.

> [!watch] Lifting too many elements
> Each removal takes the whole pile apart and puts it back. With 100,000 elements that is 10^10 steps. Stop as soon as equally many old and new elements have been lifted. Then each element moves only about `log n` times.

> [!watch] Putting the two groups back the wrong way round
> After sorting, the old ones must lie on top, since they leave first. If the new ones are put back last, the next removal takes away a **new** element. Order: first the new ones, then the old ones.

> [!watch] Remembering one particular edge as the guilty one
> Edge 5 closed a ring, so you store "edge 5". After reordering, 5 is put in first, and now edge 2 closes the ring. Store only **how many** edges had a conflict, and count anew when putting them back.

> [!watch] Asking for a bound per step
> One pop may take linear time. If a program must answer each step within a time limit, this matters. For the total it does not.

### Check yourself

**1. Compute by hand.** The pile is `3* 2* 4`. What does it look like after a pop?

<details class="answer">
<summary>Answer</summary>

Lift 4 (one newcomer) and 2 (one marked). Put back 4, then 2. Remove 2. The pile is `3* 4`.

</details>

**2. Predict.** Ten pushes are followed by ten pops. How many entries are lifted in total?

<details class="answer">
<summary>Answer</summary>

Ten for turning over, then one per pop: 20.

</details>

**3. True or false.** The marked entries always lie together at the top.

<details class="answer">
<summary>Answer</summary>

False. After pushes, newcomers lie on top of them. And after an exchange, some marked ones can still lie below the newcomers.

</details>

**4. Find the bug.** A program calls `undo` only for successful unions. The answers go wrong after the first edge inside a group.

<details class="answer">
<summary>Answer</summary>

The pile contains an entry for that edge, but the log does not. From then on each undo belongs to a wrong entry. Log a "nothing" for it.

</details>

**5. Explain it back.** Why do you lift **equally many** marked entries and newcomers?

<details class="answer">
<summary>Answer</summary>

The newcomers must be lifted anyway. Lifting the same number again only doubles the work, and it makes that many later removals cheap.

</details>

**6. What changes if.** each removal takes out the entry with the smallest priority, not the oldest?

<details class="answer">
<summary>Answer</summary>

Lift from the top until at least half of the lifted entries are the ones with the smallest priorities. Put them back sorted, the smallest on top. The cost per operation is again logarithmic on average, plus the sorting.

</details>

**7. Estimate.** `q = 2 · 10^5` operations and a DSU for `10^5` people. How many elementary steps?

<details class="answer">
<summary>Answer</summary>

About 10 to 18 moves per removal, each with a walk of up to 17 steps, mostly far fewer. That is about `10^7` to `6 · 10^7`: well below a second.

</details>

### Change one thing

The club asks: "What is the longest period without any cycle at all, odd or even?" Predict which part of the program changes.

Only the counter. An edge inside a group is now always bad, whatever the colours are. The queue and the window stay as they are.

### Quick recap

- The structure can undo the newest update; the window wants to remove the oldest. If the order of the updates does not matter, the pile can be re-ordered.
- Marked entries lie in serving order. If newcomers cover them, lift off equally many of both kinds and put the marked ones on top.
- If nothing is marked, turn the whole pile over.
- `O(log q)` moves per removal on average, but a single one can be linear.
- With all times known in advance, the tree over time does the same job.
