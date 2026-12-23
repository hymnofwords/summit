## The 60-second version

**Hard constructive problems join habits.** First find what no move can change. Then build something that meets the bound it gives. For an interactive problem, grow a partial answer that is always correct and pay for each step with a few questions.

1. **Parity per group.** Every group of switches needs an even number of lit lamps, and then a spanning tree solves it ([[ADH-11.01]]).
2. **Spare choices.** The loops give 2^(m-n+c) answers.
3. **Pair the odd ones.** Add temporary edges, walk, delete them.
4. **Two mirrors.** Any permutation sorts in two shifts of disjoint swaps.
5. **Insert by halving.** A line of winners needs no transitivity ([[ADH-11.02]]).
6. **Halve a list that touches the other side** to discover a hidden edge.

### One-minute example

Eight players stand in a line where each beat the next. A newcomer asks the fourth one: did you beat me? If yes, look only at the last four places. If no, only at the first four. After three questions there is a gap between a player who beat the newcomer and one the newcomer beat. Nobody had to ask about the other pairs, and nobody assumed that results are consistent.

### What ties these together

In each method, you keep a small promise true while the object grows: every lamp below is dark, every walk is closed, both ends of the search range are honest. Say the promise out loud before writing code. If you cannot say it, you do not have a construction yet, only a hope.

## Use this when

- The statement says "print any", "construct", "or report impossible".
- A move changes two things at once, so a parity may be hidden.
- You must orient, pair, order or split, and a count of odd objects appears.
- A hidden structure is revealed by questions and you must output the structure.

**Not this article:** one habit is enough ([[ADH-10]]). The hidden value is a single number or position ([[ADH-09]]).

| Statement says | Move | Lesson |
|---|---|---|
| "each button toggles two" | parity per component, spanning tree | [[ADH-11.01]] |
| "count the ways to choose edges with given odd vertices" | 2^(m-n+c) | [[ADH-11.01]] |
| "direct the roads so that each town is balanced" | pair odd vertices, walk | [[ADH-11.01]] |
| "in parallel, disjoint swaps" | cycles, two mirrors | [[ADH-11.01]] |
| "find an order where each beats the next" | insertion with binary search | [[ADH-11.02]] |
| "is there an edge between A and B" | halve the side that touches | [[ADH-11.02]] |

## When you're stuck on a problem like this

1. **Solve tiny cases by brute force** and print all answers, not only one.
2. **Ask what each move leaves unchanged**, group by group.
3. **Count the defects** that cannot be avoided. That is your bound.
4. **Delete a leaf** or the last element. Is the rest the same problem?
5. **Add temporary objects** to make the case nice, then remove them.
6. **Interactive:** write the partial object you would keep, and count queries with a calculator before coding.
7. **Write the checker first.** It verifies your answer's properties, whatever answer you chose.

A checker is the fastest teacher here. Samples show one valid answer of many, so a different output may be right. Verify the count, the ranges and the required property, and compare only "is it possible" against exhaustive search.

**Reading the limits.** With n around 100,000 the construction must be linear or close. With n around 10 the statement may want search. A query limit of about n log n says "binary search for each item". A limit near n says each answer must settle one item. A limit near 2n log n usually means two searches per item.

**Where the bound hides.** When the limit is unclear, compute log2 of the number of possible answers and divide by the information in one query. If your design is within a small factor of that, you are on a sensible track.

**How to review a failure.** For each hard constructive problem you miss, write one sentence: the invariant, the structure and the bound. Reread the sentences before a contest. Patterns recur far more often than problems do.

## Cheat card

| You see | Try |
|---|---|
| toggle two lamps | parity per component, tree |
| free choices left over | power of two count |
| balance or parity of degree | pair odd vertices, closed walks |
| cycles of a permutation | two reflections |
| cyclic results, need a chain | binary insertion |
| hidden edges, set queries | halve the touching side |

**Before you submit.** Write a checker. Handle the impossible case. Test n = 1 and disconnected input. In interactive code, flush and exit on -1.

**Three most common bugs.** Parity checked on the whole instead of each part. A second search run against the wrong set. A loop that sets lo = mid.

### Practice assignment · Five problems

Five tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 05 are folded.

**Run your code locally.** Open `learn/work/ADH-11/Practice`, write your solution in `01.cpp` (through `05.cpp`), and run `node check.mjs 01` from that folder. The answers are fixed by each statement, so a text comparison works.

#### 01 · Dim the gallery

A gallery's switches form a tree of `n` lamps; each switch flips the two lamps it joins. Print the switches to press once each so that every lamp ends dark.

Input: `n`, then `n-1` lines `a b` (switch `i` is the i-th line), then a string of `n` characters, `1` meaning lit. `1 ≤ n ≤ 100000`.

Output: the number pressed, then their indices in increasing order (no second line when the number is 0), or `-1`.

```input
5
1 2
2 3
2 4
4 5
10100
```

```output
2
1 2
```

In the sample, lamps 1 and 3 are lit. Pressing switch 1 moves the light from lamp 1 to lamp 2, and switch 2 clears lamps 2 and 3.

<details class="spoiler">
<summary>Hint for 01</summary>

A leaf has one switch. Decide it, then forget the leaf.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — one dark lamp

```input
1
0
```

```output
0
```

**Test 2** — one lit lamp

```input
1
1
```

```output
-1
```

**Test 6** — two lit among twelve

```input
12
1 2
1 3
1 4
5 1
6 2
7 6
1 8
1 9
10 3
2 11
9 12
110000000000
```

```output
1
1
```

</details>

<details class="spoiler">
<summary>Task 02 · How many ways to dim</summary>

#### 02 · How many ways to dim

The switches may now form any graph, with repeated wires but no lamp to itself. Count the sets of switches that darken every lamp, modulo 1000000007.

Input: `n m`, then `m` lines `a b`, then the string of lamps. `1 ≤ n ≤ 100000`, `0 ≤ m ≤ 100000`.

```input
4 5
1 2
2 3
3 4
4 1
1 3
1010
```

```output
4
```

Lamps 1 and 3 are lit. There are two spare wires, so there are four ways.

<details class="spoiler">
<summary>Hint for 02</summary>

Which switches can you choose freely, and what is forced afterwards?

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 3** — repeated wires

```input
2 5
1 2
1 2
1 2
1 2
1 2
11
```

```output
16
```

**Test 4** — two groups

```input
4 2
1 2
3 4
1010
```

```output
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Strokes of the pen</summary>

#### 03 · Strokes of the pen

Draw every road of a map exactly once, using as few strokes as possible. A stroke goes from road to road without lifting the pen. Junctions without roads need none.

Input: `n m`, then `m` lines `a b` with `a ≠ b`; roads may repeat. `n, m ≤ 100000`.

```input
6 4
1 2
1 3
1 4
5 6
```

```output
3
```

A star with three arms needs two strokes, and the separate road needs one.

<details class="spoiler">
<summary>Hint for 03</summary>

In each connected piece, count the junctions with an odd number of roads.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 2** — no roads

```input
4 0
```

```output
0
```

**Test 3** — a triangle

```input
3 3
1 2
2 3
3 1
```

```output
1
```

**Test 5** — two triangles

```input
6 6
1 2
2 3
3 1
4 5
5 6
6 4
```

```output
2
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Two shifts of porters</summary>

#### 04 · Two shifts of porters

The box in place `i` belongs in place `p[i]`. One shift swaps any disjoint pairs of places. Print the fewest shifts.

Input: `n`, then the permutation. `1 ≤ n ≤ 100000`.

```input
5
2 3 4 5 1
```

```output
2
```

One ring of five places cannot be done in a single shift.

<details class="spoiler">
<summary>Hint for 04</summary>

What does doing one shift twice give?

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 2** — already sorted

```input
3
1 2 3
```

```output
0
```

**Test 5** — three swapped pairs

```input
6
2 1 4 3 6 5
```

```output
1
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The queue of champions</summary>

#### 05 · The queue of champions

Every pair of players 1..n has a winner. Insert players 1, 2, ..., n into an empty line. For each, set `lo = 0`, `hi = ` the line length, and while `lo < hi` take `mid = (lo+hi)/2`: if the player at `mid` beat the newcomer set `lo = mid+1`, else `hi = mid`. Insert at `lo`. Print the final line and the number of who-won tests.

Input: `n`, then `n` strings; character `b` of string `a` is `1` if `a` beat `b`. `n ≤ 300`.

```input
5
01010
00101
10010
01001
10100
```

```output
1 4 2 5 3
6
```

<details class="spoiler">
<summary>Hint for 05</summary>

Follow the rule exactly. Count one per test, even when the answer is obvious.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — one player

```input
1
0
```

```output
1
0
```

**Test 4** — a three-cycle

```input
3
010
001
100
```

```output
1 2 3
2
```

</details>

</details>

### Where to return if you get stuck

- Task 01: leaf peeling in [[ADH-11.01]].
- Task 02: spare switches in [[ADH-11.01]].
- Task 03: pairing odd vertices in [[ADH-11.01]].
- Task 04: two mirrors in [[ADH-11.01]].
- Task 05: the insertion invariant in [[ADH-11.02]].
