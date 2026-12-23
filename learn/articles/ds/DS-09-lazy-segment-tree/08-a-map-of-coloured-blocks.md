---
id: DS-09.08
title: "A map of coloured blocks: painting ranges without a tree"
level: L5
hard: false
prereqs: [DS-09.03, LNG-18.01]
cues: ["paint a range with one colour", "range assign", "set of disjoint intervals", "merge intervals online", "Chtholly tree", "old driver tree", "coordinates up to 10^18"]
---

> [!story] The very long fence
> A fence has a billion billion posts. Painters come one after the other. Each paints a range of posts in one colour, over whatever was there before. After each painter, the owner asks how many posts are blue.
>
> A segment tree over `10^18` posts needs nodes created on demand and a lazy tag. But look at the fence. After 100,000 painters it has at most about 200,000 blocks of one colour. Why not store the blocks?

### The picture

> [!picture] Strips of tape on a table
> The line is covered by strips of coloured tape, end to end, with no gaps. To paint a range, cut the tape at both ends of the range, peel off everything in between, and stick down one new strip.
>
> | On the table | In the program |
> |---|---|
> | a strip and where it begins | one entry of the map: start and colour |
> | where a strip ends | the start of the next entry |
> | a cut with a knife | `split(p)` |
> | peeling off strips | erasing a range of entries |
> | the new strip | one inserted entry |

![Painting 4 to 9 cuts the tape twice, removes what lies between and adds one strip](img/paint.svg)

### The idea in plain words

Keep a `map` from the first post of each block to its colour. The end of a block is not stored, since it is where the next one begins. Two operations are enough. A **cut** makes sure that some block starts at a given post. A **paint** cuts at both ends, removes all blocks in between and inserts one.

This looks slow, because one paint may remove thousands of blocks. But each block can be removed only once, and each paint creates at most three. So over the whole run, very little is removed per paint.

### A tiny example by hand

A fence with posts 0 to 9, all in colour 0. Ranges include the left end and exclude the right end.

| Step | Blocks afterwards | Posts per colour |
|---|---|---|
| start | [0,10) 0 | 0: 10 |
| paint [2,6) with 1 | [0,2) 0, [2,6) 1, [6,10) 0 | 0: 6, 1: 4 |
| cut at 9 | [0,2) 0, [2,6) 1, [6,9) 0, [9,10) 0 | no change |
| cut at 4 | [0,2) 0, [2,4) 1, [4,6) 1, [6,9) 0, [9,10) 0 | no change |
| paint [4,9) with 2 | [0,2) 0, [2,4) 1, [4,9) 2, [9,10) 0 | 0: 3, 1: 2, 2: 5 |

Colour 0 still has posts 0, 1 and 9, that is 3 ✓.

A cut never changes the fence. It only writes one block as two. So you may cut wherever it is useful.

### The precise version

The map holds pairs (start, colour). A guard entry at position `n` marks the end, so every block has a next one.

`split(p)`: find the first entry with a start of at least `p`. If it starts exactly at `p`, nothing has to be done. Otherwise step back to the block that contains `p` and insert a new entry at `p` with the same colour.

`paint(l, r, colour)`: cut at `r`, cut at `l`, walk over the blocks between the two and subtract their lengths from their colours, erase them, insert one block.

{{code: DS-09/paint.main.cpp region=ribbon}}

Reading the colour of a post `p` is one search: the last block that starts at or before `p`.

### Why it works

**The state is always correct.** After each operation the entries start at 0, their starts are increasing, and each post belongs to the last entry at or before it. A cut keeps all colours. A paint removes exactly the blocks inside `[l, r)`, since the two cuts made both ends borders.

**The total work is small.** Count the entries. At the start there are two. Each paint adds at most two by cutting and one by inserting. So `q` paints create at most `3q + 2` entries. Each erased entry was created before, and it is erased only once. So all paints together erase at most `3q + 2` entries, although a single one may erase many. This is an amortised bound ([[CPX-02.02]]).

**In one breath.** Peeling is paid for by sticking.

### What it costs

`O(log q)` per created or erased entry, so `O(q log q)` in total. The length of the line does not matter at all. The memory is one map entry per block, about 50 bytes.

The bound needs one thing: every operation that **walks** over many blocks must also **merge** them. That is true for paint. It is not true for a question that only looks. See the traps below.

### Example problem E1: the biggest colour

> **Problem.** A line has `n ≤ 10^18` posts, all white. There are `q ≤ 2 · 10^5` operations: paint a range, or print how many posts have the colour `c`.
>
> Example: `n = 10`, paint [2, 6) with 1, paint [4, 9) with 2. The counts for the colours 0, 1 and 2 are 3, 2 and 5.

**From first reading to a plan.** The questions are about the whole line, not about a range. So one counter per colour is enough, and paint updates the counters while it peels. A question costs one lookup.

The same frame solves many relatives. Whenever a block of length `len` and colour `c` disappears, call `remove(len, c)`; whenever one appears, call `add(len, c)`. What the two functions do depends on the task: a sum of squares of block lengths, a multiset of lengths, a Fenwick tree over positions.

### Worked example: the last painter offline

Paint operations also appear in disguise. "For each query `r`, how many different values does the block `[l, r]` have?" can be read as painting: when the scan reaches position `r`, the time stamp `r` is painted on the range where the value becomes the newest. Problems of the form "every operation replaces a whole range; for each moment, sum up something over positions" become a stream of `add` and `remove` calls, and a Fenwick tree indexed by time stamp answers them.

So the map is a machine that turns range painting into `O(q)` simple events in total. That is its most valuable use at 2000 and above. The problem then has two halves: the map produces the events, and a second structure stores them.

### A set of free intervals

The same idea with only two colours, "taken" and "free", is worth its own look. You then store only the taken intervals, without the free ones.

- **Insert `[l, r)`:** find the intervals that touch it, take the smallest start and the largest end, erase them, insert the union.
- **Is `x` taken?** Look at the last interval that starts at or before `x` and compare its end.
- **First free place at or after `x`:** if `x` is taken, it is the end of that interval. This assumes that touching intervals were merged.

{{code: DS-09/paint.main.cpp region=taken}}

The loop in `take` erases every interval that touches the new one. By the same argument as before, all erasures together are bounded by the number of insertions. The typical task: seats in a very long row are booked in ranges, and between the bookings somebody asks for the next free seat behind a given one. Another one: rain falls on ranges of a road, and you want to know after each shower how much of the road is wet. For that, keep the total length, subtract each erased interval and add the merged one.

For whole numbers, decide whether `[1, 3]` and `[4, 6]` count as touching. In half-open form they are `[1, 4)` and `[4, 7)`, which share the border 4, so the question answers itself.

### When the test data are random

A famous trick goes one step further. Suppose there are other operations, such as "add 5 to a range" or "print the sum of the 3rd powers over a range". Do them with a plain loop over the blocks in the range. That breaks the bound: 100,000 different blocks and 100,000 questions are `10^10` steps.

But if the ranges are **random** and about a quarter of the operations are paints, each paint wipes out about a third of the line. The number of blocks drops quickly to something like `log n`, and the loop is very short. This version is known as the **Chtholly tree** or "old driver tree". Use it only when the statement says that the input is random. On ordinary tests somebody has written the case that breaks it.

### Where the picture breaks

> [!picture] Where the tape misleads
>
> | The picture suggests | What is true |
> |---|---|
> | walking over strips is always cheap | only if the strips you walk over disappear |
> | neighbouring strips differ in colour | after a cut or a paint two neighbours may have the same colour; merge them if the task counts blocks |
> | you can count in any range | a count inside `[l, r)` needs a second structure, such as a tree or a Fenwick tree |

### Mistakes and misconceptions

> [!watch] Cutting at `l` before `r` and keeping both iterators
> In a `map`, iterators stay valid, so either order works. In versions based on `set` that erase and re-insert the block, a cut at `r` can destroy the iterator for `l`. Cutting at `r` first is safe in both.

> [!watch] Forgetting the guard
> Without the entry at `n`, the last block has no end, and `next(it)` runs off the map.

> [!watch] Mixing closed and half-open ranges
> With a closed `[l, r]`, the second cut is at `r + 1`. One missing `+ 1` leaves a single post in the old colour.

> [!watch] Counting blocks that only touch
> After painting [0, 5) and [5, 10) with the same colour, the map has two entries. If the task asks for the number of blocks, look at both neighbours and merge equal ones.

> [!watch] A question that runs over all blocks
> Each question adds up all blocks of its range. With 50,000 blocks and as many questions that is 2.5 · 10^9 steps. The proof for painting works because blocks **disappear**; here none does. Keep the sums per colour, or use a Fenwick tree as well.

> [!watch] Using `operator[]` to read a colour
> `block[p]` inserts a new entry with colour 0 if `p` is not a start. Use `upper_bound` and step back.

> [!watch] Using an iterator after erasing it
> A loop that calls `erase(it)` and then `++it` moves an iterator whose element no longer exists. It often works at home and crashes on the judge. Cut at both ends first, then remove the whole stretch in one call: `erase(first, last)`.

### Check yourself

**1. Compute by hand.** Posts 0 to 7, colour 0. Paint [0, 3) with 1, then [2, 5) with 1, then [1, 4) with 2. How many posts have colour 1?

<details class="answer">
<summary>Answer</summary>

After two paints posts 0 to 4 have colour 1. Then 1, 2 and 3 become 2. Posts 0 and 4 remain, so the answer is 2.

</details>

**2. Predict.** How many entries can the map have at most after 5 paints?

<details class="answer">
<summary>Answer</summary>

Each paint raises the number of blocks by at most 2: one block becomes three. So there are at most 11 blocks, and 12 entries with the guard.

</details>

**3. Explain it back.** A single paint erased 90,000 blocks. Why is the program still fast?

<details class="answer">
<summary>Answer</summary>

Those 90,000 blocks had been created by at least 30,000 earlier paints. Each creation pays for one later removal. No block is removed twice.

</details>

**4. Find the bug.** `for (it = first; it != last; ++it) cells[it->second] -= it->second - it->first;`

<details class="answer">
<summary>Answer</summary>

`it->second` is the colour, not the end. The length is the start of the next entry minus the start of this one.

</details>

**5. What changes if.** each paint must also report how many posts really changed their colour?

<details class="answer">
<summary>Answer</summary>

While peeling, add up the lengths of the blocks whose colour differs from the new one. Nothing else changes.

</details>

**6. A cost question.** One single paint can remove 100,000 blocks. Why is the total time still small?

<details class="answer">
<summary>Answer</summary>

Each paint creates at most three blocks: the new one, and a rest on each side. A block can be removed only once. So `q` paints remove at most about `3q` blocks plus those from the start, and each removal costs `O(log n)`. An expensive paint has been paid for by many cheap ones before.

</details>

### Change one thing

Instead of a colour, each paint now **adds** 1 to all posts in the range. Predict whether the bound survives.

It does not. Adding does not merge blocks. After `q` operations there may be `2q` different blocks, and each new operation may walk over all of them. For adding, use a difference array, a Fenwick tree or a lazy segment tree ([[DS-09.02]]).

### Quick recap

- Store only the starts of the blocks and their colours, with a guard at the end.
- Paint = cut, cut, peel, stick.
- Total cost `O(q log q)`, since each peeled block was created once.
- The method turns range painting into a stream of "block added" and "block removed" events.
- Loops that do not remove blocks are safe only for random data.
