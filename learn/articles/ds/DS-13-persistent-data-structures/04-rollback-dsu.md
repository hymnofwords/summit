---
id: DS-13.04
title: "Rollback DSU"
level: L6
hard: false
prereqs: [DS-13.03]
cues: ["rollback DSU", "union find with undo", "offline dynamic connectivity", "no path compression", "undo log", "deletions over time"]
---

> [!story] The step back button
> In a drawing program, two shapes are joined into one group. Then you see that this was a mistake. You press "undo", and the group falls apart into exactly the two groups from before. Pressed twice, the last two joins are gone.
>
> A DSU can learn this button, if one remembers one number per step. This section is about the button, and about the question of how much history a DSU can have beyond that.

### The picture: the last link is cut

> [!picture] Joining and cutting
> Each join hangs one group under another by a single link. Cutting this link restores the earlier state.
>
> | In the drawing program | In the program |
> |---|---|
> | two groups are joined | the root `b` is hung under the root `a` |
> | one entry in the history | `log.push_back(b)` |
> | a click without effect (already joined) | the entry −1 |
> | "undo" | cut the link of the last entry |
> | the number of shapes on the page | `components` |

![Uniting hangs the smaller group under the larger; undo cuts the last link.](img/dsu.svg)

### The idea in plain words

`unite` changes three values. All three can be calculated back if one knows which root was hung. So one number per call is enough as a history. In contrast to [[DS-14.02]], **every** call writes an entry here, also the ineffective ones. So "undo" always means "take back the last call", and nobody has to remember marks.

### A tiny example by hand

{{trace: DS-13/dsu.trace.md}}

The last union hung 3 under 1. Undoing makes 3 a root again, and 4 is still under 3.

> [!pause] Predict first
> After the table, `unite 1 2` is called and then `undo`. What happens?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Nothing twice: 1 and 2 are already together, so −1 is written and taken away again.
>
> </details>

### The precise version

- `find(x)`: up to the root, without path compression.
- `unite(a, b)`: the same root: write −1. Otherwise hang the smaller root `b` under `a`, add the sizes, reduce the number of groups, write `b`.
- `undo()`: take the last entry `b`. For −1, finished. Otherwise: `size[parent[b]] −= size[b]`, `parent[b] = b`, one group more.

{{code: DS-13/dsu.teach.cpp region=solve}}

### Why it works

**Backwards in the right order.** When the entry `b` is taken off, all later unions have been reversed already. So `parent[b]` is still the root under which it was hung, and `size[b]` is still the value of that time.

**Without path compression** no other parents change. That is why one number is enough.

**The depth.** By hanging the smaller tree, no tree gets deeper than `log2 n` ([[DS-06.02]]).

**In one breath.** One link per call; undoing cuts the newest one.

**Check on the tiny example.** After the undo: parents 1 1 3 3, two groups ✓.

### What it costs

`find` and `unite`: `O(log n)`. `undo`: `O(1)`. Memory: one number per call.

### Example problem E1: unite, undo, count

> **Problem.** Process `1 a b` (unite), `2` (undo the latest unite, if any) and `3` (print the number of groups).
>
> Limits: `n ≤ 8`, `q ≤ 30` in the tests.
>
> Example: unite 1 with itself, then ask: still `n` groups.

**From first reading to a plan.** Only the latest call is undone. The structure above, with the log. "If any": test for an empty log.

**Testing.** The output was compared with rebuilding the groups from the list of remaining unions at every question.

{{code: DS-13/dsu.contest.cpp region=snippet}}

### Two kinds of undo

There are two meanings of "undo", and the statement must tell which one is meant.

| | undo the last **call** | undo the last **effective** union |
|---|---|---|
| entry for an ineffective call | −1 | none |
| used for | "take back the last command" | going back to a mark |
| code | here | [[DS-14.02]] |

**An example where they differ.** Three people: `unite 1 2`, `unite 2 1`, `undo`. With the first meaning, the second call is taken back: 1 and 2 stay together, 2 groups. With the second meaning, the first union is reversed: 3 groups.

### A history with three levels

How much history do you need? Three methods, from the easy to the hard one.

**1. Going back only** (this section). The state is always the newest one.

**2. Asking old states, but changing only the newest.** "Were `a` and `b` connected at the time `t`?", online. For this there is a beautiful solution without any tree: write at each root, when it is hung, the **time** of the union.

- `find(x, t)`: go up as long as the link was made at a time `≤ t`.
- Connected at the time `t`: both give the same root.

Why does it work? A vertex is hung only once, and the links on a way up have growing times: a root gets its own parent only after it has received its children. So at the time `t` the way up ends where the first later link comes.

**Example.** Time 1: unite 1, 2. Time 2: unite 3, 4. Time 3: unite 2, 3. The links: 2 under 1 (time 1), 4 under 3 (time 2), 3 under 1 (time 3).

| question | way of the first | way of the second | connected? |
|---|---|---|---|
| 1 and 4 at time 2 | 1 is a root | 4, 3 (the next link has the time 3) | no |
| 1 and 4 at time 3 | 1 | 4, 3, 1 | yes |
| 3 and 4 at time 1 | 3 | 4 | no |
| since when 2 and 4? | 2, 1 (time 1) | 4, 3 (time 2), 1 (time 3) | since time 3, the largest one |

The sizes at the time `t` need a list per root: (time, size), with binary search.

**3. Changing old states too.** Now the history branches. Store `parent` and `size` in the versioned array of [[DS-13.03]]. A version of the DSU is a pair of roots. `find` reads `log2 n` parents with `log2 n` steps each: `O(log² n)`. A union makes two writes, so about `2·(log2 n + 1)` nodes. For `n = q = 10^5` that is about 3.6·10^6 nodes.

> [!pause] Quick check
> Which level do you need for "after each new road: which was the first road that connected `a` and `b`"?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Level 2: only the newest state grows, but one asks about the past.
>
> </details>

### Building level 2 step by step

What has to be changed in the code of this section to get time stamps?

1. An array `when[x]`, at the start infinite for all: "not hung yet".
2. In `unite(a, b, time)`: after `parent[b] = a`, also `when[b] = time`.
3. `find(x, t)`: `while (when[x] <= t) x = parent[x];`. For a root, `when` is infinite, so the loop ends there by itself.
4. The log and `undo` are not needed.

"Since when are `a` and `b` connected?" can be answered without binary search. As long as `a` and `b` are different: take the one with the **smaller** `when` and go up one step from there, and remember this time. If both are infinite and the vertices are different, they are not connected. The last time remembered is the answer. This works because the times grow on the way up: whoever has the earlier link cannot be the meeting point.

**In the example** for 2 and 4: `when[2] = 1`, `when[4] = 2`. Go up from 2: 1, with the time 1. Now 1 (infinite) and 4 (time 2): go up from 4: 3, time 2. Now 1 and 3 (time 3): go up from 3: 1, time 3. Both are at 1: the answer is 3 ✓.

This is a short, fast and online solution for a problem that is often solved with parallel binary search ([[DS-14.04]]) or a reconstruction tree ([[GR-05.10]]).

### Branching, but everything known in advance

As with arrays, one can walk through the tree of versions with a DFS and a single DSU with undo. Entering: `unite`. Answer the questions of this version. Visit the children. Leaving: `undo`.

**Example.** Four people. Version 1 = version 0 plus (1, 2). Version 2 = version 1 plus (3, 4). Version 3 = version 0 plus (2, 3). The walk: enter 1 (3 groups), enter 2 (2 groups), leave 2, leave 1 (4 groups again), enter 3 (3 groups). The question "are 1 and 3 connected in version 3?": no, there 2 and 3 are together, and 1 is alone ✓.

That costs `O((n + q)·log n)` and hardly any memory. So for contests: first ask whether offline is allowed. The persistent version is the last resort.

### A test that finds nearly everything

Generate random calls for 6 people: unite, undo, and the question about the number of groups. Beside the structure, keep a plain list of the calls that are still valid. `undo` removes the last one from the list. At each question, build the groups anew from the list and compare not only the number, but also "are `a` and `b` together?" for all pairs, and the size of each group. The number alone hides mistakes: a DSU can have the right number of groups with the wrong members.

### Undoing in a different order

"Remove the **oldest** union" (as in a queue: a window that moves over a list of edges). The pile can only remove the newest. Two ways out:

- **All known in advance:** lifetimes and the tree over time ([[DS-14.03]]).
- **Two piles as a queue:** keep the edges in an order in which the next ones to be removed lie on top. From time to time, take off a part of the pile and put it back in a different order. With a clever choice, each edge is moved `O(log q)` times on the average. This is known as the "queue undo trick"; [[DS-14.08]] builds it step by step.

You should know that the second method exists. In most problems with a window, the answer changes monotonically and another method is shorter.

### Where the picture breaks

> [!picture] Where the drawing program differs
> There, "undo" remembers everything: positions, colours, texts. Here it remembers only one number.
>
> | The picture suggests | What is true |
> |---|---|
> | after "undo" there is also "redo" | not here: the entry is gone; whoever wants it must store the pairs |
> | any step can be selected in the history | only the newest |
> | the groups know their members | only the way up is known; listing the members needs additional data |
> | a click without effect leaves no trace | here it does, on purpose: the entry −1 |

### Mistakes and misconceptions

> [!watch] No entry for a call that changed nothing
> `unite 1 2`, `unite 2 1`, `undo`: the second call did nothing. Without an entry, `undo` cancels the first one, and 1 and 2 are apart, although they should be together. Write -1 for "nothing happened".

> [!watch] Undoing with an empty log
> One `undo` too many reads `log.back()` of an empty list. That is undefined: a crash, or a random number that is used as a root. Test `log.empty()` first, and decide what the task wants then.

> [!watch] Path compression together with times
> Each link stores **when** it was made. If you hang vertex 7 directly under the root, its link gets one time for several, and "were 7 and 3 together at time 4?" gets a wrong answer. Use union by size alone; the ways stay short.

> [!watch] Cutting off before correcting the size
> The root `b` hangs under `a`. If you first set `parent[b] = b` and then subtract from `size[parent[b]]`, you subtract from `b` itself: `a` stays too large, and `b` becomes 0. Note `a = parent[b]`, correct `size[a]`, then cut.

> [!watch] Sizes at old times
> In level 2, `size[root]` is the **present** size. For the time `t`, a list is needed.

> [!watch] Path compression in persistent arrays
> Every `find` would write new parents, and each write costs a new path of 18 nodes, although the question changes nothing. Memory grows with the questions. Only union by size is useful here: ways stay below 20 steps without writing.

> [!watch] Weighted DSU without storing the weight
> With potentials ([[DS-06.06]]), the weight of the cut link must be reset too.

### Check yourself

**1. Compute by hand.** Five people: `unite 1 2`, `unite 3 4`, `unite 1 4`, `undo`, `undo`. How many groups?

<details class="answer">
<summary>Answer</summary>

4: only 1 and 2 are together.

</details>

**2. Compute by hand.** The log after `unite 1 2`, `unite 2 1`, `unite 3 1`?

<details class="answer">
<summary>Answer</summary>

2, −1, 3. The first call hangs 2 under 1. The second changes nothing, and −1 stands for that. The third hangs 3 under 1.

</details>

**3. Predict.** How long is a way up at most with 10^6 people?

<details class="answer">
<summary>Answer</summary>

19 links, since `2^19 ≤ 10^6 < 2^20`.

</details>

**4. True or false.** In level 2, the times on a way up are strictly growing.

<details class="answer">
<summary>Answer</summary>

True. A vertex can receive a child only while it is a root, so before it is hung itself.

</details>

**5. Find the bug.** A program for level 2 compares the times with `<` in place of `<=`.

<details class="answer">
<summary>Answer</summary>

Then a union at the time `t` is not yet visible at the time `t`. For the statement "after the step `t`" that is wrong.

</details>

**6. What changes if.** `undo k` is to take back `k` calls at once?

<details class="answer">
<summary>Answer</summary>

Call `undo` `k` times. On the average it is cheap, since each entry is taken off only once.

</details>

**7. Explain it back.** Why is one number per union enough?

<details class="answer">
<summary>Answer</summary>

The hung root tells, by its parent, under whom it was hung. And its own size tells how much has to be subtracted. Nothing else was changed.

</details>

### Change one thing

In addition, each group should know its smallest member. Predict what an entry must contain now.

The old minimum of the root `a`. It cannot be calculated from the new one: `min(5, 3) = 3` does not tell whether there was a 5. So an entry is a pair (hung root, old minimum).

### Quick recap

- An entry per call, −1 for calls without effect.
- `undo` cuts the newest link and corrects size and number.
- Asking old states online: time stamps at the links.
- Changing old states: persistent arrays, `O(log² n)`.
- Offline: DFS over the tree of versions with one DSU.
