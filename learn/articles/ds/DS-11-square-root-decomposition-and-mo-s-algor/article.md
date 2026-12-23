## The 60-second version

Many problems have a slow plan that loops over items and no neat tree to speed it up. **Square-root decomposition** splits the work into two parts that are each about `√n`. Cut an array into blocks and keep a summary of each. Treat large groups and small groups differently. Keep a few recent changes in a list and rebuild now and then. Or, when all range questions are known in advance, answer them in **Mo's order** and slide one window between them.

The common thought is balance. One cost grows with the block size and another shrinks, so you choose the size where they meet.

### How the eight sections fit

Read them in order the first time. [[DS-11.01]] cuts an array into blocks. [[DS-11.02]] splits items into large and small ones instead of cutting positions. [[DS-11.03]] splits time: an old structure plus a few recent changes. [[DS-11.04]] reorders the questions themselves, and [[DS-11.05]] shows how to choose the one free number in that method. [[DS-11.06]] is about the two small functions where each new Mo problem is really solved. [[DS-11.07]] uses the same counting argument on sums of parts, and [[DS-11.08]] replaces the block size with a curve.

The first three are tools for programs that must answer as events arrive, apart from the offline variant inside the third. Mo's order in the next three needs every question in advance. That is the first thing to check in a statement: if each query is encoded with the previous answer, reordering is impossible, and you must fall back on blocks or rebuilding.

### What you should be able to do afterwards

- Write a block structure with point updates and range questions without looking.
- State, for a given problem, which quantity is bounded by a shared total.
- Turn a fast static routine into one that accepts changes, using a pending list.
- Write the four loops of Mo in the right order and explain why that order is safe.
- Derive a block size from two cost formulas.
- Say when a segment tree or a simple sweep is the better tool.

A block method is rarely the fastest possible answer. Its strength is that it is short, hard to get wrong, and works on questions that defeat trees. Learn to see the balance of two costs, and you will find the same idea in graph problems, string problems and counting problems far from arrays.

## Use this when

- The limits are about `10^5`, and `n√n` (about `3 * 10^7`) is affordable.
- A segment tree cannot combine two halves of the answer.
- Sizes add up to a fixed total, so only a few can be large.
- Updates are awkward for the structure you like, but rare rebuilding is fine.
- All queries are known in advance and one element can be added or removed cheaply.

## When you're stuck on a problem like this

1. Write the slow solution and find which part is large in the bad case.
2. Look for a total that is shared: lengths, degrees, group sizes.
3. Ask what you could store per block, and how to repair it after a change.
4. Ask whether the queries may be reordered.
5. Write both costs as formulas in `B` before choosing it.

## Cheat card

| Situation | Method | Cost |
|:---|:---|:---|
| point updates, range questions | blocks of `√n` | `O(√n)` each |
| heavy and light groups | threshold `B` | about `n√n` in total |
| good static structure, few changes | rebuild every `√q` | `O(q√n)` |
| offline ranges, easy add and remove | Mo, block `n / √q` | `O(n√q)` moves |
| parts with bounded sum | binary bundles and a bitset | `O(n√n / 64)` |
| Mo without a block size | Hilbert order | `O(n√q)` moves |

Four loops of Mo, in this order: extend left, extend right, shrink left, shrink right.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded, one fold each.

**Run your code locally.** Open `learn/work/DS-11/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Tall enough

`n` children stand in a row with heights `a_i`. Two kinds of event: `1 i v` child `i` now has height `v`; `2 l r x` count the children in positions `l..r` with height at least `x`.

Input: `n q`, the heights, then `q` events. Output: one line for each count. `1 ≤ n, q ≤ 10^5`, heights up to `10^9`.

**Sample input**

```input
5 3
1 5 3 5 2
2 1 5 3
1 2 1
2 1 5 3

```

**Sample output**

```output
3
2
```

<details class="spoiler">
<summary>Hint for 01</summary>

Keep a sorted copy of each block. Which parts of a query can use binary search, and which must be scanned?

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One child, a low and a high bar

```input
1 2
7
2 1 1 7
2 1 1 8

```

```output
1
0
```

**Test 2** — Everybody equal, then one change

```input
9 4
4 4 4 4 4 4 4 4 4
2 1 9 4
2 2 8 5
1 5 9
2 1 9 5

```

```output
9
0
1
```

**Test 3** — Ranges of one and of several

```input
10 3
1 2 3 4 5 6 7 8 9 10
2 1 2 1
2 4 6 5
2 1 10 10

```

```output
2
2
1
```

**Test 4** — Several updates between counts

```input
6 5
6 5 4 3 2 1
1 1 1
1 6 6
2 1 3 4
2 4 6 4
2 2 5 3

```

```output
2
1
3
```

**Test 5** — Read a single child after a change

```input
4 3
9 9 9 9
1 2 1
2 2 2 5
2 1 4 5

```

```output
0
3
```

</details>

<details class="spoiler">
<summary>Task 02 · Stepping stones</summary>

Stones `1..n` carry values `a_i`. A walk starts on stone `s` and jumps `k` stones forward each time until it leaves the row. Print the sum of the values it steps on.

Input: `n q`, the values, then `q` lines `s k`. `1 ≤ n, q ≤ 10^5`, values up to `10^9`.

**Sample input**

```input
5 3
1 2 3 4 5
1 1
2 2
1 4

```

**Sample output**

```output
15
6
6
```

<details class="spoiler">
<summary>Hint for 02</summary>

A long jump visits few stones. How many different short jumps are there?

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — One stone

```input
1 1
9
1 1

```

```output
9
```

**Test 2** — Short jumps over equal values

```input
9 4
1 1 1 1 1 1 1 1 1
1 2
2 2
3 3
9 1

```

```output
5
4
3
1
```

**Test 3** — A start near the far end

```input
10 4
5 0 5 0 5 0 5 0 5 7
1 1
2 1
2 8
10 3

```

```output
32
27
7
7
```

**Test 4** — Large values that need 64 bits

```input
6 3
1000000 1000000 1000000 1000000 1000000 1000000
1 1
1 2
4 6

```

```output
6000000
3000000
1000000
```

**Test 5** — Several jump lengths on one row

```input
16 5
1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16
1 1
1 2
1 3
1 4
2 5

```

```output
136
64
51
28
21
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Nearest lamp</summary>

A grid has `h` rows and `w` columns. A lamp stands at row 1, column 1. Event `1 r c` places a lamp at that cell; event `2 r c` asks for the smallest number of steps (up, down, left, right) from the cell to a lamp.

Input: `h w q`, then `q` events. `h x w ≤ 10^5`, `q ≤ 10^5`.

**Sample input**

```input
3 3 3
2 3 3
1 3 3
2 2 3

```

**Sample output**

```output
4
1
```

<details class="spoiler">
<summary>Hint for 03</summary>

A search from all lamps gives every answer at once. What must a query do about lamps added since that search?

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A single cell

```input
1 1 1
2 1 1

```

```output
0
```

**Test 2** — A one-row corridor

```input
1 10 5
2 1 10
1 1 8
2 1 10
2 1 5
2 1 2

```

```output
9
2
3
1
```

**Test 3** — Lamps added one by one

```input
5 5 9
2 5 5
1 5 5
2 4 4
1 1 5
2 2 4
1 5 1
2 4 2
2 3 3
2 5 5

```

```output
8
2
2
2
4
0
```

**Test 4** — A lamp far from the first

```input
4 6 4
1 4 6
2 3 5
2 1 6
2 4 1

```

```output
2
3
3
```

**Test 5** — Two questions, two corners

```input
10 10 3
1 6 6
2 5 5
2 10 10

```

```output
2
8
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Exact pairs</summary>

For each range `l..r`, how many different values occur exactly twice?

Input: `n q`, the values, then `q` ranges. `1 ≤ n, q ≤ 10^5`, values up to `10^6`.

**Sample input**

```input
5 3
1 1 2 2 1
1 5
1 2
3 5

```

**Sample output**

```output
1
1
1
```

<details class="spoiler">
<summary>Hint for 04</summary>

All ranges are known in advance. How does the count of one value change when it enters the window?

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — One value

```input
1 1
4
1 1

```

```output
0
```

**Test 2** — All values equal

```input
7 3
3 3 3 3 3 3 3
1 2
1 3
2 7

```

```output
1
0
0
```

**Test 3** — Overlapping ranges

```input
8 4
1 2 1 2 1 2 3 3
1 8
1 4
5 8
3 6

```

```output
1
2
1
2
```

**Test 4** — Large values

```input
6 2
1000000 5 1000000 5 1000000 9
1 4
1 6

```

```output
2
1
```

**Test 5** — A mirrored row

```input
9 4
1 2 3 4 5 4 3 2 1
1 9
2 8
5 5
4 6

```

```output
4
3
0
1
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The crowd favourite</summary>

For each range `l..r`, how many times does the most common value occur?

Input: `n q`, the values, then `q` ranges. `1 ≤ n, q ≤ 10^5`, values up to `10^6`.

**Sample input**

```input
5 3
1 1 2 2 1
1 5
1 2
3 4

```

**Sample output**

```output
3
2
2
```

<details class="spoiler">
<summary>Hint for 05</summary>

Keep the count of each value, and also how many values have each count. Why can the maximum fall by only one?

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — One value

```input
1 1
4
1 1

```

```output
1
```

**Test 2** — All values equal

```input
7 3
3 3 3 3 3 3 3
1 7
2 3
5 5

```

```output
7
2
1
```

**Test 3** — All values different

```input
9 3
1 2 3 4 5 6 7 8 9
1 9
3 3
2 6

```

```output
1
1
1
```

**Test 4** — The favourite leaves the window

```input
10 5
5 5 5 1 2 3 4 6 7 8
1 10
4 10
2 8
8 9
1 3

```

```output
3
1
2
1
3
```

**Test 5** — Nested ranges

```input
12 4
1 1 1 1 2 2 2 3 3 4 5 6
1 12
4 12
6 12
10 12

```

```output
4
3
2
1
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Two buses</summary>

`n` pupils, `m` friendships. Friends, and friends of friends, must travel in the same bus. One bus takes some whole groups and the other takes the rest. Print the largest possible number of pupils in the smaller bus.

Input: `n m`, then `m` pairs. `1 ≤ n ≤ 10^5`, `0 ≤ m ≤ 10^5`.

**Sample input**

```input
5 2
1 2
3 4

```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 06</summary>

First find the group sizes. Their total is fixed, so how many different sizes can there be?

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — Nobody has friends

```input
1 0

```

```output
0
```

**Test 2** — One chain

```input
6 5
1 2
2 3
3 4
4 5
5 6

```

```output
0
```

**Test 3** — Two pupils and repeated friendships

```input
5 4
1 2
3 4
4 5
2 1

```

```output
2
```

**Test 4** — Six pairs

```input
12 6
1 2
3 4
5 6
7 8
9 10
11 12

```

```output
6
```

**Test 5** — One large group

```input
9 6
1 2
2 3
3 4
4 5
5 6
6 7

```

```output
2
```

</details>

</details>

### Where to return if you get stuck

| Task | Go back to |
|:---:|:---|
| 01 | [[DS-11.01]] |
| 02 | [[DS-11.02]] |
| 03 | [[DS-11.03]] |
| 04 | [[DS-11.04]] and [[DS-11.05]] |
| 05 | [[DS-11.06]] |
| 06 | [[DS-11.07]] |
