---
id: GAM-02.07
title: "Famous games worth knowing by sight"
level: L6
hard: false
prereqs: [GAM-02.03, GAM-02.05]
cues: ["Wythoff", "game of Euclid", "Moore's Nim", "take from at most k piles", "Kayles", "Hackenbush", "cutting branches of a tree", "take the same number from both piles", "subtract a multiple of the smaller number"]
---

> [!story] The café with six board games
> In a café by the station, an old man plays against every guest and always wins. He has six games on the shelf. They look different: coins, pins, a tree made of matches. He does not calculate for long. He looks at the board, nods, and knows whether he wants to go first.
>
> His secret is not a gift. Each game has a short rule that somebody proved long ago. In contests these games return in new costumes, with candies or robots. If you know the rule, you only have to recognise the game.

### The picture

> [!picture] A box of name tags
> You already have the machine for unknown games: small table, Grundy numbers, pattern ([[GAM-02.05]]). This section fills a box with name tags for games whose pattern is known.
>
> | On the table | Its name | Who loses when to move |
> |---|---|---|
> | subtract a multiple of the smaller number from the larger | Euclid's game | decided by the first forced stretch |
> | take from one pile, or equally from both | Wythoff | golden ratio pairs |
> | take from up to `k` piles | Moore's Nim | every bit count divisible by `k + 1` |
> | knock down one pin or two neighbours | Kayles | Grundy numbers with period 12 |
> | cut a branch, everything above falls | green Hackenbush | XOR of the stalks is 0 |

![Five games and their losing positions](img/famous.svg)

### The idea in plain words

For each of the games there is a set of losing positions with a simple description. The proof always has the same two halves ([[GAM-01.01]]): from a losing position every move leads out of the set, and from any other position some move leads into it. When you meet a new game, print the losing positions of a small table and compare them with the ones here.

### A tiny example by hand: the game of Euclid

Two piles with 7 and 11 coins. A move takes a positive multiple of the smaller pile from the larger one. Whoever empties a pile wins.

- `(7, 11)`: only one move, to `(4, 7)`.
- `(4, 7)`: only one move, to `(3, 4)`.
- `(3, 4)`: only one move, to `(1, 3)`.
- `(1, 3)`: here there is a choice: 1, 2 or 3 times 1. Taking all three wins.

The player who moves at `(1, 3)` wins. That is the fourth position, so the **second** player. The first player loses at `(7, 11)`.

Now the rule. Let `a ≤ b`. If `b ≥ 2a`, the player to move **wins**. If `b < 2a`, there is only one move, and you look at the next position with the roles swapped.

### Why a choice always wins

Let `b ≥ 2a`, and let `r` be the remainder of `b` divided by `a`. Look at the position `(r, a)`. If it is losing for the player to move, go there directly by taking all full multiples. If it is winning, leave one multiple: go to `(a, a + r)`. From there the only move leads to `(r, a)`, and that one is winning for you. So the player with a choice can decide who gets the next stretch.

{{code: GAM-02/famous.main.cpp region=euclid}}

The recursion is as short as the Euclidean algorithm, so numbers up to `10^18` are no problem.

> [!pause] Who wins at (10, 25)?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `25 ≥ 2 · 10`, so the first player wins without further calculation.
>
> </details>

### Wythoff: both piles at once

Two piles. A move takes any number from one pile, or the **same** number from both. Whoever takes the last coin wins.

The losing pairs begin with (0,0), (1,2), (3,5), (4,7), (6,10), (8,13). Two patterns are visible. The differences are 0, 1, 2, 3, 4, 5. And the smaller number of each pair is the smallest number that has not appeared before.

There is a formula with the golden ratio `φ = (1 + √5)/2`: the pair with the difference `d` begins with `⌊d · φ⌋`. For `d = 3`: `3 · 1.618 = 4.85`, so 4, and the pair is (4, 7) ✓.

**Why these pairs?** From a losing pair, each move changes the difference or keeps it while changing the numbers. Each difference occurs once and each number occurs once. So a move can never lead to another losing pair. In the other direction, from every other position one of the three kinds of moves reaches a pair of the list.

{{code: GAM-02/famous.main.cpp region=wythoff}}

With `double`, the product `d · φ` is wrong by one for large `d`. The program computes `⌊(d + √(5d²))/2⌋` with an exact integer root. The book *Problem-Solving Strategies* treats this game among its first examples ([[book:ENG:376|ENG, PDF p. 376]]) and puts Euclid's game right after it.

**The table version.** If the piles are at most a few thousand, you do not need the formula. Go through the numbers, and pair the smallest unused one with "itself plus the next difference".

### Moore's Nim: up to k piles

Normal Nim, but a move may reduce **one to `k`** piles, each by any amount. For `k = 1` it is the usual Nim.

Write the piles in binary and count for each bit how many piles have it. The player to move loses exactly when each of these counts is divisible by `k + 1`. For `k = 1` that says "each count is even", so the XOR is 0 ✓.

Take the piles 1, 2 and 3 with `k = 2`. Bit 0 appears in 1 and 3, twice. Bit 1 appears in 2 and 3, twice. 2 is not divisible by 3. So the first player wins. With the piles 1, 1, 1, bit 0 appears three times: a loss. In fact, whatever you take from one or two of the piles, the other player takes the rest.

{{code: GAM-02/famous.main.cpp region=moore}}

This is a statement about winning and losing only. The value is **not** a Grundy number. So you cannot XOR it with other games.

### Kayles and its family

Pins stand in a row. A ball knocks down one pin or two neighbouring ones. The row may split into two rows, which are then independent games. So the Grundy number of a row of `n` is the mex over all `g[left] ^ g[right]` ([[GAM-02.03]]).

{{code: GAM-02/famous.main.cpp region=kayles}}

The first values from 1 to 12 are 1, 2, 3, 1, 4, 3, 2, 1, 4, 2, 6, 4. From 71 on the sequence repeats with period 12. For `n` up to a few thousand compute the table; for `n = 10^18` compute 200 values and use the period.

The family is large: "take three neighbouring pins", "take exactly two neighbouring pins" (**Dawson's Kayles**, period 34 after some exceptions), "split a pile into two different parts" (**Grundy's game**, where no period is known). For all of them: write the splitting rule, compute the table, look for the period, and test it far beyond the first repetition.

**Lasker's Nim** is another relative: a move takes coins from a pile **or** splits a pile into two. Its Grundy numbers follow the remainder modulo 4: `4k+1` and `4k+2` keep their value, `4k+3` gets `4k+4` and `4k+4` gets `4k+3`.

### Green Hackenbush: cutting branches

A tree stands on the ground. A move cuts one edge, and everything that is no longer connected to the ground disappears. Whoever cannot move loses.

A single stalk with `n` edges is a Nim pile of size `n`: cutting it leaves any smaller size. If several branches meet at a vertex, you can replace them by a single stalk whose length is the **XOR** of their lengths. This is called the colon principle. So the value of a vertex is the XOR of "value of the child plus 1" over all children.

{{code: GAM-02/famous.main.cpp region=stalks}}

#### A small example with branches

The ground vertex 0 has the children 1 and 4. Vertex 1 has the children 2 and 3, both leaves. Vertex 4 has the child 5. The value of 1 is `1 ^ 1 = 0`, the value of 4 is 1. So the total is `(0 + 1) ^ (1 + 1) = 1 ^ 2 = 3`. The first player wins.

> [!pause] Two equal branches meet at a vertex. What are they worth together?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 0. The second player can copy every move on the other branch. For the game they might as well be missing.
>
> </details>

With cycles there is one more rule: all vertices of a cycle may be melted into one, and each edge of the cycle becomes a loop with the value 1. So an even cycle counts as nothing, an odd one as a single edge.

### Moving a token on a graph

A token stands on a vertex. Players move it along edges to vertices that were not visited before. Whoever cannot move loses. On a general graph, the first player wins exactly when **every** maximum matching covers the start vertex. The strategy is to move along the matching. [[GR-14.03]] has the proof and the test. In contests the graph is often hidden: words that differ in one letter, numbers that are multiples of each other.

### Example problem E1: recognise the game

> **Problem.** On an `n × m` board, a queen stands on a square. Two players move it in turn to the left, down, or diagonally left and down, by any number of squares. Whoever puts it into the corner wins. Who wins?

Left is "take from the first pile". Down is "take from the second pile". Diagonal is "take the same from both". So this is Wythoff's game with the two distances to the corner as piles. The square (4, 7) is lost for the player to move, (4, 6) is won.

If the queen were a rook, the diagonal move would be missing, and it would be Nim with two piles: lost exactly on the diagonal.

### Where the picture breaks

> [!picture] Where the name tags mislead
>
> | The picture suggests | What is true |
> |---|---|
> | a known game with one rule changed has a similar answer | one extra move can change everything; compute a small table again |
> | every rule gives a Grundy number | Wythoff, Euclid and Moore above only tell who wins; for a sum of games you need real Grundy numbers |
> | the last move always wins | in the misère version the table must be computed again ([[GAM-02.06]]) |

### Mistakes and misconceptions

> [!watch] Trusting the golden ratio in decimals
> For the difference 10^11 the factor 1.6180339887 is already wrong by 4, because its digits end too early. Even with a full `double`, products near 10^15 can be off by one. Use whole numbers: `(d + isqrt(5·d·d)) / 2` with 128 bits.

> [!watch] Sorting only once in Euclid's game
> From `(7, 11)` the only move leads to `(7, 4)`. If the program still takes the first number as the smaller one, it computes `4 mod 7 = 4`. The pair does not change any more, and the loop never ends. After each step the roles change. Order the two numbers at the beginning of every round.

> [!watch] XOR of Moore results
> Group A has two heaps of 1, and you may change two heaps at once. Group B has one heap of 1. Both are won, and `1 XOR 1 = 0` says that together they are lost. The real values are 2 and 1, and `2 XOR 1 = 3` is won. The digit sum tells only won or lost. For a sum, compute the Grundy value of each group.

> [!watch] A period from too few values
> Kayles has exceptions up to 70. Someone who looks at 40 values may find a false pattern or none.

> [!watch] Adding branches in Hackenbush
> Branches at one vertex are XORed, and the edge below adds 1. The order matters: first XOR, then plus 1.

> [!watch] Forgetting that a cut in the middle keeps the lower part
> A stalk has three edges, one above the other. If you cut the middle one, the top edge falls as well, but the lowest still stands on the ground. The new value is 1, not 0 and not 2. Remove what has lost its connection to the ground, and nothing else.

> [!watch] Reading "who wins" without "who starts"
> Some statements let the second person named move first. Your calculation "the player to move wins" is right, and you still print the wrong name in every case. Mark in the statement who starts, and check it with the first sample.

### Check yourself

**1. Compute by hand.** Euclid's game at (6, 10): who wins?

<details class="answer">
<summary>Answer</summary>

`10 < 12`, so there is one move, to (4, 6). `6 < 8`, one move, to (2, 4). `4 ≥ 4`: the player to move wins there. That is the first player again, after two forced moves.

</details>

**2. Compute by hand.** What is the Wythoff pair with the difference 6?

<details class="answer">
<summary>Answer</summary>

`6 · 1.618 = 9.7`, so (9, 15). By the other rule: the used numbers are 0 to 8, 10 and 13, so the smallest unused one is 9 ✓.

</details>

**3. Predict.** Moore's Nim with `k` at least as large as the number of piles. Who wins?

<details class="answer">
<summary>Answer</summary>

The first player, by taking everything, unless all piles are empty. The rule agrees: no bit count from 1 to `k` is divisible by `k + 1`.

</details>

**4. True or false.** In green Hackenbush a tree with one edge at the ground is never lost for the first player.

<details class="answer">
<summary>Answer</summary>

True. The value is "something plus 1", so at least 1. The first player can also cut the lowest edge at once.

</details>

**5. Find the bug.** For Kayles, someone takes the mex over `g[left] + g[right]`.

<details class="answer">
<summary>Answer</summary>

Independent games are combined with XOR, not with a sum. For a row of 3 the middle shot leaves two single pins with `1 ^ 1 = 0`, not 2.

</details>

**6. Explain it back.** Why does a choice win in Euclid's game?

<details class="answer">
<summary>Answer</summary>

The next stretch begins at the same position for whoever gets it. The player with a choice can enter it as the next mover's opponent or force the opponent to hand it over. One of the two is good.

</details>

**7. What changes if.** in Wythoff's game whoever takes the last coin **loses**?

<details class="answer">
<summary>Answer</summary>

Only the small pairs change: (0,1) and (2,2) become losing, and from (3,5) on the list is the same as before. Do not learn this by heart; print the small table.

</details>

### Change one thing

In Euclid's game, a player may now also take the larger pile away completely only if it is a multiple of the smaller one, which is already so. Predict what happens if instead the player who empties a pile **loses**.

The forced stretches stay the same, but the last position changes its value. At `(a, a)` the only move empties a pile and loses. So the base case turns round, and "a choice wins" has to be proved again: at `(1, 2)`, take 1 and leave `(1, 1)`. It still holds for `b ≥ 2a`, since leaving one multiple is always possible.

### Quick recap

- Euclid's game: whoever first has a real choice (`b ≥ 2a`) wins.
- Wythoff: losing pairs `(⌊dφ⌋, ⌊dφ⌋ + d)`, computed with integers.
- Moore's Nim: every bit count divisible by `k + 1` means a loss.
- Kayles and relatives: split, XOR, mex, then search for the period.
- Hackenbush on trees: XOR over the children of "value + 1".
- For an unknown game print a small table and compare.
