## The 60-second version

**Analyse the actual game rules and the player-to-move perspective.** In a finite terminating normal-play game, a state is winning when it has a legal move to a losing state. It is losing when every legal move gives the opponent a winning state. A terminal with no legal move is losing.

Dynamic programming evaluates small acyclic state graphs without repeatedly exploring the same positions. For games with score utilities and alternating adversaries, minimax combines child results using maximum for one player and minimum for the other. In normal Nim, a proven XOR invariant replaces large state-product enumeration. Symmetry can establish a constructive strategy when every opponent action has a legal mirrored reply restoring a paired state.

## Use this when

The statement asks who wins if both players play optimally. Write down the terminal rule, legal actions and state. If every move decreases a measure, work from terminal states backwards. A guaranteed winning move must hand the opponent a losing successor, not merely a state where they might make a mistake.

A small state space can be enumerated. Memoise complete game states or fill the transition graph in reverse topological order. Check whether player-specific rules or remembered actions need to be included in the key.

The two players optimise opposing numerical outcomes. Minimax applies when each terminal has a utility from one fixed perspective and turns alternate between maximising and minimising it. If there is chance or hidden information, the simple deterministic minimax model requires adaptation.

The task is exactly normal-play Nim: choose one positive pile and remove any positive amount up to its size. Compute the XOR of pile sizes. Zero means losing; otherwise a pile can be reduced to make XOR zero. Limited-removal and misere games have different conditions.

The game has independent identical paired components or a symmetry that preserves every legal move. Maintain the paired state after each response, and prove why the responder always has a legal move and the other player eventually cannot move.

## When you're stuck on a problem like this

1. Define whose perspective the value uses. The player-to-move win/lose label changes meaning at each edge. A fixed-player score keeps its perspective and changes max/min decisions instead.
2. State the terminal payoff carefully. Normal play makes a player without a legal action lose. A misere rule can make taking the last item a loss. Draws and repeated positions need separate rules.
3. Find a decreasing measure or a valid acyclic dependency graph. Without termination, evaluation may encounter cycles and unknown outcomes.
4. Write the legal successors from a few tiny positions. Include only moves that satisfy all constraints. For a winning move, find a losing successor; for a losing state, verify every successor is winning.
5. Estimate the full state-space size. A small number of coordinates can still yield exponentially many possibilities. Explore tiny cases to discover patterns and prove them before claiming a general formula.
6. Distinguish a game-tree payoff from the largest reachable leaf. Opponents choose some branches and can prevent your preferred outcome.
7. When applying Nim, verify the exact removal and normal-play conditions. Compute XOR of sizes, not their sum. Verify the proposed new heap is smaller than the original.
8. When applying symmetry, inspect every kind of move. The partner must be distinct, unchanged by the first move and able to make the corresponding reply. A fixed central position or a move affecting both halves may break the strategy.

For a small game, draw the transitions and mark terminal positions. Label each nonterminal by examining its successors. After finding a pattern, try changing the allowed moves or the terminal rule. This tests whether your proof genuinely depends on the game's assumptions. A winning strategy should describe replies to every opponent move, not a single favourable playthrough.

For minimax, label nodes with the player who controls the choice. Work from leaves toward the root. For an independent check, write a recursive evaluator for a small tree and compare with a bottom-up reduction. For normal Nim, directly enumerate every legal move in tiny piles to verify the XOR result and check that the proposed target heap is legal. These tests support the theorem's proof without relying on the same algorithm twice.

## Cheat card

| Game contract | Rule |
|---|---|
| terminating normal play | winning iff some legal successor is losing |
| small explicit acyclic graph | reverse dependency order or memoisation |
| fixed-player zero-sum utility | MAX nodes take max, MIN nodes take min |
| normal Nim | losing iff XOR of all piles is zero |
| winning Nim move | replace x with x XOR S when it is smaller |
| paired independent components | mirror opponent action to restore equality |

Keep terminal semantics, state completeness, arithmetic representation and witness format visible. In a state graph, the DP value belongs to a precisely defined perspective. In Nim, the returned new pile size differs from the number removed. In a symmetry strategy, the actual legal response must be constructed, not only asserted.

### Book shelf

[[book:CPH:245|Competitive Programmer's Handbook, PDF pages 245-247]] explains game states and normal Nim. [[book:GCP:197|Guide to Competitive Programming, PDF pages 197-199]] gives the same normal-play analysis and winning/losing strategy. [[book:ERK:91|Erickson, PDF pages 91-93]] develops recursive game-tree reasoning. [[book:ENG:375|Problem-solving strategies, PDF pages 375-386]] and [[book:ZTZ:154|The Art and Craft of Problem Solving, PDF pages 154-158]] give mathematical game strategy examples. [[book:CP4-2:48|Competitive Programming 4 Book 2, PDF pages 48-50]] covers basic contest game theory; [[book:MCS:240|Mathematics for Computer Science, PDF pages 240-245]] discusses games as recursive structures.

### Before practice

The five tasks deliberately test distinct abilities: a simple winning-state table, evaluation of an acyclic room game, fixed-utility minimax, a constructive Nim move and a legal paired response. For each, explain the state and terminal condition before implementing. Check a no-move state, a known losing pattern, an alternating payoff tree and equal paired piles. Use a small independent search when possible, then justify why the selected efficient implementation respects the original game rules.


### Practice assignment

#### Task 01: Stick choices

Read n,m and m distinct positive removal sizes. Two players alternate, choosing one permitted removal not exceeding the remaining n. Normal play applies. Print WIN if the first player can force victory, otherwise LOSE.

**Constraints.** 0 <= n <= 200000; 1 <= m <= 20; removal sizes between 1 and 200000.

**Output.** Print WIN or LOSE.

**Sample input**

```input
10 3
1 2 3

```

**Sample output**

```output
WIN
```

With ten sticks and removals 1,2,3, remove two to leave eight, a losing position.

<details class="spoiler">
<summary>A hint for task 01</summary>

Evaluate smaller pile states first.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0 1
1

```

```output
LOSE
```

```input
4 3
1 2 3

```

```output
LOSE
```

```input
1 1
2

```

```output
LOSE
```

```input
7 3
1 3 4

```

```output
LOSE
```

</details>

<details class="spoiler">
<summary>Task 02: Room game</summary>

Read n,m and starting vertex s, then m directed edges u v, each with v<u. Players alternate moving the token along an outgoing edge; no legal move loses. Print whether the player starting at s wins under optimal play.

**Constraints.** 1 <= n <= 200000; 0 <= m <= 200000; 0 <= v < u < n; 0 <= s < n.

**Output.** Print WIN or LOSE.

**Sample input**

```input
6 9 5
1 0
2 0
2 1
3 1
3 2
4 2
4 3
5 1
5 4

```

**Sample output**

```output
LOSE
```

For the rooms in the lesson, start at room five; all legal successors are winning, so print LOSE.

<details class="spoiler">
<summary>A hint for task 02</summary>

The indices already supply a compatible dependency order.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0 0

```

```output
LOSE
```

```input
2 1 1
1 0

```

```output
WIN
```

```input
2 0 1

```

```output
LOSE
```

```input
3 2 2
2 1
1 0

```

```output
LOSE
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Decision tree value</summary>

Read depth d and exactly 2^d signed leaf utilities in left-to-right order. The binary tree has MAX at the root and alternating MAX/MIN levels. Print the root minimax value.

**Constraints.** 0 <= d <= 17; absolute leaf value <= 1000000000.

**Output.** Print one integer.

**Sample input**

```input
2
3 5 2 9

```

**Sample output**

```output
3
```

For d=2 and leaves 3,5,2,9 the root value is three.

<details class="spoiler">
<summary>A hint for task 03</summary>

Use the parent's level from the root to decide whether to take max or min.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0
7

```

```output
7
```

```input
1
-5 -1

```

```output
-1
```

```input
2
4 4 4 4

```

```output
4
```

```input
3
3 8 2 5 7 1 4 6

```

```output
6
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Nim first choice</summary>

Read n nonnegative pile sizes. For normal-play Nim, if no forced winning move exists print -1. Otherwise print the smallest zero-based pile index for which a winning move exists, followed by its new pile size.

**Constraints.** 1 <= n <= 200000; 0 <= pile size <= 10^18.

**Output.** Print -1 or two integers separated by a space.

**Sample input**

```input
3
3 4 5

```

**Sample output**

```output
0 1
```

Piles 3,4,5 have XOR two. Pile index zero can be reduced from three to one.

<details class="spoiler">
<summary>A hint for task 04</summary>

The required new size for a pile is the pile XOR the total nim-sum.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1
0

```

```output
-1
```

```input
3
1 2 3

```

```output
-1
```

```input
3
1 4 6

```

```output
2 5
```

```input
1
1

```

```output
0 0
```

</details>

</details>

<details class="spoiler">
<summary>Task 05: Mirror the reply</summary>

Read p,q then p initial nonnegative sizes of pairs. There are 2p labelled piles; pair j consists of indices 2j and 2j+1, both initially the given size. Then q opponent moves specify a pile index i and positive removal x. After each move, output the distinct partner index and matching removal amount. All given moves are legal under this paired-response strategy.

**Constraints.** 1 <= p,q <= 100000; initial sizes <= 1000000000; 0 <= i < 2p; 1 <= x <= remaining selected pile size.

**Output.** Print q lines, each containing partner index and removal amount.

**Sample input**

```input
2 2
5 3
0 2
3 1

```

**Sample output**

```output
1 2
2 1
```

For pair sizes 5 and 3, move 0 2 is answered by 1 2, then the pair is equal again.

<details class="spoiler">
<summary>A hint for task 05</summary>

Each index is paired with i XOR 1.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 1
1
1 1

```

```output
0 1
```

```input
1 2
3
0 1
1 2

```

```output
1 1
0 2
```

```input
2 1
0 2
2 1

```

```output
3 1
```

```input
2 2
9 9
3 2
0 4

```

```output
2 2
1 4
```

</details>

</details>

### Where to return if you get stuck

Task 01: see [[GAM-01.01]].

Task 02: see [[GAM-01.02]].

Task 03: see [[GAM-01.03]].

Task 04: see [[GAM-01.04]].

Task 05: see the pairing invariant in [[GAM-01.05]].
