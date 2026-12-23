---
id: DP-02.05
title: "Coin and grid probability DP, and a preview of game DP"
level: L4
hard: false
prereqs: [DP-02.02]
cues: ["probability DP", "probability of ending in a state", "distribution over states", "coins with different head probabilities", "random walk with absorbing walls", "probability modulo a prime", "fraction modulo 998244353", "modular inverse of the denominator", "game DP", "winning and losing positions", "player who cannot move loses", "a position is winning if some move leads to a losing one", "two player game on a line", "slide a token"]
---

> [!story] The drunk walker and the token game
> A walker stands in a corridor of five squares, numbered 0 to 4, at square 2. Squares 0 and 4 are doors: once he reaches a door he goes through and stays there. Each minute he steps right or left with equal chance. What is the chance that after 6 minutes he is at door 4? Listing every path means `2^6 = 64` of them, and `2^60` for an hour of minutes.
>
> A second puzzle: two players share a token on a strip of squares. A move slides the token 1 to 3 squares to the right. Someone who cannot move loses. Who wins from each square if both play perfectly?

Two quite different questions have the same answer: *a table over positions, filled from what is simpler.* For probabilities, the table says how likely each position is after `t` steps. For games, it says whether the player to move wins. The second is a short **preview**; later articles study games properly.

### The picture: sand poured on a corridor

> [!picture] A pile of sand that spreads
> Imagine one kilo of sand dropped on the walker's square. Each minute, the sand on every non-door square splits in two: half moves one square right and half one square left. Sand that reaches a door stops. The probability of each square is the share of sand there. The whole kilo is always somewhere, so the shares add up to 1.
>
> | In the corridor | In the program |
> |---|---|
> | a square | an index `x` |
> | the sand on it | `mass[x]`, the probability of standing there |
> | a minute passing | one pass over the array |
> | the sand splitting in two | `mass[x] * right` goes to `x + 1`, `mass[x] * left` to `x - 1` |
> | a door | an absorbing square: its mass stays |
> | the kilo of sand | the total, which stays 1 |

![The corridor of squares 0 to 4 with sand heaps drawn as bars after 0, 2, 4 and 6 minutes. At the start all sand is on square 2. After 2 minutes it is on squares 0, 2 and 4 with shares 1/4, 1/2 and 1/4. After 6 minutes squares 0 and 4 hold 28/64 each and square 2 holds 8/64.](img/walk.svg)

### The idea in plain words

**Probability tables.** To find how likely something is after many random steps, do not follow single paths. Keep the probability of every *position* and push all of it forward one step at a time. The table `p[t][x]` is the chance of being at `x` after `t` steps, and each row comes from the row before.

**Coins.** With independent coins, the chance of exactly `j` heads after `i` coins is `p[i][j]`. The new coin comes up heads with chance `q`: `p[i][j] = p[i-1][j] * (1 - q) + p[i-1][j-1] * q`. This is the same shape as the knapsack: a new item either leaves the count alone or adds one.

**Games.** In a game where the player who cannot move loses, a position is **winning** if the player to move has at least one move that leads to a **losing** position (for the opponent, who then has no good reply). A position is losing if every move leads to a winning position, including the case of no moves at all.

**Modulo a prime.** When an answer is a fraction `a / b` and the problem asks for it modulo `998244353`, multiply the numerator by the *inverse* of the denominator. Integer division gives nonsense.

### A tiny example by hand

For three coins with chances of heads 1/2, 1/3 and 1/4, the table of the number of heads is: 0 heads 1/4, 1 head 11/24, 2 heads 1/4, 3 heads 1/24. They add to 1 (`6 + 11 + 6 + 1 = 24` over 24).

Now the walker. Corridor 0 to 4, start at 2, chance 1/2 each way. The table below shows the probability of each square times `2^t`.

> [!pause] Before the table: predict
> After 2 minutes, where can the walker be? How much of the sand has reached a door?

{{trace: DP-02/walk.trace.md}}

After 2 minutes, 1/4 of the sand is at each door and 1/2 is back at square 2. A door never gives back its sand, so its number doubles when the common denominator doubles: from 1 over 4 it becomes 2 over 8, then adds new sand. After 6 minutes the walker is at door 4 with probability 28/64 = 7/16.

Now the game. The strip is `..#...#.....`, where `#` is a pit that the token may not land on, and a move slides the token 1 to 3 squares to the right.

> [!pause] Before the table: predict
> The last square (11) has no moves. Is it winning or losing for the player to move? What about square 10, which can move to 11?

{{trace: DP-02/slide.trace.md}}

Square 11 has no move, so the player to move loses. Square 10 can move to 11, a losing square for the opponent, so it wins. Square 7 can reach only 8, 9 and 10, all winning, so it loses. Seven of the ten open squares are winning.

### The precise version

**Probability of the walker.**
1. `mass[s] = 1`, all others 0.
2. Repeat `T` times: make an empty `next`. Keep door mass in place. For every other square, send `mass[x] * right` to `x + 1` and `mass[x] * left` to `x - 1`.
3. The answer is `mass[L]`.

With `right = a / b`, compute it modulo the prime as `a * b^(p - 2) mod p` and `left = 1 - right`.

{{code: DP-02/walkprob.teach.cpp region=solve}}

**Win or lose for the strip.** Go from the right end to the left. A non-pit square `i` is winning if any non-pit square among the next `k` is losing. A running count of losing squares answers "is there one in this window" in one subtraction.

{{code: DP-02/slide.teach.cpp region=solve}}

Rules to remember:

1. **Doors keep their sand.** Without that, the probability that has reached a door keeps moving.
2. **The table adds up to 1.** Check the total; it catches most mistakes.
3. **Use the inverse for a fraction modulo a prime.** `b^(p - 2)` by fast power.
4. **Winning means *some* move to a losing square.** Losing means *all* moves lead to winning squares, which is true when there are none.
5. **Fill the game table from the end.** The squares near the end have no choices.

### Why it works

**In one breath.** Probabilities of different positions at the same time add up, and the next row depends only on the current row, so keeping one number per position is enough.

**The walker.** The events "at `x` after `t` steps" for different `x` are disjoint and cover everything. The walker is at `x` after `t + 1` steps if he was at `x - 1` and stepped right, or at `x + 1` and stepped left (for a non-door square), or already at the door `x`. The three cases are disjoint, so their probabilities add, and each is a product of the earlier probability and the step chance, because the step is independent of the past. That is the update.

**Coins.** The same argument: `j` heads in `i` coins happens either with `j` heads in the first `i - 1` coins and a tail, or `j - 1` heads and a head.

**The game.** Position `i` is winning exactly when the player to move can reach a position that is losing for the opponent. Induction from the right end: the last square has no move, so it is losing, and then each square follows from the squares to its right, which are decided already. Perfect play is meaningful because the game ends: every move goes right, so it cannot go on for ever.

**Check on the tiny example.** Square 7 in the trace: it reaches 8, 9 and 10, all winning (the player there can move to 11), so no move leads to a loss for the opponent and 7 is losing. ✓

### What it costs

The walker: `O(T L)` time and `O(L)` memory. With 200 000 minutes and a corridor of 1 000 squares that is `2 * 10^8`, within reach. The game: `O(N)` with the running count, `O(N k)` without. A table of `T` rows is not needed: two rows suffice.

### Example problem E1: the drunk walk

> **Problem.** A corridor has squares `0..L`, and squares 0 and `L` are doors. A walker starts on square `s` (`0 < s < L`). Each minute he steps right with probability `a / b` and left otherwise. Once on a door he stays. Print the probability, modulo 998244353, that he is on square `L` after `T` minutes.
>
> Limits: `2 ≤ L ≤ 2000`, `0 ≤ T ≤ 2000`, `1 ≤ b ≤ 1000`, `0 ≤ a ≤ b`.
>
> Example: `L = 4`, `T = 6`, `a / b = 1/2`, `s = 2` gives 7/16, which prints as 561512449.

**Plan.** Push the mass forward `T` times, with the doors absorbing.

The program was compared with a brute force that follows every walk recursively. The random inputs have `L` from 2 to 7, `T` up to 13, random chances and a random start. The hand-made inputs include `T = 0` (0), one step with chance 1/2 (1/2, which prints 499122177), one step with chance 0 (0), five steps with chance 1 (1), and longer walks with `L = 3`, `L = 5` and `L = 6` (up to 13 minutes).

**Cost.** `O(T L)`.

**Contest version.**

{{code: DP-02/walkprob.contest.cpp region=snippet}}

### Example problem E2: the slide game

> **Problem.** A strip of `N` squares holds pits (`#`) and open squares (`.`). A token stands on an open square. Two players move in turn; a move slides the token 1 to `k` squares to the right onto an open square. A player who cannot move loses. Count the open squares from which the player to move wins.
>
> Limits: `1 ≤ N ≤ 2 * 10^5`, `1 ≤ k ≤ N`.
>
> Example: the strip `..#...#.....` with `k = 3` gives 7. A strip of 12 open squares with `k = 4` gives 9.

**Plan.** From the right, for each open square count whether a losing square lies among the next `k` squares, using a suffix count of losing squares.

The program was compared with a plain recursive minimax with no table. The random inputs have `N` from 1 to 12 and `k` from 1 to 4, with up to 3 pits in 4. The hand-made inputs include a single open square (0), a single pit (0), two open squares with `k = 1` (1), three with `k = 1` (1), `.#.` with `k = 2` (1), five open squares with `k = 2` (3), `..#...` with `k = 3` (3), `.#.#.#..` with `k = 2` (2) and 12 open squares with `k = 4` (9).

**Cost.** `O(N)`.

**Contest version.**

{{code: DP-02/slide.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the sand stops helping
> The sand picture explains the probability table. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | the sand is real numbers | modular probabilities are residues, not sizes; you cannot compare two of them |
> | the table has one kilo | with absorbing doors it does, but with a leak the total drops |
> | the future depends on the position | only when the process forgets the past, which is the Markov property |
> | games are probability | no chance is involved; a game table is yes or no |
> | any game has such a table | only if every move makes progress so that the game ends |

### Mistakes and misconceptions

> [!watch] Doors that do not absorb
> If the mass on a door keeps moving, the answer for `L = 4`, `T = 6`, chance 1/2 is 15/64 instead of 7/16.

> [!watch] Dividing integers
> `1 / 2` in integer division is 0. A probability `a / b` modulo a prime must use `a * b^(p - 2)`, so that 1/2 prints as 499122177.

> [!watch] Not checking that the total is 1
> The total mass after every step must be 1 (or the whole numerator, in a modular check). A leak, such as forgetting the door, shows up at once. In the trace the numbers of every row add to `2^t`.

> [!watch] The wrong base case in a game
> If the last square is treated as winning, the answers flip down the strip. On `...` with `k = 1` the program reports 2 winning squares where the right count is 1.

> [!watch] "All" instead of "some"
> A square wins if *some* move reaches a losing square, not if *all* moves do. On `....` with `k = 2`, the right count of winning squares is 2 and the version with "all" gives 1.

> [!watch] Reading a modular probability as a size
> A probability modulo a prime is not smaller or larger than another one. Do not compare two such numbers or round them.

> [!watch] Moving the walker twice in one minute
> You use one row and go from left to right. Square 2 gives half of its chance to square 3. When you come to square 3, you move this half again, in the same minute. After one minute, door 4 already has the chance 1/4, though it is two steps away. Write the new values into a second row.

### Check yourself

**1. Predict.** The walker starts on square 1 of a corridor with doors at 0 and 2, chance of right 1/3. What is the probability of ending at door 2 after one minute?

<details class="answer">
<summary>Which step reaches door 2?</summary>

1/3. A single step to the right reaches door 2.

</details>

**2. True or false.** After 40 minutes, the walker from the example is at door 4 with probability very close to 1/2.

<details class="answer">
<summary>Look at the pattern of fractions</summary>

True. By symmetry the two doors share almost all the sand. After 10 minutes it is 31/64, after 40 it is 1048575/2097152, about 0.4999995.

</details>

**3. Find the bug.** A program uses `a / b` with integers for the chance of a step right (`a = 1`, `b = 2`). What does it print for one step?

<details class="answer">
<summary>What is 1 / 2 in integers?</summary>

0. The chance of right becomes 0 and the chance of left becomes 1 minus 0 = 1, so the walker can never reach door `L`. Use the modular inverse of `b`.

</details>

**4. What changes if...** the strip has no pits and `k = 1`?

<details class="answer">
<summary>Who moves last?</summary>

The token moves one square per turn, so the player who faces the last square loses. Squares alternate: the last is losing, the one before it winning, and so on. The player to move wins from a square exactly when the distance to the last square is odd.

</details>

**5. Compute by hand.** Squares `..` (two open squares, no pits), `k = 1`. Which squares win?

<details class="answer">
<summary>Start with the last square</summary>

Square 1 (the last) loses, since there is no move. Square 0 can move to square 1, a losing square, so it wins. One winning square.

</details>

**6. Explain it back.** In three sentences, say why a game position is winning if *some* move leads to a losing one.

<details class="answer">
<summary>What does the player to move want?</summary>

The player to move wants to leave the opponent in a position the opponent loses. One such move is enough, so the position wins. If every move leaves the opponent in a winning position, there is nothing to choose and the player loses.

</details>

### Change one thing

Compute the probability of ending at door 4 for different numbers of minutes `T`. Predict first: what happens as `T` grows?

For `T = 2, 4, 6, 8, 10` the probabilities are 1/4, 3/8, 7/16, 15/32 and 31/64, always one half minus a halving amount. For `T = 40` it is about 0.4999995. Output of `learn/work/DP-02/demos/variations.py`:

```text
T 2 P(on square 4) = 1/4 float 0.25
T 4 P(on square 4) = 3/8 float 0.375
T 6 P(on square 4) = 7/16 float 0.4375
T 8 P(on square 4) = 15/32 float 0.46875
T 10 P(on square 4) = 31/64 float 0.484375
T 40 P(on square 4) = 1048575/2097152 float 0.4999995231628418
```

By symmetry the walker ends at either door with the same chance in the long run, so the limit is 1/2 for each.

### Variants and extensions

- **Expected values.** Instead of the probability of a position, keep the expected value. A later article covers expectation and linearity.
- **Grid walks.** A walker on a grid moves right or down with given chances; the table is two-dimensional and the update has two terms.
- **Distribution of a count.** The coin table above: the probability that the number of successes is `j`.
- **Game with pits and several moves.** Add moves of different kinds; the quantifier "some move leads to a loss" stays the same.
- **Grundy values.** A game that can be split into parts needs more than win or lose. A later article covers Sprague and Grundy.
- **Exact fractions.** For small problems keep numerator and denominator as integers.

### What to practise next

- Fill the table for three coins with the chances 1/2, 1/3 and 1/4 by hand and check that it adds to 1.
- Solve the strip `.....` with `k = 2` by hand and compare with the program's 3.
- Continue with the next section: prefix sums for wide transitions, and top-down against bottom-up.

### Quick recap

- A probability table keeps one number per position and pushes all of them forward one step.
- Absorbing squares keep their mass; the total stays 1.
- For fractions modulo a prime, multiply by the inverse of the denominator.
- A game position wins if some move reaches a losing position; with no move it loses.
- Fill game tables from the end of the game, where positions are simplest.
