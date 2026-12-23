## The 60-second version

A **treap** is a search tree by key and a heap by random ticket. It stays balanced without any balance rules, with expected height `O(log n)`.

Two moves do everything. **Split** cuts one treap into a first part and a second part. **Merge** glues two treaps whose order is already right.

- **Split by key** gives an ordered set: insert, erase, rank and k-th.
- **Split by size** gives a sequence with no stored positions: the **implicit treap**. It can insert, delete, cut, paste and reverse in `O(log n)`.
- **Lazy notes** on a subtree root handle reverse and range add. Sums, minima and sizes are recomputed from the two children.
- **In a contest, ranks of values** come ready-made from the `pb_ds` tree of g++.
- **Fixed positions** need none of this. A segment tree is faster and shorter.

### One-minute example

The line is `5 8 2 9 4 7`. Reverse positions 1 to 4. Split off the first item, then the next four, giving `5`, `8 2 9 4` and `7`. Flag the middle. Merge the three. The line reads `5 4 9 2 8 7`, and no value was copied.

## Use this when

- The statement **inserts or deletes in the middle** of a list, again and again.
- It **moves, swaps, rotates or reverses blocks**.
- It asks for **ranks or positions** in a set that changes.
- It needs a range total **and** the shape of the array changes.
- It stores intervals and asks which of them **overlap** a query, with additions and removals.

Choose something else when positions never move ([[DS-07.02]], [[DS-08.01]], [[DS-09.01]]), when all you need is order with no counts (`std::set`), or when every command is known in advance and positions can be planned.

### Recognition clues

| Statement says | Move | Lesson |
|---|---|---|
| "a set changes; k-th smallest; how many below" | library tree or treap | [[DS-15.03]] |
| "cut the block and paste it" | split and merge by size | [[DS-15.02]] |
| "reverse the segment" | lazy flag | [[DS-15.02]] |
| "edit a string: insert, delete, show" | one node per character | [[DS-15.04]] |
| "does any interval overlap" | augment with the largest end | [[DS-15.05]] |
| "point update, range sum, fixed array" | not a treap | [[DS-15.06]] |

### Map of the article

| Lesson | What you get |
|---|---|
| [[DS-15.01]] | Tickets, split, merge, why the height is small |
| [[DS-15.02]] | Sequences by size, reversal, sums |
| [[DS-15.03]] | `find_by_order`, `order_of_key`, duplicates |
| [[DS-15.04]] | Editor commands, linear build |
| [[DS-15.05]] | The augmentation recipe, ranks, interval search |
| [[DS-15.06]] | When to use which structure, measured |

Read .01 and .02 first. Lesson .03 stands on its own if you only need ranks. Lessons .04 to .06 build on .02.

## When you're stuck on a problem like this

1. **What moves?** Values only, or the positions too?
2. **Name the key.** Is it a value you search by, or a position you count?
3. **List the questions.** Sum, minimum, rank, position of an item?
4. **For each question, name the field** a node must keep, and how to recompute it from two children.
5. **For each command on a block, ask for a note.** What must the root record, and what does `push` hand down?
6. **Check how two notes interact.** Does their order matter?
7. **Check sizes and types.** 64-bit sums, and a node pool large enough for all inserts.
8. **Test against a vector.** Ten items and thirty random commands find almost every bug.

To rebuild from memory, write `pull`, then `split`, then `merge`. Add `push` only when the first three work. Lesson .01 has the ordered version, and .02 the sequence version.

### Practice assignment

Six original tasks cover the lessons. Task 01 is open. Try the others with the lessons closed. Each has a starter file and a local checker in the practice folder. A pass means your program matched the published cases, not that it is proven correct.

#### Task 01 · The door list

Guests arrive and leave a party, and you keep their ages. `1 x`: a guest of age `x` arrives. `2 x`: one guest of age `x` leaves, if there is one. `3 x`: print how many are younger than `x`. `4 k`: print the age of the `k`-th youngest, counting from 1, or -1. Input `q`, then `q` lines, with q ≤ 200000 and x ≤ 10^9.

```input
8
1 30
1 25
1 30
3 30
4 2
2 30
4 3
3 100
```

```output
1
30
-1
2
```

Two guests of age 30 and one of age 25 are present at first. One guest is younger than 30. The second youngest is 30. After one 30 leaves, the third youngest does not exist.

<details class="answer">
<summary>Hint</summary>

Equal ages must all be kept. Return to [[DS-15.03]].

</details>

<details>
<summary>Task 02 · Carousel blocks</summary>

Positions 0 to `n − 1` hold numbers. `1 l r s` moves every item of the block `l..r` by `s` places towards `r`; items pushed past `r` come back in at `l`. `2 p` prints the number at position `p`. Input `n q`, the numbers, then the commands, with n ≤ 100000, q ≤ 200000 and s ≤ 10^9.

```input
6 4
1 2 3 4 5 6
1 1 4 1
2 1
1 0 5 8
2 0
```

```output
5
4
```

The first command turns `2 3 4 5` by one place, giving `1 5 2 3 4 6`, so position 1 holds 5.

Hint: a turn is one block moving past another. Reduce `s` first. Return to [[DS-15.02]].

</details>

<details>
<summary>Task 03 · Lowest step, mirrored</summary>

`1 l r` reverses the heights in positions `l..r`. `2 l r` prints the smallest height in the block and the leftmost position of the block where it now stands. Input `n q`, the heights, then the commands, with n ≤ 100000 and q ≤ 200000.

```input
5 4
4 1 3 1 5
2 0 4
1 0 2
2 0 4
2 3 4
```

```output
1 1
1 1
1 3
```

At first the smallest height 1 is at positions 1 and 3. The leftmost is 1. After reversing `0..2` the line reads `3 1 4 1 5`.

Hint: keep a minimum per subtree, then walk down towards the left side first. Push on the way. Return to [[DS-15.02]] and [[DS-15.05]].

</details>

<details>
<summary>Task 04 · The sign painter</summary>

A sign is a string of letters. `I p word` inserts. `D p len` deletes. `R p len` reverses. `F p len` swaps upper and lower case. `P p len` prints. Input the word, `q`, then the commands, with q ≤ 100000 and at most 200000 letters ever present.

```input
summit 5
F 0 1
R 1 3
I 6 Day
P 0 9
D 0 2
```

```output
SmmuitDay
```

Follow the first sample by hand before writing code. The case change and the reversal are two different notes.

Hint: two lazy flags. Each must be applied to the node and owed to its children. Return to [[DS-15.04]].

</details>

<details>
<summary>Task 05 · Stay until late</summary>

Bookings are closed ranges `[a, b]`. `1 a b` adds one. `2 a b` cancels one with those ends, if present. `3 t` prints the latest end among bookings that contain `t`, or `NONE`. Input `q`, then the commands, with q ≤ 200000.

```input
7
1 2 9
1 4 6
3 5
2 2 9
3 5
3 8
3 4
```

```output
9
6
NONE
6
```

At time 5 both bookings are active and the later one ends at 9. After cancelling `[2, 9]`, only `[4, 6]` is left.

Hint: among bookings that start at or before `t`, you want the largest end. Return to [[DS-15.05]].

</details>

<details>
<summary>Task 06 · The loading belt</summary>

The belt starts empty. `1 p x` places a parcel of weight `x` at position `p`. `2 l r` prints the total of positions `l..r`, then removes them. `3 l r d` adds `d` to each. `4 l r` reverses. `5 l r` prints the lightest. Input `q`, then the commands, with q ≤ 200000.

```input
7
1 0 5
1 1 9
1 2 2
3 1 2 10
4 0 2
5 0 1
2 0 1
```

```output
12
31
```

After the surcharge the weights are 5, 19, 12. The reversal gives 12, 19, 5.

Hint: two notes and two totals. An empty side has no minimum. Return to [[DS-15.06]].

</details>

### Where to return if you get stuck

| Symptom | Go to |
|---|---|
| time limit on inserts in the middle | the two moves, [[DS-15.01]] |
| search misses a key that is present | merge order, [[DS-15.01]] |
| reversal affects the wrong items | push, [[DS-15.02]] |
| block is one item too long or short | lengths, [[DS-15.02]] |
| copies vanish from the set | duplicates, [[DS-15.03]] |
| text changes after printing | paste back, [[DS-15.04]] |
| overlap answer "none" although one exists | the stored maximum, [[DS-15.05]] |
| correct but too slow | choice of structure, [[DS-15.06]] |

## Cheat card

| Piece | Rule |
|---|---|
| Node | key or value, ticket, size, two links, totals, notes |
| Heap order | smallest ticket on top; use `std::mt19937` |
| `pull` | recompute size and totals from the two children |
| `push` | before reading or changing children |
| Split by key | smaller keys, then the rest |
| Split by size | first `k`, then the rest |
| Merge | order must already be right; winner by ticket |
| Block `[l, r]` | split at `l`, split the rest at `r − l + 1`, merge back |
| Reverse | toggle the flag on the block's root |
| pb_ds | `find_by_order(k)` 0-based; `order_of_key(x)` counts smaller |
| Duplicates | pairs `(value, id)`, never `less_equal` |
| Overlap | go left if `max_hi(left) >= lo` |
| Cost | `O(log n)` expected; `O(n)` memory |

**Three common bugs:** a missing `push` or `pull`; passing `r` where a length is wanted; a 32-bit sum.

**Code to copy:** `Treap` in [[DS-15.01]], `Sequence` in [[DS-15.02]], `RankedBag` in [[DS-15.03]], `FullSequence` in [[DS-15.06]].

### Book shelf

- [[book:GCP:284|Laaksonen, Guide to Competitive Programming, §15.3 Treaps (pp. 276–281 printed)]]. Short and practical: split, merge, the reversal trick.
- [[book:CP4-1:117|Halim and others, Competitive Programming 4, book 1, §2.3.4 (from p. 87 printed)]]. The order-statistics tree and the pb_ds shortcut.
- [[book:CLRS:633|CLRS chapter 17, augmenting data structures (from PDF 633)]]. Order statistics, the augmentation theorem, interval trees with full proofs.

### Related and next

The plain search tree and rotations are [[DS-04.03]]. Report cards on trees are [[DS-08.02]], and lazy notes are [[DS-09.01]]. Keeping old versions is [[DS-13.01]].
