## The 60-second version

**Advanced segment trees** are seven ways to stretch the tree you already know. Each one keeps the halving shape and changes one assumption.

1. **A tag cannot work out the new sum.** Keep the maximum, its count and the second maximum, and tag only when the sum is exact ([[DS-17.01]]).
2. **The range is huge.** Create a node only when an update passes through it ([[DS-17.02]]).
3. **Two dimensions.** Put a Fenwick tree inside each block of a Fenwick tree ([[DS-17.03]]).
4. **Lines that exist only on a range.** Cover the range, then run the Li Chao insert in each block ([[DS-17.04]]).
5. **Statistics of every subtree.** Pour the children's sparse trees into the parent's ([[DS-17.05]]).
6. **Old versions with range updates.** Never write to a shared node ([[DS-17.06]]).
7. **Values that grow at steady rates.** Keep the leader and the next time it changes ([[DS-17.07]]).
8. **The update has no tag, but each value changes only a few times.** Go down to the leaves and skip blocks where nothing changes ([[DS-17.08]]).

### One-minute example

Cap the array 9 9 4 8 at 8.5. The root knows its maximum 9, held twice, and its second maximum 8. The cap lies between them, so only the two 9s move. The sum falls by 2 × 0.5, and no child is visited. A cap of 7 would pass below the second maximum, so the walk must go down.

### What ties these together

Each lesson asks the same two questions. What does a node have to remember so that its answer is exact? Which nodes must be touched, and can the others be shared, skipped or never built? Beats remembers more to skip more. Sparse trees skip what is empty. Persistence shares what is unchanged. A kinetic tree skips what cannot have changed yet.

## Use this when

- Updates say **"at most v"** or **"at least v"** on a range and you need **sums**.
- Positions go up to **10^9** and questions cannot be read ahead.
- Points sit on a **plane** and you ask about rectangles.
- **Segments of lines** arrive and you want the best one at a point.
- Each **subtree** needs a frequency statistic.
- Updates branch from **earlier versions**.
- Every value **changes with time** and time only moves forward.

Choose something simpler when you can. Range add with sums needs ordinary lazy propagation. Known coordinates call for compression. Whole lines need the plain Li Chao tree. If all operations are known ahead, an offline sweep or rollback is often smaller than any of these.

**A range is replaced by its square roots, remainders or quotients** ([[DS-17.08]]).

### Recognition clues

| Statement says | Move | Lesson |
|---|---|---|
| "replace each value by min(value, v)", "total" | beats | [[DS-17.01]] |
| "coordinates up to 10^9", answers feed the next input | sparse tree | [[DS-17.02]] |
| "points in a rectangle", all points listed | offline BIT of BITs | [[DS-17.03]] |
| "valid from day l to day r", "cheapest" | segment Li Chao | [[DS-17.04]] |
| "for every subtree", "most frequent", "k-th" | merge trees | [[DS-17.05]] |
| "from version v", "range add" | persistent tags | [[DS-17.06]] |
| "each grows by a per day", "after day t" | kinetic tree | [[DS-17.07]] |

### Map of the article

| Lesson | What you get |
|---|---|
| [[DS-17.01]] | Break and tag conditions, the potential proof, chmax and add |
| [[DS-17.02]] | A node pool, walking down, painting on demand |
| [[DS-17.03]] | Dense, offline and rectangle-add Fenwick trees |
| [[DS-17.04]] | Segments of lines, two layers of descent |
| [[DS-17.05]] | Merging, retirement proof, subtree answers |
| [[DS-17.06]] | Permanent tags and copy-before-push |
| [[DS-17.07]] | Flip times and heating |
| [[DS-17.08]] | Square roots, remainders, divisions, and the spread argument |

The lessons stand mostly alone. Read .02 before .05. Read [[DS-09.01]] before .01 and .06.

## When you're stuck on a problem like this

1. **Write what one update does to one block.** If the block's summary cannot predict its new summary, ask what extra fact would let it.
2. **Count the positions that are ever non-default.** If there are few, build on demand or compress.
3. **Ask what is known ahead.** Offline usually means less code.
4. **Draw which nodes are shared.** If two versions or trees share a node, no one may write to it.
5. **Estimate memory before code.** Nodes per operation times operations times bytes per node.
6. **Write the slow program first.** A loop over an array checks every one of these structures.
7. **Test shapes that hurt:** equal values, one position, a chain, repeated updates on one range.

## Cheat card

| You want | You keep | Cost |
|---|---|---|
| chmin and sum | max, second max, count | `O(log n)` amortised per operation |
| chmin, chmax, add, sum | both ends and an add tag | `O(log² n)` amortised (quoted) |
| range 10^9 | index pool, 0 = missing | `O(log C)`, about 31 nodes per point update |
| rectangle sum | Fenwick in Fenwick | `O(log n log m)`; offline `O(log² k)` |
| segments of lines | line per node, two descents | insert `O(log² C)`, ask `O(log C)` |
| subtree statistics | one sparse tree per vertex, merge | `O(n log C)` total |
| versions with range add | tags never pushed, collect above | `O(log n)` nodes per update |
| values `a·t + b` | winner and flip time | query `O(log n)` |

**The three most common bugs.** Tagging when the second maximum is not strictly below the cap. Holding a reference into the node pool across `push_back`. Writing to a node that another version or tree still uses.

**Snippets.** `Beats`, `SparseSum`, `SparseCover`, `Bit2`, `OfflineBit2`, `RectBit2`, `SegmentLiChao`, `ColourForest`, `PersistAdd`, `PersistAssign`, `KineticMax`.

### Practice assignment · Seven problems

Seven original tasks, one for each lesson. Task 01 is open. Solve the others with the lesson closed, then compare. Each has starter files and a local checker in the practice folder. Run `node check.mjs 01` there.

#### 01 · Rent caps

A building lists `n` rents. `1 l r v` means no rent in flats `l` to `r` may exceed `v` from now on. `2 l r` asks for their total. `3 l r` asks how many of those flats pay the highest rent found there. Input `n q`, the rents, then `q` lines. `n, q ≤ 200,000`, rents and `v` in 1 to 10^9, flats numbered from 1.

```input
4 5
9 9 4 8
2 1 4
3 1 4
1 1 4 8
3 1 4
2 1 4
```

```output
30
2
3
28
```

The total is 30, and two flats pay the highest rent, 9. After the cap the rents are 8 8 4 8, so three pay 8 and the total is 28.

<details class="answer">
<summary>Hint</summary>

The count of the maximum is already in the node. For operation 3 walk the cover and add counts only where the block maximum equals the range maximum. See [[DS-17.01]].

</details>

<details>
<summary>02 · Seats on the night train</summary>

Seats 0 to 999,999,999 start free. Each line is `op a len`. Let `last` be the previous printed number, 0 at first. Then `l = (a + last) mod 10^9` and `r = min(999,999,999, l + len)`. `op = 1` reserves seats `l` to `r`, and `op = 2` frees them. After every line print the number of reserved seats. Input `q ≤ 100,000`, then the lines, with `0 ≤ a, len < 10^9`.

```input
3
1 10 4
1 7 9
2 0 5
```

```output
5
12
6
```

First seats 10 to 14 are reserved: 5. Then `l = 7 + 5 = 12`, so seats 12 to 21 join them: 12 in all. Then `l = 0 + 12 = 12` and seats 12 to 17 are freed, leaving 6.

<details class="answer">
<summary>Hint</summary>

The input cannot be decoded ahead, so build nodes on demand and paint. See [[DS-17.02]].

</details>
</details>

<details>
<summary>03 · Harbour survey</summary>

`1 x y w` adds `w` to the reading at point `(x, y)`. `2 x1 y1 x2 y2` prints the total reading with `x1 ≤ x ≤ x2` and `y1 ≤ y ≤ y2`. Input `q ≤ 100,000`, then the lines. Coordinates are 0 to 10^9 and `|w| ≤ 10^9`.

```input
4
1 2 3 5
1 7 1 4
2 0 0 7 2
2 2 1 7 3
```

```output
4
9
```

The first rectangle stops at y = 2, so only (7, 1) is inside: 4. The second holds both points: 9.

<details class="answer">
<summary>Hint</summary>

All points that will ever be written are in the input. Collect them first. See [[DS-17.03]].

</details>
</details>

<details>
<summary>04 · Ferry offers</summary>

`1 a b l r` offers the price `a·x + b` at every integer `x` from `l` to `r`. `2 x` prints the **highest** price offered at `x`, or `-`. Input `q ≤ 100,000`, then the lines. `x, l, r` lie in -10^9 to 10^9 and `|a|, |b| ≤ 10^9`.

```input
5
1 2 0 0 10
1 0 9 3 5
2 4
2 8
2 11
```

```output
9
16
-
```

At 4 the first offer gives 8 and the second 9. At 8 only the first applies, giving 16. At 11 none does.

<details class="answer">
<summary>Hint</summary>

Negate both numbers and keep a minimum. An empty result stays empty. See [[DS-17.04]].

</details>
</details>

<details>
<summary>05 · Median of each branch</summary>

A tree of villages is numbered so each parent has a smaller number than its child. For every village print the median skill level of its branch: itself and all descendants. With `k` values sorted, take position `⌈k/2⌉`. Input `n ≤ 100,000`, the `n` values (1 to 10^9), then the parents of villages 2 to `n`.

```input
5
5 2 9 4 4
1 1 2 2
```

```output
4 4 9 4 4
```

Village 1 sees 2 4 4 5 9, so its median is 4. Village 2 sees 2 4 4, villages 3 to 5 see one value each.

<details class="answer">
<summary>Hint</summary>

Merge count trees from the highest number down, then walk to position `⌈k/2⌉`. See [[DS-17.05]].

</details>
</details>

<details>
<summary>06 · Branching flood records</summary>

Version 0 holds `n` water levels. `1 v l r x` makes a new version from version `v` by adding `x` to positions `l` to `r`. New versions are numbered 1, 2, and so on. `2 v l r` prints the highest level there in version `v`. Input `n q`, the levels, then the lines. `n, q ≤ 100,000`, levels and `x` within 10^9 in size.

```input
4 6
5 2 8 1
1 0 1 4 10
1 1 2 3 -3
2 0 1 4
2 2 1 4
2 2 2 2
2 1 3 3
```

```output
8
15
9
18
```

Version 1 is 15 12 18 11. Version 2 is 15 9 15 11. The four questions get 8, 15, 9 and 18.

<details class="answer">
<summary>Hint</summary>

Permanent add tags work for a maximum too. A node's value includes its own tag, so the pull step adds it back. See [[DS-17.06]].

</details>
</details>

<details>
<summary>07 · Orchard heights</summary>

Tree `i` stands `h` tall on day 0 and grows `a` per day. `1 t` means it is now day `t`, never earlier than before. `2 i h a` replaces tree `i`: it stands `h` today and grows `a` per day. `3 l r` prints the tallest height among trees `l` to `r` today. Input `n q`, then `n` lines `h a`, then the lines. `n, q ≤ 100,000`, `h ≤ 10^9`, `a ≤ 10^6`, `t ≤ 10^9`.

```input
4 7
20 1
2 4
12 2
25 0
3 1 4
1 7
3 1 4
2 2 0 1
1 9
3 1 4
3 1 2
```

```output
25
30
30
29
```

On day 0 the tallest is 25. On day 7 the second tree has 2 + 28 = 30. Tree 2 is then replaced with height 0. On day 9 the third tree stands 30, and the first two trees reach 29.

<details class="answer">
<summary>Hint</summary>

Store the line `a·t + b`. A tree reset on day `t` has `b = h - a·t`. See [[DS-17.07]].

</details>
</details>

### Where to return if you get stuck

| If this went wrong | Go back to |
|---|---|
| A capped total is off | [[DS-17.01]] |
| A seat count drifts | [[DS-17.02]] |
| A rectangle misses its edge | [[DS-17.03]] |
| A price appears outside its range | [[DS-17.04]] |
| A median is one place off | [[DS-17.05]] |
| An old version changed | [[DS-17.06]] |
| A tree that grew faster is missed | [[DS-17.07]] |

### Book shelf

| Book | Where | What to read |
|---|---|---|
| Guide to CP | [[book:GCP:281\|§15.2 (p. 273)]] | Dynamic, sparse, persistent and two-dimensional trees |
| Guide to CP | [[book:GCP:283\|§15.2.4 (p. 275)]] | The two-dimensional segment tree |

Segment tree beats, merging and the kinetic tree have no book source.
