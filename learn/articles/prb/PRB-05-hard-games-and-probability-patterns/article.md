## The 60-second version

**Hard game and probability problems are mostly a choice of direction and of state.** One lesson covers six shapes: [[PRB-05.01]].

- **Games that can repeat:** label backwards from the dead ends.
- **Games that split into parts:** Grundy values combined by XOR.
- **Sliding coins:** find which places matter.
- **Retries from the start:** one equation per level.
- **Collect everything:** subsets as states.
- **Stop or continue:** the value of continuing, computed from the last turn.

## Use this when

**Two players move in turn** and the question is who wins with best play.

**A process is random** and the question is an expected number of steps or a best expected value.

**The obvious forward simulation loops** because positions repeat.

**Not this article:**
- First games and basic expectation: [[PRB-01]].
- Heavier expectation tools: [[PRB-04]].

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Write the exhaustive solver** and print its answers for tiny inputs.
2. **Can a position repeat?** If yes, use queue labelling, not recursion.
3. **Does the position split?** Compute Grundy values and XOR them.
4. **Is there a mirroring reply?** Look for an invariant the second player can keep.
5. **For expectations, name one unknown per state** and write its equation.
6. **Does the dependence point only one way?** Solve from the end.
7. **Is there a self-loop?** Move it to the left side and divide.
8. **Is there a choice?** Take the best option using values already computed.

## Cheat card

| You see | Think |
|---|---|
| token moves, may cycle | retrograde labels |
| several independent boards | XOR of Grundy values |
| split a pile | Grundy of a split is an XOR |
| coins moving down stairs | odd steps only |
| fail and restart | recurrence in one pass |
| all types collected | subset states or inclusion and exclusion |
| reroll or keep | threshold on the value of continuing |
| fraction modulo a prime | inverses, no floating point |

### A method for a new game or process

**Name the state completely.** It must contain everything that affects what can happen next: the position, whose turn it is if the players differ, and any counter of moves already used.

**Draw the arrows.** If they can never form a cycle, memoised recursion is enough. If they can, decide whether labels, an iteration to a fixed point or an algebraic elimination applies.

**Find the ends.** Every method here starts from positions whose value is known without looking further.

**Compute small cases and look.** Patterns with a period, a parity rule or a threshold appear in the first twenty values far more often than they can be guessed.

**Prove the pattern by a strategy.** For games, describe the reply to every possible move that keeps the invariant. For stopping problems, show that the decision is monotone in the value seen.

### Checking an expected value

**Solve the full linear system** on small inputs and compare it with your shortcut.

**Test the deterministic cases.** With every probability equal to one the answer is the number of steps.

**Test one state.** A single level with success one half needs two attempts on average.

**Watch for impossible events.** A probability of zero makes the expectation infinite, and the statement normally rules it out.

### Limits as hints

A graph with a hundred thousand positions points to the queue method. Up to twenty types or items points to subset states. A very large die or number of turns points to a closed form for the threshold.

### Worked recognitions

**A token on a board that can be pushed back and forth.** Repetition is possible, so the statement must say what an endless game means. That sentence tells you there are three outcomes, and queue labelling finds all of them in time linear in the number of positions and moves.

**Several frogs on lily pads that do not block each other.** Independence is the signal. Compute one value per pad, then XOR the values of the occupied pads. If the frogs block each other, the parts are no longer independent and this fails.

**A machine that breaks and loses all progress.** One unknown per stage and one equation per stage, solved from the first stage forwards. Check the single stage case by hand before trusting the general formula.

**A shop that hands out random cards.** When the cards are equally likely, add the expected waits, one for each new card. When they are not, move to subsets of cards seen.

**An offer you may accept or refuse.** Start at the final offer, which you must take, and step backwards. At each step the rule is to accept exactly the offers worth more than what waiting is worth.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/PRB-05/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The corridor maze

Two players push a token along one-way arcs; whoever cannot move loses. Print W, L or D for every start vertex.

`n m`, then m arcs `a b`.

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
<summary>Hint for 01</summary>

Label backwards.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1 0

```

```output
L
```

**Test 2** — An edge case

```input
1 1
0 0

```

```output
D
```

**Test 3** — A random case

```input
2 1
0 1

```

```output
WL
```

**Test 4** — A larger case

```input
4 4
0 1
1 2
2 0
2 3

```

```output
WLWL
```

**Test 5** — Another large case

```input
4 4
0 1
1 1
0 2
2 3

```

```output
DDWL
```

</details>

<details class="spoiler">
<summary>Task 02 · The splitting stones</summary>

#### 02 · The splitting stones

A move splits a pile into two piles of different sizes. Print first or second.

`k`, then k pile sizes.

**Sample input**

```input
1
5

```

**Sample output**

```output
first
```

<details class="spoiler">
<summary>Hint for 02</summary>

Grundy values.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1
1

```

```output
second
```

**Test 2** — An edge case

```input
1
3

```

```output
first
```

**Test 3** — A random case

```input
2
3 3

```

```output
second
```

**Test 4** — A larger case

```input
3
7 4 2

```

```output
second
```

**Test 5** — Another large case

```input
1
13

```

```output
first
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The staircase coins</summary>

#### 03 · The staircase coins

A move slides some coins from one step down one step. Print first or second.

`n`, then the coins on steps 1..n.

**Sample input**

```input
3
2 7 2

```

**Sample output**

```output
second
```

<details class="spoiler">
<summary>Hint for 03</summary>

Only some steps matter.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1
0

```

```output
second
```

**Test 2** — An edge case

```input
1
3

```

```output
first
```

**Test 3** — A random case

```input
2
0 5

```

```output
second
```

**Test 4** — A larger case

```input
4
1 0 0 4

```

```output
first
```

**Test 5** — Another large case

```input
3
1 0 2

```

```output
first
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The climbing levels</summary>

#### 04 · The climbing levels

Level i is passed with p_i percent, otherwise restart from level 0. Print the expected attempts modulo 1000000007.

`n`, then n percentages.

**Sample input**

```input
2
50 50

```

**Sample output**

```output
6
```

<details class="spoiler">
<summary>Hint for 04</summary>

One equation per level.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
1
100

```

```output
1
```

**Test 2** — An edge case

```input
1
50

```

```output
2
```

**Test 3** — A random case

```input
3
100 100 100

```

```output
3
```

**Test 4** — A larger case

```input
3
1 99 50

```

```output
585858796
```

**Test 5** — Another large case

```input
4
25 25 25 25

```

```output
340
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The sticker album</summary>

#### 05 · The sticker album

Type i appears with weight w_i. Print the expected draws to see all types, with 6 decimals.

`n`, then n weights.

**Sample input**

```input
2
1 1

```

**Sample output**

```output
3.000000
```

<details class="spoiler">
<summary>Hint for 05</summary>

States are sets.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
1
7

```

```output
1.000000
```

**Test 2** — An edge case

```input
3
1 1 1

```

```output
5.500000
```

**Test 3** — A random case

```input
2
1 9

```

```output
10.111111
```

**Test 4** — A larger case

```input
4
5 5 5 5

```

```output
8.333333
```

**Test 5** — Another large case

```input
3
2 3 5

```

```output
6.654762
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The patient roller</summary>

#### 06 · The patient roller

Roll an f-faced die at most t times and keep one value. Print the best expected value with 6 decimals.

`f t`.

**Sample input**

```input
6 2

```

**Sample output**

```output
4.250000
```

<details class="spoiler">
<summary>Hint for 06</summary>

Work backwards.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1 1

```

```output
1.000000
```

**Test 2** — An edge case

```input
6 1

```

```output
3.500000
```

**Test 3** — A random case

```input
6 3

```

```output
4.666667
```

**Test 4** — A larger case

```input
20 15

```

```output
18.457678
```

**Test 5** — Another large case

```input
4 2

```

```output
3.000000
```

</details>

</details>

### Where to return if you get stuck

- Every task: the matching pattern in [[PRB-05.01]].
