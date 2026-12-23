---
id: DS-19.06
title: "Disjoint sparse table and sqrt tree"
level: L8
hard: true
prereqs: [DS-19.05, DS-07]
cues: ["disjoint sparse table and sqrt tree", "disjoint sparse table", "sqrt tree", "static range composition", "O(1) query without inverse or idempotence"]
---

> [!story] The fixed assembly line
> A factory line has 100,000 stations that never change. Each maps a part size `x` to `a·x + b`. A planner asks millions of times: "what comes out if a part runs stations `l` to `r`?"
>
> A segment tree answers in about 30 compositions. With millions of questions, that is the whole runtime.

Ordinary tables do not work here. **Prefix sums** need an inverse, and a booth with `a = 0` has none. The **sparse table** of [[DS-07]] uses two overlapping windows. That needs **idempotence**, which means applying the same item twice changes nothing. Composing a station twice changes the result.

So you need two windows that meet but never overlap.

### The idea in plain words

Pick a wall between two positions. Store, for every position left of it, the combined booth from there to the wall. Store, for every position right of it, the combined booth from the wall to there. A range that straddles the wall is one left piece and one right piece.

Build walls at every power-of-two scale, so every range straddles some wall.

### The picture: two tape measures from a post

> [!picture] Measuring from a post
> A fence post stands in a field. You unroll one tape to the left and one to the right, marking every distance. The length from a point left of the post to a point right of it is one reading from each tape.
>
> | In the field | In the table |
> |---|---|
> | the post | a wall |
> | the left tape | suffix booths ending at the wall |
> | the right tape | prefix booths starting at the wall |
> | two readings | one composition |
> | posts at many spacings | one level per power of two |

**Where the picture breaks.** Distances add in any order. Booths must be joined left piece first. Also the tapes only measure across their own post.

![A query is one stored suffix and one stored prefix at a wall.](img/06.svg)

### Choosing the wall

Level `h` puts walls at `2^h`, `3·2^h`, `5·2^h` and so on. The question is which level splits `[l, r]`.

Write `l` and `r` in binary. Take the highest bit where they differ, say bit `h`. Above bit `h` they agree, so both lie in the same block of `2^(h+1)`. At bit `h`, `l` has 0 and `r` has 1. So `l` is left of the block's middle and `r` is right of it. That middle is a wall of level `h`.

{{code: DS-19/dst.hpp region=get}}

One XOR, one bit count, one composition.

> [!pause] First sub-idea
> Which level answers `[2, 5]` in an array of 8? Which wall does it use?
>
> <details class="answer">
> <summary>Two XOR five</summary>
>
> `2 ^ 5 = 7`, highest bit 2. Level 2 has its wall before index 4.
>
> </details>

### Building the table

{{code: DS-19/dst.hpp region=build}}

For each wall, the left side is built from the wall outward, and each new item goes **in front**. The right side is built forwards. There are `log n` levels and `n` entries per level.

### A worked example by hand

To keep the numbers readable, use "add `v`" booths. Their combination adds the values, so each table entry is a total.

{{trace: DS-19/06.trace.md}}

Ask for `[2, 5]`. Level 2 gives the total from 2 to 3, which is 5, and from 4 to 5, which is 14. Their composition adds 19, and 4 + 1 + 5 + 9 = 19.

### Why it works

> [!why] One sentence
> The highest differing bit names a wall that lies inside the range, and the two stored pieces tile the range with no overlap.

**Claim.** For `l < r`, `level[h][l]` equals the composition of items `l` up to the wall minus one. `level[h][r]` equals the composition from the wall to `r`.

**Construction.** Walls of level `h` are the middles of blocks of size `2^(h+1)`. The left loop extends the suffix one item at a time, in front. The right loop extends the prefix one item at a time, behind. Each entry is therefore correct by induction on the distance from the wall.

**Coverage.** By the bit argument, the wall of level `h` lies in `(l, r]`. So the two pieces are adjacent and cover exactly `[l, r]`. Associativity lets them be joined.

**Single item.** When `l = r` there is no differing bit, so return the item itself.

Cost: `O(n log n)` time and memory to build, `O(1)` to ask.

### A second picture: a library catalogue

> [!picture] Shelf, aisle, floor
> A library files books by floor, aisle and shelf. To collect a run that starts on one aisle and ends on another, you take the tail of the first aisle, the whole aisles between, and the head of the last.
>
> | In the library | In the sqrt tree |
> |---|---|
> | the tail of an aisle | `suf` |
> | the head of an aisle | `pref` |
> | a run of whole aisles | `between` |
> | zooming in to one aisle | going to the next layer |

**Where the picture breaks.** A librarian would walk shelf by shelf. The table has stored the answer for every run of whole aisles in advance, which only works because aisles are few.

> [!pause] Second sub-idea
> At level 1, the walls are before indices 2 and 6. What does `level[1][3]` hold?
>
> <details class="answer">
> <summary>Right of the wall</summary>
>
> The combination of items 2 and 3, read from the wall to index 3.
>
> </details>

### The sqrt tree

The sqrt tree stores fewer entries. It cuts a segment of length `2^bits` into about `√` blocks of length `2^inner`. For each segment it stores:

- `pref` and `suf` inside each block;
- `between`, the combined booth of blocks `i` to `j`, for every pair.

A query inside one block is passed to the next layer, whose segments are those blocks. A query that crosses blocks is at most `suf`, `between`, `pref`: two compositions.

{{code: DS-19/sqrttree.hpp region=build}}

The number of pairs is at most the square of the block count, which is at most about the segment length. So each layer stores `O(n)`. Each layer halves the number of bits, so there are `O(log log n)` layers.

The highest differing bit also names the layer: the one whose blocks separate `l` and `r`. A small array `layer_of` stores it, so no walk is needed.

{{code: DS-19/sqrttree.hpp region=get}}

### Is the smaller table worth it?

| n | disjoint sparse table entries | sqrt tree entries |
|---:|---:|---:|
| 1,024 | 10,240 | 11,264 |
| 131,072 | 2,228,224 | 1,703,936 |
| 1,048,576 | 20,971,520 | 14,680,064 |

I counted these from the built structures. The saving is modest at contest sizes, and at 1,024 the sqrt tree is bigger. The disjoint table is shorter to write. Use it first. Reach for the sqrt tree when memory is tight and `n` is large.

### Example problem E1: the fixed assembly line

**Statement.** 100,000 stations, fixed. 10^6 questions: what does a part of size `x` become after stations `l` to `r`?

**First thought.** Segment tree, about 30 compositions per question, 3·10^7 in all. That often passes.

**Key observation.** The array never changes and composition is associative. A disjoint sparse table pays `n log n` once and then one composition per question.

**Solution.** `DisjointSparse(booths).get(l, r)(x)`.

**Check on a tiny case.** Stations `x+1`, `2x`, `x+3`. Range 0 to 2 on 5 gives 6, 12, 15.

### A second example: maximum of 2×2 matrices

A dynamic programme on a fixed line often has a 2×2 max-plus transfer matrix per item. They are not commutative and have no inverse. A disjoint table answers "value of the DP over `[l, r]`" at once.

### A third example: a layered tree

For `n = 16`, the sqrt tree has layers of 4 bits, then 2 bits. A query with `l^r` having highest bit 3 or 2 uses the first. Highest bit 1 uses the second. Highest bit 0 is two neighbours.

### A word on testing

Use an operation that depends on the order, such as joining short strings. Then a swapped side shows at once: instead of `abcd` you read `cdab`. With sums or maxima the same mistake would go unnoticed. Run through all pairs `l ≤ r` for every length from 1 to 40, including those that are not powers of two.

### Where the picture breaks

- **Both need a fixed array.** A single change rebuilds `O(n log n)` entries. Use a segment tree then.
- **Associativity is essential.** Averages, for example, do not compose directly. Store sum and count.
- `O(1)` **means two compositions, not one lookup.** A heavy composition, like a large matrix, still costs its size.

### Mistakes and misconceptions

> [!watch] Choosing the level by length
> Eight "add 1" booths, ask for items 2 to 5. The answer is 4. Using the highest bit of `r − l` gives 2, because the wall chosen lies in the wrong place.

> [!watch] Growing the prefix in front
> Booths `x+1`, `x+1`, `2x`, `x+3`, send 5 through 1 to 3. The answer is 15. Joining the new booth before the stored ones gives 18.

> [!watch] Growing the suffix behind
> Booths `2x`, `x+3`, `x+1`, `x+1`, send 5 through 0 to 2. The answer is 14, and the wrong order gives 17.

> [!watch] No special case for one item
> Asking `[1, 1]` without it takes the bit width of 0 and reads level −1. The program crashed.

> [!watch] Stopping one level early
> Writing `(2 << h) < n` builds too few levels. On three booths, asking the whole range crashed.

> [!watch] Including the end blocks in between
> Four "add 1" booths, ask `[1, 2]`. The answer is 2. Taking blocks `bl` to `br` also counts the whole end blocks and prints 6.

> [!watch] No case for neighbours
> Ask `[0, 1]` without the special case for highest bit 0. No layer exists for it, and the program crashed.

### Check yourself

**1. Compute.** Which level of a disjoint sparse table answers `[5, 6]`?

<details class="answer">
<summary>Five XOR six</summary>

`5 ^ 6 = 3`, highest bit 1. Level 1 has a wall before index 6.

</details>

**2. True or false, with a reason.** A disjoint sparse table needs the operation to be idempotent.

<details class="answer">
<summary>No overlap</summary>

False. The two pieces never share an item. Associativity is enough.

</details>

**3. Which technique?** Static array, range GCD, many queries.

<details class="answer">
<summary>Overlap is fine</summary>

The ordinary sparse table. GCD is idempotent, so two overlapping windows work.

</details>

**4. What changes if** single items can change?

<details class="answer">
<summary>Rebuild cost</summary>

Both tables rebuild many entries for one change. Use a segment tree, which repairs only one path.

</details>

**5. Predict.** `n` is 5. How long is the array inside the sqrt tree?

<details class="answer">
<summary>Next power of two</summary>

8, the next power of two. The three extra places hold booths that do nothing.

</details>

**6. Find the bug.** `between` is filled with `then(pref, run)`.

<details class="answer">
<summary>Whole blocks</summary>

It must join whole block totals, which are `suf` of each block's first item, in order.

</details>

**7. Explain it back.** Why does each sqrt tree layer need only `O(n)` for `between`?

<details class="answer">
<summary>Square of a square root</summary>

A segment of length `L` has about `√L` blocks, so about `L` pairs. Summed over segments that is `n`.

</details>

### Change one thing

Keep the data fixed but make queries go along a tree path. Root the tree and build a table on the heavy chains of [[TR-07.01]]. Each chain piece is then one composition instead of a segment tree walk.

### Variants and extensions

- **Updates.** A changed item forces its block's `pref`, `suf` and many `between` entries to be rebuilt. That is costly in this plain form, so prefer a segment tree when items change.
- **Four Russians blocks.** For minima, small blocks of 8 or 16 with bit masks reach `O(n)` memory.
- **Range DP.** The same walls split DP ranges when the combine step is associative.

### Book shelf for this lesson

No book in the Learn shelf covers disjoint sparse tables or sqrt trees. The proofs are written here and the code is checked against a brute force.
