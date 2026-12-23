---
id: PRB-05.01
title: "Hard games and probability"
level: L8
hard: false
prereqs: [ALG-04]
cues: ["retrograde analysis", "games with cycles", "win lose draw", "expected value with retries", "coupon collector", "optimal stopping"]
---

> [!story] The lamplighter and the maze
> Two players push one token through a maze of one-way corridors, taking turns. Whoever cannot push loses. Some corridors form loops, so a game might never end. Instead of following games forwards, a patient onlooker starts at the dead ends and writes on each room whether the player arriving there is lost, safe or neither.

Hard game and probability problems are solved by choosing the right **direction** and the right **state**. The central tool here is **retrograde analysis**: label positions backwards from the ends, even when the game graph has cycles.

### The picture: writing from the dead ends

> [!picture] Labels spread backwards
> The dead end is losing, its predecessor wins, and a loop may stay undecided.
>
> | In the maze | In the mathematics |
> |---|---|
> | room | position |
> | corridor | move |
> | dead end | losing position |
> | a door into a lost room | winning position |
> | every door leads to safety | losing position |
> | never decided | draw |

![Labels travel against the arrows.](img/retro.svg)

### The idea in plain words

A position with no move is **lost**. A position with a move to a lost one is **won**. A position whose every move goes to a won one is **lost**. Whatever is never labelled is a **draw**.

### A tiny example by hand

Arcs 0 to 1, 1 to 0, 1 to 2. Position 2 has no move.

> [!pause] Before the table: predict
> What are positions 0 and 1?

> [!pause] Predict first
> Two positions that only move to each other. What label do they get?

<details class="answer">
<summary>Then check</summary>

Neither gets a label. Both players can go on for ever, so both positions are draws.

</details>

{{trace: PRB-05/retro.trace.md}}

2 is lost, so 1 wins by moving there. Position 0 can only move to 1, which is won, so 0 is lost.

### The precise version

Keep for each position a **counter** of moves not yet shown to be bad. Put all positions with counter zero in a queue as losing. When a losing position is taken out, every predecessor becomes winning. When a winning position is taken out, decrease the counter of every predecessor, and if it reaches zero that predecessor is losing.

{{code: PRB-05/retro.teach.cpp region=solve}}

Rules to remember:

1. **Store arcs reversed.**
2. **Count outgoing arcs per position.**
3. **Label each position once.**
4. **Unlabelled means draw.**

### Why it works

**In one breath.** A label is written only when it is forced, so what remains can be prolonged for ever.

**In more detail.** Every written label is correct by induction on the order of writing: it rests only on labels written earlier. For an unlabelled position, it has no move to a lost position, else it would be labelled winning, and it has at least one move to an unlabelled one, else its counter would reach zero. So each player can keep choosing unlabelled positions for ever, and neither can force a win.

**Check on the tiny example.** Position 2 starts in the queue. It makes 1 winning. Then 1 lowers the counter of 0 from 1 to 0, so 0 is losing. ✓

### What it costs

`O(n + m)`: each position is queued once and each arc is inspected once.

| positions | arcs | verdict |
|:---|:---|:---|
| 10^5 | 10^6 | fast |

### Example problem E1: the maze

> **Problem.** For every start, print W, L or D.
>
> Limits: `n ≤ 8` in the tests.
>
> Example: self-loop only gives D.

**Plan.** Retrograde labelling with a queue.

**Testing.** Compared with repeating the definitions until nothing changes.

**Contest version.**

{{code: PRB-05/retro.contest.cpp region=snippet}}

### Six patterns in one view

Hard problems in this family rarely need a new theorem. They need you to recognise which of six shapes is in front of you, often after a change of viewpoint.

| Shape | Signal in the statement | Tool |
|---|---|---|
| positions can repeat | tokens may move back and forth | retrograde labelling |
| the position is a set of independent parts | several piles, boards or segments | Grundy values and XOR |
| moves push things along a chain | stairs, coins moving left | find the invariant that only some places matter |
| a failure sends you back to the start | retries, checkpoints | express each state through the previous one |
| wait until everything is collected | coupons, all colours seen | bitmask states or inclusion and exclusion |
| you may stop or continue | rerolls, offers, cards | backward induction on the value of continuing |

### Pattern two: splitting games

A move that breaks one object into two creates two independent games, so the value of the pair is the XOR of the two values. The value of the whole object is the smallest number not obtainable by any move. For the rule "split a pile into two unequal piles" the table starts 0, 0, 0, 1, 0, 2 for sizes 0 to 5.

{{trace: PRB-05/grundy.trace.md}}

{{code: PRB-05/grundy.teach.cpp region=solve}}

There is no tidy formula here, which is the point: when a pattern is not obvious, compute the table for small sizes, print it, and look for a period. If none appears and the limit is large, the statement usually has a different rule than you think, or the limit on pile sizes is small enough for the quadratic table. A quadratic table for sizes up to a few thousand costs a few million operations.

To find a winning move, try every split and keep one whose resulting XOR over all piles is zero. The same loop that decides who wins therefore also constructs the strategy.

### Pattern three: the staircase

Coins sit on numbered steps and a move slides some coins down by one step. Treating it as one big state is hopeless, but the XOR of the coins on odd steps decides the game.

{{trace: PRB-05/staircase.trace.md}}

{{code: PRB-05/staircase.teach.cpp region=solve}}

The argument is a strategy, not a calculation. Suppose the XOR over odd steps is zero. If the opponent moves coins from an even step to an odd step, you move the same number of coins from that odd step further down, restoring the odd steps exactly. If the opponent moves coins from an odd step, the XOR becomes non-zero and, as in ordinary Nim, you can make it zero again by moving coins off one odd step. So even steps are only a buffer that can always be answered. Many puzzles in which tokens slide along a line are this game after you take the gaps between tokens as the step sizes.

### Pattern four: falling back to the start

Levels 0 to n-1, an attempt at level i succeeds with probability q and otherwise returns you to level 0. Writing one unknown per level gives a linear system with a long range dependence, and general elimination costs cubic time. The structure allows a single pass. Let `e_i` be the expected number of attempts to reach level i for the first time. To reach level i+1 you first reach level i, spend one attempt, and with probability 1-q start all over again:

`e_(i+1) = e_i + 1 + (1 - q) e_(i+1)`, so `e_(i+1) = (e_i + 1) / q`.

{{trace: PRB-05/reset.trace.md}}

{{code: PRB-05/reset.teach.cpp region=solve}}

Division modulo a prime is multiplication by an inverse. The stress test compares this one-line recurrence with Gaussian elimination on the full system, which is the right way to trust a derivation of this kind. If a failure sends you back only part of the way, to a checkpoint, keep the expectation at the checkpoint and apply the same equation with that value subtracted.

### Pattern five: collect everything

With unequal probabilities the harmonic-number formula no longer works. Use the set of types already seen as the state. From state S, a draw either stays in S with probability equal to the weight of S, or moves to a larger set. The self-loop is solved algebraically: multiply out and divide by the weight of the missing types.

{{trace: PRB-05/coupon.trace.md}}

{{code: PRB-05/coupon.teach.cpp region=solve}}

This costs `n 2^n`, fine up to about twenty types. A second method uses the maximum-minimum identity: the time until all types appear is the maximum of the first appearance times, and the minimum over a subset is an ordinary geometric wait. Summing with alternating signs over subsets gives the same number, and the stress test uses it as the independent check. For larger n with small integer weights, group subsets by total weight and count them with a knapsack.

### Pattern six: stop or go on

You may reroll a die up to t times and keep the last value you accept. Working forwards is confusing because the decision depends on the future. Working backwards is immediate: with no roll left the worth is zero, and with one more roll available you keep a face exactly when it beats the current worth.

{{trace: PRB-05/stop.trace.md}}

{{code: PRB-05/stop.teach.cpp region=solve}}

Because the rule is a threshold, the sum over faces can be replaced by a closed expression when f is huge: count the faces at or below the current worth, and add the arithmetic series above it. When the number of rolls is huge the value approaches f, and you can stop iterating once it stops changing at the required precision.

### A worked chain of reasoning

Suppose a statement says: two players move a token on a directed graph, and if the game goes on for ever it is a tie. First write the three possible outcomes. Then ask what forces each: a winning position has some move into a losing one, a losing position has only moves into winning ones, and everything that is never forced is a tie. That sentence is the algorithm. The queue holds newly labelled positions, each incoming arc is examined once, and the counter of unanswered replies turns "all moves are bad" into a constant-time check.

Now suppose instead the statement adds a score that must be maximised while the game may cycle. The three labels are no longer enough, and the usual route is to binary search the score, turning it back into a win or lose question. Recognising that a new problem is an old label problem after a transformation is most of the skill at this level.

### Testing a game or an expectation

Games are unusually easy to test: an exhaustive solver with memoisation is a dozen lines and is plainly correct. Compare it on every small input, not only random ones. Expectations can be checked in two ways: by solving the full linear system, and by simulating a few million trials, which confirms the first two or three digits. Prefer the exact check whenever states can be enumerated.

### Precision and modular answers

When the answer is printed as a fraction modulo a prime, every division is an inverse and no floating point appears. When it is printed as a decimal, use double, iterate from the end states backwards, and avoid subtracting two large nearly equal numbers; the alternating sum over subsets loses accuracy for more than about twenty types.

### Where the picture breaks

> [!picture] Where the maze differs
> The token is the whole position.
>
> | The picture says | What to remember |
> |---|---|
> | one token | several independent tokens need Grundy values or product states |
> | players take turns | put the mover in the state when the two have different moves |
> | tie only by looping | a move limit adds a counter to the state |
> | no score | scores need another layer |

### Mistakes and misconceptions

> [!watch] Recursion on a game with cycles
> Two positions lead to each other. The recursion asks the first, which asks the second, which asks the first again. Either it never ends, or an "in progress" mark is read as a result and gives a wrong label. Work backwards from the finished positions instead.

> [!watch] Counting the arcs at the wrong end
> The counter says how many moves a position still has that are not known to be bad. So it belongs to the position from which the arc **starts**, and its first value is the number of outgoing arcs. If you count the incoming ones, positions become losing too early or never.

> [!watch] Reading "no label" as "lost"
> After the queue is empty, some positions have no label. The player there can always avoid a loss, but cannot force a win. The game goes on for ever: a draw. If your array starts with 0 for "lost", use a separate value for "not decided".

> [!watch] XOR of "won" and "won"
> Two heaps of 1 and 2 stones: each alone is won, and `1 XOR 1 = 0` says that together they are lost. The heap sizes give `1 XOR 2 = 3`, won, and that is right. Only Grundy numbers may be combined, not the labels won and lost.

> [!watch] Leaving out a move that stays in place
> A position has two moves: one to a position that is won for the opponent, and one to itself. Without the second it is lost. With it, the player can wait for ever, and the result is a draw. The self-loop adds 1 to the counter, and this 1 is never taken away.

> [!watch] Multiplying chances that depend on each other
> Two lamps hang on the same switch, each on with chance 1/2. Both are on with chance 1/2, not 1/4. Expected values may always be added, even here: on average one lamp is on. Multiply only if the statement or a proof gives you independence.

> [!watch] Deciding a stopping problem from the front
> You may throw a die twice and keep the last throw. Is a 4 good enough? You can answer only if you know what going on is worth: 3.5. So keep 4, 5 and 6, and the value of the game is 4.25. Compute the last step first and go backwards.

### Check yourself

**1. Predict.** A single position with a self-loop.

<details class="answer">
<summary>Never forced</summary>

A draw. The player always has a move, and nothing ever ends the game.

</details>

**2. True or false.** A winning position may also have moves to winning positions.

<details class="answer">
<summary>One good move suffices</summary>

True. One move to a lost position is enough, and the others do not matter.

</details>

**3. Find the bug.** A position is labelled losing as soon as one successor wins.

<details class="answer">
<summary>All, not one</summary>

Lower a counter for each winning successor, and wait until it is zero. One bad move does not lose the game.

</details>

**4. What changes if....** the player with no move wins?

<details class="answer">
<summary>Initial labels</summary>

Start the queue with the positions without a move as **won**. All other steps stay the same.

</details>

**5. Compute by hand.** Two levels, success one half each.

<details class="answer">
<summary>Recurrence</summary>

6 attempts. `E = 2 + 4`: two successes in a row, and each failure sends you back to the start.

</details>

**6. Explain it back.** Why do even steps not matter in the staircase game?

<details class="answer">
<summary>Mirror</summary>

Coins that arrive on an odd step can be moved on at once by the other player, so nothing changes.

</details>

**7. Cost.** Coupons with 20 types?

<details class="answer">
<summary>n times 2^n</summary>

About 2·10^7 steps: `2^20` sets of coupons, with 20 types to test in each.

</details>

### Change one thing

The game is declared won for the player who forces it within k moves. Predict. Record the round in which each label is written; the queue order already gives it for winners.

### Variants and extensions

- **Cat and mouse on a graph:** state is both positions and the mover.
- **Misère Nim:** special case when all piles are one.
- **Expected value on a cycle:** eliminate along the cycle.
- **Stopping with a cost per roll:** subtract it from the value of continuing.

### What to practise next

- Label a five-vertex graph by hand.
- Code it.
- Then take the practice pack.

### Quick recap

- Start at the dead ends.
- Count unanswered moves.
- Draws are leftovers.
- Solve expectations backwards.
