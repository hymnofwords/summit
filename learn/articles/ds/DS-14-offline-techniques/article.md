## The 60-second version

**Offline means that you know every query before you answer the first one.** Then the order is yours. You can sort the work, bundle it, turn it around or undo it. In this way, a simple structure often does the work of a complicated one.

- **Sort the queries together with the data**, so that one pass serves all: [[DS-14.01]].
- **Undo unions** with a pile of notes: [[DS-14.02]].
- **Adding and removing mixed:** lifetimes in a tree over time: [[DS-14.03]].
- **Many binary searches** share one pass per round: [[DS-14.04]].
- **Only removals:** run the time backwards: [[DS-14.05]].
- **All but one:** divide and conquer: [[DS-14.06]].
- **Questions about subtrees and ways in a tree:** merge small into large, or answer during the DFS: [[DS-14.07]].

What they have in common: something your structure cannot do ("remove", "two conditions at once") is replaced by a clever **order**.

- **Remove the oldest** with a structure that undoes only the newest: [[DS-14.08]].

## Use this when

- **All input is there at the beginning**, and no query depends on an earlier answer.
- **The online version needs a heavy structure**: persistent, two-dimensional or fully dynamic.
- **Something is removed**, left out, or asked about "for the first time".
- **Each query alone is a binary search** over the same sequence of changes.
- **A window moves over updates**, and its left end depends on the state itself ([[DS-14.08]]).

**Not this article:**

- The queries are encrypted with the last answer: persistent structures ([[DS-13]]), dynamic trees ([[DS-18]]).
- Three-dimensional conditions and CDQ in detail: [[SRC-10.02]].
- Range queries by moving both ends: Mo's algorithm ([[DS-11.04]]).

## When you're stuck on a problem like this

1. **Is offline allowed?** Look for `xor lastAnswer` or for interactive input.
2. **Write down what the structure would have to do.** Mark the operation it cannot do.
3. **Only one of adding and removing?** Choose the direction of time in which it is easy.
4. **Both?** Can you undo? Then lifetimes and a tree over time.
5. **Two conditions?** Sort by one, and let the structure handle the other.
6. **"The first time" or "the smallest limit"?** Is it monotonic? If so, one binary search per query, all in parallel.
7. **A tree?** Is the question about subtrees (small into large, DFS order) or about ways to the root (enter and leave)?
8. **Write the slow solution first.** It answers each query alone, and it is your test.

## Cheat card

| Problem | Order | Structure | Cost |
|---|---|---|---|
| values at most `x` in a range | by `x` | Fenwick | `O((n + q) log n)` |
| different values in a range | by the right end | Fenwick, last places | `O((n + q) log n)` |
| connected with limit `h` | edges and queries by `h` | DSU | `O((m + q) log)` |
| groups, edges come and go | tree over time | DSU with undo | `O(m log q log n)` |
| connected since when | rounds, buckets by `mid` | DSU | `O((m + q) log m log n)` |
| groups after removals | backwards | DSU | `O(m log n)` |
| all but one | halves | anything with undo | `m log m` inclusions |
| colours in subtrees | leaves to root | sets, small into large | `O(n log² n)` |
| all LCAs | DFS | DSU | nearly `O(n + q)` |

**The operations and their opposite**

| Structure | can easily | cannot easily |
|---|---|---|
| DSU | unite | separate |
| DSU by size, with log | unite, undo the newest | remove an old edge |
| linked list | remove | insert by value |
| maximum | insert | remove |
| Fenwick tree | both | two conditions |

**Mistakes that cost the most time**

1. The answers printed in the order of calculation.
2. For equal keys, data and query in the wrong order.
3. Path compression in a DSU with undo.
4. The mark set after the changes in place of before.
5. The structure not reset between two rounds.

**In which order to learn it.** First [[DS-14.01]] and [[DS-14.05]]: they need nothing new, only another order. Then [[DS-14.02]] as a tool, and with it [[DS-14.03]] and [[DS-14.06]]. [[DS-14.04]] and [[DS-14.07]] are independent of these.

**An example of the whole process.** "A network has 10^5 cables. In the course of the day, cables are cut and new ones are laid. For each of 10^5 questions `(a, b, t)`: were `a` and `b` connected at the time `t`?" Step 1: all is known in advance. Step 2: the DSU cannot cut. Step 3: both operations occur, so turning the time around does not help. Step 4: each cable has a lifetime; tree over time with undo. The questions sit at the leaf `t`. If the task said "cables are only cut", one would stop at step 3 and be finished with a third of the program. So go through the steps in this order: the cheap ideas stand at the top.

**How to test.** The slow version answers each query from the beginning, without any structure. Use small cases: up to 6 vertices and 20 operations, with many repetitions (the same edge twice, loops, a removal without a partner). Large random graphs are a poor test, because they are nearly always connected, and then most answers are equal.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/DS-14/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The guest list

Given `n` values and `m` queries `l r x`, print how many of positions `l..r` hold a value at most `x`.

The first line holds `n m`, then the values, then the queries.

**Sample input**

```input
5 3
3 1 4 1 5
1 4 3
1 5 1
2 5 4

```

**Sample output**

```output
3
2
3
```

<details class="spoiler">
<summary>Hint for 01</summary>

Sort values and queries by the limit and sweep with a Fenwick tree.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1 1
5
1 1 4

```

```output
0
```

**Test 2** — An edge case

```input
3 2
2 2 2
1 3 2
1 3 1

```

```output
3
0
```

**Test 3** — A small random case

```input
6 5
2 -1 1 -2 2 -5
4 6 5
2 3 4
1 2 -2
3 3 4
2 6 3

```

```output
3
2
0
1
5
```

**Test 4** — A larger case

```input
4 3
4 3 2 1
4 4 1
1 1 4
2 3 2

```

```output
1
1
1
```

**Test 5** — Another large case

```input
5 2
-2 4 -1 -5 -3
1 5 1
4 5 4

```

```output
4
2
```

</details>

<details class="spoiler">
<summary>Task 02 · Teams on the whiteboard</summary>

#### 02 · Teams on the whiteboard

`n` vertices and `m` edges are given. For each of `k` queries `l r`, print the number of groups when only edges `l..r` are present. The tests are small.

The first line holds `n m k`, then the edges, then the queries.

**Sample input**

```input
4 3 3
1 2
3 4
2 3
1 2
3 3
1 3

```

**Sample output**

```output
2
3
1
```

<details class="spoiler">
<summary>Hint for 02</summary>

Union, read, undo back to empty.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1 1 1
1 1
1 1

```

```output
1
```

**Test 2** — An edge case

```input
3 2 2
1 2
1 2
1 2
2 2

```

```output
2
2
```

**Test 3** — A small random case

```input
5 5 4
3 3
4 1
3 4
4 5
2 5
3 5
1 3
1 1
3 5

```

```output
2
3
5
2
```

**Test 4** — A larger case

```input
5 4 3
1 2
2 3
3 4
4 5
4 4
1 4
2 3

```

```output
4
1
3
```

**Test 5** — Another large case

```input
4 9 3
3 3
3 4
4 1
2 4
1 4
4 1
4 1
4 1
4 1
3 4
6 7
1 9

```

```output
2
3
1
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Ferry lines</summary>

#### 03 · Ferry lines

`1 a b` adds an edge, `2 a b` removes one copy of it if present, `3` asks for the number of groups.

The first line holds `n q`, then the operations.

**Sample input**

```input
2 4
1 1 2
3
2 1 2
3

```

**Sample output**

```output
1
2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Turn each edge into a lifetime on a tree over time.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1 1
3

```

```output
1
```

**Test 2** — An edge case

```input
2 5
1 1 2
1 2 1
2 1 2
3
3

```

```output
1
1
```

**Test 3** — A small random case

```input
2 25
3
2 2 1
1 2 1
1 1 1
1 2 1
1 1 2
1 2 1
1 1 1
1 1 1
1 2 2
3
1 2 2
3
3
2 1 1
1 1 2
2 2 1
1 1 2
1 2 1
3
3
1 2 1
1 1 2
3
3

```

```output
2
1
1
1
1
1
1
1
```

**Test 4** — A larger case

```input
3 7
2 1 2
3
1 1 2
1 2 3
3
2 2 1
3

```

```output
3
1
2
```

**Test 5** — Another large case

```input
3 16
1 2 3
3
1 2 1
3
1 2 2
2 1 1
2 3 2
1 3 3
3
1 3 2
1 2 3
1 3 3
1 3 3
2 1 2
1 2 3
3

```

```output
2
1
2
2
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · First contact</summary>

#### 04 · First contact

Edges are added one at a time. For each of `k` pairs print the first step after which the two are connected, `0` if they are the same vertex, `-1` if never.

The first line holds `n m k`, then the edges, then the pairs.

**Sample input**

```input
4 3 2
1 2
3 4
2 3
1 4
1 2

```

**Sample output**

```output
3
1
```

<details class="spoiler">
<summary>Hint for 04</summary>

Binary search every pair at once, one sweep per round.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
1 0 1
1 1

```

```output
0
```

**Test 2** — An edge case

```input
2 1 2
1 2
1 2
2 2

```

```output
1
0
```

**Test 3** — A small random case

```input
2 9 4
1 1
2 2
2 2
1 1
1 2
1 1
1 1
2 2
1 1
2 1
2 1
1 1
1 2

```

```output
5
5
0
5
```

**Test 4** — A larger case

```input
4 2 2
1 2
3 4
1 3
3 4

```

```output
-1
2
```

**Test 5** — Another large case

```input
6 1 6
5 5
2 4
5 4
3 2
6 4
6 6
2 1

```

```output
-1
-1
-1
-1
0
-1
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The crumbling causeway</summary>

#### 05 · The crumbling causeway

All `m` edges exist; `k` of them are removed in a given order. Print the number of groups after each removal.

The first line holds `n m k`, then the edges, then the removed edge numbers.

**Sample input**

```input
3 3 3
1 2
2 3
3 1
1 2 3

```

**Sample output**

```output
1
2
3
```

<details class="spoiler">
<summary>Hint for 05</summary>

Run time backwards.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
1 1 1
1 1
1

```

```output
1
```

**Test 2** — An edge case

```input
2 2 2
1 2
1 2
1 2

```

```output
1
2
```

**Test 3** — A small random case

```input
4 2 1
3 3
1 2
1

```

```output
3
```

**Test 4** — A larger case

```input
4 3 2
1 2
2 3
3 4
2 1

```

```output
2
3
```

**Test 5** — Another large case

```input
4 3 3
2 3
2 4
1 2
1 2 3

```

```output
2
3
4
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Recipe boxes</summary>

#### 06 · Recipe boxes

A rooted tree has a colour at each vertex; vertex 1 is the root and each parent has a smaller number than its child. Print the number of distinct colours in every subtree.

The first line holds `n`, then the parents of vertices `2..n`, then the colours.

**Sample input**

```input
5
1 1 2 2
1 2 1 2 3

```

**Sample output**

```output
3 2 1 1 1
```

<details class="spoiler">
<summary>Hint for 06</summary>

Merge the smaller set into the larger.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1

7

```

```output
1
```

**Test 2** — An edge case

```input
4
1 2 3
5 5 5 5

```

```output
1 1 1 1
```

**Test 3** — A small random case

```input
3
1 1
2 2 4

```

```output
2 1 1
```

**Test 4** — A larger case

```input
3
1 1
1 2 2

```

```output
2 1 1
```

**Test 5** — Another large case

```input
3
1 1
4 4 3

```

```output
2 1 1
```

</details>

</details>

### Where to return if you get stuck

- Task 01: sorting queries in [[DS-14.01]].
- Task 02: marks and undo in [[DS-14.02]].
- Task 03: lifetimes in [[DS-14.03]].
- Task 04: rounds in [[DS-14.04]].
- Task 05: reversal in [[DS-14.05]].
- Task 06: merging in [[DS-14.07]].
