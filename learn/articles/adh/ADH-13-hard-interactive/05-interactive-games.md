---
id: ADH-13.05
title: "Interactive games"
level: L8
hard: true
prereqs: [ADH-13.04]
cues: ["interactive games", "you may choose to move first", "respond to the judge move", "winning strategy interactive", "mirror strategy", "hidden moving target", "chase with queries", "keep an invariant"]
---

> [!story] The guest who changes rooms
> Five rooms stand in a row. A guest is in one of them. Each night you may knock on one door, and after that the guest **must** move to a neighbouring room. You never see the guest. Can you be sure of finding them, and in how few nights?

Knocking on doors 1 to 5 in turn looks thorough. It is not. A guest who starts in room 2 slips to room 1 just as you move on. The plan needs a reason, not luck.

Many interactive problems are games. The judge is a player. You may have to choose who starts, then answer every move. Or the judge hides something that reacts. Theory from [[GAM-01]] and [[GAM-02]] says who wins. Here you must **play it out**, move by move, without ever losing the position.

### The picture: shooing a mouse along a corridor

> [!picture] A mouse and a torch
> A mouse moves one cell each step in a corridor. Because it must move every time, its parity changes every time. A torch moved one cell each step keeps its parity too. So the torch can sweep it up, as long as their parities match.
>
> | In the corridor | In the problem |
> |---|---|
> | where the mouse may be | the set of possible rooms |
> | shining the torch | knocking on a door |
> | the mouse must move | the set shifts to neighbours |
> | sweep once | meets all mice of one parity |
> | sweep back | meets the others |

**Where the picture breaks.** A torch lights a small area. Your knock checks one room and tells you nothing about the others, apart from the fact that the guest is not there.

### The idea in plain words

Keep the **set of rooms the guest could be in**. A knock removes one room. Then everyone left moves, so the set spreads to neighbours. The schedule wins when the set is empty, whatever the guest did.

### A tiny example by hand

With 5 rooms the program knocks on doors 2, 3, 4, 4, 3, 2. Predict the set after the first night.

{{trace: ADH-13/hunter.trace.md}}

After the first knock, room 1 is gone from the set. It can only be reached from room 2, which was just checked. Six nights empty the set. The last table checks this schedule against an exhaustive search over every possible schedule, up to 14 rooms: it is always the shortest.

![A grid of rooms against nights. A question mark shows rooms still possible and a cross marks the door checked.](img/05.svg)

> [!pause] After night 3 the set is {2, 4}. Which door is checked on night 4, and why does one knock not finish it?
> <details class="answer">
> <summary>Look at both possible rooms</summary>
>
> Door 4. It removes room 4, but the guest in room 2 moves to 1 or 3.
>
> </details>

### Why it works

> [!why] One sentence
> Parity splits the guest's positions into two classes, and each sweep clears one class.

**Proof for n ≥ 3.** The guest moves one step each night, so `room - night` keeps its parity. In the first sweep, the door on night `t` is `t + 1`, for `t = 1` to `n - 2`. Suppose the guest has `room - night` odd. Then the gap "guest minus door" is even. On the first night it is at least -1, so, being even, at least 0. On the last night of the sweep it is at most 1, so at most 0. Each night it changes by 0 or -2. It cannot go from 0 or more to 0 or less without equalling 0, so the two meet. The return sweep from `n-1` down to 2 handles the other parity class in the same way.

**What this shows.** The schedule needs `2(n - 2)` knocks. It works against any guest, including an adaptive one, because it uses no replies until it finds the guest.

{{code: ADH-13/hunter.hpp region=schedule}}

{{code: ADH-13/hunter.teach.cpp region=solve}}

### The second picture: the shadow dancer

> [!picture] Answering every step with its mirror
> A dancer copies each of the other dancer's steps on the opposite side of a line. As long as the other can step, the shadow can too. So the shadow never runs out first.
>
> | On stage | In the game |
> |---|---|
> | the line down the middle | an axis of symmetry |
> | the leader's step | the opponent's move |
> | the mirrored step | your reply |
> | a symmetric stage | the invariant you keep |

**Where the picture breaks.** A dancer can always mirror. In a game the mirrored move may be illegal if the axis passes through a token. Check that case.

### Example problem E1: choose who starts

> **Problem (interactive).** Stones lie in `n ≤ 100` heaps. A turn removes any positive number of stones from one heap. Taking the last stone wins. First print `First` or `Second`. Then play: your move is `i k`, and the judge replies with its own move. Win every game.

The invariant is that after your move the **XOR** of the heap sizes is 0. A move from a XOR-zero position always breaks it, because one heap changes. A move from a non-zero position can restore it, by lowering a heap that holds the top bit of the XOR. That is the classic nim result.

{{code: ADH-13/game.teach.cpp region=solve}}

If the XOR starts non-zero, go first. If it starts zero, go second. Either way, after each of your moves the XOR is zero. The final position is all zeros, which you reach. The test played a random judge, checked every move for legality, and required the program to take the last stone.

**Read the judge's messages carefully.** When the game ends, the judge sends nothing more. A program that waits for one more move hangs. The loop above stops when the total is zero, so it never reads after the end.

### Example problem E2: coins in a ring

> **Problem.** `n ≥ 3` coins in a ring. A turn takes one coin, or two coins that touch. The last coin wins. You choose who starts.

Play second. After the first move, the coins form a line. Reply in the middle of that line, leaving two equal arcs. From then on, answer each move in one arc with the mirrored move in the other. The exhaustive table below confirms that the second player wins for every `n ≥ 3` up to 14.

{{trace: ADH-13/ring.trace.md}}

The first reply depends on parity. The line has `n - 1` or `n - 2` coins. If its length is odd, take the middle single coin. If even, take the middle two.

> [!pause] With n = 7, the opponent takes one coin. What is your first reply?
> <details class="answer">
> <summary>Six coins remain in a line</summary>
>
> Take the two middle coins, leaving two arcs of two.
>
> </details>

### The precise version

A strategy is a function from the whole history to your next move. To prove it wins:

1. **Invariant.** After every move of yours, some property `P` holds.
2. **Restore.** From any position after an opponent move from a `P` position, you have a legal move that gives `P` again.
3. **Terminal.** The winning position satisfies `P`, and the losing one cannot.
4. **Progress.** The game ends, for example because a count falls.

With hidden information, `P` describes the **set of possible worlds**, as in the room game.

### What it costs

Nim: `O(n)` per move, `O(n)` memory. The room schedule: `O(n)` knocks. Solving a game by exhaustive search costs about `2^n` states, which is why it served only to check.

### Example problem E3: two heaps

Heaps 4 and 4: go second and copy every move onto the other heap. It is the mirror strategy, and also the nim rule, since equal heaps have XOR 0.

### When no pattern comes to mind

Many games have small state spaces. Then compute, before the first move, whether each position wins. Keep a table. During play, move to any position marked as losing for the player to move. That move is your reply.

Take one heap where a turn removes 1, 3 or 4 stones, and the last stone wins. A position is **losing** when every move reaches a winning one. Work upwards. Zero is losing. From 1 you reach 0, so 1 wins. From 2 you reach only 1, so 2 is losing. From 3, 4, 5 and 6 some move reaches 0 or 2, so they win. From 7 you reach 6, 4 and 3, all winning, so 7 is losing. The pattern repeats every 7: the losing sizes leave remainder 0 or 2.

Read your role from the table. With 14 stones, `14 mod 7 = 0`, so go second. With 15, go first and take 1, leaving 14. Then answer each reply by moving back to remainder 0 or 2.

The table is a proof for those sizes and a hint for the rest. Print it for small sizes, look for the period, and then prove the period by the same upward argument.

Test your player against every opening move of the judge on small sizes.

### Where the picture breaks

> [!picture] Limits of mirroring
> | The story suggests | What is true |
> |---|---|
> | every board has a mirror | many positions have no symmetry |
> | the opponent cannot spoil it | a move on the axis breaks it |
> | a sweep always works | only when the guest **must** move |

If the guest may stay in place, the room schedule fails. A guest waiting in room 1 is never checked.

### Mistakes and misconceptions

> [!watch] Choosing who begins without computing
> With the heaps 4 and 4 the second player can copy every move and wins. If you say "I begin", you have already lost, whatever you do later. Compute the XOR of the heaps first: 0 means "let the other one begin".

> [!watch] Moving before you have read the answer
> The judge took 3 coins, but you compute your move from the old heap. Your move is then not allowed, or both programs wait for each other. Fixed order: print, flush, read, update the heaps, and only then think.

> [!watch] Reading after the end of the game
> After your last move the judge sends nothing more. If you still call `cin`, the program waits until the time runs out, and the verdict is a time limit although you have won. Test after each move whether the game is over.

> [!watch] Going through the rooms only once
> Knocking on 2, 3, 4 catches the guest only if they started with the right parity. In the other case they slip past you each night. The way back, 4, 3, 2, catches those. So you need both sweeps.

> [!watch] Including the rooms at the ends
> With 5 rooms you also knock on 1 and 5 and need 10 nights instead of 6. The guest leaves an end room only to its single neighbour, and that one is checked anyway. Sweep only from 2 to `n − 1`.

> [!watch] Mirroring a line with an odd number of coins
> For 7 coins the copy of the middle coin is the coin itself, so the plan "copy every move" has no answer to it. Take the middle one first. Then 3 coins lie on each side, and every move has a mirror image.

> [!watch] Testing only against a random opponent
> You win 1,000 games and lose the first one on the judge. A random player makes mistakes and hides yours. For heaps up to 5, compute by brute force who wins, and let your program play against perfect moves.

### Check yourself

**1.** Heaps 1, 2, 3: do you start?

<details class="answer">
<summary>XOR them</summary>

`1 ^ 2 ^ 3 = 0`, so let the other one begin.

</details>

**2.** True or false: the room schedule needs replies to choose doors.

<details class="answer">
<summary>Is it adaptive?</summary>

False. It is a fixed list that works for every behaviour of the guest.

</details>

**3.** How many nights for 100 rooms?

<details class="answer">
<summary>Two sweeps of the inner rooms</summary>

`2 · 98 = 196`: one sweep over the rooms 2 to 99, and one back.

</details>

**4.** Explain why a move from XOR zero breaks zero.

<details class="answer">
<summary>One heap changes</summary>

Changing exactly one number changes the XOR by the XOR of its old and new values, which is non-zero.

</details>

**5.** What if the player who takes the last stone loses?

<details class="answer">
<summary>Misere nim</summary>

Play as usual while some heap has 2 or more stones. When your move would leave only single stones, leave an odd number of them.

</details>

**6.** In the ring game with `n = 2`, who wins?

<details class="answer">
<summary>Both coins touch</summary>

The first player: both tokens are neighbours and can be taken together.

</details>

**7.** Why does an adaptive judge not beat the room schedule?

<details class="answer">
<summary>The schedule never depends on replies</summary>

The guest's choices are inside the set of possible rooms, and the set empties for every one of them.

</details>

### Variants and extensions

Change one thing: the rooms form a ring. Then parity no longer splits an odd ring, and one knock per night can fail. Another variant gives two searchers, which needs a new invariant. For harder games, sum Grundy values with [[GAM-02]] and reply to restore zero.

### Quick recap

- A game is won by an invariant you can restore.
- Hidden movement: keep the set of possible places.
- Choose first or second before the first move.
- Never read after the game is over.
