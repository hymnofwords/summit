---
id: DP-03.02
title: "Games on an interval"
level: L4
hard: false
prereqs: [DP-03.01]
cues: ["two players take from the ends", "optimal play", "both players play optimally", "difference of scores", "zero-sum game on a row", "take from left or right", "minimax on intervals", "score difference dp", "first player wins if difference is non-negative", "game on an array"]
---

> [!story] The card tray
> Five cards lie in a row on a tray, showing 3, 9, 1, 2 and 7. Ana and Boris take turns, Ana first. On a turn you take one card from the left end or the right end, **or** two neighbouring cards from the same end. Each player keeps the cards they take and wants the biggest own total. What is Ana's total minus Boris's total if both play as well as they can?
>
> A rule like "grab the biggest card" feels natural, but a big card can sit right behind a small one, and taking the small one hands the big one to the opponent.

A game played on the ends of a row is an interval problem: after any number of moves, what remains is always **one stretch** `l..r` of the original row. The game state is the stretch, and the table `dp[l][r]` of section 01 describes the game on it.

### The picture: two people dismantling a shelf

> [!picture] A shelf taken apart from its ends
> A shelf of books stands against a wall. Two people alternately take books from the left end or the right end. At any moment the books still on the shelf form one contiguous block, and a person who has to move looks at the block, picks a move, and then the *other* person faces a smaller block.
>
> | On the shelf | In the program |
> |---|---|
> | the books still on the shelf | the stretch `l..r` |
> | the person to move | "the mover" (it changes every turn, so it is not stored) |
> | what the mover can gain over the other from here | `lead[l][r]` |
> | taking a book of value `v` and then the other moves on the smaller shelf | `v - lead[smaller shelf]` |
> | an empty shelf | `lead = 0` |

![Five cards 3, 9, 1, 2, 7. The first player takes the two left cards 3 and 9, worth 12, and the cards 1, 2, 7 are left. The other player then leads by 8 on those, so the first player leads by 12 minus 8, which is 4.](img/tray.svg)

### The idea in plain words

**Store a difference, not two totals.** The value of a position is *the mover's total minus the other player's total*, counting only the cards still on the tray. It is the same kind of number for both players, so one table serves both.

**Taking a card and passing the move.** If the mover takes cards worth `v` and leaves the stretch `s`, the other player now moves on `s` and can get `lead[s]` more than the mover from there. Seen by the first mover, that is `v - lead[s]`.

**The mover picks the best option.** `lead[l][r]` is the maximum of `v - lead[leftover]` over all legal moves. Both players do this, so playing "as well as they can" is built into the table.

**Fill by length.** The leftover stretch is shorter, so lengths in increasing order work, exactly as in section 01.

### A tiny example by hand

Cards 3, 9, 1, 2, 7. There are 15 stretches.

> [!pause] Before the table: predict
> On the two cards `3 9`, the mover can take both for 12. What is the lead of the mover on `3 9 1`? Consider taking `3` and consider taking `1`.

{{trace: DP-03/tray.trace.md}}

On `3 9 1`, taking `3` leaves `9 1`, where the other player leads by 10, so the lead is `3 - 10 = -7`. Taking `3 9` leaves `1`, with lead `1`, so the lead is `12 - 1 = 11`. The best is 11. For the whole tray the mover's best is 4, reached by taking the two left cards `3 9` (value 12) and leaving `1 2 7`, where the other player leads by 8. The 22 cards in total split into 13 for Ana and 9 for Boris.

### The precise version

**The lead of the first player, with moves "one or two cards from either end".**
1. For an empty stretch, `lead = 0`.
2. For `len = 1, 2, ..., n`, for every stretch `l..r`:
   - one card from the left: `a[l] - lead[l + 1][r]`;
   - one card from the right: `a[r] - lead[l][r - 1]`;
   - when `len ≥ 2`, two cards from the left: `a[l] + a[l + 1] - lead[l + 2][r]`;
   - when `len ≥ 2`, two cards from the right: `a[r] + a[r - 1] - lead[l][r - 2]`;
   - `lead[l][r]` is the largest of these.
3. The answer is `lead[0][n - 1]`. If the sum of all cards is `S`, the first player gets `(S + lead) / 2`.

{{code: DP-03/tray.teach.cpp region=solve}}

Rules to remember:

1. **The sign flips.** The other player's lead is *subtracted*, because it is a lead for them.
2. **Empty stretches are worth 0.** The helper `after` returns 0 for any stretch with `l > r`.
3. **A move that is not legal is not tried.** Two cards need two cards on the tray.
4. **Total from difference.** The first player's total is `(S + lead) / 2` and the second's is `(S - lead) / 2`. The two have the same parity as `S`.

### Why it works

**In one breath.** Whatever the mover does, the other player then faces the same kind of question on a smaller stretch, and whatever the other player can lead by there is lost by the mover.

**Proof.** By induction on the number of cards `m` left, we show `lead[l][r]` is the best final difference (mover minus other) that the mover can force from the stretch `l..r`, whatever the other player does.

- *Base case.* With no cards the difference is 0.
- *Step.* Take a stretch of `m ≥ 1` cards. Fix a legal move for the mover that takes cards worth `v` and leaves a stretch `s` of fewer cards. From there, by the induction hypothesis, the other player can force a final difference of `lead[s]` in their own favour but no more, and the mover can hold it to that. So after this move the mover can force exactly `v - lead[s]`. The mover chooses the move that gives the largest of these. ∎

**Why a difference is enough.** The game is zero-sum: every card goes to exactly one of the two players. Maximising own total is the same as maximising own minus the other's, because the sum of the two totals is fixed.

**Check on the tiny example.** The trace has `lead = 4`, and `(22 + 4)/2 = 13` and `(22 - 4)/2 = 9`. The two numbers are whole, as parity requires. ✓

### What it costs

`O(n²)` stretches, each with at most four options, so `O(n²)` time and `O(n²)` memory. With cards up to `10^9` and `n` up to a few thousand, the sums fit in `long long`. If the move set has `k` options, the time is `O(n² k)`.

### Example problem E1: the tray

> **Problem.** A row of `n` cards has integer values (possibly negative). Two players alternate, the first moving first. On a turn the mover takes one card from either end, or two neighbouring cards from the same end. Both players want to maximise their own total. Print the first player's total minus the second player's total.
>
> Limits: `1 ≤ n ≤ 3000`, `|a_i| ≤ 10^9`.
>
> Example: `3 9 1 2 7` gives 4. `-2 7` gives 9. `1 100 1` gives 100.

**Plan.** The table above.

The program was compared with a brute force that plays the whole game tree on the actual list of cards. The random inputs have 1 to 9 cards with values from -6 to 24. The hand-made inputs include one card `5` (5) and `-3` (-3), two equal cards `4 4` (8), `-2 7` (9), `1 100 1` (100), four equal cards (0), `1 2 3 4 5` (5), five zeros (0) and `9 1 1 1 1 9` (2).

**Cost.** `O(n²)` time and memory.

**Contest version.**

{{code: DP-03/tray.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the shelf stops helping
> The shelf pictures a game where each move removes books from an end and every book is worth something to the taker. Games on an interval have other forms.
>
> | The picture says | What to remember |
> |---|---|
> | the winner is who has the larger total | some problems only ask *who wins* (a yes/no) and then a boolean table is enough |
> | each book goes to one player | in a game where taken cards are also lost to both, the difference trick does not apply |
> | players take turns strictly | if a move can give a free extra turn, the sign does not always flip |
> | the position is the stretch | when moves also depend on a counter, such as the last move size, the state has more parts |
> | both play perfectly | it is a game of perfect information, with no luck |

### Mistakes and misconceptions

> [!watch] Always taking the biggest option
> A player who takes the move with the largest immediate gain is not always optimal. On the cards `15 16 12 18 1` the best lead is 6, and two players who both grab the biggest immediate gain end with a lead of 2.

> [!watch] Adding the other player's lead
> With `+ lead[...]` instead of `- lead[...]`, the program adds the lead of the opponent to the mover. On `3 9 1 2 7` it prints 22 instead of 4: it believes the mover also collects the opponent's cards.

> [!watch] Reading cells of the wrong length
> For two cards from the right the leftover is `l..r - 2`. Writing `l..r - 1` there makes the mover take two cards but lose only one from the tray. On `3 9 1 2 7` the program prints 6 instead of 4, and on random rows of up to 7 cards it is wrong in about half of the cases (987 of 2000).

> [!watch] Forgetting that some moves are illegal
> Taking two cards from a stretch of one card reads `a[l + 1]`, which is outside the stretch. Guard the two-card moves with `len ≥ 2`.

> [!watch] Splitting the total wrongly
> The first player's total is `(S + lead) / 2`, not `lead`. The difference is the lead; the totals need the sum.

> [!watch] Storing two tables
> A table for "the first player's best total" and one for "the second's" works, but needs the same sign care and doubles the code. The difference is shorter and has fewer chances for mistakes.

> [!watch] Starting the maximum at 0
> The mover may be forced into a bad move. On the cards `1 1 5 1 1` every move opens the 5, and the lead is -3. If the search begins with `best = 0`, no option is larger, and the program reports a draw. Start with the first legal move, or with minus infinity.

### Check yourself

**1. Predict.** Two cards `1 100`. What is the lead of the mover?

<details class="answer">
<summary>Which move is best?</summary>

101. Taking both cards at once beats taking the `100` alone (lead 99), and taking only `1` hands over the `100`.

</details>

**2. True or false.** If the lead of the first player is 0, the game is a draw.

<details class="answer">
<summary>What does 0 say about the totals?</summary>

True. A lead of 0 means that both end with the same total under best play, which is a draw by totals. A first player cannot do better than 0, and neither can the second.

</details>

**3. Find the bug.** A table has `best[l][r] = max(a[l] + best[l + 1][r], a[r] + best[l][r - 1])`. What does it compute?

<details class="answer">
<summary>Who takes the cards in the leftover stretch?</summary>

It adds the leftover's value to the mover's own, as if the mover also played the rest. It computes the sum of all cards (every card ends in `best`), not the lead.

</details>

**4. What changes if...** a player may also pass once per game?

<details class="answer">
<summary>Does the stretch say enough?</summary>

No. The state must say whether the pass is still available, for each player: `lead[l][r][passes left]`. The table gets a factor 4 for the combinations.

</details>

**5. Compute by hand.** The cards are `2 7 1 8`. What is the lead of the mover?

<details class="answer">
<summary>Use the table</summary>

0. Whatever the mover takes, the other player can answer so that the totals come out equal, for example `8` is answered by the pair `2 7`.

</details>

**6. Explain it back.** In three sentences, say why one table is enough for both players.

<details class="answer">
<summary>What does the number measure?</summary>

The number is always "mover minus other". After a move the roles swap, which turns the sign. Both players use the same rule on a smaller stretch, so one table serves both.

</details>

### Change one thing

Allow only one card per move, then the original rule. Predict first: does the answer for `3 9 1 2 7` rise or fall?

With one card per move the answer is 0; with one or two cards it is 4. A rule that gives the mover more options can only raise the mover's lead, and here it rises by 4. Output of `learn/work/DP-03/demos/v02.py`:

```text
cards [3, 9, 1, 2, 7] lead 4 greedy 4 wrongsign 22 onecard 0
```

The same file checks that the greedy rule disagrees with the table on 196 of 2000 random rows; the shortest disagreement it found is `15 16 12 18 1`, where the table gives 6 and the greedy rule 2.

### Variants and extensions

- **One card per move.** The classic version; the table has two options per stretch.
- **A "who wins" question.** The table of a boolean "mover wins" for games where positions are only won or lost.
- **Moves of a size** `k`**.** Up to `k` cards from an end, `O(n² k)`.
- **A game on a circle.** Doubling the row, as in section 04.
- **Bounds from both sides.** Games with a limit on the previous move add that limit to the state.

### What to practise next

- Fill the table for `2 7 1 8` by hand and compare with 0.
- Change the rule so the first player must take exactly two cards when possible.
- Continue with the next section: cutting problems.

### Quick recap

- After any number of moves on the ends, the cards left form one stretch `l..r`.
- Store the mover's total minus the other's.
- `lead[l][r] = max(value of move - lead[leftover])`; empty stretches are worth 0.
- Fill by increasing length. `O(n²)` states times the number of move kinds.
- The first player's total is `(S + lead) / 2`.
