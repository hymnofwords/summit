---
id: TR-03.06
title: "Lifting on functional graphs"
level: L5
hard: false
prereqs: [TR-03.01]
cues: ["functional graph", "apply f k times", "each node has one outgoing edge", "teleporter", "after k steps where am I", "k up to 10^18", "successor graph", "cycle with tail"]
---

> [!story] The teleporter game
> A game has 6 rooms. Each room has one door, and it always leads to the same place. A player starts somewhere and walks through `10^18` doors. Where do they end up?
>
> Walking is hopeless. But "where am I after 2 doors" is two lookups of "after 1", "after 4" is two of "after 2", and sixty doublings cover every number up to `10^18`.

A **functional graph** has exactly one outgoing edge per node: a function `f` from nodes to nodes. It is not a tree, since it has cycles. The doubling table works anyway, because it never needed a root, only a single next step.

### The picture: a tail and a loop

> [!picture] A road that ends in a roundabout
> From any starting point you drive along a road, always with one choice, until you enter a roundabout and go round forever. The road part is the tail, the roundabout is the cycle.
>
> | On the road | In the graph |
> |---|---|
> | a junction with one exit | a node with `f(x)` |
> | driving `2^j` junctions | `up[x][j]` |
> | the approach road | the tail before the cycle |
> | the roundabout | the cycle |
> | `k` junctions | jumps for the bits of `k` |

![Nodes 6, 1, 2 form a tail into the cycle 3, 4, 5.](img/functional.svg)

### The idea in plain words

**Doubling works on any successor function.** Set `up[x][0] = f(x)`, then `up[x][j] = up[up[x][j-1]][j-1]`. To move `k` steps, apply the jumps for the set bits of `k`. There is no "missing" node and no depth check.

### A tiny example by hand

The arrows are `1 to 2 to 3 to 4 to 5 to 3` and `6 to 1`.

> [!pause] Before the table: predict
> Where is room 6 after 2 steps? After 4?

{{trace: TR-03/functional.trace.md}}

Seven steps from 6 is `4 + 2 + 1`. The jumps go `6, 4, 3, 4`, so the player is in room 4.

Each column comes from the one before it, used twice. From 6, two steps lead to 2. From 2, two steps lead to 4. So four steps from 6 lead to 4. The table needs no other rule.

The number 7 is `111` in binary, and its ones tell you which columns to use. It does not matter that rooms 3, 4 and 5 form a loop. A jump goes around it as often as needed.

### The precise version

1. `up[x][0] = f(x)` for every `x`.
2. For `j = 1 .. B-1`: `up[x][j] = up[ up[x][j-1] ][j-1]`.
3. To find `f^k(x)`: for each set bit `j` of `k`, `x = up[x][j]`.

`B` must satisfy `2^B > k`; 60 covers `10^18`.

{{code: TR-03/functional.teach.cpp region=solve}}

Rules to remember:

1. **Finish level** `j-1` **for every node before level** `j`**.** There is no root-first order in a graph with cycles.
2. `B` **follows the size of** `k`**,** not of `n`.
3. `k` **needs** `long long`**.**
4. **Indices start where the input starts;** slot 0 can point to itself.

### Why it works

**In one breath.** `f^(a+b)(x) = f^b(f^a(x))`, so powers of two combine into any `k`.

**Proof.** By induction, `up[x][j] = f^(2^j)(x)`: true for `j = 0`, and `f^(2^j)(x) = f^(2^(j-1))(f^(2^(j-1))(x))`. For general `k = sum 2^j`, composing the jumps applies `f` exactly `k` times. Composition of powers of one function commutes, so bit order is irrelevant.

**Check on the tiny example.** `up[6][2] = 4`, meaning four steps: `6, 1, 2, 3, 4`. ✓

### What it costs

`O(n B)` time and memory to build, `O(B)` per query. With `n = 2 * 10^5` and `B = 60` that is 12 million integers, about 48 MB.

**Offline trick.** If all queries are known, do not store the table. Keep only the current jump array, and in round `j` advance every query whose bit `j` is set, then square the array. Memory drops to `O(n + q)`.

### Example problem E1: the teleporter

> **Problem.** Given `f` on `n` nodes and queries `(x, k)`, print `f^k(x)`.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `q ≤ 2 * 10^5`, `0 ≤ k ≤ 10^18`.
>
> Example: a 3-cycle `1 to 2 to 3 to 1`: `(1, 3)` gives `1`, `(2, 10^18)` gives `3`.

**Plan.** Sixty levels of the table.

**Testing.** The program was compared with a method that records the walk until it repeats and reduces `k` modulo the cycle length, with huge `k`.

**Contest version,** the offline form:

{{code: TR-03/functional.contest.cpp region=snippet}}

**Note the copy.** `next[v] = jump[jump[v]]` must be written into a second array. Updating in place mixes old and new values and applies the wrong power.

### Using the structure instead

For one query, find the tail length `t` and cycle length `L` of the start, then use `k` directly if `k < t`, else the node at position `t + (k - t) mod L`. This is `O(n)` per start and needs no table. With many queries from many starts, doubling is simpler than decomposing the whole graph.

### Reaching a target

"How many steps from `x` until first reaching a node with a property that, once true, stays true?" Binary search on jumps: from large `j` down, take the jump while the landing node does **not** yet have the property, then take one more step. This mirrors the path search of [[TR-03.02]].

**Sums along the walk** ride on the table: `s[x][j] = s[x][j-1] + s[up[x][j-1]][j-1]`. Teleport games often ask for both the final room and the total toll.

With tolls equal to the room left, the 7-step walk from 6 visits `6, 1, 2, 3, 4, 5, 3`, total `24`.

### Worked example: cutting a rope into pieces

An array must be cut into consecutive pieces, each with a sum of at most 6. How many pieces does a part of the array need at least? Taking as much as possible each time is best. So every start position has exactly **one** next start, and that is a functional graph.

Array `4, 2, 3, 1, 5, 2`, positions 0 to 5, position 6 is the end.

| start | piece | next start |
|:---:|:---|:---:|
| 0 | 4 + 2 | 2 |
| 1 | 2 + 3 + 1 | 4 |
| 2 | 3 + 1 | 4 |
| 3 | 1 + 5 | 5 |
| 4 | 5 | 5 |
| 5 | 2 | 6 |

The end points to itself. The next starts come from two pointers in `O(n)`.

**Question:** how many pieces for the whole array? Walk `0, 2, 4, 5, 6`: four pieces. With the table: from 0, a jump of 4 leads to 6, which is the end, so do not take it. A jump of 2 leads to 4, take it. A jump of 1 leads to 5, take it. Three pieces, and one more makes 4. ✓

For 200,000 questions about different parts of the array each takes about 18 lookups. The same idea answers "how many trains must I take at least?" and "how many intervals cover this stretch?". Whenever a greedy method always has **one** best next step, think of lifting.

If the array is a ring, write it down twice. Then a start position and its copy lie `n` apart, and one asks for the number of jumps until at least `n` has been covered.

### Worked example: collecting on the way

In every room `x` lie `x` coins. You start at 6 and take seven steps. How many coins do you collect in the rooms you **leave**? Store next to each jump the sum of the rooms it leaves.

The way is `6, 1, 2, 3, 4, 5, 3`, and then 4. The rooms left are `6 + 1 + 2 + 3 + 4 + 5 + 3 = 24`.

With the table: 4 steps from 6 collect `6 + 1 + 2 + 3 = 12` and lead to 4. 2 steps from 4 collect `4 + 5 = 9` and lead to 3. 1 step from 3 collects 3. Total `24`. ✓ The sum of a double jump is the sum of its first half plus the sum of the second half, which starts where the first ended. For `k` up to `10^18` these sums can overflow, so reduce them or use `__int128`.

### Where the picture breaks

> [!picture] Where the roundabout stops helping
> The road has one exit everywhere.
>
> | The picture says | What to remember |
> |---|---|
> | one successor | with choices, you need graph search, not doubling |
> | the function is fixed | changing one arrow spoils many table entries |
> | cycles are harmless | questions about "distance to a node" must decide whether it lies on a tail or a cycle |
> | `k` is a count | for "which step first hits", search on the bits |

### Mistakes and misconceptions

> [!watch] Keeping the depth check from trees
> In a tree you stop when `k` exceeds the depth. Here every room has an exit, so you can walk 10^18 steps from anywhere. If you copy the check, valid queries return "none". Drop it, and drop the marker 0 as well.

> [!watch] Doubling inside the same array
> `jump[v] = jump[jump[v]]` for v = 1 to 5 changes room 3 to "5" before room 5 is handled. Room 5 then reads the new entry and lands on 5, three steps on instead of two. The right value is 4. Write each level into a new column.

> [!watch] Too few levels
> `10^18` needs 60 binary digits. With 30 levels the upper half of `k` is ignored, and the program walks only `k mod 2^30` steps. No crash shows it. Choose the levels from the limit for `k`, not from `n`.

> [!watch] Reading `k` into an `int`
> For `k = 10^12` the input does not fit. Reading fails or gives a wrong number, and all later input may be lost too. Use `long long` for `k` and for every shifted copy of it.

> [!watch] Building level j node by node across levels
> `up[up[x][j-1]][j-1]` must be ready. Loop over `j` outside.

> [!watch] Taking `n` as the length of the cycle
> There are six rooms, but the cycle is 3, 4, 5. Computing `k mod 6` moves you to a wrong place: from 3, six steps lead back to 3 and seven to 4, but so does one. Different starts may also have different cycles. Measure them, or use the jumps.

> [!watch] Reducing `k` before you are on the cycle
> The cycle has length 3, so you may think that 7 steps equal 1 step. From room 6, one step leads to 1, but seven steps lead to 4. The first three steps, 6, 1, 2, form a tail that is walked only once. Subtract the tail first, then reduce.

### Check yourself

**1. Predict.** Where is room 1 after 5 steps?

<details class="answer">
<summary>Follow</summary>

Room 3. The steps are `2, 3, 4, 5, 3`.

</details>

**2. True or false.** Every functional graph has at least one cycle.

<details class="answer">
<summary>Finite</summary>

True: an endless walk in a finite set must repeat.

</details>

**3. Find the bug.** `for x: for j: up[x][j] = up[up[x][j-1]][j-1]`.

<details class="answer">
<summary>Order</summary>

`up[x][j-1]` leads to a room whose level `j-1` may not be filled yet. Put `j` outside, so that a whole level is ready before the next one begins.

</details>

**4. What changes if...** you need the first time a node is revisited?

<details class="answer">
<summary>Tail plus cycle</summary>

Walk with a visited array. The first repeat comes after tail length plus cycle length steps, because the walk must go round the cycle once.

</details>

**5. Compute by hand.** `f^1000(3)`.

<details class="answer">
<summary>Cycle of 3</summary>

`1000 mod 3 = 1`: room 4.

</details>

**6. Explain it back.** Why is no root needed?

<details class="answer">
<summary>Only the next step</summary>

The table uses only "where do I go next". Every room has an answer to that, so no top is needed.

</details>

### Worked example: tail length and cycle length

Start at room 6. Write the walk: `6, 1, 2, 3, 4, 5, 3`. The first repeat is room 3, seen first at position 3. So the tail has length `3` and the cycle has length `6 - 3 = 3`. For `k >= 3`, the room is the entry at position `3 + (k - 3) mod 3`.

For `k = 7`: `3 + 4 mod 3 = 4`, the entry is room 4. It agrees with the jumps.

For `k = 10^18`: `10^18 - 3` leaves remainder `1` on division by `3`, since `10^18` leaves `1` and `3` leaves `0`. Position `4` again: room 4.

This is a good independent check of a doubling program, and it is the brute force used to test it.

### Worked example: where do two players meet?

Two players start at `x` and `y` and step together. "Do they ever stand in the same room at the same moment?" Once they meet they stay together, because the function gives both the same next room. So the property "same room after `s` steps" is monotone, and you can find the first meeting time by jumping from large to small, exactly like the LCA loop: take a jump only when the landing rooms differ. After `2^60` steps still differing means they never meet.

That is the LCA algorithm on a graph with cycles. Seeing it once makes both easier to remember.

### Floyd's method, for comparison

To find the cycle with no memory at all, move one pointer by one step and another by two until they meet; then restart one from the beginning and move both by one. They meet at the start of the cycle. It costs `O(tail + cycle)` time and `O(1)` space. Doubling is for many queries; Floyd is for one.

### Change one thing

Each door leads to a random one of two rooms with equal chance. Predict whether doubling still helps. The object to square is now a probability matrix, costing `n^3` per level, feasible only for tiny `n`.

### Variants and extensions

- **Cycle detection** by Floyd or Brent with `O(1)` memory.
- **Permutations.** There every vertex lies on a cycle, and `k` steps are `k mod ℓ` steps ([[NT-05.07]]).
- **Distances.** Take the trees that hang on the cycle and the cycle itself separately ([[GR-07.06]]).
- **Doubling on strings and arrays** in other topics.

### What to practise next

- Draw the graph of `f(x) = (x*x) mod 11`.
- Code both versions and compare.
- Continue with the constant-time LCA.

### Quick recap

- One successor is all doubling needs.
- Build level by level; 60 levels for `10^18`.
- Offline form saves memory.
- Cycle arithmetic is the check.
