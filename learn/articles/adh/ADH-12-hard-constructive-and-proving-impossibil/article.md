## The 60-second version

**A hard construction is two proofs: why the bad inputs are impossible, and how to solve all the others.**

- **Invariants, colourings and parity** give the impossibility side.
- **Loops, exchanges, reductions and greedy building** give the construction side.
- **Exhaustive search on tiny cases** finds the boundary between them.

The full treatment is in [[ADH-12.01]], with six worked problems: a board with holes, heaps, inversions, tournament scores, sliding tiles and an equal split.

## Use this when

**The statement allows the answer -1 or NO** and the limits are far beyond any search.

**The operation is small and local,** such as adding to two neighbours or swapping, which usually hides an invariant.

**Any valid object is accepted,** so the task is to build rather than to optimise.

**Not this article:**
- Fast polynomial arithmetic: [[ALG-04]].
- Problems where the judge answers questions during the run belong to the interactive articles.

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Solve tiny cases by computer** and list the impossible ones.
2. **What does one move change?** Look for sums, remainders, parity and colourings.
3. **Write the equations.** Unknown operation counts often solve in a single pass.
4. **Which counting inequality is forced?** Test it on every prefix or subset.
5. **How does size n reduce to a smaller legal instance?** Peel, delete or merge.
6. **Do the values form an unbroken range?** Then existence needs no explicit object.
7. **Check the condition against brute force** before submitting.

## Cheat card

| You see | Think |
|---|---|
| tiles on a board | colouring |
| swaps or rotations | permutation parity |
| add to neighbours | alternating sum, solve left to right |
| win counts or degrees | prefix inequalities |
| sliding puzzle | permutation and hole parity |
| choose a subset with given sum | reachable range |
| fewest moves | potential gives the lower bound |

**Numbers to remember.** A board with two holes of opposite colour and an even area is always coverable when both sides are at least two. A sorted score list needs the first k entries to total at least k choose 2. The total of 1 to n is even exactly when n leaves remainder 0 or 3 on division by 4.

### A method for the hardest cases

**Separate the two claims on paper.** Head one column impossible because, and the other possible because. An entry may move from one column to the other only with a reason.

**Strengthen the statement when induction fails.** Proving that a board can be covered is often harder than proving that it can be covered with a chosen edge left in a chosen position, since the stronger claim gives the next step more to work with.

**Treat small cases as part of the theorem.** Strips, single elements and sizes two or three frequently break the general pattern. List them explicitly and handle them before the general code.

**Distrust patterns seen in samples.** Three examples fit many rules. A search over all inputs up to size six or seven costs little and settles the question.

**Write a checker.** It reads the output, applies the moves or checks the object, and reports the first violation. It catches errors that reading the code does not.

**Prefer constructions with symmetry.** Pairing opposite elements, alternating from both ends and repeating a fixed block of small size solve a large share of problems, and each has a short proof once written down. When none fits, look at what the exhaustive search produced for consecutive sizes and see what was added.

### Reading the answer format

The statement itself leaks information. If it says that any valid answer is accepted, many constructions exist and a regular one is worth seeking. If it asks for the lexicographically smallest, build greedily from the front and test at each step whether the rest can still be completed, which needs exactly the necessary and sufficient condition. If it asks only for YES or NO with enormous limits, the answer is a formula, and the work is entirely in the proof. If it asks for at most a certain number of moves, the bound is a hint: compare it with n, 2n or n log n and ask what procedure naturally spends that many.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/ADH-12/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The two drains

An n by m board has two cells removed. Print YES if dominoes can cover the rest, else NO. Both sides are at least 2.

`n m r1 c1 r2 c2`, cells are 0-based and different.

**Sample input**

```input
4 4 0 0 0 1

```

**Sample output**

```output
YES
```

<details class="spoiler">
<summary>Hint for 01</summary>

Count the colours.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
4 4 0 0 3 3

```

```output
NO
```

**Test 2** — An edge case

```input
2 2 0 0 0 1

```

```output
YES
```

**Test 3** — A random case

```input
3 3 0 0 0 1

```

```output
NO
```

**Test 4** — A larger case

```input
2 3 0 0 1 2

```

```output
YES
```

**Test 5** — Another large case

```input
4 5 1 0 3 4

```

```output
NO
```

</details>

<details class="spoiler">
<summary>Task 02 · The shy permutation</summary>

#### 02 · The shy permutation

Print the lexicographically smallest permutation of 1..n with exactly k inversions, or -1.

`n k`.

**Sample input**

```input
5 4

```

**Sample output**

```output
1 3 5 4 2
```

<details class="spoiler">
<summary>Hint for 02</summary>

Use the shortest reversed tail.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1 0

```

```output
1
```

**Test 2** — An edge case

```input
1 1

```

```output
-1
```

**Test 3** — A random case

```input
4 6

```

```output
4 3 2 1
```

**Test 4** — A larger case

```input
4 7

```

```output
-1
```

**Test 5** — Another large case

```input
6 3

```

```output
1 2 3 6 5 4
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The paired heaps</summary>

#### 03 · The paired heaps

You may add one stone to each of two neighbouring heaps. Print the fewest operations that make all heaps equal, or -1.

`n`, then the n heap sizes.

**Sample input**

```input
4
4 0 0 4

```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 03</summary>

Solve for each operation count in turn.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
2
3 3

```

```output
0
```

**Test 2** — An edge case

```input
2
1 2

```

```output
-1
```

**Test 3** — A random case

```input
3
2 1 2

```

```output
2
```

**Test 4** — A larger case

```input
3
1 2 1

```

```output
-1
```

**Test 5** — Another large case

```input
6
4 0 4 4 0 4

```

```output
16
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The league table</summary>

#### 04 · The league table

Each pair of players plays once with no draws. Print YES if the win counts are possible.

`n`, then the n win counts.

**Sample input**

```input
4
0 0 3 3

```

**Sample output**

```output
NO
```

<details class="spoiler">
<summary>Hint for 04</summary>

The k weakest must own their mutual games.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
1
0

```

```output
YES
```

**Test 2** — An edge case

```input
2
1 0

```

```output
YES
```

**Test 3** — A random case

```input
2
1 1

```

```output
NO
```

**Test 4** — A larger case

```input
3
1 1 1

```

```output
YES
```

**Test 5** — Another large case

```input
4
3 3 0 0

```

```output
NO
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The jammed tray</summary>

#### 05 · The jammed tray

Tiles 1..nm-1 and a hole 0 lie on an n by m tray. Print YES if sliding can sort them row by row with the hole last.

`n m`, then the board row by row.

**Sample input**

```input
2 2
2 1 3 0

```

**Sample output**

```output
NO
```

<details class="spoiler">
<summary>Hint for 05</summary>

Two parities move together.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
2 2
1 2 3 0

```

```output
YES
```

**Test 2** — An edge case

```input
2 2
0 1 3 2

```

```output
YES
```

**Test 3** — A random case

```input
2 3
1 2 3 4 5 0

```

```output
YES
```

**Test 4** — A larger case

```input
2 3
1 2 3 5 4 0

```

```output
NO
```

**Test 5** — Another large case

```input
2 3
1 2 3 4 0 5

```

```output
YES
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The fair split</summary>

#### 06 · The fair split

Split 1..n into two groups with equal sums. Print the size of the smallest group that works, or -1.

`n`.

**Sample input**

```input
7

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 06</summary>

Take the largest numbers.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1

```

```output
-1
```

**Test 2** — An edge case

```input
2

```

```output
-1
```

**Test 3** — A random case

```input
3

```

```output
1
```

**Test 4** — A larger case

```input
4

```

```output
2
```

**Test 5** — Another large case

```input
16

```

```output
5
```

</details>

</details>

### Where to return if you get stuck

- Tasks 01 to 03: the board, permutation and heaps parts of [[ADH-12.01]].
- Tasks 04 to 06: the score list, sliding tray and splitting parts of [[ADH-12.01]].
