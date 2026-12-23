## The 60-second version

A finite impartial normal-play game has a Grundy number at every state. Calculate it as the mex of the numbers of all immediate legal successors. Terminal positions have Grundy number zero. Zero means a losing state, and every positive state has a move to a zero state.

Independent components combine by xor. If the combined xor S is nonzero, a winning move changes one component of value g to g XOR S when that target is smaller than g. If a move splits a component into independent subgames, xor those new subgames before taking the mex over all possible moves.

Staircase Nim has Grundy value equal to xor of odd-numbered stair piles. For finite subtraction games, complete repeated history windows prove eventual periodicity. At-least-half removal has Grundy value equal to the pile's binary length. Misère Nim uses ordinary nonzero xor when a pile exceeds one, but odd singleton counts are losing when all piles are at most one.

Some games return again and again in new clothes: Euclid's game, Wythoff's game, Moore's Nim, Kayles and Hackenbush. Their losing positions are known and short ([[GAM-02.07]]).

## Use this when

- Two players move alternately with complete information.
- Legal moves depend on the game state rather than the identity of the current player.
- The game terminates and the player with no legal move loses.
- Multiple components are independent and each turn changes exactly one component.
- The rules resemble a known game: two piles with a joint move, multiples of the smaller pile, several piles per move, cutting branches ([[GAM-02.07]]).

If the last move loses instead, check the misère rules separately. If components interact, the xor formula for their separate states may fail. If a graph contains cycles, establish a termination argument or handle possible draws using an appropriate model.

## When you're stuck on a problem like this

Write the full state, including everything that affects future legal moves. Draw a few small states and find a decreasing measure. Compute their nimbers by mex, retaining positive numbers rather than only win/lose labels. For a combined game, check whether one move changes just one independent component. When guessing a formula, prove that every smaller nimber is reachable and the proposed nimber is absent among successors.

For staircase games, track which parity of stair numbers contributes to xor and how both odd-source and even-source moves change that quantity. For misère Nim, identify the moment when a move leaves only singleton piles. Verify the terminal convention explicitly.

## Cheat card

| Quantity | Rule |
|---|---|
| Normal terminal state | Grundy 0 |
| Mex of d values | At most d; mark candidates 0 through d |
| Independent game sum | XOR component nimbers |
| Winning move | Find g XOR S < g and reach that value |
| Unequal heap splitting | Mex of g[left] XOR g[right] |
| Staircase Nim | XOR odd one-based stair piles |
| At-least-half removal | Bit length, including zero -> zero |
| All-singleton misère Nim | Odd loses, even wins |
| Misère with any large pile | Nonzero xor wins |
| One large misère pile | Leave an odd number of singleton heaps |

Use unsigned 64-bit values for huge heaps. For a finite state DAG the Grundy table costs O(V+E). For a fixed subtraction set, table construction costs O(Nk) with the bounded mex routine. For unequal splits it costs O(N^2). The pattern proof, rather than a long table alone, justifies huge-size shortcuts.

### Book shelf

[[book:CPH:248|CPH pp. 248–251, Sprague–Grundy theorem]] explains misère strategy, mex, independent subgames and unequal heap splitting. [[book:GCP:200|GCP pp. 200–202, 11.5.3]] develops the same methods with maze games. [[book:CP4-2:274|CP4-2 pp. 274–278, 9.16]] covers normal and misère Nim, nimber calculation and the at-least-half example. [[book:ENG:375|Engel pp. 375–386, Games]] offers finite move graphs, losing-position strategies, subtraction patterns and symmetric game examples. The lessons use original examples and explicit proofs of the listed curriculum patterns.

### Before practice

Trace one DAG with a nonterminal zero-Grundy state. Prove why mex of d successor values is bounded by d. Derive the xor rule for independent games and show why a target smaller than the xor is attainable. For staircase Nim, explain why transfers terminate and affect exactly one counted pile. For pattern recognition, prove either the repeating-window argument or the bit-length formula. Finally compare one large misère heap with an all-singleton position and choose a correct winning response.

### Practice assignment

#### Task 01: Grundy values on a game DAG

Read n m, then m directed edges u v of a guaranteed acyclic game graph. On each turn a player moves a token from its current vertex along one outgoing edge. When no move exists the current player loses. Calculate the Grundy number of every vertex.

**Constraints.** 1<=n<=200,000, 0<=m<=200,000. Vertices zero-based. Parallel edges permitted but the graph is acyclic.

**Output.** Print n space-separated Grundy numbers in label order.

**Sample input**

```input
5 6
1 0
2 0
2 1
3 1
4 2
4 3

```

**Sample output**

```output
0 1 2 0 1
```

For successor lists none, {0}, {0,1}, {1}, {2,3}, the Grundy values are 0,1,2,0,1.

<details class="spoiler">
<summary>A hint for task 01</summary>

Obtain a topological ordering. Process it backwards, taking mex of completed successor values.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0

```

```output
0
```

```input
3 2
0 1
1 2

```

```output
0 1 0
```

```input
3 3
0 2
0 2
1 2

```

```output
1 1 0
```

```input
4 6
3 0
3 1
3 2
1 0
2 0
2 1

```

```output
0 1 2 3
```

</details>

<details class="spoiler">
<summary>Task 02: Unequal heap splits</summary>

Read p and then p heap sizes. On a turn choose one heap and split it into two nonempty heaps of different sizes. A player with no available split loses. Determine whether the first player can force a win.

**Constraints.** 1<=p<=200,000, 0<=heap size<=2,000. Zero-sized heaps have no move.

**Output.** Print WIN for a winning position and LOSE for a losing position.

**Sample input**

```input
2
9 5

```

**Sample output**

```output
WIN
```

Heaps of sizes nine and five have Grundy values one and two, whose xor is three. The first player can win.

<details class="spoiler">
<summary>A hint for task 02</summary>

A split's successor nimber is the xor of its two new heap nimbers. Take mex across legal splits, then xor initial heaps.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1
0

```

```output
LOSE
```

```input
2
1 2

```

```output
LOSE
```

```input
2
8 5

```

```output
LOSE
```

```input
1
13

```

```output
WIN
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Counters down the stairs</summary>

Read n then n counter counts from the lowest playable stair (number 1) upwards. A legal move takes any positive number of counters from a single stair and transfers them exactly one step down; counters leaving stair 1 disappear. A player unable to move loses. Determine who wins.

**Constraints.** 1<=n<=200,000. Counts are nonnegative integers and their sum is at most 10^18.

**Output.** Print WIN if the first player wins under optimal play, otherwise LOSE.

**Sample input**

```input
4
2 7 5 0

```

**Sample output**

```output
WIN
```

Counts 2,7,5,0 have odd-stair xor 2 XOR 5=7. The first player can move three counters from stair 3 to stair 2 and leave xor zero.

<details class="spoiler">
<summary>A hint for task 03</summary>

Use the xor of odd one-based stair numbers. Even piles may still have legal moves.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1
0

```

```output
LOSE
```

```input
2
0 1

```

```output
LOSE
```

```input
5
3 4 6 2 5

```

```output
LOSE
```

```input
3
1 0 1

```

```output
LOSE
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Subtraction-game nimber</summary>

Read N k followed by k positive legal removal sizes. Starting with a single heap of N stones, players alternate removing exactly a legal amount if enough stones remain. The player with no legal move loses. Output the Grundy number of the initial heap, not merely its winner.

**Constraints.** 0<=N<=200,000, 1<=k<=20. Removal sizes are positive and at most 10^9. Repeated removal sizes permitted.

**Output.** Print the Grundy number.

**Sample input**

```input
9 3
1 3 8

```

**Sample output**

```output
3
```

For N=9 and removals 1,3,8, the reachable values are 2,0,1, so mex is three.

<details class="spoiler">
<summary>A hint for task 04</summary>

Build the table in ascending size. Ignore removal sizes larger than the current heap.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0 1
1

```

```output
0
```

```input
1 1
2

```

```output
0
```

```input
5 3
1 2 3

```

```output
1
```

```input
8 3
1 1 100

```

```output
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 05: Remove at least half</summary>

Read p then p nonnegative heap sizes. Choose one heap on each turn and remove at least half of its stones, rounded up, and at most all its stones. A player with no move loses. Calculate the xor of the component Grundy values.

**Constraints.** 1<=p<=200,000, 0<=heap size<=10^18.

**Output.** Print the integer xor of the component nimbers.

**Sample input**

```input
3
5 7 2

```

**Sample output**

```output
2
```

Heaps 5,7,2 have binary-length Grundy numbers 3,3,2. Their xor is two.

<details class="spoiler">
<summary>A hint for task 05</summary>

Derive the bit-length formula rather than preparing a table through the largest heap.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1
0

```

```output
0
```

```input
1
1

```

```output
1
```

```input
2
7 8

```

```output
7
```

```input
1
1000000000000000000

```

```output
60
```

</details>

</details>

<details class="spoiler">
<summary>Task 06: Last-stone penalty</summary>

Read p then p nonnegative heap sizes. On each turn remove a positive number of stones from exactly one heap. A player with no legal move wins, so taking the final stone loses. Determine whether the player to move can force a win.

**Constraints.** 1<=p<=200,000, 0<=heap size<=10^18.

**Output.** Print WIN if the first player wins under optimal misere play, otherwise LOSE. An empty position is WIN.

**Sample input**

```input
3
1 1 3

```

**Sample output**

```output
WIN
```

In [1,1,3], reduce the size-three pile to one and leave three singletons to the opponent. The first player wins.

<details class="spoiler">
<summary>A hint for task 06</summary>

Count large heaps and singleton heaps. Use the singleton parity rule when no large heap exists.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1
0

```

```output
WIN
```

```input
1
1

```

```output
LOSE
```

```input
2
1 1

```

```output
WIN
```

```input
2
2 2

```

```output
LOSE
```

</details>

</details>

### Where to return if you get stuck

Task 01: [[GAM-02.01]] and [[GAM-02.02]] for the DAG recurrence and mex.

Task 02: [[GAM-02.03]] for independent sums and split transitions.

Task 03: [[GAM-02.04]] for the odd-stair proof.

Task 04: [[GAM-02.02]] and [[GAM-02.05]] for mex and practical DP.

Task 05: [[GAM-02.05]] for the closed-form mex proof.

Task 06: [[GAM-02.06]] for the misere classification.
