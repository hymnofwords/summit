## The 60-second version

**Hard probability and game problems become small when you choose the right thing to look at.**

- **Sum contributions** of single objects and use symmetry: [[PRB-04.01]].
- **Walk between two walls** with first-step analysis: [[PRB-04.02]].
- **Solve cycles of states** as a linear system: [[PRB-04.03]].
- **Turn graph games into numbers** or a backward pass: [[PRB-04.04]].
- **Win without computing** by pairing and stealing: [[PRB-04.05]].

## Use this when

**The statement asks for an expected value** over far too many outcomes to list.

**A process wanders** until it hits a stopping state.

**Two players move in turn** with full information and no chance.

**Not this article:**
- Basic linearity of expectation: [[PRB-02]].
- First games and Nim: [[PRB-01]].

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Compute small cases** by brute force and print them.
2. **Is the answer a count of things?** Add one indicator each.
3. **Is there a symmetry** that makes contributions equal?
4. **Does the process depend only on its current state?** Write first-step equations.
5. **Do the states form cycles?** Eliminate, or find a closed form on a line.
6. **Is it a game on independent parts?** Grundy and XOR.
7. **Is the limit enormous and the answer a winner?** Look for a mirror.

## Cheat card

| You see | Think |
|---|---|
| expected number of | indicators |
| expected maximum | tail sum |
| up or down until an end | gambler's ruin |
| random neighbour until target | linear system |
| several tokens, same moves | XOR of mex values |
| moves can go round for ever | backward pass, draws |
| huge n, winner only | pairing or parity |

**Results to remember.** A fair walk from `a` reaches `N` before 0 with chance `a/N` and lasts `a(N-a)` rounds. A path of length `d` walked from its end takes `d^2` steps. A random permutation has one fixed point on average.

**Before you submit.** Test zero trials and a one-vertex graph. Check that the target is reachable. Test the fair case separately. Compare a game rule with a full search on small sizes.

**The three most common bugs.** Assuming independence where only linearity is available, or the reverse. Missing the step cost in an equation. Combining game parts with addition or booleans in place of XOR.

### A method for an unfamiliar problem

**Start by deciding what is random and what is chosen.** If nothing is chosen, the problem is a pure expectation. If one player chooses to make a value large, each state takes a maximum of averages. If two players choose against each other with no randomness, it is a game, and probability plays no part.

**Write the state down in one sentence.** A good state says everything that affects the future and nothing else. If the sentence needs the history, something is missing; if two different states always behave alike, merge them by symmetry. The number of states, counted before any code, tells you which method can run in time.

**Look at the direction of the arrows.** When every move reduces something, such as the coins left, a plain table filled from small to large is enough. When a move can return to an earlier state, you need algebra for expectations and the backward pass for games. Self-loops are the gentlest cycle and can be removed by one division.

**Check numbers against simulation.** For a probability or an expectation, a short random simulation with a hundred thousand trials agrees with a correct formula to about two decimals. It will not prove the formula, but it exposes a wrong one at once. For games, a memoised search over every position is the reference, and it is usually twenty lines.

**Then simplify.** After the general method works, look at the printed values. Evenly spaced probabilities, squares, or a winner that alternates with parity all point to a closed form, which may be the only thing fast enough for the real limits.

**Modular output.** Keep every quantity reduced, add the modulus before reducing a difference, and compute each division as a multiplication by an inverse. Keep a floating point version beside it while debugging, since residues cannot be read by eye. Never branch on the size of a residue.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/PRB-04/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The sticker album

Print the expected number of different faces seen in `k` throws of an `n`-sided die, modulo 1000000007.

`n k`.

**Sample input**

```input
6 2

```

**Sample output**

```output
833333341
```

<details class="spoiler">
<summary>Hint for 01</summary>

One face at a time.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1 0

```

```output
0
```

**Test 2** — An edge case

```input
6 6

```

```output
166538071
```

**Test 3** — A random case

```input
2 1

```

```output
1
```

**Test 4** — A larger case

```input
5 3

```

```output
80000003
```

**Test 5** — Another large case

```input
4 4

```

```output
609375007
```

</details>

<details class="spoiler">
<summary>Task 02 · The booth at the fair</summary>

#### 02 · The booth at the fair

Start with `a` tickets and win each round with probability `x/y`. Print the chance of reaching `N` before 0, modulo 1000000007.

`a N x y`.

**Sample input**

```input
1 4 1 2

```

**Sample output**

```output
250000002
```

<details class="spoiler">
<summary>Hint for 02</summary>

Check for the fair case first.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
0 5 1 3

```

```output
0
```

**Test 2** — An edge case

```input
2 4 1 3

```

```output
400000003
```

**Test 3** — A random case

```input
5 5 2 3

```

```output
1
```

**Test 4** — A larger case

```input
3 10 1 3

```

```output
663734120
```

**Test 5** — Another large case

```input
7 12 3 4

```

```output
629470877
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The lost tourist</summary>

#### 03 · The lost tourist

A walker picks a random edge at every vertex of a connected graph. Print the expected number of steps from vertex 0 to vertex `n-1`, modulo 1000000007.

`n e`, then `e` edges.

**Sample input**

```input
3 2
0 1
1 2

```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 03</summary>

One equation per vertex.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
2 1
0 1

```

```output
1
```

**Test 2** — An edge case

```input
3 3
0 1
1 2
0 2

```

```output
2
```

**Test 3** — A random case

```input
4 3
0 1
1 2
2 3

```

```output
9
```

**Test 4** — A larger case

```input
4 4
0 1
1 2
0 2
2 3

```

```output
9
```

**Test 5** — Another large case

```input
5 4
0 4
0 1
0 2
0 3

```

```output
7
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The garden stones</summary>

#### 04 · The garden stones

Tokens sit on a graph whose edges go from smaller to larger numbers. A turn moves one token along an edge; a player who cannot move loses. Print First or Second.

`n e k`, then `e` edges and `k` token positions.

**Sample input**

```input
3 3 1
0 1
1 2
0 2
0

```

**Sample output**

```output
First
```

<details class="spoiler">
<summary>Hint for 04</summary>

XOR the Grundy values.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
1 0 1
0

```

```output
Second
```

**Test 2** — An edge case

```input
2 1 2
0 1
0 0

```

```output
Second
```

**Test 3** — A random case

```input
3 3 2
0 1
1 2
0 2
0 1

```

```output
First
```

**Test 4** — A larger case

```input
4 3 3
0 1
1 2
2 3
0 1 2

```

```output
Second
```

**Test 5** — Another large case

```input
5 4 2
0 1
0 2
2 3
3 4
0 2

```

```output
First
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The one-way town</summary>

#### 05 · The one-way town

One token on a directed graph that may contain cycles. For each vertex print W, L or D for the player to move.

`n m`, then `m` edges.

**Sample input**

```input
3 3
0 1
1 0
1 2

```

**Sample output**

```output
LWL
```

<details class="spoiler">
<summary>Hint for 05</summary>

Start from the vertices with no moves.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
1 0

```

```output
L
```

**Test 2** — An edge case

```input
2 2
0 1
1 0

```

```output
DD
```

**Test 3** — A random case

```input
4 3
0 1
1 2
2 3

```

```output
WLWL
```

**Test 4** — A larger case

```input
4 4
0 1
1 2
0 3
3 3

```

```output
DWLD
```

**Test 5** — Another large case

```input
5 5
0 1
1 2
2 0
3 4
4 3

```

```output
DDDDD
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The round table</summary>

#### 06 · The round table

`n` coins lie in a ring. A turn removes 1 to `k` neighbouring coins. Taking the last coin wins. Print First or Second.

`n k`.

**Sample input**

```input
6 2

```

**Sample output**

```output
Second
```

<details class="spoiler">
<summary>Hint for 06</summary>

Mirror across the centre.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1 1

```

```output
First
```

**Test 2** — An edge case

```input
4 1

```

```output
Second
```

**Test 3** — A random case

```input
5 5

```

```output
First
```

**Test 4** — A larger case

```input
7 3

```

```output
Second
```

**Test 5** — Another large case

```input
9 1

```

```output
First
```

</details>

</details>

### Where to return if you get stuck

- Task 01: indicators in [[PRB-04.01]].
- Task 02: the closed formula in [[PRB-04.02]].
- Task 03: elimination in [[PRB-04.03]].
- Tasks 04 and 05: graph games in [[PRB-04.04]].
- Task 06: mirroring in [[PRB-04.05]].
