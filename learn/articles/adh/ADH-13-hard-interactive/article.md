## The 60-second version

**Hard interactive problems** are about what a reply is worth. Eight ideas cover most of what comes after [[ADH-09]].

1. **A lying judge.** Keep strikes, not a range. Balance the futures each value still has.
2. **Hidden structure.** A counting reply can be subtracted, so one half comes free.
3. **Random order.** Shuffle so that fixed data cannot be hostile. The k-th item is a record with chance at most 1/k.
4. **Real peaks.** Golden-section probes reuse a value, so each step costs one question.
5. **Games.** Keep an invariant, or the set of places the hidden thing could be.
6. **Information.** `k^q >= N` is a floor. Adversary and flag arguments are often much stronger.
7. **Trees.** Ask the centroid. Use depths and one distance to find where paths split.
8. **Your program runs twice.** Count secrets and possible messages, number the messages, and use every free choice ([[ADH-13.08]]).

### One-minute example

The judge holds a number from 1 to 12 and may lie once. Treat no reply as proof. A value that has one reply against it is only suspected. Choose the next threshold so that the clean values and the suspected values are fairly shared. After six replies in the traced game, the only value with fewer than two strikes is the secret.

Before writing any code, spend two minutes on arithmetic. Count the hidden possibilities. Read what one reply can be. Note whether the reply is a yes or no, a count, a value or a direction. Then compare the limit with `log N`, with `2 log N`, with `n` and with `n log n`.

## Use this when

- A statement says one reply **may be wrong**, or the judge is **adaptive**.
- The secret is a **graph**, a **permutation** or a **tree**, and replies are counts or distances.
- A budget fits `n + c log n`, and most items can be rejected with one question.
- You must find the lowest point of a **convex** or one-dip function by values.
- The judge **moves**: it plays a game, or hides something that reacts.
- A limit looks impossibly tight and you need to know whether it is.

Choose something simpler when the limit is generous. A limit near `2 log n` invites asking each question twice. A limit near `n log n` invites sorting. For protocol and flushing basics, read [[ADH-05]].

**The statement speaks of a first and a second run, or of two players who cannot talk** ([[ADH-13.08]]).

### Recognition clues

| Statement says | Move | Lesson |
|---|---|---|
| "at most one of your answers may be false" | strikes and weights | [[ADH-13.01]] |
| "how many edges are inside this set" | subtract and split | [[ADH-13.02]] |
| "the numbers are fixed before the game" | shuffle | [[ADH-13.03]] |
| "cost of a position", convex | golden section | [[ADH-13.04]] |
| "choose to move first or second" | XOR or mirror invariant | [[ADH-13.05]] |
| "exactly q weighings" | search tiny cases | [[ADH-13.06]] |
| "the tree is known, find the hidden vertex" | centroid | [[ADH-13.07]] |
| "find each parent by distances" | depths and heavy paths | [[ADH-13.07]] |

### Map of the article

| Lesson | What you get |
|---|---|
| [[ADH-13.01]] | Ulam's one-lie game, Berlekamp weights, a counting bound |
| [[ADH-13.02]] | Finding edges by subtraction, permutations from differences |
| [[ADH-13.03]] | Record search, majority, probe counts and failure chance |
| [[ADH-13.04]] | Golden section, nested search, where flat stretches break it |
| [[ADH-13.05]] | Nim by moves, the ring of coins, the guest who changes rooms |
| [[ADH-13.06]] | Fixed and adaptive weighings, pairs for minimum and maximum |
| [[ADH-13.07]] | Centroid questions, diameter, rebuilding a tree |
| [[ADH-13.08]] | Numbering sets, the five-card trick, sending only what matters |

Read them in order the first time. Later, jump to the row that matches your statement.

## When you're stuck on a problem like this

1. **Name the hidden object** and count how many there can be.
2. **Name one reply.** Can it be added, subtracted, compared or only believed?
3. **Ask who may adapt.** If the judge can, randomness does not help.
4. **Compare the limit with the floor.** `ceil(log_k N)` first, then an adversary.
5. **Solve a tiny size by search.** A minimax over candidate sets shows the true optimum.
6. **Keep the candidate set** on paper for one game. See what a reply removes.
7. **Write a hostile local judge** before you submit, and count the questions.
8. **Check the end of the game.** Do not read after the last reply.

## Cheat card

| Situation | Method | Questions |
|---|---|---|
| one possible lie, few questions | Berlekamp weights | counting bound or one more (checked to 1000) |
| one possible lie, roomy limit | ask twice, third on a tie | `2 ceil(log2 n) + 1` |
| sparse hidden graph, counts | subtract and split | `O(n + m log n)` |
| permutation from differences | two sweeps | `2n - 3` |
| maximum, costly measuring | random record search | about `n + H(n) log V` |
| majority | random guess and verify | under `2n` expected |
| convex cost | golden section | `steps + 2` |
| hidden vertex in a tree | centroid | `floor(log2 n)` |
| minimum and maximum | compare in pairs | `ceil(3n/2) - 2` |
| moving guest in a row | two sweeps of inner rooms | `2n - 4` |

**Three most common bugs.** Dropping a value on one reply when the judge may lie. Using a fixed probing order where shuffling was the point. Reading a reply after the game has ended.

**Code.** The tested snippets are in the lessons: the weighted chooser, the edge finder, the record search, the golden search, the nim responder, the centroid search and the tree rebuild.

**Book shelf.** [[book:CP4-2:321|CP4 Book 2, section 9.31]] is a short overview of interactive problems with practice names. No book in this library covers the hard methods in depth. The ideas here are standard contest and combinatorial search results, taught from first principles. The one-lie game is often named after Ulam, and the weighting after Berlekamp.

**Where this leads.** Combine these with game values in [[GAM-02]], centroids in [[TR-07]] and lower bounds in [[ADH-09]].

### Practice assignment · Seven problems

Each problem is a replay with a fixed expected output, so you can check it offline. The local pack is in `learn/work/ADH-13/Practice`: open `START-HERE.txt` and follow it.

#### 01 · The ledger with one liar

A secret lies in `1..n`. Each reply answers "is it at most m?", and at most one reply is false. Keep a strike count per value, capped at 2. After each reply print how many values have no strike and how many have one. At the end print `secret x` if one value is alive, else `open k`, with the number alive. Skills: [[ADH-13.01]].

Input: `n q`, then q lines `m yes` or `m no`, with `1 ≤ n ≤ 1000`, `1 ≤ q ≤ 12` and `1 ≤ m ≤ n`. The replies are always possible with at most one lie.

```input
12 3
6 no
9 no
10 yes
```

```output
6 6
3 3
1 5
open 6
```

<details class="answer">
<summary>Hint</summary>

A value gains a strike when `(v <= m)` differs from the reply.

</details>

<details class="answer">
<summary>Boundary cases</summary>

`m = n`, a repeated question and two values that stay alive.

</details>

<details>
<summary>02 · Neighbours by subtraction</summary>

A graph on `1..n` is given. For vertex v, replay the search over `1..v-1`. Print `1 v-1 k` first, where k is the number of neighbours there. Then run split(l, r, k): stop if `k = 0` or `l = r`. Otherwise, with `mid = (l+r)/2`, print `l mid left`, split the left half, then the right with `k - left`. Finally print `neighbours` followed by them in order. Skills: [[ADH-13.02]].

Input: `n m v`, then m edges, with `2 ≤ v ≤ n ≤ 200`.

```input
6 5 6
1 2
2 5
3 6
5 6
1 6
```

```output
1 5 3
1 3 2
1 2 1
1 1 1
4 4 0
neighbours 1 3 5
```

**Hint.** A table of neighbour counts by prefix answers every block at once.

**Boundary cases.** No neighbour, every earlier vertex a neighbour and `v = 2`.

</details>

<details>
<summary>03 · Records in a chosen order</summary>

n hidden values in `[0, L]` are visited in the given order. The record starts at 0. Each visit asks once whether the value exceeds the record. If it does, binary search it in `(record, L]` with `mid = lo + (hi - lo) / 2`, one question per step. Print the record, the number of items measured and the total questions. Skills: [[ADH-13.03]].

Input: `n L`, the values, then the order, with `1 ≤ n ≤ 1000` and `0 ≤ L ≤ 10^9`.

```input
6 63
12 40 7 33 58 21
3 1 6 2 5 4
```

```output
58 5 33
```

**Hint.** Count the first question of a visit even when nothing is measured.

**Boundary cases.** All values equal, ascending order and `L = 0`.

</details>

<details>
<summary>04 · Probe budget</summary>

For each line `W eps`, print the number of questions golden-section and ternary search need to narrow an interval of width W to at most eps. If `W ≤ eps` both are 0. Golden search with `k ≥ 2` probes leaves width `W·r^(k-1)`, where `r = (√5 - 1)/2`. Ternary search asks 2 per step and keeps two thirds. Skills: [[ADH-13.04]].

Input: `t`, then t lines, with `1 ≤ t ≤ 100`, `1 ≤ W ≤ 10^6` and `1 ≤ eps ≤ 1000`.

```input
3
100 1
5 5
9 4
```

```output
11 24
0 0
3 4
```

**Hint.** For ternary, compare `W·2^m` with `eps·3^m` in whole numbers.

**Boundary cases.** Width equal to the target, and the smallest targets.

</details>

<details>
<summary>05 · The guest next door</summary>

Rooms `1..n` stand in a row. Each night one door is checked, and then the guest, if not found, moves to a neighbouring room. Print `caught t` for the first night t after whose check no room is possible. If the doors run out, print `open` followed by the rooms possible after the last move. Skills: [[ADH-13.05]].

Input: `n k`, then k doors, with `2 ≤ n ≤ 1000` and `1 ≤ k ≤ 2000`.

```input
5 6
2 3 4 4 3 2
```

```output
caught 6
```

**Hint.** Remove the door first, then spread to neighbours.

**Boundary cases.** Two rooms, and a schedule one door too short.

</details>

<details>
<summary>06 · Both ends in pairs</summary>

Find the smallest and largest of n distinct values. If n is even, compare positions 1 and 2 first. If n is odd, position 1 starts as both. Then take the rest in pairs `(i, i+1)`. Print `? i i+1`, then `? s low` for the smaller s, then `? high b` for the larger b. Each `? i j` asks whether value i is below value j. Finish with `low high count`. Skills: [[ADH-13.06]].

Input: `n`, then n integers, with `1 ≤ n ≤ 50`.

```input
6
31 8 55 19 72 4
```

```output
? 1 2
? 3 4
? 4 2
? 1 3
? 5 6
? 6 2
? 3 5
6 5 7
```

**Hint.** The order of the three questions per pair is fixed.

**Boundary cases.** One value, two values and a sorted list.

</details>

<details>
<summary>07 · Shouts from the centroid</summary>

A token sits on a vertex of a tree. While more than one vertex is alive, ask the smallest-numbered centroid of the alive set. Print `c r`, where r is the neighbour of c towards the token, or 0 if c holds it. If `r = 0`, print `found c` and stop. Otherwise keep the alive part holding r. When one vertex is left, print `found x`. Skills: [[ADH-13.07]].

Input: `n target`, then `n - 1` edges, with `1 ≤ n ≤ 100`.

```input
10 9
1 2
2 3
3 4
4 5
3 6
6 7
7 8
7 9
9 10
```

```output
3 6
7 9
9 0
found 9
```

**Hint.** A centroid has no alive part larger than half of the alive set.

**Boundary cases.** A single vertex, a path and a star.

</details>
