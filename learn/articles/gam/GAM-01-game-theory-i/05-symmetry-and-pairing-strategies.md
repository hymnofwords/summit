---
id: GAM-01.05
title: "Symmetry and pairing strategies"
level: L4
hard: false
prereqs: [GAM-01.04]
cues: ["symmetry and pairing strategies"]
---

> [!story]
> A board game starts with two identical independent regions. Each turn a player may make one legal move in either region. If you play second, you might be able to copy every move to the matching place in the other region. This restores symmetry after each pair of turns. The idea looks simple, but its correctness rests on several precise conditions. A symmetry that only looks similar in a picture is not enough.

### The picture

> [!picture] Two identical mirrors with independent shelves
> Imagine two shelves containing matching objects. Whenever the first player takes an allowed object from one shelf, the second takes its matching object from the other. After the second player's reply the shelves match again. Since each pair of moves removes something, the first player eventually faces a state without a legal move.
>
> | In the situation | In the method |
> |---|---|
> | two mirrored shelves | paired independent positions |
> | matching objects | symmetry correspondence |
> | copying an action | legal paired response |
> | matching shelves after reply | restored invariant |

![An opponent move in one component is followed by its matching move in an identical independent component.](img/05.svg)

### The idea in plain words

A pairing strategy matches positions or moves so that whenever the opponent performs a legal action, you have a corresponding legal reply. If that reply does not interfere with the opponent's move and restores a symmetric invariant, then the opponent is the next player to face another paired state. Under normal play and guaranteed termination, this can establish a second-player win.

Sometimes a first player can make one initial move to create such a paired state, then adopt the replying strategy. The efficient strategy follows from the symmetry proof rather than enumerating the entire game tree.

### A tiny example by hand

Take two independent piles of five stones. A player may remove one or two stones from one pile, and the player unable to move loses. Start from [5,5].

| Move | Piles | Invariant |
|---|---|---|
| first player removes 2 from left | [3,5] | unequal |
| second removes 2 from right | [3,3] | equal |
| first removes 1 from right | [3,2] | unequal |
| second removes 1 from left | [2,2] | equal |
| first removes 2 from right | [2,0] | unequal |
| second removes 2 from left | [0,0] | equal |

> [!pause] Why is the matching move always legal?
> Before the opponent acts, both pile sizes are equal. Their partner has not yet changed.

If the opponent removed x stones from one pile, its partner originally had enough stones to remove x too. The rules allow the same removals in both piles. Hence the reply exists. After the reply, equality is restored. Normal play then makes the second player win in this example.

### The precise version

Suppose the board is divided into components paired by an involution P. An involution is a mapping satisfying P(P(x))=x. In our pairing argument it has no fixed points among the positions where moves occur, so every component has a distinct partner.

Require each pair to have identical state and identical move rules after translating by the pairing. Require a move in one component to leave the partner's state unchanged. Define the reply: if the other player plays a legal move in component i, perform its translated counterpart in component P(i). Under the invariant, that counterpart is legal and the pair returns to identical states.

{{code: GAM-01/game.hpp region=mirror}}

The simple helper applies to paired independent piles and removes the same amount in the partner. It assumes the given pairing really is a fixed-point-free involution, the pairs were equal immediately before the opponent acted, and the same subtraction is legal on both sides. The helper does not prove those assumptions itself. A program responding to moves should validate the index range and command format when needed, and maintain its own state consistently.

The normal-play Nim solver offers another way to understand equal pairs.

{{code: GAM-01/game.hpp region=nim}}

Equal pile values cancel in XOR. However, pairing works for many independent identical games whose legal moves are not arbitrary Nim removals. The direct symmetry proof is valid whenever the required reply exists and restores the invariant.

### Why it works

Define a paired state as one in which every component and its partner have corresponding configurations. Assume the first player is to move at such a state.

If the first player has no legal action, they lose immediately under normal play. Otherwise they act in one component i. Its partner remains unchanged because the move affects only i. Immediately before that move, the two components were identical under the specified correspondence. Thus the translated action in P(i) is legal for the second player, provided both players have the same relevant move permissions. Performing it changes the partner in precisely the same way that the first action changed i.

After the reply, every untouched component pair remains identical. The affected pair has also been restored to equality. Therefore the second player re-establishes the paired-state invariant and returns the turn to the first player.

By induction on pairs of turns, the second player can respond to every legal first-player action while preserving the invariant. If all play terminates, the game eventually reaches a state where some player cannot move. The second player always has a legal response whenever the first player has just made a move. Hence the first player is the one who eventually cannot move and loses.

This proof requires a well-founded measure that decreases over legal moves, or another termination guarantee. A mirror reply strategy that continues forever might force a draw instead of a win in a game allowing repetition. Also, if the rule awards victory to the player who cannot move, the terminal conclusion reverses. Check that normal play is indeed the statement's convention.

The proof does not say every unpaired state is winning. It gives a sufficient losing pattern under the stated symmetry. To prove a first-player win using symmetry, find an initial legal move that leaves a proven paired losing state for the opponent. If no such move exists, another strategy may still win; the pairing argument alone does not settle it.

### What it costs

For a paired-pile game with a stored partner array, computing the mirrored move costs O(1). Checking whether a configuration satisfies all equal-pair conditions takes O(n) time over n components. Game length depends on its measure; if every action removes at least one stone from finitely many piles, at most the initial total number of stones are removed across all turns.

This strategy proof can replace an exponential state search in a game where the symmetry conditions hold. But the algorithm must still find or represent the correct pairing. In graph games, discovering an automorphism may be nontrivial. For a grid with a known reflection or rotation, the mapping is often a simple coordinate transformation. Verify that the transformation preserves obstacles, legal moves, and move ownership.

Symmetry may also reduce a state-space search rather than directly prove a winning reply. If swapping two indistinguishable regions yields a truly equivalent state, a canonical key can merge them in a memo table. This reduces the number of states under the same full-game equivalence conditions. It does not establish win or loss by itself.

### Example problem E1: A first move that creates a pair

There are two piles of sizes seven and four. A turn can remove any positive number from exactly one pile. The first player can remove three from the larger pile, leaving [4,4]. The opponent now faces a paired state. Whenever the opponent removes x from either pile, the first player removes x from the other pile. The two sizes are restored to equality and the first player eventually takes the last stone.

This is also a two-pile Nim proof. The equal configuration has XOR zero. The first move makes the XOR zero, and subsequent mirror responses preserve it after every opponent-response pair.

If the rules instead allow removing only one or two stones, the proposed first move removing three is illegal. The equal-pile reply strategy would still work from [4,4] if reached, but that exact initial construction is unavailable. The current position might still be winning or losing for another reason. Use the subtraction-state analysis for the changed rule.

### Example problem E2: Opposite cells on a board

Imagine an even-length row of initially empty cells. A move marks one unmarked cell. The player unable to make a move loses. Pair cell i with the reflected cell n-1-i. For even n, no cell is fixed by the reflection. Because each move marks exactly one cell and does not affect its partner, mark the reflected cell in reply. After each pair of moves, the board is symmetric. The second player makes the last move.

Now change the row length to odd. Reflection fixes the middle cell. The second-player pairing argument fails there because the opponent might mark that cell and there is no distinct partner to mark. Instead, the first player can mark the middle cell at the beginning, leaving every other cell paired under reflection. They can then mirror every subsequent opponent move. This proves the first-player win for that simple odd-length game.

A grid game with more complicated placements needs more than a cell pairing. If one legal move marks a whole shape, its reflected shape must still be legal and must not overlap the newly marked cells in a way that prevents the reply. A symmetric board alone does not establish these conditions.

### Example problem E3: A symmetry that fails

Consider an empty two-cell board and a rule that a player marks either one cell or both adjacent cells at once. The first player can mark both cells immediately and win. Pairing the two cells would suggest mirroring a single-cell move, but it cannot answer the move occupying both paired cells in one action. The essential independence condition fails.

When reading a symmetry problem, test every type of legal move, particularly moves that cross the reflection axis, interact with both components, or involve a central fixed point. If a counterexample exists to the matching-action condition, do not claim a pairing strategy. You may need another invariant or a normal-play state search.

### Example problem E4: Pairing is not a complete classification

Normal Nim position [1,2,3] has XOR zero, but there are no equal piles to pair. The XOR theorem still proves it losing. Conversely, not every configuration with some visible symmetry is automatically losing; the game may contain a legal move that removes or alters both symmetric components together.

When solving a new game, try symmetry because it can produce a short constructive proof. If it does not establish an invariant for every legal opponent action, use the general dynamic-programming classification on small instances to discover patterns. Derive a general proof before extrapolating to large inputs.

### Where the picture breaks

Mirrors in a picture do not prove legal responses. The partner must be distinct and untouched by the opponent's action, the rules must agree after translation, and the reply must remain legal. A central fixed point or a move affecting both halves can destroy the correspondence.

### Mistakes and misconceptions

> [!watch] Forgetting the piece without a partner
> In a row of five cells the middle one mirrors itself. If the opponent plays there, you have no answer. Take the middle yourself first, if you may move first, or show that nobody can use it.

> [!watch] Mirroring a move that overlaps the first move
> Four coins lie in a row, and a move takes two neighbours. The opponent takes coins 2 and 3. The mirror image is the same pair, and it is already gone. Your plan stops here. Show for each move that its partner lies **apart** from it, or make a first move that destroys the middle.

> [!watch] Not proving that the game ends
> "I always have a reply" only says that you never get stuck first. If pieces may move back and forth, both can go on for ever, and the result is a draw. Find a number that falls with every move, such as the stones left.

> [!watch] Copying under the reversed rule
> With two piles of one stone each, you copy and take the last stone. Normally that wins. If the last one loses, the same reply loses. The mirror guarantees that you make the last move, and nothing more.

> [!watch] Calling every unsymmetric position won
> 1, 2, 3 has no two equal piles, but it is lost. Symmetry proves that **some** positions are lost. It does not find all of them. For piles, use the XOR; for other games, a table of small cases.

> [!watch] Copying although the parts share something
> Two equal piles, but at most six stones may be taken in the whole game. After five, a copied move of two is no longer allowed. The reply works only if the two parts are independent. Look for common limits in the statement.

> [!watch] Choosing an initial pairing move without checking legality
> The heaps are 5 and 8, and you may take 1 or 2. "I make them equal and then copy" needs a first move of 3, and that is not allowed. The heaps can be compared only modulo 3. Check that the first move is legal before you announce a win.

### Check yourself

What property must the partner map satisfy?

<details class="answer">
<summary>Pair twice to return</summary>

`P(P(i)) = i`, with `P(i)` different from `i`. Then each position has exactly one partner, and answers never collide.

</details>

When is the mirrored action legal?

<details class="answer">
<summary>Corresponding unchanged state</summary>

When the partner is still in the same state as the position before the move, and the same action is allowed there.

</details>

Who wins from a valid paired state under normal play?

<details class="answer">
<summary>The responder</summary>

The second player, if the game is sure to end. They always have a reply, so the first player gets stuck.

</details>

What can the first player do to exploit pairing?

<details class="answer">
<summary>Create a losing paired state</summary>

Make a legal first move that leaves a paired position. From then on the opponent is the one whose moves are copied.

</details>

Why can a central square cause trouble?

<details class="answer">
<summary>Fixed point</summary>

Its reflection is itself, so there is no distinct mirrored reply.

</details>

Does pairing equal piles classify all losing Nim positions?

<details class="answer">
<summary>Compare [1,2,3]</summary>

No. For example 1, 2, 3 has XOR 0 and is lost without equal piles.

</details>

### Change one thing

Change the row game from six cells to seven. The reflection gains a fixed middle cell. The first player can mark that cell, then reply by reflecting each subsequent opponent move among the remaining paired cells. The winner changes from second to first.

### Variants and extensions

A pairing strategy can use rotations or component isomorphisms, not only reflection. Another common strategy is maintaining a complement equation between successive moves, such as removing amounts that add to a fixed constant in a subtraction game.

### Verified program outputs

The finished program printed these outputs. Each input is small enough to check by hand.

{{trace: GAM-01/05.trace.md}}

### Quick recap

A pairing strategy needs an invariant, a legal response to every opponent move, and termination under the stated winning condition. Prove these conditions rather than relying on visual symmetry.
