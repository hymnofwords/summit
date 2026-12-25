---
id: DS-11.03
title: "Sqrt on queries (rebuild every √q)"
level: L5
hard: false
prereqs: [DS-11.02]
cues: ["rebuild every sqrt q operations", "buffer of pending updates", "batch updates", "offline in blocks of queries", "nearest red node", "static structure with few changes"]
---

> [!story] The accountant's sticky notes
> An accountant has a ledger with running totals printed on every page. Changing one entry means reprinting all the totals that follow it, an hour of work.
>
> So the accountant does not reprint. Each change goes on a sticky note. When someone asks for a total, the accountant reads the printed figure and adjusts it by the notes. When the pile of notes grows thick, the ledger is reprinted once and the notes are thrown away.

Some structures are superb to query and terrible to update. **Rebuilding every few operations** keeps them usable: hold recent changes in a short list, apply them at query time, and rebuild when the list reaches about `√q`.

### The picture: print, patch, reprint

> [!picture] A book and its corrections
> The printed book is fast to read. Corrections are few, so reading them all is quick.
>
> | With the ledger | In the program |
> |---|---|
> | printed totals | the static structure |
> | sticky notes | the `pending` list |
> | reading a total plus notes | answering a query |
> | reprinting | rebuilding |
> | how thick a pile is allowed | the limit `B` |

![A timeline with a rebuild after every few changes.](img/rebuild.svg)

### The idea in plain words

**Old answer plus recent corrections.** A query uses the structure as it was at the last rebuild, then accounts for each pending change one by one.

**The pile is bounded.** With at most `B` notes, a query costs `O(B)` extra.

**Rebuilds are rare.** With `q` operations there are at most `q / B` rebuilds, each `O(n)`.

### A tiny example by hand

Array `1 2 3 4` with a rebuild after every two changes.

> [!pause] Before the table: predict
> After adding 10 at position 1, what is the sum of the whole array, and where does the 10 come from?

{{trace: DS-11/rebuild.trace.md}}

The first sum is the printed total 10 plus the pending 10. The second change fills the list, so the prefix sums are recomputed and the list is emptied.

### The precise version

State: `a`, the prefix sums of `a`, and a list of `(index, delta)` not yet applied.

- **add(i, d):** append to the list; if its length reaches `B`, rebuild.
- **rebuild:** apply all deltas to `a`, clear the list, recompute prefix sums.
- **sum(l, r):** `prefix[r+1] - prefix[l]`, plus the deltas of pending indices inside `[l, r]`.

{{code: DS-11/rebuild.teach.cpp region=solve}}

Rules to remember:

1. **The structure reflects the last rebuild only.**
2. **Every pending change must be considered by every query.**
3. **Rebuild clears the list.**
4. **Choose** `B` **from the number of operations,** about `√q` when a rebuild costs as much as `q` queries scan.

### Why it works

**In one breath.** The true array is the rebuilt array plus the pending changes, and sums are linear.

**Proof.** Invariant: the real value at `i` is `a[i]` plus the sum of pending deltas at `i`. It holds after `add`, which appends the delta, and after `rebuild`, which moves deltas into `a`. So the real sum over `[l, r]` is the sum of `a` there, which the prefix array gives, plus the pending deltas inside the range.

**Check on the tiny example.** Printed `0 1 3 6 10`, pending `+10` at position 1: total `10 + 10 = 20`. ✓

### What it costs

A rebuild is `O(n)`; there are `q / B` of them. Each query is `O(B)`. Total `O(n q / B + q B)`, smallest at `B = √n`; with `n` and `q` of the same size this is `O(q √n)`.

| `B` | rebuild work | query work |
|:---:|:---:|:---:|
| 1 | `q x n` | almost nothing |
| `√n` | `q √n` | `q √n` |
| `q` | none | `q x q` |

The two ends of the table are the two naive methods. The middle row is the compromise.

### Example problem E1: the ledger

> **Problem.** `n` numbers; `1 i d` adds `d` to `a_i`; `2 l r` prints a range sum.
>
> Limits: `1 ≤ n, q ≤ 10^5`.
>
> Example: `1 2 3 4`: add 10 at position 2, then the total is `20`.

**Plan.** Prefix sums, pending list, rebuild at `B`.

**Testing.** The program was compared with a plain array and `accumulate`.

**Contest version.**

{{code: DS-11/rebuild.contest.cpp region=snippet}}

A Fenwick tree does this particular problem better. It is shown because the pattern is easy to see here, and it still works where no tree exists.

### Where it really earns its keep: nearest red node

A tree has one red node at the start. Operations paint a node red, or ask the distance from a node to the nearest red node.

- A multi-source breadth-first search from all red nodes gives `near[v]` for every `v` in `O(n)`. That is the static structure.
- Newly painted nodes go to a list. A query answers `min(near[v], dist(v, u))` over the pending nodes `u`, with each distance found by the lowest common ancestor, see [[TR-03.07]].
- When the list reaches `√q`, run the search again from all red nodes.

No standard tree handles this as also.

### Worked example: nearest red on a path

On the path `1-2-3-4-5-6`, node 1 is red, so `near = 0 1 2 3 4 5`. Paint node 6: it joins the list. Ask node 5: `min(4, dist(5, 6) = 1) = 1`. With `B = 1` the search would now run and give `near = 0 1 2 2 1 0`.

### Offline in groups of queries

A related version reads all operations first and splits them into groups of `B`. At the start of a group, build a structure from everything that will **not** change during the group. The few elements that do change are handled by brute force within the group. This solves problems such as connectivity with a few edges added and removed: union the untouched edges once, then for each query add the group's active edges and undo them afterwards with a union-find that records its changes.

### Deletions by the same idea

If the structure supports insertion but not deletion, keep a second structure of the same kind holding deleted items, and subtract its answers. That works for counts and sums. It does not work for minima, since a minimum cannot be subtracted.

### Choosing what goes on the notes

The pending list should hold exactly what the static structure does not yet know, in a form each query can evaluate quickly. For sums it is an index and a difference. For nearest red node it is only the node. For "count strings from a set that occur in a text", with strings added over time, the static part is one automaton over the old strings and the pending part is a short list matched directly; when the list is full, rebuild the automaton with all of them.

A test for a good design: a query must be able to combine the old answer with one note in constant or logarithmic time. If it cannot, the method does not apply, however small the list is.

### A relative: levels instead of one list

If you only **insert**, you can keep several static structures, with sizes that are powers of two. Thirteen elements lie in structures of size 8, 4 and 1. A new one makes a second structure of size 1, so the two merge into 2. The next merges further, like carrying in binary addition. Each element takes part in at most `log n` rebuilds.

### Where the picture breaks

> [!picture] Where sticky notes stop working
> Notes must be easy to apply.
>
> | The picture says | What to remember |
> |---|---|
> | adjust the printed figure by each note | each pending change must be combinable with the old answer |
> | reprinting is affordable | if a rebuild is `O(n log n)`, choose a larger `B` |
> | notes only add | removal from a minimum cannot be patched |
> | the pile is small | keep `B` fixed by count, not by time |

### Mistakes and misconceptions

> [!watch] Answering from the last rebuild only
> Array `1 2 3 4`, add 10 at position 1, ask for the total: the stored prefix sums say 10, the truth is 20. The structure is out of date until the next rebuild. Go through the pending list and add every change that lies inside the range.

> [!watch] Rebuilding after each update
> Then the pending list always has one entry, and every update costs `n` steps: 10^10 for `n = q = 10^5`. The gain comes from waiting. Rebuild when the list has `B` entries, and only then.

> [!watch] Never clearing the list
> After the rebuild the 10 is part of the prefix sums. If it also stays in the list, the next query reports 30 instead of 20. Clear the list in the same function that rebuilds, as its last line.

> [!watch] Patching a stored minimum when a value rises
> The array is `4 7`, the stored minimum 4. Now the 4 becomes 9. `min(4, 9)` still says 4, but the minimum is 7. A pending **increase** cannot be repaired from the minimum alone. Keep the changed positions out of the stored structure, or use one that supports deletions.

> [!watch] Choosing B from the number of queries alone
> The cost is `q · B` for the pending lists plus `(q / B) · n` for the rebuilds. For `n = 10^4` and `q = 10^6`, `B = √q = 1,000` costs about 10^9, while `B = √n = 100` costs 2·10^8. "Rebuild every √q" is a good rule only when `q` and `n` are of similar size.

> [!watch] Allocating memory in every rebuild
> With 1,000 rebuilds of 100,000 elements, a fresh `vector<vector<int>>` each time may take longer than the calculation itself. Keep the arrays global, and overwrite or `assign` them. The same goes for a recursive search: rebuilds are the hot loop of this method.

> [!watch] Adding up two assignments to the same place
> The value 2 is set to 5, then to 8. Stored as differences to the **old array** these are +3 and +6, and the sum shows 11 instead of 8. Store each difference to the current value: +3, then +3. Or keep only the latest assignment per position.

### Check yourself

**1. Predict.** `q = 10^4` updates with `B = 100`: how many rebuilds?

<details class="answer">
<summary>Divide</summary>

`100`.

</details>

**2. True or false.** Queries cost `O(1)` in this method.

<details class="answer">
<summary>Pending scan</summary>

False. Each query must also look at the pending list, which holds up to `B` changes, so it costs `O(B)`.

</details>

**3. Find the bug.** `rebuild` recomputes prefix sums but keeps the list.

<details class="answer">
<summary>Double</summary>

The changes are counted twice: once inside the new prefix sums, and once more by each later query. Clear the list after the rebuild.

</details>

**4. What changes if...** rebuild costs `O(n log n)`?

<details class="answer">
<summary>Balance</summary>

Balance again: `q · B` against `(q / B) · n log n` gives `B` about `√(n log n)`. Rebuilds are dearer, so you do them less often.

</details>

**5. Compute by hand.** Nearest red from node 4 after painting 6, before any rebuild.

<details class="answer">
<summary>Minimum</summary>

`min(3, 2) = 2`.

</details>

**6. Explain it back.** Why is the total about `q √n`?

<details class="answer">
<summary>Two sums</summary>

There are `q/√n` rebuilds for `n` steps each, that is `q√n`. Each question looks at up to `√n` changes since the last rebuild, together `q√n` as well.

</details>

### A longer walk through the lamp problem

Take a single row of ten cells with one lamp in cell 1, and `B = 2`. The first search gives distances `0` to `9`.

1. Ask cell 10. The stored value is 9 and nothing is pending. Answer 9.
2. Add a lamp at cell 8. It goes on the list.
3. Ask cell 10. The stored value is still 9. The pending lamp is 2 steps away. Answer 2.
4. Add a lamp at cell 4. The list now holds two lamps, so the search runs again from cells 1, 8 and 4, and the list is emptied.
5. Ask cell 6. The stored value is 2, reached from cell 8 or cell 4. Answer 2.

Notice that the stored distances are never wrong in a dangerous way. They can only be too large, because lamps are only added. Taking the minimum with the pending lamps repairs exactly that.

On a grid with no obstacles, the distance to a pending lamp is the difference in rows plus the difference in columns, so no lowest common ancestor is needed. With walls, that formula fails, and the method needs a different way to measure distance to a pending lamp.

### When rebuilding beats a clever structure

A clever structure may answer in `O(log^2 n)` but take an hour to write and debug. Rebuilding is one static routine you already trust, plus a short loop. In a contest, that trade is often right when `n` and `q` are around `10^5`.

It is the wrong choice when the rebuild itself is slow, such as `O(n^2)`, or when a time limit leaves no room for a factor of `√q`. Estimate the count of basic steps first: `q √q` for `q = 10^5` is about `3 * 10^7`.

### Rebuilding by count or by cost

The rule "after `B` changes" is the simplest trigger. Another is to rebuild when the total pending work since the last rebuild exceeds the cost of rebuilding. It adapts to inputs where queries are rare: if nobody asks, the pile costs nothing and need not be cleared. It never does more than about twice the work of the best schedule.

### Change one thing

Operations may also un-paint a node. Predict. The distance array cannot be patched downward safely. Use the offline grouping: build from nodes that stay red through the whole group, and check the others directly.

### Variants and extensions

- **Query groups with rollback.** Join the edges that stay during the whole group. Add the few others per query and undo them ([[DS-14.02]]).
- **Insert into an array** by rebuilding, or by splitting blocks.
- **Logarithmic method:** rebuild in doubling sizes for insert-only data.
- **Time blocks on graphs.** Within one block the changes touch at most about `2√q` vertices. Shrink everything else once, and answer on the small rest.

### What to practise next

- Code the nearest-red-node problem.
- Measure different `B`.
- Continue with Mo's order.

### Quick recap

- Static structure plus short pending list.
- Query: old answer, then corrections.
- Rebuild when the list reaches `B`.
- Total `O(q √n)`.
