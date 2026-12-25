---
id: PRB-04.04
title: "Games on graphs with Grundy values"
level: L7
hard: false
prereqs: [PRB-04.03]
cues: ["Sprague-Grundy theorem", "mex", "nim sum", "retrograde analysis", "games on graphs with cycles"]
---

> [!story] The garden stones
> Two friends put a few stones on the paving squares of a garden. Painted arrows lead from square to square. A turn moves one stone along one arrow. Whoever cannot move loses. With one stone the friends can reason it out. With five stones the number of positions explodes, unless each square can be summarised by a single number.

A **Grundy value** turns each square into a Nim pile, so independent stones combine by **XOR**. When arrows form **cycles**, use **retrograde analysis** to classify positions as win, loss or draw.

### The picture: the garden

> [!picture] Values flow backwards
> Each square takes the smallest number missing among the squares it points to.
>
> | In the garden | In the mathematics |
> |---|---|
> | a square | a vertex |
> | an arrow | a legal move |
> | the number on a square | Grundy value: mex of successors |
> | several stones | XOR of their values |
> | walking in circles for ever | a draw |

![Value 0 means a single stone there is lost for the player to move.](img/grundy.svg)

### The idea in plain words

Every place gets a number that tells you how good it is, measured in the heaps of Nim. A place without an exit gets 0, because whoever must move there loses. Every other place looks at the numbers it can reach and takes the smallest one that is missing.

`g(v) = mex{ g(u) : v -> u }`. With several stones, the player to move wins exactly when the XOR of the values is not 0.

### A tiny example by hand

Arrows 0 to 1, 1 to 2, 0 to 2.

> [!pause] Before the table: predict
> Grundy values?

> [!pause] Predict first
> Two stones on the same square: who wins?

<details class="answer">
<summary>Then check</summary>

The second player, since `g XOR g = 0`: copy every move with the other stone.

</details>

{{trace: PRB-04/grundy.trace.md}}

`g(2) = 0`, `g(1) = 1`, `g(0) = 2`.

### The precise version

On a finite DAG every position of the sum game is equivalent to a Nim heap of size `g`, and the sum of games has value equal to the XOR of the values.

{{code: PRB-04/grundy.teach.cpp region=solve}}

Rules to remember:

1. **Grundy needs an acyclic game graph.**
2. **mex of successor values.**
3. **XOR across independent parts.**
4. **With cycles, work backwards from the losing sinks.**

### Why it works

**In one breath.** A value g lets you move to any smaller value, and never lets you stay at g.

**In more detail.** Let `X` be the XOR. If `X = 0`, any move changes exactly one stone to a square of a different value, since `mex` excludes its own value, so the new XOR is not 0. If `X ≠ 0`, take a stone whose value `g` has the highest bit of `X`; then `g XOR X < g`, and by the definition of mex there is an arrow to a square of that value, giving XOR 0. The final position, no moves, has XOR 0 and is lost, so by induction XOR 0 positions are exactly the losing ones.

**Check on the tiny example.** Stones on 0 and 1: `2 XOR 1 = 3`, not zero, so the first player wins. ✓

### What it costs

`O(n + m)` for all values and `O(k)` to combine `k` stones. The brute force over positions grows like `n^k`.

### Example problem E1: stones

> **Problem.** Decide whether the first player wins with `k` tokens on a DAG whose edges go from smaller to larger vertex.
>
> Limits: Tests use `n ≤ 7`, `k ≤ 3`.
>
> Example: No edges means Second.

**Plan.** Values from the last vertex back, then XOR.

**Testing.** Compared with a memoised search over token positions.

**Contest version.**

{{code: PRB-04/grundy.contest.cpp region=snippet}}

### Cycles and draws

Start with sinks marked L. A predecessor of an L position is W. A position whose moves all lead to W is L. Each edge is handled once; whatever stays unmarked is a draw.

### Why not mex with cycles

The recursion has no starting order, and a position may be neither won nor lost.

### Games that split

If a move turns one pile into two, the successor value is the XOR of the two parts, and then take the mex.

### Patterns

For large sizes print the first values and look for a period.

### Worked example: splitting a pile unequally

A move divides one pile into two piles of **different** size. Whoever cannot move loses. This is Grundy's game, and it shows how values work when a position falls apart.

- Piles of 1 and 2 cannot be divided: value 0.
- Pile 3: only `1 + 2`, value `0 ^ 0 = 0`. Smallest missing: 1.
- Pile 4: only `1 + 3`, value `0 ^ 1 = 1`. Missing: 0. (`2 + 2` is forbidden.)
- Pile 5: `1 + 4` gives 0, `2 + 3` gives `0 ^ 1 = 1`. Missing: 2.
- Pile 6: `1 + 5` gives 2, `2 + 4` gives 0. Missing: 1.

| pile | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| value | 0 | 0 | 1 | 0 | 2 | 1 | 0 | 2 | 1 | 0 | 2 | 1 | 3 |

**Playing with it.** Piles 5 and 6 have the values 2 and 1, so `2 ^ 1 = 3`: the player to move wins. How? Find a move that makes the XOR zero. Turn the pile of 5 into `2 + 3`, value 1. Then `1 ^ 1 = 0`.

Up to pile 12 the values look as if they repeated with period 3: `1, 0, 2`. Then comes a 3, and the pattern breaks. Nobody knows whether this game ever becomes periodic, although very many values have been computed. So a pattern from ten values is a guess, not a proof. For the splitting games that appear in contests, compute some thousand values, and look for a period that holds over several full lengths.

### Worked example: how long does the game last?

Sometimes the winner wants to win quickly and the loser wants to delay. Then run the backward pass as a **breadth-first search**. End positions have length 0. A position that can reach a lost one is won, with the shortest such length plus 1. A position from which all moves lead to won ones is lost, with the longest of these lengths plus 1.

Since the queue handles positions in order of length, the first lost successor found is the nearest one. And the counter reaches 0 with the **last** successor, so with the longest. No extra comparison is needed.

### Where the picture breaks

> [!picture] Where the garden differs
> Both players have the same moves.
>
> | The picture says | What to remember |
> |---|---|
> | each friend owns stones | partisan game, other theory |
> | last move loses | misere play needs care |
> | one turn moves every stone | not a sum of games |
> | arrows form loops | draws appear |

### Mistakes and misconceptions

> [!watch] Adding the values of several stones
> Two stones with the values 1 and 1 give the sum 2, "a win". In truth the second player copies each move and wins. The right combination is XOR: `1 XOR 1 = 0`. Sums fail as soon as two equal heaps meet.

> [!watch] Keeping only win or loss for each stone
> Two stones on squares with value 1 are both "winning", and together they lose. With values 1 and 2 both are winning too, and together they win. Win or loss alone cannot tell these apart. You need the number.

> [!watch] A mex search that ends too early
> With successors 0 and 1 the smallest missing number is 2, as large as the number of successors. A loop `for (g = 0; g < count; ++g)` never tries 2. Let it run up to and including `count`.

> [!watch] Computing a square before its successors
> For 0 → 1 → 2 with 0 → 2, working in the order 0, 1, 2 reads values that are not set. Square 0 gets 1 instead of 2, since both successors still show 0. Use the reverse topological order or recursion with memory.

> [!watch] Computing mex on a cycle
> With arrows 1 → 2 and 2 → 1 each value needs the other, and the recursion never ends. Such games can go on for ever, so a third result exists: the draw. Use the backward method with win, loss and draw.

> [!watch] Calling unmarked positions losses
> The backward method ends, and some positions have no mark. On a pure cycle nobody can force an end, so these are draws. If you print "loss", you claim a forced defeat that does not exist.

> [!watch] Counting an edge down twice
> A position is lost when **all** its successors are won. The counter starts at the number of arrows. If a won successor is processed twice, the counter reaches 0 too early, and a position with a way out is called lost. Mark a position once, and only then follow its incoming arrows.

### Check yourself

**1. Predict.** Value of a square with no arrows.

<details class="answer">
<summary>Empty set</summary>

0. The player to move has no move and loses, like an empty heap.

</details>

**2. True or false.** Two winning stones always give a winning position.

<details class="answer">
<summary>XOR</summary>

False. Two stones with equal values lose, because the opponent copies every move.

</details>

**3. Find the bug.** Mark L as soon as one successor is W.

<details class="answer">
<summary>All</summary>

One winning successor is not enough. The position is lost only if **every** move gives the opponent a win.

</details>

**4. What changes if....** a player may pass once?

<details class="answer">
<summary>State</summary>

Then the state also says who still has their pass. A pass is a move to the same square with one pass less.

</details>

**5. Compute by hand.** mex of 0, 1, 3.

<details class="answer">
<summary>Smallest missing</summary>

2. The numbers 0 and 1 are there, and 2 is the first one missing. The 3 plays no part.

</details>

**6. Explain it back.** Why XOR 0 loses?

<details class="answer">
<summary>Every move breaks it</summary>

Every move changes one value and makes the XOR non-zero. The opponent can then bring it back to 0, until no move is left.

</details>

**7. Cost.** n=10^5, k=10^5?

<details class="answer">
<summary>Linear</summary>

No problem: one pass over the arrows for all values, then one XOR per stone, a few hundred thousand steps.

</details>

### Worked example: taking from a heap on a graph

Let the squares be the numbers 0 to 10, with arrows from `v` to `v-1`, `v-3` and `v-4` when they exist. This is the game of removing 1, 3 or 4 counters. Compute in order: `g(0) = 0`, `g(1) = 1`, `g(2) = 0`, `g(3) = 1`, `g(4) = 2`, `g(5) = 3`, `g(6) = 2`, `g(7) = 0`, `g(8) = 1`, `g(9) = 0`, `g(10) = 1`. The values repeat with period 7. With heaps of 5, 6 and 7 the XOR is `3 XOR 2 XOR 0 = 1`, so the first player wins. A winning move must make the XOR zero: change the 5, value 3, into value 2 by removing 1 to reach 4.

### Worked example: a graph with a cycle

Squares 0 and 1 point to each other, and 1 also points to 2, which has no arrows. Square 2 is lost for the mover. Square 1 can move there, so it is won. Square 0 can only move to 1, a won square for the opponent, so 0 is lost. No draws, despite the cycle, because nobody is forced round it. Delete the arrow from 1 to 2 and add nothing: then 0 and 1 have only each other, neither can be marked, and both are draws.

### Why the counter is enough

In the backward pass each vertex keeps the number of its moves not yet shown to lead to a won position. Each time a successor is marked W the number drops by one. When it reaches zero, every move hands the opponent a win, so the vertex is L. A successor marked L settles the vertex as W immediately. Every edge is examined once, when its head is taken from the queue, so the time is linear even on enormous graphs.

The order of the queue also gives distances. Positions marked in round `t` are won or lost in exactly `t` moves under best play, if the winner hurries and the loser delays. A chess endgame table is built this way, with a position being the placement of all pieces and the side to move.

### Modelling a position

The vertex must hold everything that affects the future: where the token is, whose turn it is if the players differ, what was just moved if repetition is forbidden. For a game of two tokens that block each other the tokens are not independent, so XOR does not apply; the vertex is the pair of places, and there are `n^2` of them.

### When values are not enough

The XOR rule needs three things: both players have the same moves, the parts never interact, and the player who cannot move loses. Check each before using it. If a move in one part changes another, the sum breaks. If the last mover loses, the plain XOR gives wrong answers in positions where all heaps are small. And when the two players have different moves, there is no single number per square.

### In a contest

Faced with a new game, first decide which kind it is. One token and both players alike on an acyclic graph needs only win and lose flags. Several independent parts need Grundy values and XOR. A graph with cycles and one token needs the backward pass with counters. Parts that interact need a joint state, and then the only question is whether the joint state space is small enough.

For large parameters print the values for small ones and look. Heap games with a fixed set of allowed removals are eventually periodic. Many grid games have values given by coordinates, such as parity of the sum or the XOR of row and column residues. Guess, then verify the guess against the computed table for every size you can afford, not only the first twenty.

Two traps cost the most submissions. The mex array must be large enough to hold every value up to the number of successors, inclusive. And for an implicit graph, compute values in an order where all successors come first, or memoise with recursion whose depth you have checked.

### Change one thing

A turn may move a stone along one arrow or remove it from a sink. Predict. Sinks then have value 1; recompute upwards.

### Variants and extensions

- **Games that split.** If a move divides a pile, the new position is a sum. Its value is the XOR of the parts ([[GAM-02.03]]).
- **Graphs with cycles.** Start at the finished positions and work backwards. What is never reached is a draw ([[GAM-01.01]]).
- **Values that repeat.** For large piles, compute the first few thousand values and look for a period ([[GAM-02.05]]).
- **The last one loses.** In misère Nim play as usual, until your move would leave only piles of size 1. Then leave an odd number of them ([[GAM-02.06]]).

### What to practise next

- Label a five-square graph by hand.
- Code both solvers.
- Then look for mirror strategies.

### Quick recap

- mex for values.
- XOR for sums.
- Zero is losing.
- Cycles need retrograde.
