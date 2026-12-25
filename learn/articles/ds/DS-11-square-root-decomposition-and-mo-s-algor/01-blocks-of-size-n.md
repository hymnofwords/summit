---
id: DS-11.01
title: "Blocks of size √n"
level: L5
hard: false
prereqs: [GR-03]
cues: ["square root decomposition", "blocks of size sqrt n", "point update range minimum", "simple alternative to a segment tree", "block answers", "O(sqrt n) per query"]
---

> [!story] The librarian's shelves
> A library has 100,000 books in one long row, each with a number of pages. Readers ask, all day, for the thinnest book between two positions, and new editions keep replacing old books.
>
> Looking at every book in the range is slow. Writing down the answer for every possible range takes billions of notes. So the librarian divides the row into shelves of about 300 books and keeps one note per shelf: its thinnest book.

That one note per shelf turns a walk past 100,000 books into a walk past a few hundred. It is the plainest form of **square-root decomposition**: cut the data into blocks of about `√n` items and keep a summary of each block.

### The picture: shelves with labels

> [!picture] Read the labels, open only the end shelves
> A range of books covers some shelves completely and at most two shelves partly. For a complete shelf, read its label. For a partial shelf, look at the books one by one.
>
> | In the library | In the program |
> |---|---|
> | the row of books | the array `a` |
> | one shelf | a block of `size` elements |
> | the label on the shelf | the block's summary `best[b]` |
> | a fully covered shelf | one read |
> | a partly covered shelf | element by element |
> | a replaced book | rewrite one label |

![Nine values in three blocks; a range reads its two ends element by element and the middle block at once.](img/blocks.svg)

### The idea in plain words

**Two kinds of work, both small.** A query touches fewer than `2 x size` single elements and at most `n / size` block labels. An update rewrites one element and recomputes one label.

**Balance them.** If `size` is about `√n`, both `size` and `n / size` are about `√n`. For `n = 100,000` that is about 316, instead of 100,000.

**No clever structure is needed.** There are two arrays and two loops.

### A tiny example by hand

The array is `5 8 6 3 9 2 7 4 1` in blocks of three. Ask for the minimum of positions 1 to 7, counting from 0.

> [!pause] Before the table: predict
> Which positions are read one at a time, and which block label is used?

{{trace: DS-11/blocks.trace.md}}

Positions 1 and 2 are read singly, since their block starts at position 0 which is outside the range. Positions 3 to 5 form a whole block, so its label, 2, is used. Positions 6 and 7 are read singly, because position 8 is outside. Five reads instead of seven. On nine items the saving is tiny; on a million it is a factor of hundreds.

### The precise version

Let `size = floor(√n)` and `B = ceil(n / size)` blocks. Block `b` covers indices `b*size` to `min(n, (b+1)*size) - 1`, and `best[b]` is the minimum there.

**Update** position `i`: set `a[i]`, then recompute `best[i / size]` from its elements.

**Query** `[l, r]`: walk `i` from `l`. If `i` starts a block and the whole block lies inside the range, use `best` and jump `size` forward; otherwise take `a[i]` and step one.

{{code: DS-11/blocks.teach.cpp region=solve}}

Rules to remember:

1. **Block of index** `i` **is** `i / size`**,** with 0-based indices.
2. **A block is used only if fully inside:** `i % size == 0` and `i + size - 1 <= r`.
3. **The last block may be short,** so bound loops by `n`.
4. `size` **at least 1,** even when `n` is tiny.

### Why it works

**In one breath.** The range splits into disjoint pieces, single elements and whole blocks, and the minimum of the pieces is the minimum of the range.

**Proof.** The walk visits positions in order. Each step consumes either one element or one whole block, both entirely inside `[l, r]`, and the next step starts right after it. So the pieces are disjoint and cover the range exactly. The minimum over a union is the minimum of the minima, and `best[b]` is correct because every update recomputes it from all of its elements.

**Counting the steps.** Before the first block boundary at or after `l` there are fewer than `size` single steps. After the last full block there are fewer than `size`. In between there are at most `n / size` block steps.

**Check on the tiny example.** `min(8, 6, 2, 7, 4) = 2`. ✓

### What it costs

| operation | cost | for `n = 10^5` |
|:---|:---|:---:|
| build | `O(n)` | 100,000 |
| update | `O(√n)` | about 316 |
| query | `O(√n)` | about 950 at worst |
| memory | `n + √n` | tiny |

With `10^5` queries that is at most about `10^8` very cheap steps. A segment tree does `O(log n)`, about 34, so it is faster in theory. Blocks still win on simplicity and often come close in practice, because they read memory in order.

### Example problem E1: the thinnest book

> **Problem.** Array of `n` numbers, `q` operations: `1 i v` sets `a_i = v`; `2 l r` prints the minimum of `a_l .. a_r`.
>
> Limits: `1 ≤ n, q ≤ 10^5`.
>
> Example: values `4 3 2 1`; `2 1 4` gives `1`; after `1 4 9`, the same query gives `2`.

**Plan.** Build blocks, then handle each operation.

**Testing.** The program was compared with `min_element` over the raw array for random operations with negative values.

**Contest version.**

{{code: DS-11/blocks.contest.cpp region=snippet}}

### Sums instead of minima

For sums, an update is `O(1)`: add the difference to the element and to its block total. Queries are unchanged. This is often written with two arrays and no class at all.

**Range add, point read** is the mirror image: add to whole blocks by a lazy value per block, add to end elements one by one, and read `a[i] + lazy[i / size]`.

**Range add and range sum** keeps both a lazy value and a total per block. The total of a fully covered block grows by `lazy x length`.

### Sorted blocks: a question trees find awkward

"How many values in `[l, r]` are at least `x`?" with updates. Keep a sorted copy of each block. A full block is answered by binary search, in `O(log √n)`; partial blocks are scanned. An update rewrites one element and re-sorts its block, or moves the element to its new place. A query costs about `√n log n`. This is where blocks shine, since a segment tree version needs a tree of sorted lists and struggles with updates.

### Worked example: a lazy block

Array of nine zeros, blocks of three. Add 5 to positions 1 to 7. Position 1 and 2 are single: they become 5. Block 1 is whole: its lazy value becomes 5, and its elements stay 0. Positions 6 and 7 become 5. Reading position 4 returns `a[4] + lazy[1] = 0 + 5`. Six writes were replaced by five; with blocks of 300 the saving is large.

### Why the square root

Suppose blocks have length `B`. A query costs about `2B` single reads plus `n/B` labels. The sum `2B + n/B` is smallest when the two parts are equal in size, `2B = n/B`, so `B = √(n/2)`. Any `B` within a small factor of this is nearly as good, so nobody tunes it closely. When updates cost much more than queries, or the reverse, shift `B` to favour the common operation.

### Where the picture breaks

> [!picture] Where shelf labels stop helping
> A label must summarise a shelf in a way that can be combined.
>
> | The picture says | What to remember |
> |---|---|
> | one number per shelf | some questions need a sorted list or a frequency table per block |
> | replace one book, fix one label | updating a whole range needs lazy labels |
> | the row is fixed | insertions shift positions; see rebuilding, [[DS-11.03]] |
> | `√n` is fast enough | for `10^6` queries on `10^6` items, a tree is safer |

### Mistakes and misconceptions

> [!watch] Using a block that sticks out of the range
> Array `5 8 6 …` in blocks of three, question: minimum of positions 1 to 2. The label of block 0 is 5, but the 5 stands at position 0, outside the range. The right answer is 6. Use a label only if the start **and** the end of the block lie inside `[l, r]`.

> [!watch] Updating the label with a minimum only
> The block is `3 7 9`, its label 3. The 3 is replaced by 8. `min(3, 8)` stays 3, although the 3 no longer exists. When a value may grow, compute the label anew from the whole block.

> [!watch] Forgetting the short last block
> With `n = 10` and blocks of three, the last block has one element. A loop over "start to start + 2" reads positions 10 and 11, which do not exist, and may pick up a garbage minimum. Let the loop end at `min(n, start + size)`, and allow `(n + size - 1) / size` labels.

> [!watch] A block size of 0
> For `n = 0` the square root is 0, and `i / size` crashes with a division by zero. The same happens with formulas such as `n / √q` for many queries. Write `size = max(1, …)`.

> [!watch] Mixing input from 1 with blocks from 0
> For the array `5 8 6 3` in blocks of two, "change position 2" means the 8 in block 0. Unshifted, index 2 is the 6 in block 1: the wrong element changes and the wrong label is computed. Subtract 1 in the line that reads the input, not later.

> [!watch] Recomputing every label after each update
> One changed element affects one block. Rebuilding all labels costs `n` steps per update: 10^10 for 100,000 updates on 100,000 elements, as slow as the plain loop. Recompute only the block `pos / size`.

> [!watch] Expecting the speed of a segment tree
> For `n = q = 10^5` a block query takes up to about 1,000 steps, together 10^8: fine. For `n = q = 10^6` it is about 3·10^9 and too slow, where a segment tree needs 4·10^7. Blocks win when the merge is awkward or the code must be short, not in raw speed.

### Check yourself

**1. Predict.** With `n = 10,000`, about how many steps does a query take?

<details class="answer">
<summary>Two ends and the middle</summary>

At most about `100 + 100 + 100 = 300`.

</details>

**2. True or false.** A sum update in blocks is `O(1)`.

<details class="answer">
<summary>Difference</summary>

True. The sum of the block changes by "new minus old", so one addition is enough. For a minimum this trick fails, because the old minimum may disappear.

</details>

**3. Find the bug.** `if (i + size <= r)` used to decide whether a block fits, with `r` inclusive.

<details class="answer">
<summary>Boundary</summary>

It should be `i + size - 1 <= r`, otherwise a block ending exactly at `r` is read element by element. Still correct, only slower.

</details>

**4. What changes if...** you need the position of the minimum?

<details class="answer">
<summary>Store pairs</summary>

Keep pairs `(value, index)` in the labels. The minimum of pairs compares the value first, and carries the position with it.

</details>

**5. Compute by hand.** Block of index 250 with `size = 100`.

<details class="answer">
<summary>Division</summary>

Block 2, because `250 / 100 = 2` in whole numbers. It holds the indices 200 to 299.

</details>

**6. Explain it back.** Why balance the block size?

<details class="answer">
<summary>Two costs</summary>

A long block means many single elements at the two ends, a short one means many blocks in the middle. The sum `B + n/B` is smallest where both are equal, at `√n`.

</details>

### A second trace: an update

Keep the array `5 8 6 3 9 2 7 4 1` in blocks of three, with labels `5, 2, 1`. Now set position 5, which holds 2, to 10.

The element changes first. Then the block that owns position 5, block 1, is rebuilt from its three members `3, 9, 10`. Its label becomes 3. The other two labels are not touched. Had we tried to repair the label by taking `min(old label, new value)`, we would have kept 2, a value that no longer exists anywhere in the array.

The same query as before, positions 1 to 7, now reads `8, 6`, the label 3, then `7, 4`. The answer is 3.

### Recognising the pattern in a statement

Look for three signs together.

- The limits are about `10^5`, so `O(n)` per query is too slow but `O(√n)` is comfortable.
- The queries are about ranges, and a piece of the range can be summarised.
- The summary is awkward to combine in a tree: a sorted list, a small frequency table, or something you can only rebuild.

If the summary is a plain sum or minimum and speed matters, a segment tree from [[DS-08]] is the better choice. Choose blocks when they let you finish a correct program sooner, or when the tree cannot express the question.

### Testing a block structure

Bugs in blocks live at the edges. Test with `n = 1`, with `n` equal to a perfect square, and with `n` one more than a square, so that the last block holds one element. Query a single element, a whole block exactly, and a range that starts at the last index of one block and ends at the first index of the next. Then compare with the two-line brute force on many small random arrays. The programs above were tested in that way.

### Change one thing

The queries ask for the most frequent value in a range, with no updates. Predict what a label per block is not enough for. The mode of a union is not the mode of the parts. Precompute the mode for every pair of block boundaries, `O(n√n)`, and check only the values that appear in the two partial ends.

### Variants and extensions

- **Lazy blocks** for range updates. Add to a whole block by changing one number, and touch single elements only at the two ends.
- **Sorted blocks** for counting by value. Keep a sorted copy of each block. "How many in the range are below `x`?" is then one binary search per block.
- **Two levels of blocks** for `O(n^{1/3})` steps. Group the blocks into bigger blocks. A query then walks over few elements, few blocks and few big blocks.
- **Blocks over values** as well as positions. Changing a count costs one step, and a prefix sum costs `√n`. That suits Mo's algorithm, which has many changes and few questions.

### What to practise next

- Code range add with range sum using blocks.
- Time it against a segment tree.
- Continue with size thresholds.

### Quick recap

- Cut into blocks of about `√n`.
- Whole blocks use summaries, ends are scanned.
- Updates fix one block.
- Balance `size` against `n / size`.
