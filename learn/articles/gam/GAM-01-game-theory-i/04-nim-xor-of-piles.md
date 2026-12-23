---
id: GAM-01.04
title: "Nim (XOR of piles)"
level: L4
hard: false
prereqs: [GAM-01.03]
cues: ["Nim (XOR of piles)"]
---

> [!story]
> There are several piles of stones. On your turn you choose exactly one nonempty pile and remove any positive number of stones from it. The player unable to move loses. With three huge piles, a DP table of all size triples would be impossible. Nim has a much shorter mathematical solution using the bitwise XOR of the pile sizes. The rule is useful only because we can prove a move property for every position.

### The picture

> [!picture] Balance each binary column
> Write the pile sizes in binary, aligning their units bits. In each column, ask whether an even or odd number of piles have a one. XOR records the parity of all columns. A balanced arrangement has even parity in every column. One move can disturb balance, and from any disturbed arrangement a particular pile can be reduced to restore balance.
>
> | In the situation | In the method |
> |---|---|
> | binary column | bit position |
> | even one count | XOR bit zero |
> | balanced arrangement | nim-sum zero |
> | restoring balance | reduce one pile to make XOR zero |

![Piles 3,4,5 have XOR two; reducing the pile of three to one makes all XOR columns even.](img/04.svg)

### The idea in plain words

Compute the XOR of all pile sizes, called the nim-sum. Under normal-play Nim, a position with nim-sum zero is losing, and a position with nonzero nim-sum is winning. From a winning state, reduce one pile x to x XOR nim-sum, choosing a pile for which that new size is smaller. This makes the new nim-sum zero.

The rule requires exactly the Nim move contract: on each turn choose one heap and remove any positive number of stones, including the whole heap. The last move wins. Changing the legal removals or terminal outcome can change the theorem.

### A tiny example by hand

Piles are 3,4,5. In three bits:

| Pile | Binary |
|---:|---|
| 3 | 011 |
| 4 | 100 |
| 5 | 101 |
| XOR | 010 |

The nim-sum is two. Its highest set bit is bit one (value two). Pile three contains that bit. Replace pile three by 3 XOR 2 = 1. This removes two stones, a legal move. The resulting piles [1,4,5] have XOR 001 XOR 100 XOR 101 = 000.

> [!pause] Why can't the opponent keep the nim-sum at zero by changing a single pile?
> If one pile changes from x to a different y, the XOR changes by x XOR y, which is nonzero.

After the opponent moves, the nim-sum becomes nonzero. We can restore zero again with the prescribed rule. This leads to a winning strategy, once we establish that a smaller target pile always exists in any nonzero state.

### The precise version

Use unsigned integers for nonnegative pile sizes. Compute the XOR with an accumulator initially zero. If the result is zero, report that no guaranteed winning move exists under the normal-play theorem. If nonzero, try each pile. Set candidate=pile XOR sum. If candidate is strictly less than the old pile, reduce it to that candidate. Return the pile index and the new size, or convert to number removed if the statement asks for it.

{{code: GAM-01/game.hpp region=nim}}

The function returns {-1,0} for zero nim-sum. A winning move contains both an index and a new pile size. The number of stones removed is old size minus new size. Never confuse the returned new size with the removal amount.

For a small independent test, enumerate all legal moves and classify states recursively using the finite-game recurrence.

{{code: GAM-01/game.hpp region=take}}

The subtraction table works for one pile with a fixed removal set. An exhaustive multi-pile reference instead recursively considers each pile and every smaller replacement. The project stress suite compares the XOR winner classification against that brute procedure for small piles and checks the proposed move leads to zero XOR.

### Why it works

The theorem has two essential parts.

**Any legal move from XOR zero produces a nonzero XOR.** Let the old nim-sum be S=0. Change exactly one pile from x to y, with 0<=y<x. XORing away x and XORing in y changes the sum to S XOR x XOR y = x XOR y. Since x and y are different, this is nonzero. Thus no move connects two states of XOR zero.

**Every state of nonzero XOR has a legal move to XOR zero.** Let S be the nonzero nim-sum. Let b be the highest set bit of S. Since S is the XOR of all piles, an odd number of piles have bit b set. In particular at least one pile x has bit b set.

Set y=x XOR S. All bits higher than b are unchanged because S has no set bits above b. At bit b, x has one and y has zero. Lower bits may change arbitrarily, but the highest differing bit dominates every lower position. Consequently y<x. Both are unsigned nonnegative integers, so replacing x by y is a legal removal.

The new total XOR is S XOR x XOR y. Substitute y=x XOR S:

S XOR x XOR x XOR S = 0.

Thus at least one legal move restores zero. The code searches all piles for a candidate smaller than its current value; the highest-bit argument guarantees at least one will be found whenever S is nonzero.

The all-empty position has XOR zero and no legal move, so it is losing under normal play. Every legal move reduces the total number of stones, hence the game terminates. Induct on that total. A zero-XOR position has only nonzero-XOR successors, which are winning by induction, so it is losing. A nonzero-XOR position has a zero-XOR successor, losing by induction, so it is winning. This proves the classification.

It also proves a constructive strategy. Begin by moving to zero XOR. Each time the opponent changes one pile, their move disturbs the balance. Restore it with the same procedure. Since the game terminates and the opponent receives every zero-XOR state, they are eventually the player unable to move.

### What it costs

For n piles, XOR accumulation takes O(n) time and O(1) extra storage beyond the input. Searching for a winning move takes another O(n) scan. Each candidate calculation uses a small fixed number of machine-word operations.

Pile sizes can be large within the unsigned representation without changing the asymptotic algorithm. The XOR itself does not overflow in the arithmetic-addition sense. If input sizes exceed a machine word, use an exact multiword representation and apply XOR and comparison to those words. For ordinary contest constraints up to 10^18, unsigned 64-bit integers are adequate.

This avoids a state-product explosion. For three piles of sizes a,b,c, direct dynamic programming could require (a+1)(b+1)(c+1) positions and many transitions. Nim's proof replaces that enumeration by the parity invariant.

### Example problem E1: Find a legal winning move

Piles are [10,12,7]. Compute 10 XOR 12=6; 6 XOR 7=1. The nim-sum is one. Its highest set bit is the units bit. Piles ten and twelve are even; seven has the units bit set. Change seven to 7 XOR 1=6. Remove one stone.

The resulting piles are [10,12,6], with XOR 10 XOR 12 XOR 6 = 6 XOR 6 = 0. Suppose the opponent reduces twelve to eight. The new XOR is 10 XOR 8 XOR 6 = 2 XOR 6 = 4. Pile six contains the highest set bit of this XOR. Reducing six to 6 XOR 4=2 restores zero. This is how the strategy responds to legal opponent choices without predicting them in advance.

There can be multiple valid winning moves. If the problem asks for any, return the first pile satisfying the candidate-smaller test. If it asks for the minimum removed count or smallest index, evaluate the stated tie rule among all winning moves. There is exactly one target size for each pile that makes the complete XOR zero, because the other piles' XOR is fixed.

### Example problem E2: Why a nonzero target could be larger

Piles [1,4,6] have XOR 1 XOR 4 XOR 6 = 3. Trying pile one gives target 1 XOR 3 = 2. This would increase the pile, which is illegal. The formula by itself does not certify legality for an arbitrary pile. Try pile four: 4 XOR 3=7, also larger. Try pile six: 6 XOR 3=5, smaller, so that is the move.

Check that the resulting XOR is 1 XOR 4 XOR 5 = 0. The highest set bit of S=3 is bit one. Of the original piles, six is the one containing that bit. The highest-bit proof predicted precisely why at least one legal candidate works.

### Example problem E3: Equal paired piles

Piles [5,5,9,9] have XOR zero because any number XORed with itself is zero. The position is losing. There is also a direct pairing strategy for the second player. If the first player reduces one pile in an equal pair, reduce its partner to the same new size. All pairs are equal again after the reply.

This strategy is consistent with the XOR theorem but applies by a more concrete symmetry argument. It also suggests other games where no XOR formula is available but a pairing strategy may be proven, as in [[GAM-01.05]].

For contrast, piles [1,2,3] also have XOR zero, although no two piles are equal. Thus pairing equal piles is only a sufficient special pattern in Nim. The XOR theorem recognises more losing positions.

### Example problem E4: Changing last-move rules

If the player taking the last stone loses, the game is misere Nim. The ordinary all-empty terminal convention changes, and normal-play XOR zero no longer characterises every losing position. For example, a single pile of size one is winning under normal play and losing under misere play because the only move takes the last stone.

For misere Nim with every nonempty pile of size one, players remove one pile per move. An even number of such piles is winning for the player to move and an odd number is losing. In positions containing larger piles, the full misere strategy requires special handling to avoid leaving an even or odd collection of ones incorrectly as play approaches that phase. The normal-play helper in this lesson must not be used as a complete misere solver.

### Where the picture breaks

Balanced binary columns express the normal Nim rule, not a universal game balance. In a game that only permits removing certain amounts, the computed target might be smaller but unreachable by the allowed move. Misere play also changes terminal classification. Verify the mathematical game model before using XOR.

### Mistakes and misconceptions

> [!watch] Adding the pile sizes
> For 1, 2, 3 the sum is 6, but the position is lost, because `1 XOR 2 XOR 3 = 0`. The sum says nothing about who wins. XOR compares the binary digits: every digit must occur an even number of times.

> [!watch] Assuming a nonzero XOR gives a move on every pile
> The piles are 1, 2 and 7, and the XOR is 4. Pile 1 would have to become `1 XOR 4 = 5`, and pile 2 would become 6. Both would grow, and that is not allowed. Only `7 XOR 4 = 3` is smaller. Test `(a XOR S) < a` for each pile.

> [!watch] Printing the new size instead of the number taken
> From the pile 3 you go to 1. If the statement asks how many stones to take, the answer is 2. The formula `x XOR S` gives the size that **stays**. Print `x - (x XOR S)`.

> [!watch] Choosing an empty pile
> For the piles 0 and 5 the XOR is 5. The target for the empty pile would be `0 XOR 5 = 5`, which means adding stones. The test "target smaller than the pile" rejects it. Never leave out this test, not even for a pile that looks suitable.

> [!watch] Signed numbers for the highest bit
> `1 << 31` does not fit in a signed `int`, and negative numbers fill with ones when shifted to the right. For pile sizes up to 2^32 or 2^63 the search for the highest bit goes wrong. Use `unsigned` types, or test `(x ^ S) < x`, which needs no shift.

> [!watch] Using it when only a few stones may be taken
> If at most three may be taken, the pile 4 is lost: whatever you take, the opponent takes the rest. But its XOR is 4, "won". The theorem needs "any number from one pile". With a limit of three, use the remainders modulo 4 instead of the sizes.

> [!watch] Applying it when the last one loses
> For two piles of one stone each the XOR is 0: lost under normal play. Under the reversed rule you take one, the opponent must take the last, and you win. The two rules differ as soon as only piles of size 1 remain.

### Check yourself

What is the XOR of equal paired piles?

<details class="answer">
<summary>Cancel each pair</summary>

Zero. Equal numbers cancel each other digit by digit.

</details>

Why does changing one pile disturb a zero XOR?

<details class="answer">
<summary>Cancel old and add new</summary>

The XOR changes by `x XOR y`. This is 0 only for equal numbers, and a move always changes the pile.

</details>

For S nonzero, how choose a legal pile?

<details class="answer">
<summary>Highest set bit</summary>

Take a pile in which the highest bit of `S` is set. XOR with `S` switches this bit off, so the pile gets smaller.

</details>

What is the new size formula?

<details class="answer">
<summary>Restore balance</summary>

`x XOR S`, for a pile `x` where this is smaller than `x`.

</details>

What is time complexity for n piles?

<details class="answer">
<summary>Scan twice</summary>

`O(n)`: one pass for the XOR and one to find a suitable pile.

</details>

Does [1,2,3] have a winning normal-play move?

<details class="answer">
<summary>Compute XOR</summary>

No. `1 XOR 2 = 3`, and `3 XOR 3 = 0`, so the position is lost.

</details>

### Change one thing

Replace pile sizes [3,4,5] with [1,4,5]. Their XOR becomes zero, so the new position is losing under normal play. Any single legal removal gives the opponent a nonzero-XOR position.

### Variants and extensions

Sprague-Grundy theory assigns a nimber to a general finite impartial normal-play game state and combines independent components using XOR of those nimbers. That theorem extends Nim's invariant beyond heaps with arbitrary removal; study its proof and conditions in the next games topic.

Famous relatives of Nim, such as the games of Euclid, Wythoff and Moore, are collected in [[GAM-02.07]].

### Verified program outputs

The finished program printed these outputs. Each input is small enough to check by hand.

{{trace: GAM-01/04.trace.md}}

### Quick recap

Normal Nim is losing exactly at XOR zero. Every legal move from zero disturbs it. From nonzero XOR the highest set bit identifies a pile that can be reduced to restore zero.
