---
id: PRB-04.05
title: "Pairing strategies and strategy stealing"
level: L7
hard: false
prereqs: [PRB-04.04]
cues: ["pairing strategy", "symmetry strategy", "strategy stealing", "mirroring", "second player wins"]
---

> [!story] The round table
> Coins lie in a ring on a table. On each turn a player picks up one coin, or two that touch. The one who takes the last coin wins. The second player smiles: whatever you take, they will take the matching coins on the far side.

Some games are won **without computing anything**: **pair** each position with an answer, or **steal** the other player's strategy to show they cannot have one.

### The picture: the table

> [!picture] Mirror across the centre
> After the first reply the table is split into two equal halves.
>
> | At the table | In the mathematics |
> |---|---|
> | the ring | positions modulo n |
> | your coins | a move |
> | the opposite coins | its partner |
> | two equal arcs | a sum of two equal games |
> | always having a reply | winning strategy |

![The reply exists because your move left its mirror image untouched.](img/circle.svg)

### The idea in plain words

Here `n` is the number of coins in the ring, and a move takes up to `k` neighbouring coins. The first move opens the ring and leaves one row. The second player now takes coins from the middle of that row, so that two equal rows are left. From then on they copy: whatever happens in one row, they repeat in the other. They always have an answer, so they never run out of moves first.

With `n ≤ k` the first player takes everything. With `k = 1` only parity matters. Otherwise the second player removes a block that leaves two equal rows, then mirrors.

### A tiny example by hand

Six coins, take 1 or 2.

> [!pause] Before the table: predict
> Who wins?

> [!pause] Predict first
> Seven coins and the first player takes 1. What should the second take?

<details class="answer">
<summary>Then check</summary>

The 2 coins opposite the one that was taken. Two rows of 2 are left, and from now on the second player copies each move.

</details>

{{trace: PRB-04/circle.trace.md}}

The second player: after any first move they can leave two equal rows.

Play one game. The first player takes 1 coin, and a row of 5 is left. The second player takes the middle coin, which leaves 2 and 2. If the first player had taken 2 coins, a row of 4 would be left. Then the second player takes the middle two, which leaves 1 and 1. In both cases the copying can begin.

### The precise version

After the first move the ring is a row of `n - t` coins. The second player takes a central block of the same parity as `n - t`, of size 1 or 2, leaving two equal rows.

{{code: PRB-04/circle.teach.cpp region=solve}}

Rules to remember:

1. **Look for a symmetry** of the board.
2. **Check the reply is always legal.**
3. **Handle small boards** where the first move takes all.
4. **Parity of the block** must match the row.

### Why it works

**In one breath.** If every move of yours has a twin, I make the last move.

**In more detail.** After the second move the position is two rows of equal length that do not touch. The moves in one row are unaffected by the other. Whatever the first player does in one row, the same move is available in the other row, because the rows started equal and every earlier move was copied. So the second player is never the one without a move, and takes the last coin. For `k = 1` every turn removes exactly one coin, so the winner is decided by the parity of `n`.

**Check on the tiny example.** `n = 6`, `k = 2`: not `6 ≤ 2`, `k ≠ 1`, so Second. ✓

### What it costs

`O(1)`. The game search used to check it grows like `2^n`.

### Example problem E1: table

> **Problem.** Decide the winner for `n` coins in a ring, taking 1 to `k` neighbours.
>
> Limits: Tests use `n ≤ 12`, `k ≤ 5`.
>
> Example: `n ≤ k` gives First.

**Plan.** Three cases.

**Testing.** Compared with a search over all subsets of remaining coins.

**Contest version.**

{{code: PRB-04/circle.contest.cpp region=snippet}}

### Strategy stealing

In games where an extra move never hurts and draws are impossible, the second player cannot have a winning strategy: the first player makes any move and then follows that strategy. The argument proves who wins without saying how. Hex and Chomp are the classic cases.

### Pairing on a board

If the cells can be split into pairs so that each winning line contains a whole pair, answering in the partner cell stops every line.

### Centre symmetry

On a symmetric board the first player takes the centre and then mirrors.

### Verify with search

Always test the claimed rule against a full search for small sizes.

### Worked example: a game without draws

Six points on a sheet, no three in a line. Two players take turns to join two points, one in red and one in blue. Whoever first closes a triangle in his own colour **wins**. Can the game end in a draw?

No. Look at the finished picture with all 15 lines. Take one point. Five lines leave it, so at least three have the same colour, say red. They lead to `A`, `B` and `C`. If one of the lines between these three is red, it closes a red triangle. If none is, `A`, `B`, `C` form a blue one. So with six points there is **always** a triangle in one colour.

Now strategy stealing applies: no draw is possible, and an extra line never hurts. So the first player has a winning strategy, although the argument does not show a single move of it.

With five points a draw is possible: colour the pentagon red and the star inside blue. Neither contains a triangle.

The statement "in every large enough structure some order appears" is the subject of **Ramsey theory**. A sister of it with numbers: colour `1, 2, 3, 4, 5` red or blue. There are always `x + y = z` in one colour, where `x = y` is allowed. Try to avoid it: 1 red, so 2 blue, so 4 red (`2 + 2`), so 3 blue (`1 + 3 = 4`), and 5 is stuck: `1 + 4` is red and `2 + 3` is blue. For the numbers up to 4 it works. This is **Schur's theorem** for two colours.

In contests such a result has a practical side. If a statement asks "find such a triple" and gives large `n`, perhaps a small part of the input already guarantees one. Then brute force on the first six points is a complete solution.

### Worked example: dominoes on a board

Two players place dominoes on a board of `m x n` squares, without overlap. Whoever cannot place one loses.

- **Both sides even:** the second player answers every domino with its image under a half turn about the centre. The image never overlaps the domino itself, since the centre lies on a grid crossing. So the second player always has an answer and wins.
- **One side even, one odd:** the centre lies in the middle of an edge between two squares. The first player puts a domino exactly there and from then on answers with the image. So the first player wins.
- **Both odd:** the centre is a square. No domino is its own image, and the copy can collide with the original. The trick fails, and one has to compute.

So the first question with symmetry is: **what lies at the centre?** And the second: can a move get in the way of its own copy?

### Where the picture breaks

> [!picture] Where the table differs
> The ring is perfectly symmetric.
>
> | The picture says | What to remember |
> |---|---|
> | coins of different value | mirroring equalises only |
> | last coin loses | the copy strategy backfires |
> | a fixed centre piece | breaks the pairing |
> | different moves per player | no twin move |

### Mistakes and misconceptions

> [!watch] Mirroring a move that touches its own mirror image
> In a row of six coins the first player takes the two in the middle. The mirror image is the same two coins, and they are gone. Mirroring works only if a move and its image never overlap. Remove the centre first, or show that nobody can take it.

> [!watch] Forgetting that everything can be taken at once
> With three coins and up to three per move, the first player clears the ring and wins. The mirror argument needs a remaining row. So handle `n ≤ k` first, and only then say "the second player wins".

> [!watch] Overlooking `k = 1`
> If only single coins may be taken, nothing can be decided: with 5 coins the first player takes the last one. The second player cannot take "one or two from the middle" to make the rows equal. For `k = 1` only the parity of `n` counts.

> [!watch] Expecting a move from strategy stealing
> The argument shows that the first player **can** win, by contradiction. It never says how. If the statement wants the winning first move, you need another method, for example a search or a pattern for small sizes.

> [!watch] Stealing where an extra move can hurt
> The argument uses a first move that costs nothing: "make any move, then play like the second player". In a game where every move weakens you, such as taking from a single heap under the rule "the last one loses", that is not true. Check that an extra move never harms.

> [!watch] Mirroring when the last one loses
> Two equal rows of one coin each: the opponent takes one, you copy and take the last. Under the normal rule you win, under the reversed rule you lose. Mirroring makes you move last. For the reversed rule you must break the symmetry near the end.

> [!watch] Trusting a symmetry without a test
> "The second player always mirrors" sounds right for coins in a ring, and yet it fails for `n ≤ k` and for `k = 1`. A search over all positions up to `n = 12` takes minutes to write and shows both exceptions. Do it before you submit.

### Check yourself

**1. Predict.** n=3, k=3.

<details class="answer">
<summary>Take all</summary>

The first player: all three coins can be taken at once.

</details>

**2. True or false.** Strategy stealing gives an explicit winning line.

<details class="answer">
<summary>Existence</summary>

False. The proof assumes that the second player could win and finds a contradiction. It never names a move.

</details>

**3. Find the bug.** Second wins for all n above 1.

<details class="answer">
<summary>Cases</summary>

For `n ≤ k` the first player takes everything. Also, for `k = 1` the parity of `n` decides.

</details>

**4. What changes if....** the coins are in a row?

<details class="answer">
<summary>Centre</summary>

Then the first player takes the middle, one or two coins to fit the parity, and mirrors from there.

</details>

**5. Compute by hand.** n=5, k=1.

<details class="answer">
<summary>Parity</summary>

The first player. Each move takes one coin, and 5 is odd, so the first player also takes the last.

</details>

**6. Explain it back.** Why is the reply legal?

<details class="answer">
<summary>Untouched twin</summary>

Both rows are equal before the opponent's move. So whatever was taken in one is still there in the other.

</details>

**7. Cost.** n=10^18?

<details class="answer">
<summary>Cases</summary>

Constant: two comparisons, `n ≤ k` and `k = 1` with the parity.

</details>

### Worked example: seven coins

Number the ring 0 to 6 and let the first player take coin 0. Six coins remain in a row, 1 to 6. The second player takes the two middle ones, 3 and 4, leaving rows `1 2` and `5 6`. Now suppose the first player takes coin 2; the second takes coin 5, the mirror image. Coins 1 and 6 remain, separate. The first takes one and the second takes the last. If instead the first player takes both 1 and 2, the second takes 5 and 6 and wins at once.

If the first move takes two coins, say 0 and 1, five coins remain, 2 to 6, and the second player takes the single middle coin 4. The rows `2 3` and `5 6` are equal again. The parity rule is visible here: an even row needs a middle block of size 2 and an odd row one of size 1.

### Worked example: Chomp

A chocolate bar of squares has a poisoned corner. A move picks a square and eats it with everything above and to the right. Whoever eats the poison loses. On any bar bigger than one square the first player wins. Suppose the second player had a winning reply to everything. Let the first player eat only the far corner square. Whatever reply wins against that could have been played as the very first move, since it also removes the far corner. So the first player could have used it, a contradiction. Nobody knows the winning first move for large bars.

### Worked example: a strip

Two players place marks on a long strip, and a player wins by owning both cells of a marked pair `(2i, 2i+1)`. The second player answers every move in the partner cell, so the first never completes a pair. The same idea defends against five in a row on a large board: choose pairs of cells so that every line of nine contains a whole pair, and answer in the partner. The defender does not need to calculate anything.

### How to find such a strategy

Solve tiny cases by search and print who wins for each size. A column that says Second for every large size suggests symmetry; one that says First suggests taking the centre and then mirroring. Then ask what the mirror map is: rotation by half a turn, reflection, or a fixed partner list. Finally prove two facts: the partner move is always legal when the opponent's move was, and the position stays symmetric afterwards. The most common gap is a move that touches both a cell and its own partner, which cannot be copied. In the ring this is why the first reply must break the symmetry into two separate rows: on the full ring a move lying across the mirror line has no twin.

### When symmetry fails

Small changes destroy it. If the last coin loses, copying makes you take the last one. If a player may skip a turn once, the twin argument must track the skip. In each case go back to the search, look at the new table of winners and find a different pattern. A strategy argument is only as good as the rules it was made for.

### In a contest

Problems solved by pairing usually have enormous limits and a one-line answer, which is the clue. If `n` goes to `10^18` and the output is just a winner, look for parity, a small modulus or a mirror. Write the search for tiny sizes first and let it print a grid of winners; the pattern is normally visible within a minute.

When the pattern is found, state the winning reply in words and try to break it by hand: choose the move that straddles the centre, the move that takes the largest block, the move on the smallest board. A reply rule that survives those three is nearly always right. If the problem is interactive and asks you to play, the pairing is also the program: keep the partner map and answer each move with its partner, after handling your opening move.

Stealing arguments decide the winner but cannot play. If a statement asks for the actual first move, stealing is not enough, and the search or a genuine construction is needed. Before using the argument, check both conditions: no draws, and an extra mark or move never harms its owner.

### Change one thing

Coins in a row instead of a ring, `k = 2`. Predict. The first player takes the middle one or two and mirrors, so First for every `n ≥ 1`.

### Variants and extensions

- **In a row.** With coins in a row, take the middle and then copy each move on the other side ([[GAM-01.05]]).
- **Chomp.** The first player wins on every board larger than 1 × 1. The proof steals a strategy and does not tell the winning move.
- **Pairs of cells.** Tile the grid with dominoes. Whenever the opponent enters one half, step onto the other.
- **Mirror at the centre.** On a board with a centre, take it and answer each move at the opposite place. It fails if one move can block its own mirror image.

### What to practise next

- Play seven coins on paper.
- Code the cases and the search.
- Then take the practice pack.

### Quick recap

- Find twins.
- Reply in the partner.
- Steal to prove existence.
- Check small cases.
