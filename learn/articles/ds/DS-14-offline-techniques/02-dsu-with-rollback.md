---
id: DS-14.02
title: "DSU with rollback"
level: L6
hard: false
prereqs: [DS-14.01]
cues: ["rollback union find", "undo a union", "reuse one DSU for many queries", "log of parent changes", "no path compression"]
---

> [!story] Notes in pencil
> You solve a crossword with a pencil. You are not sure about one word. So you put a small mark at the edge of the page: "Everything after this is only a guess". If the guess is wrong, you do not rub out the whole crossword. You go back, letter by letter, to the mark.
>
> A DSU can do the same, if you write down each change. Then you can go back to any earlier mark, as with "undo" in a text editor.

### The picture: a pile of small changes

> [!picture] The pencil and the mark
> Each change is written on a slip and laid on a pile. Going back means taking slips off the top.
>
> | In the crossword | In the program |
> |---|---|
> | a letter written in pencil | one successful `unite` |
> | the slip "here I wrote something" | an entry in `log` |
> | the mark at the edge | the length of the log at this moment |
> | rubbing out back to the mark | `undo(mark)` |
> | the last letter first | the pile gives back the newest slip first |

![A mark is just the length of the log.](img/dsu.svg)

### The idea in plain words

A successful union changes only three numbers: the parent of one root, the size of the other root, and the number of groups. If you remember which root was hung under another one, you can reverse all three. A mark is nothing but the present length of the pile.

The price: **no path compression**. It would change many parents in a mere question, and all of that would have to be written down.

### A tiny example by hand

Four vertices; the edges 1-2, 3-4, 2-3:

{{trace: DS-14/dsu.trace.md}}

After "roll back" the structure is exactly as at the start. No rebuilding was needed.

> [!pause] Predict first
> How long is the log after `unite(1, 2)` if 1 and 2 are already in the same group?
>
> <details class="answer">
> <summary>Answer</summary>
>
> As long as before. Nothing has changed, so there is nothing to write down.
>
> </details>

### The precise version

- `find(x)`: go up until `p[x] = x`. No changes on the way.
- `unite(a, b)`: find both roots. If they are equal, return `false`. Otherwise hang the **smaller** tree under the larger one, add the sizes, reduce the number of groups by one, and put the hung root on the log.
- `undo(mark)`: while the log is longer than `mark`, take the last root `b`. Its parent is `p[b]`. Subtract `sz[b]` from the parent's size, set `p[b] = b`, and increase the number of groups by one.

{{code: DS-14/dsu.teach.cpp region=solve}}

### Why it works

**Undoing is exact.** Between a union and its undoing, all later unions have already been undone. So `p[b]` and both sizes have exactly the values they had directly after the union. `sz[b]` was not changed by the union, since `b` was no longer a root. So the subtraction gives the old size.

**The order matters.** Only the newest change may be undone. An older one in the middle cannot be taken out: later unions may have used the larger size.

**The height stays small.** The smaller tree is hung under the larger one. Whenever the depth of a vertex grows by 1, the size of its tree at least doubles. This can happen at most `log2 n` times. So `find` costs `O(log n)` steps, always, not only on average ([[DS-06.02]]).

**In one breath.** Each union is one slip, and taking the slips off in reverse order restores everything.

**Check on the tiny example.** Two slips, both taken off: 4 groups, log length 0 ✓.

### What it costs

`find` and `unite` cost `O(log n)`, undoing a union `O(1)`. For comparison: with path compression it would be nearly `O(1)`, but only as an average over a whole sequence. This average breaks down if one can go back: the same expensive `find` could be repeated again and again after each undo.

### Example problem E1: only the edges from l to r

> **Problem.** Given `m` edges, each query `l r` asks how many groups there are when only edges `l..r` are present.
>
> Limits: `n ≤ 7`, `m ≤ 9` in the tests.
>
> Example: a self loop changes nothing.

**From first reading to a plan.** Apply the edges, read `groups`, roll back to empty. This saves the new start of the structure: with `n = 10^5` and many short queries, resetting all arrays would cost far more than the few unions.

**Testing.** The result was compared with relabelling from scratch. The method is `O(q m log n)`: it shows rollback, and larger limits need Mo-style ordering or other ideas.

{{code: DS-14/dsu.contest.cpp region=snippet}}

### A longer run with sizes

Six vertices. Watch the size of the roots and the log.

| step | what happens | log | groups |
|---|---|---|:---:|
| `unite(1, 2)` | 2 goes under 1, size 2 | 2 | 5 |
| `unite(3, 4)` | 4 goes under 3, size 2 | 2, 4 | 4 |
| mark = 2 | nothing | 2, 4 | 4 |
| `unite(2, 4)` | roots 1 and 3; 3 goes under 1, size 4 | 2, 4, 3 | 3 |
| `unite(1, 3)` | the same group: `false` | 2, 4, 3 | 3 |
| `unite(5, 1)` | 5 is smaller: 5 goes under 1, size 5 | 2, 4, 3, 5 | 2 |
| `undo(2)` | first 5 off (size 4), then 3 off (size 2) | 2, 4 | 4 |

In the second step of the undo, `sz[1] = 4 − sz[3] = 4 − 2 = 2` ✓. If one had undone 3 before 5, the size would have been `5 − 2 = 3`, which is wrong until 5 is undone as well.

> [!pause] Quick check
> Why does `unite(5, 1)` put 5 under 1, although 5 was named first?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The code swaps the roots if the first one is smaller. The size decides, not the order of the arguments.
>
> </details>

### What else can be rolled back?

The method is not tied to the DSU. **Any structure can be undone if you write down each write access:** the address and the old value. On undoing, write the old values back in reverse order. The cost of undoing is as large as that of the change.

- **Arrays and counters:** store (index, old value).
- **A maximum or a sum:** store the old value of the variable. "The largest group" cannot be calculated backwards from the present value, but it can be remembered.
- **A Fenwick or segment tree:** either write down each changed node, or perform the opposite operation (`add(i, −v)`).
- **DP rows** such as knapsack: keep a copy of the row for each depth of the recursion.

**What suits it badly:** structures whose speed is only an average, such as `vector` with doubling (harmless, since the capacity stays), a stack with "pop until", or a DSU with path compression. A single expensive operation can be repeated by undoing and doing it again.

### Two-colouring with undo

"Is the graph still bipartite after adding this edge?" The parity DSU ([[DS-06.05]]) stores, for each vertex, the parity of the way to its parent. Without path compression, `find` adds up the parities on the way. On uniting, the hung root gets a parity. On undoing, set it back to 0. In addition, note whether the edge has closed an odd cycle, and count such edges. Undoing then reduces this counter.

So "bipartite or not" can be used in all methods of this topic, for example in the segment tree over time in [[DS-14.03]].

**An example.** The vertices 1, 2, 3 and the edges 1–2, 2–3, 1–3. After the first two edges, 1 has the parity 0, 2 the parity 1, and 3 the parity 0. The edge 1–3 joins two vertices of the same parity in the same group: an odd cycle, so the counter becomes 1. Undo this edge: the counter is 0 again, and the graph is bipartite. The groups themselves were not changed by the third edge, so there is no slip for them. But there must be a slip for the counter! The simplest way: write the old value of the counter to the log with **every** call, successful or not.

### Marks inside marks

Marks can be nested, like brackets. Set mark A, change something, set mark B, change more, go back to B, change something else, go back to A. The only rule: whoever goes back to A makes B invalid. In a recursion this happens by itself: each call has its own mark as a local variable and goes back to it before it ends. So the mark belongs on the stack of the calls, never into a global variable.

A good test for this: after each `undo(mark)`, compare the whole structure with a copy made at the time of the mark. On small examples this costs nothing, and it finds every forgotten value: a size, a counter, a maximum. Do this once when you write the template, and you can trust it from then on.

### Where rollback is used

| Situation | Section |
|---|---|
| edges appear and disappear, times are known | [[DS-14.03]] |
| leave out one element at a time | [[DS-14.06]] |
| Mo's order when removing is impossible | [[DS-11]] |
| walking through a tree of versions | [[DS-13.04]] |
| trying out and going back in a search | backtracking |

**The third row in short.** In Mo's algorithm one normally adds and removes elements at both ends. A DSU cannot remove. So sort the queries by the block of the left end and by the right end. The right end only grows. For each query, add the left part, answer, and roll back this part only. Each query costs at most about `√m` unions and as many undo steps.

### Where the picture breaks

> [!picture] Where the pencil differs
> In a crossword you may rub out any letter. Here only the newest one.
>
> | The picture suggests | What is true |
> |---|---|
> | you can rub out one letter in the middle | only from the top of the pile |
> | rubbing out leaves traces | the state is exactly the old one |
> | looking at the page changes nothing | with path compression, looking **would** change something; that is why it is missing |
> | an unsuccessful attempt leaves a mark | a `unite` within one group writes nothing |

### Mistakes and misconceptions

> [!watch] Path compression left in
> Then a vertex can point directly to a root that no longer belongs to it after the undo. Example: 3 under 2, 2 under 1; `find(3)` sets 3 under 1. After undoing the second union, 3 still points to 1.

> [!watch] Hanging without looking at the sizes
> Unite 1-2, 2-3, 3-4 and so on, always the old group under the new vertex. A chain arises, and each `find` walks along it: `n` steps instead of `log n`. As path compression is forbidden here, the sizes are your only protection.

> [!watch] Taking the number of calls as the mark
> Three calls to `unite`, one of them without effect: the log has two entries. "Undo back to 1 call" does not know which entry that is. As the mark, note the **length of the log** before the calls.

> [!watch] The size added after hanging, but not subtracted
> The sizes then grow with each round. The answers about groups remain right for a while, but the trees become deeper, and sizes in the output are wrong.

> [!watch] Undoing something in the middle
> Edges 1, 2 and 3 were added, and edge 1 is to go. `undo` takes away the 3. The log is a stack; only the newest change can be undone. To remove any edge, use the method of the next section.

> [!watch] Forgetting additional data
> If each group also stores its sum, uniting changes the sum of one root. Undoing only the parent leaves the root with a sum that is too large. Write the old value of **everything** you change into the log.

> [!watch] Copying the structure in place of undoing
> A copy costs `O(n)`. For 10^5 queries and `n = 10^5` these are 10^10 steps.

### Check yourself

**1. Compute by hand.** Five vertices, `unite(1,2)`, `unite(1,3)`, `unite(2,3)`, `unite(4,5)`. The length of the log?

<details class="answer">
<summary>Answer</summary>

3. The third call finds the same root.

</details>

**2. Compute by hand.** And the number of groups?

<details class="answer">
<summary>Answer</summary>

`5 − 3 = 2`. In general: `groups = n − log length`.

</details>

**3. Predict.** What does `undo(0)` do?

<details class="answer">
<summary>Answer</summary>

It restores the start. All entries are undone, and every vertex is alone again.

</details>

**4. True or false.** After `undo(mark)`, all `find` results are the same as at the time of the mark.

<details class="answer">
<summary>Answer</summary>

True. All parents have their old values.

</details>

**5. Find the bug.** In `undo`, someone writes `p[b] = b` first and then `sz[p[b]] -= sz[b]`.

<details class="answer">
<summary>Answer</summary>

After the first command `p[b]` is `b` itself. Then `sz[b]` becomes 0, and the old root keeps its wrong size.

</details>

**6. What changes if.** the largest group size is also asked for?

<details class="answer">
<summary>Answer</summary>

Store the old maximum in each log entry, and restore it on undoing.

</details>

**7. Explain it back.** Why is union by size enough here, although path compression is usually recommended?

<details class="answer">
<summary>Answer</summary>

It alone guarantees at most `log2 n` steps per `find`, for every single call. So nothing is lost when one goes back.

</details>

### Change one thing

You want to test for each of 10^5 candidate edges alone: "How many groups would there be with it?" Predict whether you need rollback.

It works with `unite`, read, `undo`. But it is even simpler: the edge reduces the number by one exactly when its ends have different roots. Two `find` calls are enough. Rollback becomes necessary only when a candidate consists of **several** edges.

### Quick recap

- One slip per successful union: the hung root.
- Mark = length of the log; undo from the top.
- Union by size, no path compression: `O(log n)` per call.
- `groups = n − log length`.
- Any structure can be undone if old values are written down.
