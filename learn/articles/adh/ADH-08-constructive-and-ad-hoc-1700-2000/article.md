## The 60-second version

**Constructive and ad hoc problems** ask you to build something, reach something, or show it cannot be done. At this level the trick is rarely a famous algorithm. It is one good observation, followed by a short proof and a short program. Nine places to look:

1. **Invariant and monovariant.** What never changes tells you where you can end. What only falls tells you the process stops.
2. **Induction.** Turn an answer of size n into one of size n + 1, or 2n.
3. **Graphs.** Peel weak vertices, then walk until stuck.
4. **Bits.** If bit positions do not interact, solve one and repeat.
5. **Parity.** Find what flips on every move. Often two things flip together.
6. **Greedy certificates.** An exact "can it still be finished?" test, or a bound that a method reaches.
7. **Grids.** Colour to rule cells out, then cut into rectangles to build.
8. **Describe all answers.** Then count, complete or optimise over the description.
9. **Cycles.** Repeating a permutation moves items round their rings.

Each has the same two halves: **necessary** (nothing else can work) and **sufficient** (this always works).

### One-minute example

Numbers 1 to 10 are on a board. You may erase two numbers `a` and `b` and write their difference, without sign. Can the last number be 0? The total changes by `a + b − |a − b|`, which is twice the smaller. So the total's parity is fixed. It starts at 55, which is odd. The answer is no.

## Use this when

- The statement says **print any** valid answer, or print NO.
- A move may be applied **any number of times**, and you are asked what is reachable.
- The limits are large, but the required object has a lot of freedom.
- A condition is local: every block, every window, every neighbour pair.
- The number of repetitions is huge, such as 10^18.

Choose something else when the question asks for the best value over many competing choices with no structure. That is often dynamic programming, or a graph shortest path.

### Recognition clues

| The statement says | First thing to try | Lesson |
|---|---|---|
| "one increases, another decreases" | the sum | [[ADH-08.01]] |
| "repeat while something is negative" | a quantity that rises | [[ADH-08.01]] |
| "for any n, print n numbers" | grow from n − 1 or n / 2 | [[ADH-08.02]] |
| "every vertex has at least k neighbours" | walk until stuck | [[ADH-08.03]] |
| "XOR, AND, OR of unknown pairs" | one bit at a time | [[ADH-08.04]] |
| "swap with the empty cell" | two parities together | [[ADH-08.05]] |
| "lexicographically smallest valid" | exact feasibility test | [[ADH-08.06]] |
| "cover the board with pieces" | colouring, then rectangles | [[ADH-08.07]] |
| "every 2 × 2 block" | what all solutions look like | [[ADH-08.08]] |
| "apply the shuffle k times" | cycle lengths | [[ADH-08.09]] |

## When you're stuck on a problem like this

1. **Solve tiny sizes** by hand, or by brute force for n up to 8. Print all valid answers and read them.
2. **Write what one move does.** Which sums, parities or counts survive it?
3. **Guess the condition**, then check it against the brute force on every tiny input, not only the samples.
4. **Look for the last step.** What would the answer look like just before it was finished?
5. **Ask what is independent.** Bits, rings, connected parts and remainder classes can often be solved alone.
6. **Pick something extreme**: the earliest neighbour, the largest number that fits, the weakest vertex.
7. **State both halves** of your claim in words before coding. A missing half is where wrong answers come from.

Test a construction with a **checker** that verifies the promise. Many answers may be valid, so comparing with one expected output tells you little. See [[ADH-01.05]] for hunting counterexamples.

### Study path

Lessons .01 and .05 are about quantities, and pair well. Lessons .02 and .03 grow and walk. Lessons .04, .08 and .09 split a problem into independent parts. Lessons .06 and .07 practise the two halves of a proof. This article continues [[ADH-04.02]] and [[ADH-06.02]].

### Book shelf

[[book:ENG:15|Engel, chapter 1]] on invariants and [[book:ENG:39|chapter 2]] on colouring are the core reading. [[book:ZTZ:86|Zeitz, sections 3.2 to 3.4]] treat extremes, pigeonholes and invariants. [[book:PAPS:289|Sannemo, sections 15.6 and 15.7]] connect them to programs. Attempt the book exercises after these lessons.

## Cheat card

| Idea | First line to write | Do not forget |
|---|---|---|
| invariant | what one move adds | prove reachability too |
| monovariant | what strictly improves | a floor or a ceiling |
| induction | base, then recipe | re-check every promise |
| walk | path until no new neighbour | simple graph, earliest back edge |
| bits | which positions interact | carries break independence |
| parity | what flips each move | the thin boards |
| certificate | exact test, or bound and method | both directions |
| grid | two colourings | a construction for what passes |
| description | every valid object is ... | the converse |
| cycles | k mod length | even rings pair up for square roots |

**Three common bugs:** int overflow in sums and totals; a necessary condition treated as sufficient; small sizes (n = 1, 2) never tested.

### Practice assignment

Six original tasks, each needing a short idea and a short program. Task 01 is open. Try each with the lessons closed. Starter files and a local checker are in the practice folder. A pass shows that the published cases match; it is not a proof.

#### Task 01 · Meeting cells on a ring

A ring has `n` cells numbered 0 to n − 1. `k` counters stand on them, and several may share a cell. One move takes two different counters: one steps one cell forward, from n − 1 to 0, and the other steps one cell back. Print how many cells can hold all counters together, and then those cells in increasing order. Input: `n k`, then `k` cells. 1 ≤ n, k ≤ 200000. If the count is 0, print only the count.

```input
5 2
0 1
```

```output
1
3
```

Counters on cells 0 and 1 of a ring of 5 can only meet at cell 3: move the counter on 0 back twice, to 3, and the counter on 1 forward twice, to 3.

<details class="answer">
<summary>Hint</summary>

Which total is unchanged, and by what amount can it jump? Then check that every cell passing your test can really be reached. See [[ADH-08.01]].

</details>

<details>
<summary>Task 02 · The k-th in the line</summary>

A line `L(n)` holds the numbers 1 to n. `L(1)` is just 1. For n > 1, take `L(⌈n/2⌉)` and replace each x by 2x − 1. Follow it with `L(⌊n/2⌋)` with each x replaced by 2x. Print the k-th entry. Input: `n k` with 1 ≤ k ≤ n ≤ 10^18.

```input
5 2
```

```output
5
```

`L(5)` is 1 5 3 2 4, so the second entry is 5.

<details class="answer">
<summary>Hint</summary>

Do not build the line. Which half holds position k? See [[ADH-08.02]].

</details>

</details>

<details>
<summary>Task 03 · Readings with a few survivors</summary>

There are `n` unknown non-negative integers. You have `m` clues `x[u] XOR x[v] = w`, and `f` readings `x[u] = w`. Print the smallest possible total of the n values, or −1 if the information contradicts itself. Input: `n m f`, then m lines `u v w`, then f lines `u w`. 1 ≤ n ≤ 100000, 0 ≤ m, f ≤ 100000, 0 ≤ w < 2^30.

```input
3 2 1
1 2 3
2 3 1
3 2
```

```output
5
```

The reading fixes x3 = 2. Then x2 = 3 and x1 = 0, a total of 5.

<details class="answer">
<summary>Hint</summary>

A reading removes the freedom of its whole group. What if two readings in one group disagree about the start? See [[ADH-08.04]].

</details>

</details>

<details>
<summary>Task 04 · Lamps under two counts</summary>

A board has `n` rows and `m` columns. Only `k` listed cells hold lamps. Each lamp is on or off. Row i must have `R[i]` mod 2 lit lamps, and column j must have `C[j]` mod 2. Count the settings modulo 1000000007. Input: `n m k`, then R, then C, then k distinct cells `r c`. 1 ≤ n, m ≤ 100000, 0 ≤ k ≤ 200000.

```input
2 2 4
1 1
1 1
1 1
1 2
2 1
2 2
```

```output
2
```

All four cells hold lamps and every line needs an odd number. The two diagonals are the only settings.

<details class="answer">
<summary>Hint</summary>

Make each row and column a vertex and each lamp an edge. In one connected part, what must the required parities add to? Which lamps are free? See [[ADH-08.07]], [[ADH-08.03]] and [[ADH-08.08]].

</details>

</details>

<details>
<summary>Task 05 · Coins around the table</summary>

`n` piles of coins sit round a table, so the last is next to the first. The total is a multiple of `n`. One move carries one coin to a neighbouring pile. Print the fewest moves that make all piles equal. Input: `n`, then the piles. 1 ≤ n ≤ 200000, 0 ≤ coins ≤ 10^9.

```input
3
0 0 6
```

```output
4
```

Pile 3 holds 6 and each pile wants 2. It sends two coins to each neighbour: 4 moves.

<details class="answer">
<summary>Hint</summary>

On a row, every gap's traffic is forced. On a ring, one gap's traffic is free, and it shifts all the others equally. See [[ADH-08.06]].

</details>

</details>

<details>
<summary>Task 06 · The first half-shuffle</summary>

`p` is a permutation of 1 to n. Find a permutation `q` with `q(q(i)) = p(i)` for every i. If there are several, print the first in dictionary order. If there is none, print −1. Input: `n`, then `p(1) … p(n)`. 1 ≤ n ≤ 200000.

```input
4
2 1 4 3
```

```output
3 4 2 1
```

Both `3 4 2 1` and `4 3 1 2` work. The first is smaller.

<details class="answer">
<summary>Hint</summary>

Handle positions from the left. When position i is free, its whole ring is free. List its possible images, and note that choosing `q(i)` fixes everything about that ring. See [[ADH-08.09]] and [[ADH-08.06]].

</details>

</details>

### Where to return if you get stuck

Task 01 is [[ADH-08.01]]. Task 02 is halving induction, [[ADH-08.02]]. Task 03 is [[ADH-08.04]] with the group search of [[ADH-08.03]]. Task 04 mixes parity, grids and counting a whole family, [[ADH-08.07]] and [[ADH-08.08]]. Task 05 is a lower bound that a method reaches, [[ADH-08.06]]. Task 06 is cycle structure with a greedy choice, [[ADH-08.09]].
