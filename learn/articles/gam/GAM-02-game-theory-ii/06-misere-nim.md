---
id: GAM-02.06
title: "Misère Nim"
level: L5
hard: false
prereqs: [GAM-02.05]
cues: ["misère Nim"]
---

> [!story]
> The player who removes the final stone wins in normal Nim. In misère Nim, the final stone is a trap: the player who makes that last move loses, or equivalently the player who starts their turn with no legal move wins. It is tempting to reverse every normal Nim winning and losing result. That gives incorrect answers as soon as a pile contains more than one stone.

### The picture

> [!picture]
> Imagine a race where collecting the last item incurs a penalty. While there are several large piles, players can use their ordinary Nim bookkeeping. Near the end, when only single-item piles will remain, every move removes one item. Now the parity of those remaining items determines who is forced to take the last one.
>
> | In the situation | In the method |
> |---|---|
> | Last-item penalty | Misère rule |
> | Large pile | Pile with at least two stones |
> | Endgame of singletons | All remaining piles have size zero or one |
> | Leave odd number of singletons | Force opponent to take the final stone |

![Misère Nim switches from xor reasoning to odd-singleton parity near the terminal phase.](img/06.svg)

### The idea in plain words

Normal Nim declares a player with no move the loser. The xor-zero rule classifies every position under that convention.

Misère Nim changes the terminal condition. A player with no legal move wins. If all nonempty heaps contain exactly one stone, the remaining game consists of a forced number of single-stone removals. Starting from an odd number of such heaps, the current player is forced to remove the last stone if both continue alternating. That player loses. Starting from an even positive number, the current player leaves odd many singletons to the opponent and wins.

If at least one heap has more than one stone, the winning-losing classification uses the normal Nim xor: nonzero is winning and zero is losing. However, obtaining a winning move requires care when exactly one large heap remains. Choose whether to reduce it to zero or to one according to the number of other singleton piles, so the opponent faces an odd number of singletons.

### A tiny example by hand

Consider piles [1,1,3]. There are two singleton piles and one large pile. The normal xor is 1 XOR 1 XOR 3 = 3, nonzero.

Under normal Nim, a winning move would reduce the size-three heap to zero. The remaining piles would be [1,1,0], an xor-zero position. Under misère play this would be a winning position for the opponent, because there are two singletons.

Instead reduce the size-three heap to one. The position becomes [1,1,1]. The opponent removes one, leaving two. You remove one, leaving one. The opponent must remove that last stone and loses.

| Situation | Correct misère action |
|---|---|
| Other singleton count = 2 (even) | Leave one in the large heap |
| Other singleton count = 1 (odd) | Empty the large heap |
| No large heaps | Remove one only when a winning move exists |

Try piles [1,3]. There is one existing singleton. Empty the size-three heap to leave a single stone. The opponent must take it and loses. If you reduced the large heap to one instead, there would be two singletons, and the opponent could win.

> [!pause] What is the outcome of an initially empty position?

The current player cannot make a move, so under this convention they win. There is no winning move to output because the game has already ended.

### The precise version

Let x be the xor of all heap sizes, b the number of heaps larger than one, and o the number of heaps of size exactly one.

If b=0, the current player wins if and only if o is even. This includes the empty position, where o=0 and the winner has no move.

If b>=1, the current player wins if and only if x is nonzero.

To obtain a winning move:

- If b=0 and o is positive and even, remove one singleton. If the position is empty, return no move.
- If b=1, reduce the only large heap to target one when o is even, or target zero when o is odd. The resulting singleton count is odd.
- If b>=2 and x!=0, take an ordinary Nim winning move by choosing a heap whose size XOR x is smaller than its current size. Reduce that heap to the target.
- If the position is losing, return no winning move.

All heap sizes are nonnegative. The code stores unsigned 64-bit counts and uses a zero-based heap index.

### Why the singleton rule works

When all nonempty heaps have size one, every legal move removes exactly one stone. The game will have exactly o turns. If o is odd, the first player makes turns 1,3,...,o and consequently makes the final move, losing. If o is even and positive, the second player makes the final move and loses. When o=0, the current player wins without moving.

Thus all-singleton positions are losing exactly when o is odd. Every move changes the parity, so no losing singleton position can move to a losing position.

### Why one large pile is winning

When exactly one pile has size greater than one, there is always a winning move. Choose that large pile and reduce it to either zero or one. Both are legal because its original size is at least two.

If o is odd, reducing it to zero leaves o singletons, an odd number. If o is even, reducing it to one leaves o+1 singletons, again odd. In either case the opponent faces a losing position by the singleton rule.

It also follows that the ordinary Nim xor cannot be zero in this case. The other piles are zero or one, whose xor is either zero or one. Xoring a number at least two with zero or one cannot produce zero because a higher set bit remains.

This proves the nonzero-xor classification for exactly one large heap, together with its special winning move.

### Why normal xor works with several large piles

Suppose at least two piles are larger than one and the current xor is zero. Any legal move changes exactly one heap to a different size. Therefore the xor becomes nonzero, as in ordinary Nim. At least one large heap remains because only one pile changed.

The successor is thus in the nonzero-xor class with one or more large heaps. We have shown that a successor with exactly one large heap is winning. The general classification can be proved by induction on the total remaining stones.

Conversely suppose at least two piles are larger than one and the current xor is nonzero. An ordinary Nim winning move exists that reduces a heap to make the xor zero. This move leaves at least one large pile. In fact it cannot leave exactly one large pile, because such a position always has nonzero xor as proved above. Hence the successor still has at least two large piles and xor zero.

By induction, those xor-zero positions are losing and the current nonzero-xor position is winning. The terminal and singleton cases supply the base, and each move reduces the total stone count.

Together the cases establish the complete classification. They explain why a normal winning strategy is safe as long as it retains the large-pile phase, and why the transition to all singletons must use the odd-parity target instead.

### What it costs

One pass over n heap sizes computes xor, the number of singleton heaps and the number of large heaps, in O(n) time and O(1) additional storage.

The winning-move routine first checks the outcome, then scans the counts to determine which case applies. For exactly one large heap, its index is already recorded, so the special move is immediate. In the ordinary Nim case, a scan finds an index with a smaller xor target. Total time remains O(n).

Use unsigned 64-bit heap values when sizes can be as high as 10^18. Bitwise xor stays within this type. Every returned move removes a positive amount because the selected target is strictly smaller than the old size. In a terminal winning position, return an absent index rather than inventing a move.

The standard Grundy procedure from earlier lessons used a terminal value zero corresponding to a losing position. In misère Nim the terminal position is winning, so applying the normal Grundy xor theorem without modification would fail even for a single stone.

### C++20 code

{{code: GAM-02/grundy.hpp region=misere}}

misere_win computes the xor and both heap classifications in one loop. If there is a large heap, use nonzero xor. Otherwise use even singleton parity.

The misere_move function returns {-1,0} for a losing instance and also for an empty winning instance, which has no available move. Callers that need distinguish those cases should separately use misere_win or examine whether any heap is nonempty.

For the singleton case, return an index holding one stone and remove it. For exactly one large heap, compute its target from the parity of other singletons and remove the difference. When at least two large heaps remain, scan for the ordinary Nim smaller target.

{{code: GAM-02/grundy.hpp region=sums}}

The ordinary winning_option method from the sum-of-games lesson also uses target = current XOR total. In misère Nim this strategy applies in the large-pile phase, while the singleton endgame uses its separate parity rule. Do not invoke the generic normal-play solver for arbitrary misère games.

### Example problem E1

A game provides several heaps, each with up to one trillion stones. On each turn a player removes any positive number of stones from exactly one heap. The player taking the last stone loses. Output the winner and, if the winner has a move, one optimal first action.

Read the heaps into unsigned 64-bit storage. Count singleton and large heaps, calculate the xor and determine the winner with misere_win. If the first player wins and at least one stone is present, call misere_move to identify the heap and removal amount. Translate its index to the output convention.

Test [2,2]. There are two large heaps and xor zero, so the current player loses. If they reduce one heap to one or zero, the remaining heap of size two is the opponent's unique large heap, giving that opponent the special winning transition. If they leave both heaps larger than one in another example, a changed xor gives the opponent an ordinary reduction.

Test [2,2,1]. The xor is one and two large heaps exist. Remove the singleton to obtain [2,2,0], a losing xor-zero position with two large heaps. This is a valid ordinary Nim move even under misère play.

Test [1]. The next player must take the last stone and loses. Test [1,1]. The next player removes one stone and forces the opponent into [1], so wins. Test [0,0]. The game has already ended with the current player winning.

A robust brute-force checker for small piles recursively tries every possible removal. Its terminal base returns true, unlike normal Nim. A position is winning when it has a legal move to a losing position. Compare this direct search against the formula and validate that any reported move is legal and leaves a losing position.

### The boundary of this special solution

Misère Nim is unusually well behaved under the given rule change. The classification for its large heaps looks like normal Nim, with a precise parity change at the all-singleton endgame.

A general finite impartial misère game need not admit this same correction using normal-play Grundy numbers. The terminal positions, component interactions and possible final sequences can have different structures. For instance, a subtraction game allowing only removals of one or two has its own terminal pattern under misère play. Its outcomes should be calculated with the terminal winning base, then proved for the specific rule set.

If a contest says "last player to move loses", inspect whether the game actually is misère Nim, with unrestricted removal from a single heap, before using this formula. For a variant with other legal moves, derive and test the appropriate misère strategy.



### Where the picture breaks

The last-item penalty picture works for Nim's single-heap removals and the forced singleton endgame. More general misère games can create different terminal patterns. The parity correction here depends on the ability to reduce a chosen large heap directly to zero or one.

### Mistakes and misconceptions

> [!watch] Reversing every normal Nim outcome
> For heaps [2,2], xor zero is still losing. Reverse parity only in the all-singleton case.

> [!watch] Always making xor zero near the end
> For [1,1,3], reducing the large heap to zero leaves a winning misère position. Leave one instead.

> [!watch] Counting empty heaps as single stones
> For `[1, 0]` one stone is left, and whoever moves must take it and loses. If the test is "all heaps at most 1, then look at the number of heaps", you see two heaps and say "won". Count only the heaps that are exactly 1.

> [!watch] Forgetting the empty-position convention
> All heaps are empty. In the misère game, the player who cannot move **wins**, so the position is won. The program then tries to print a winning move, finds none, and prints rubbish. This is the only won position without a move. Treat it before the general case.

> [!watch] Using a normal Grundy solver for arbitrary misère games
> One heap with one stone: the normal value is 1, "won". In the misère game you must take the last stone, so you lose. It does not help to change only the end value, because the XOR rule for sums fails then too. For Nim there is a special rule. For other games, search the whole position.

> [!watch] Attempting to reduce a heap to its current size
> The heaps are 1, 1 and 1. The position is lost, but a program without a test suggests "make heap 1 to size 1". That takes no stone, and the judge rejects it. Before you print a move, test `target < old`. If no heap passes, the position is lost.

> [!watch] Treating exactly one large pile as a losing possibility
> Take the heaps 1, 1 and 4. With one large heap, you can choose what is left: 0 or 1 stones in it. So you decide whether the number of single stones is odd. Here you leave 1, and the opponent faces three. With exactly one heap above 1, the player to move always wins.

### Check yourself

Is [1,1,1] winning or losing?

<details class="answer">
<summary>Odd singleton count.</summary>

Losing. Three single stones are taken in turn, and the first player gets the third.

</details>

Is [0,0] winning or losing?

<details class="answer">
<summary>No legal move in misère rules.</summary>

Winning. Under the reversed rule, the player without a move wins.

</details>

For [1,1,4], what should the large heap become?

<details class="answer">
<summary>Two singleton piles are even.</summary>

One. Then three single stones are left, an odd number, and the opponent moves.

</details>

For [1,4], what should the large heap become?

<details class="answer">
<summary>One singleton is already odd.</summary>

Zero. Then one single stone is left for the opponent.

</details>

Why cannot exactly one large heap have xor zero?

<details class="answer">
<summary>Look at its highest set bit.</summary>

All other values are zero or one and cannot cancel a higher bit.

</details>

What changes in the brute-force terminal base from normal play?

<details class="answer">
<summary>Player with no move wins.</summary>

The end: with no stone left, return "won" instead of "lost".

</details>

### Change one thing

Change [2,2,1] by removing the singleton first, leaving [2,2]. That is a losing position for the opponent because two large heaps remain and their xor is zero. If instead the initial position were [2,1,1], it would have only one large heap and the winning move would reduce it to one, leaving odd singleton parity.

### Variants and extensions

If asked only for the winner, the number of large heaps and singleton parity together with xor are sufficient. If asked for a move, explicitly handle the transition when one large heap remains. For other misère rule sets, use small brute force with terminal winning states to develop and test a separate formula.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: GAM-02/06.trace.md}}

### Quick recap

Misère Nim keeps the ordinary xor classification while at least one large heap exists. When all heaps are singletons, odd count loses and even count wins. With one large heap, reduce it to zero or one so the opponent receives odd singleton parity.
