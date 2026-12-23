## The 60-second version

**Persistent means: old versions remain usable after a change.** You do not copy everything for this. A change in a tree affects only one path from the root to a leaf. Copy this path, and share the rest.

- **The basic tool**, a segment tree with versions: [[DS-13.01]].
- **The most famous use**: a version per prefix, and with it the k-th smallest number in any range: [[DS-13.02]].
- **Arrays with a history**, and from them piles, queues and more: [[DS-13.03]].
- **A DSU with undo**, and how far its history can reach: [[DS-13.04]].
- **The compact alternative** for questions about values in ranges: [[DS-13.05]].

The most important thought: a "version" need not be a point in time. It can be a prefix, a limit, or a vertex of a tree. In this way "two conditions" become "choose a version, then ask about a range".

## Use this when

- **Old states are asked for**, or changes start from them.
- **Queries have two conditions** (a range of places and a range of values) and must be answered **online**.
- **"The k-th smallest in a range"** without changes in between.
- **States have to be compared** that differ only in a few places.

**Not this article:**

- All queries are known, and one order serves all of them: [[DS-14]] is shorter and needs less memory.
- Values change between range queries: sqrt decomposition ([[DS-11]]) or offline methods.
- Cutting and joining sequences: treaps ([[DS-15]]); they can be made persistent by the same path copying.

## When you're stuck on a problem like this

1. **Is the problem online?** If not, first try sorting the queries.
2. **What is a version here?** Try out: time, right end, value limit, vertex of a tree.
3. **What is in the tree?** Counts per value, ones at places, last places, minima.
4. **Can the answer be calculated from two versions by subtraction?** Counts and sums can, minima cannot.
5. **Can you walk down?** For "the k-th" and "the first with …", walk down in all versions involved at once.
6. **Calculate the memory:** changes × (levels + 1) × size of a node.
7. **Does the history branch?** If not, lists per cell or time stamps are enough.

## Cheat card

| Question | Version | Content | Cost per query |
|---|---|---|---|
| sum in an old state | time | sums | `O(log n)` |
| k-th smallest in a range | prefix | counts per rank | `O(log n)` |
| number at most `x` in a range | prefix, or limit | counts | `O(log n)` |
| different values in a range | right end | ones at last places | `O(log n)` |
| smallest missing number | right end | last place, minimum | `O(log n)` |
| k-th smallest on a tree path | vertex | counts, four roots | `O(log n)` |
| old cell of an array | time | values in leaves | `O(log n)` |
| connected at time `t` | — | time stamps in the DSU | `O(log n)` |

**The size of a persistent tree**

| changes | cells | nodes, about | memory at 16 bytes |
|:---:|:---:|:---:|:---:|
| 10^5 | 10^5 | 1.8·10^6 | 28 MB |
| 2·10^5 | 2·10^5 | 3.8·10^6 | 60 MB |
| 10^6 | 10^6 | 2.1·10^7 | 340 MB |

The last line shows the limit: for a million changes, one needs either 12-byte nodes and luck, or another method.

**Mistakes that cost the most time**

1. An old node changed.
2. A reference into the growing list of nodes.
3. `root[l]` in place of `root[l − 1]`.
4. The rank printed in place of the value.
5. Memory reserved without calculating.

**In which order to learn it.** First [[DS-13.01]]: write it until it works without looking. [[DS-13.02]] is then a small step, and it is the version you will need most often. [[DS-13.03]] and [[DS-13.04]] show how far one gets with less. [[DS-13.05]] is an extra for those who like compact structures.

**An example of the whole process.** "An array of 10^5 numbers. Online queries: how many numbers in the range `l … r` lie between `x` and `y`?" Step 1: online, so no sorting. Step 2: the version is the prefix. Step 3: counts per rank. Step 4: counts can be subtracted. So the answer is (sum of the ranks from `x` to `y` in version `r`) minus (the same in version `l − 1`). Step 6: `10^5·18·16` bytes, 29 MB: fits. If the task were offline, a Fenwick tree with sorted queries would do it with less than 1 MB.

**How to test.** Keep a full copy of the array for each version, and compare every answer. Let the random generator choose **old** versions often, not only the newest one. A program that overwrites old nodes passes all tests in which only the newest version is asked.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/DS-13/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Ledgers of the past

Version 0 is an array of `n` zeros. `1 v p d` creates a new version from version `v` by adding `d` to cell `p`; `2 v a b` prints the sum of cells `a..b` in version `v` (`n, q ≤ 10^5`).

The first line holds `n q`, then the operations.

**Sample input**

```input
4 4
1 0 3 5
1 1 1 2
2 2 3 4
2 2 1 2

```

**Sample output**

```output
5
2
```

<details class="spoiler">
<summary>Hint for 01</summary>

Copy one path per update and keep a list of roots.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1 2
1 0 1 5
2 0 1 1

```

```output
0
```

**Test 2** — An edge case

```input
3 4
1 0 1 1000000000000
1 0 2 7
2 1 1 3
2 2 1 3

```

```output
1000000000000
7
```

**Test 3** — A small random case

```input
4 2
1 0 2 -2
2 1 1 2

```

```output
-2
```

**Test 4** — A larger case

```input
5 5
1 0 1 1
1 1 2 2
1 1 3 3
2 2 1 5
2 3 1 5

```

```output
3
4
```

**Test 5** — Another large case

```input
4 3
1 0 4 2
1 1 3 2
2 1 2 3

```

```output
0
```

</details>

<details class="spoiler">
<summary>Task 02 · The k-th ticket</summary>

#### 02 · The k-th ticket

Given `n` values, answer `q` queries `l r k`: the k-th smallest among positions `l..r` (`n, q ≤ 10^5`).

The first line holds `n q`, then the values, then the queries.

**Sample input**

```input
4 2
3 1 2 1
2 4 2
1 4 4

```

**Sample output**

```output
1
3
```

<details class="spoiler">
<summary>Hint for 02</summary>

Prefix count trees over compressed values.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1 1
7
1 1 1

```

```output
7
```

**Test 2** — An edge case

```input
3 2
5 5 5
1 3 1
1 3 3

```

```output
5
5
```

**Test 3** — A small random case

```input
4 3
-503102640 239419221 -21742149 805340402
4 4 1
3 4 2
3 4 2

```

```output
805340402
805340402
805340402
```

**Test 4** — A larger case

```input
5 3
-1000000000 0 1000000000 0 0
1 5 1
1 5 5
2 4 2

```

```output
-1000000000
1000000000
0
```

**Test 5** — Another large case

```input
2 4
-2 -2
1 1 1
1 2 1
1 2 1
1 2 2

```

```output
-2
-2
-2
-2
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Recipe drafts</summary>

#### 03 · Recipe drafts

Given an array, `1 v p x` creates a new version from `v` with cell `p` set to `x`; `2 v p` prints cell `p` of version `v`.

The first line holds `n q`, then the array, then the operations.

**Sample input**

```input
3 5
5 6 7
1 0 2 9
1 0 3 1
1 1 1 4
2 2 2
2 3 2

```

**Sample output**

```output
6
9
```

<details class="spoiler">
<summary>Hint for 03</summary>

Values live at the leaves; writes copy a path.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1 2
5
1 0 1 6
2 0 1

```

```output
5
```

**Test 2** — An edge case

```input
2 4
1 2
1 0 1 8
1 1 2 9
2 0 1
2 1 2

```

```output
1
2
```

**Test 3** — A small random case

```input
4 16
7 -2 -4 8
1 0 1 -2
1 1 2 1
1 1 3 5
2 2 4
2 0 4
1 3 1 -1
2 2 1
2 3 1
1 1 4 9
1 3 1 7
2 3 1
1 1 4 -1
2 0 1
1 6 4 2
2 4 4
2 8 1

```

```output
8
8
-2
-2
-2
7
8
7
```

**Test 4** — A larger case

```input
4 4
1 1 1 1
1 0 4 -5
1 0 1 3
2 1 4
2 2 4

```

```output
-5
1
```

**Test 5** — Another large case

```input
4 16
3 -9 2 3
1 0 2 -1
2 1 3
1 0 3 6
1 0 3 -2
1 0 2 7
2 4 4
1 1 3 -6
1 2 4 8
1 4 1 3
2 1 2
1 2 2 9
1 5 4 -2
2 8 4
2 5 4
1 0 3 1
2 4 3

```

```output
2
3
-1
3
3
2
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Treaties</summary>

#### 04 · Treaties

`1 a b` unites two groups, `2` undoes the latest union still in force, `3` prints the number of groups (`n, q ≤ 2·10^5`).

The first line holds `n q`, then the operations.

**Sample input**

```input
4 6
1 1 2
1 3 4
1 2 4
3
2
3

```

**Sample output**

```output
1
2
```

<details class="spoiler">
<summary>Hint for 04</summary>

Union by size, no path compression, one log entry per union.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
2 1
3

```

```output
2
```

**Test 2** — An edge case

```input
3 6
1 1 2
1 1 2
2
3
2
3

```

```output
2
3
```

**Test 3** — A small random case

```input
3 4
3
1 1 1
2
3

```

```output
3
3
```

**Test 4** — A larger case

```input
5 7
1 1 2
1 2 3
2
2
2
1 4 5
3

```

```output
4
```

**Test 5** — Another large case

```input
3 5
3
1 1 2
1 3 1
2
3

```

```output
3
2
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Cheaper than x</summary>

#### 05 · Cheaper than x

For each query `l r x`, print how many of positions `l..r` hold a value smaller than `x`.

The first line holds `n q`, then the values, then the queries.

**Sample input**

```input
4 3
3 1 2 1
1 4 2
2 4 4
1 1 3

```

**Sample output**

```output
2
3
0
```

<details class="spoiler">
<summary>Hint for 05</summary>

The same prefix trees, summing the ranks below `x`.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
1 1
5
1 1 5

```

```output
0
```

**Test 2** — An edge case

```input
3 2
2 2 2
1 3 3
1 3 2

```

```output
3
0
```

**Test 3** — A small random case

```input
7 2
588574065 883812639 -634629950 -200521074 610901464 222649988 -685071510
2 5 28248077
4 4 -634629950

```

```output
2
0
```

**Test 4** — A larger case

```input
4 2
-1000000000 1000000000 0 5
1 4 1000000000
2 3 -5

```

```output
3
0
```

**Test 5** — Another large case

```input
7 1
-411544455 986058829 -51184677 593181717 -469412821 428288885 -948861166
3 4 -51184677

```

```output
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Roads that close</summary>

#### 06 · Roads that close

On `n` towns, `1 a b` opens a road, `2 a b` closes it (ignored if not open), `3 a b` asks whether `a` and `b` are connected (`n, q ≤ 10^5`).

The first line holds `n q`, then the operations.

**Sample input**

```input
3 7
1 1 2
1 2 3
3 1 3
2 1 2
3 1 3
3 2 3
3 1 1

```

**Sample output**

```output
YES
NO
YES
YES
```

<details class="spoiler">
<summary>Hint for 06</summary>

All operations are known: put each road on its lifetime in a tree over time, then undo on the way out.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
2 1
3 1 2

```

```output
NO
```

**Test 2** — An edge case

```input
2 5
1 1 2
1 2 1
2 2 1
3 1 2
3 2 2

```

```output
NO
YES
```

**Test 3** — A small random case

```input
2 24
1 2 2
1 2 2
3 2 2
3 2 2
1 1 2
3 2 2
3 1 1
1 1 2
1 2 2
2 2 2
1 2 2
1 2 1
2 1 2
2 1 2
1 1 2
1 1 1
3 2 1
2 2 2
3 2 1
2 2 2
2 2 2
2 1 1
3 1 1
3 1 1

```

```output
YES
YES
YES
YES
YES
YES
YES
YES
```

**Test 4** — A larger case

```input
4 8
1 1 2
1 3 4
3 1 4
1 2 3
3 1 4
2 3 2
3 1 4
3 3 4

```

```output
NO
YES
NO
YES
```

**Test 5** — Another large case

```input
4 11
1 2 4
2 4 2
1 4 3
1 2 3
1 1 3
1 2 1
2 4 3
2 3 3
2 4 4
1 4 2
3 4 1

```

```output
YES
```

</details>

</details>

### Where to return if you get stuck

- Task 01: path copying in [[DS-13.01]].
- Task 02: subtracting prefix trees in [[DS-13.02]].
- Task 03: versioned arrays in [[DS-13.03]].
- Task 04: the log in [[DS-13.04]].
- Task 05: counting below a value in [[DS-13.02]].
- Task 06: the time segment tree in [[DS-13.04]].

**A habit worth forming.** Before coding, write down two numbers: how many nodes each update creates and how many updates there are. Their product, times the bytes per node, is the memory. If it is too large, change the plan now: compress values, use an offline method, or store smaller fields. This takes a minute and saves a rewrite after a memory limit verdict.
