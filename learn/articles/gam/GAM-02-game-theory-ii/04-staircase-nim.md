---
id: GAM-02.04
title: "Staircase Nim"
level: L5
hard: false
prereqs: [GAM-02.03]
cues: ["staircase Nim"]
---

> [!story]
> Counters are scattered across stairs numbered 1,2,...,n, with a floor at level zero. A move takes any positive number of counters from one stair and places them on the stair immediately below. Counters reaching the floor are removed. The player who cannot move loses. It resembles Nim, but moves can increase another pile. Surprisingly, only the odd-numbered stairs determine the outcome.

### The picture

> [!picture]
> Imagine red and blue stair treads alternating up a staircase. Count counters on the red treads, corresponding to odd-numbered stairs. A move from a red tread decreases its counted pile and sends counters to an ignored blue tread. A move from a blue tread increases one counted red pile. The combined xor of red piles changes after every move.
>
> | In the situation | In the method |
> |---|---|
> | Red odd-numbered tread | Relevant Nim pile |
> | Blue even-numbered tread | Ignored in computed nimber |
> | Moving down one stair | Legal transfer |
> | Counters reaching floor zero | Removed counters |

![The xor of counters on odd-numbered stairs is the Grundy number of staircase Nim.](img/04.svg)

### The idea in plain words

In staircase Nim, counters do not disappear on every turn. A move shifts them down one level, except from stair one to the floor, where they disappear. Nevertheless, the game is finite. The total of each counter's stair number decreases by the number moved every time.

The winning theorem says to compute the xor of piles on odd-numbered stairs: stairs 1,3,5 and so on. If that xor is zero, the position is losing. Otherwise a winning move changes an odd stair's pile just as in ordinary Nim.

What happens when the opponent moves a pile from an even stair? Those counters move to the preceding odd stair, increasing its counted pile. An increase of one Nim-like component still changes the xor. A player can respond by finding a legal decrease on an odd stair to restore zero.

The same reasoning proves more than a winning-losing test: the Grundy number of the whole staircase position equals the xor of its odd stairs.

### A tiny example by hand

Use five stairs with counts [3,4,6,2,5] from stair one upwards.

The relevant counts are 3,6,5. Their xor is 3 XOR 6 XOR 5 = 0, so this is a losing position.

| Stair | 1 | 2 | 3 | 4 | 5 |
|---|---:|---:|---:|---:|---:|
| Counters | 3 | 4 | 6 | 2 | 5 |
| Counted in xor? | yes | no | yes | no | yes |

Suppose the opponent moves two counters from stair four to stair three. Stair four becomes empty, and stair three grows from six to eight. The updated counts are [3,4,8,0,5]. Their odd-stair xor is 3 XOR 8 XOR 5 = 14.

The current player can choose odd stair three because 8 XOR 14 = 6, which is smaller than eight. Move two counters down from stair three to stair two. The resulting state is [3,6,6,0,5]. The odd counts return to [3,6,5], whose xor is zero.

The move did not restore the entire original position. The counts on even stairs changed. It restored the quantity that determines the game result.

> [!pause] If all odd stairs are empty but an even stair contains counters, is the state necessarily terminal?

No. A player can move counters down from an even stair, increasing an odd stair's count. The state is losing because its odd xor is zero, even though moves exist.

### The precise version

Let ai be the number of counters on stair i for 1<=i<=n. The floor is numbered zero and counters reaching it leave the game. A legal move selects i with ai>0 and transfers a positive integer t<=ai counters down from i to i-1.

For i=1, reduce a1 by t and discard the moved counters. For i>1, reduce ai by t and increase a(i-1) by t.

Define X=a1 XOR a3 XOR a5 XOR ... over odd-numbered stairs. The staircase position has Grundy number X.

If X is nonzero, apply the ordinary Nim reduction strategy to the odd-stair counts. Choose an odd stair i such that target=ai XOR X is smaller than ai. Move ai-target counters down one stair. This is legal and changes the odd xor to zero. If X is zero, no winning move exists under normal play.

The reference code stores the stair counts in a zero-based vector. Consequently stair one is array index zero, stair three is index two and so on. We scan even array indices to obtain odd one-based stair numbers.

### Why the game is finite

Define the potential P as the sum over all stairs of i*ai. Every counter on stair i contributes i units. Moving t counters from stair i to stair i-1 decreases the potential by t, including the move from stair one to the floor.

The potential is a nonnegative integer and every legal move strictly decreases it. Therefore no sequence of legal moves can continue forever. The graph of reachable positions is acyclic, so the normal-play Grundy reasoning applies.

For a concrete input with huge counts, the potential need not fit in an implementation's integer type if multiplied by large stair indices. We use it as a mathematical proof of termination. The algorithm itself computes only the xor and, when required, the number of counters to move.

### Why the odd-stair xor is the Grundy number

Prove the claim by induction on P.

At the terminal position, every stair is empty. The xor of odd stairs is zero and the mex of no successors is zero, as required.

Assume the formula holds for every legal successor of a current position. Let its odd-stair xor be X.

First show that no legal move preserves X. If the move starts at an odd stair i, the count on i changes to ai-t. Its destination is an even stair or the floor, which is not counted. Thus exactly one counted value changes from ai to ai-t, two distinct values.

If the move starts at an even stair i, that stair is ignored, while destination i-1 is odd. Its count changes from a(i-1) to a(i-1)+t. Again exactly one counted value changes to a distinct number.

In either case, replacing a counted value A by B changes xor by A XOR B, which is nonzero because A!=B. Hence the successor's odd xor is not X. By induction no successor has Grundy number X.

Next take any nonnegative integer Y < X. Let the most significant differing bit of X and Y be b. At that bit X has one and Y has zero. Some odd stair pile ai has bit one at b, because the xor of all odd piles has bit one there.

Set target=ai XOR X XOR Y. Higher bits are unchanged, while bit b changes from one to zero. Therefore target < ai. We can move ai-target counters from odd stair i down to its even predecessor or the floor. Only the chosen odd pile changes its counted value.

The new odd xor is X XOR ai XOR target = Y. By the induction hypothesis, this legal successor has Grundy number Y. Every integer smaller than X is therefore available, and X itself is unavailable. The mex is exactly X.

This proves the formula for the current position and completes the induction over the decreasing potential. The proof handles even-stair moves, which may increase a counted pile, without requiring those moves to look like ordinary Nim removals.

### What it costs

Computing the odd-stair xor examines roughly half the vector entries. The runtime is O(n) and auxiliary storage is O(1). Finding a winning move scans the same indices for a smaller target, also O(n).

The code uses an unsigned 64-bit type for counter counts and xor values. The target calculation uses bitwise xor, and subtraction is performed only after checking target < ai. This avoids unsigned underflow.

Under constraints where the total number of counters across all stairs is at most 10^18, moving counters down cannot overflow a 64-bit unsigned individual pile. If there is no bound on their combined count, check arithmetic carefully before simulating a move that adds to a preceding stair. The winner calculation itself only uses xor.

The apparent state space is large. Counters may move down the staircase one unit at a time, so even a small number of stairs with enormous counts can allow extremely long plays. The xor formula avoids simulating that sequence and gives the optimal result directly.

### C++20 code

{{code: GAM-02/grundy.hpp region=staircase}}

stair_value loops over array indices zero, two, four and so on. These are the odd stairs under the one-based stair numbering in the problem.

stair_move calculates the xor first. If it is zero, return an absent index. Otherwise examine the counted piles until a smaller target exists. Return the chosen zero-based index and number of counters to move, given by a[i]-target.

The function returns the move rather than mutating a. A caller can apply it by reducing a[i] and, if i>0, increasing a[i-1]. For an output format using one-based stair labels, print i+1.

{{code: GAM-02/grundy.hpp region=sums}}

The ordinary Nim-equivalent sum method uses the same target-number idea for arbitrary Grundy components. Here the relevant components are odd-stair pile counts, and every smaller target can be achieved directly by moving counters down from that stair.

### Example problem E1

A game begins with a staircase of n steps and an initial number of pebbles on each. Both players can move any positive number of pebbles down exactly one step, and pebbles leaving the bottom are discarded. Determine the winner and, if requested, one winning move.

Read the counts in order from the lowest playable stair upwards. XOR indices 0,2,4 and so on. If the xor is zero, output that the second player wins with optimal play. Otherwise the first player can choose a counted pile with a smaller target using stair_move.

Consider counts [2,7,5,0]. The odd-stair xor is 2 XOR 5 = 7. At stair three, target=5 XOR 7=2. Move three pebbles down to stair two. The new counts are [2,10,2,0], with odd xor 2 XOR 2=0.

Now suppose the opponent moves one pebble from stair two to stair one. The counts become [3,9,2,0]. The xor is 3 XOR 2=1. Choose stair one, where target=3 XOR 1=2. Remove one pebble to the floor. The xor returns to zero.

Test a position containing one pebble on stair two and none elsewhere. Its odd xor is zero, so the first player loses. The only move sends the pebble to stair one. The opponent then moves it to the floor and makes the last move. The parity of the stair index determines whether this solitary token produces a winning or losing state.

### Adapting the idea carefully

Other staircase-like games may allow a counter to jump multiple stairs, or move different numbers of counters from several steps at once. These rules can change two counted piles or permit moves that preserve the proposed xor. The proof must be reconsidered.

For a single counter that moves exactly one stair down each turn, values alternate between zero and one according to the parity of its current stair. When counters on one stair may move together, we need the stronger xor argument because the amount moved can be larger than one.

If a modified game allows moves in both upward and downward directions, the weighted potential may no longer decrease. Draws or infinite sequences can occur. A finite normal-play result requires a separate termination argument.

The modelling habit is to identify a candidate value, then verify both mex properties: every move changes it, and every smaller value is achievable by some move. The odd-stair xor satisfies these conditions for the precise staircase rules.



### Where the picture breaks

The red-tread picture ignores even stairs only in the Grundy computation. They still contain playable counters and can increase an odd pile when moved downward. Changing the move rule, such as allowing jumps across two stairs, can invalidate the odd-xor proof.

### Mistakes and misconceptions

> [!watch] Counting the even stairs
> Put one pebble on stair one and nothing else. You move it to the floor and win. The XOR of the even stairs is 0, which says "lost". Only the stairs 1, 3, 5 … count, because from there a stone leaves the counted places.

> [!watch] Confusing one-based stairs with zero-based indices
> Odd stair numbers are vector indices 0,2,4,... in this representation.

> [!watch] Xoring every stair
> There is one single counter, on stair 2. The XOR of all piles is 1, "won". But you must move it to stair 1, and the opponent moves it to the ground and wins. A move from an even stair can always be answered in this way. Take the XOR of the **odd** stairs only.

> [!watch] Thinking that a move from an even stair does not matter
> In the example the opponent moves two stones from stair 4 to stair 3. The pile there grows from 6 to 8, and the XOR is no longer 0. You must answer: move the same two stones on from stair 3 to stair 2.

> [!watch] Trying to restore the complete position
> After your answer the two stones lie on stair 2, not on stair 4. That is fine. Only the XOR of the odd stairs must be 0 again. If you look for a move that brings the whole picture back, you find none.

> [!watch] Moving stones upwards
> Every legal move brings stones closer to the floor, so the sum of "stones times stair" falls and the game ends. If you allow upward moves, a player can always undo the last one, and the theorem no longer holds. Read the direction in the statement.

> [!watch] Moving no stone at all
> A move of 0 stones would pass the turn. From a lost position you could then hand the loss to the opponent for ever. The rule needs at least one stone; start your loop at 1.

### Check yourself

Which one-based stairs contribute to the xor?

<details class="answer">
<summary>Alternate from stair one.</summary>

1, 3, 5 and so on, counted from 1 at the bottom.

</details>

What is the value of a single counter on stair four?

<details class="answer">
<summary>Check the stair parity.</summary>

Zero. Stair four is even. Each move of the counter can be answered by moving it one step further, down to the ground.

</details>

Why does any legal move change exactly one counted pile?

<details class="answer">
<summary>Adjacent stairs have opposite parity.</summary>

A move goes from one stair to the next, so exactly one of the two is odd. That pile gets smaller or larger.

</details>

For odd counts [4,7], what is the xor?

<details class="answer">
<summary>4 XOR 7.</summary>

Three: `100 XOR 111 = 011`.

</details>

Which pile can change to make the preceding xor zero?

<details class="answer">
<summary>Try target=gi XOR 3.</summary>

The 7 can become 4, since `7 XOR 3 = 4`. So move three stones down from there.

</details>

Why is every smaller target nimber achievable?

<details class="answer">
<summary>Use the highest differing bit and an odd pile.</summary>

Take an odd pile that has the highest differing bit, and move as many counters down as you need. The even stair below does not count.

</details>

### Change one thing

Change the game so every move must transfer exactly one counter. Moving a counter from stair i decreases the weighted potential by exactly one, so the total number of turns equals that initial potential. The winner can then be determined by its parity. Odd-stair xor is no longer the appropriate general Grundy formula.

### Variants and extensions

A staircase variant may specify a fixed number of steps, prohibiting some transfers or allowing jumps. Derive its state transitions and use a small brute-force Grundy table to test any proposed pattern before proving it. For ordinary staircase Nim, the xor of odd stairs gives the full theorem.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: GAM-02/04.trace.md}}

### Quick recap

Transfers strictly decrease a weighted stair potential. Every move changes exactly one odd pile, and every smaller target xor can be achieved by reducing an odd pile. Therefore the Grundy number equals xor of the odd-numbered stair counts.
