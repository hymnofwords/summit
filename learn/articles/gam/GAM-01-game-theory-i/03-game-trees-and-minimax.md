---
id: GAM-01.03
title: "Game trees and minimax"
level: L4
hard: false
prereqs: [GAM-01.02]
cues: ["game trees and minimax"]
---

> [!story]
> Two players choose a path down a binary decision tree. The first player wants a large terminal score and the second wants a small one. At the root, a branch might contain a leaf with score one hundred, but the opponent can choose another branch within it and force a score of zero. Choosing the greatest reachable leaf is not a correct strategy. You must account for what both players can force.

### The picture

> [!picture] An alternating negotiation table
> At one level you choose between proposals and want the better outcome for yourself. At the next level the opponent chooses and wants the worse outcome for you. A complete decision tree records all possible conversations. Work backwards from the final payouts, using the correct player at every node.
>
> | In the situation | In the method |
> |---|---|
> | proposal | legal move |
> | complete discussion | root-to-leaf move sequence |
> | final payout | utility for a fixed player |
> | your turn / opponent's turn | max node / min node |

![A MAX root branches to MIN nodes, each selecting the smaller child payoff before MAX chooses the larger outcome.](img/03.svg)

### The idea in plain words

Minimax evaluates a deterministic, finite, two-player zero-sum game from a fixed player's perspective. At a terminal state, assign a utility such as a score, +1 for victory, 0 for draw and -1 for loss. At a state where the chosen player moves, take the maximum value of legal successors. At the opponent's state, take the minimum.

The result is the payoff the first player can guarantee when both sides choose optimally. The best reachable terminal is not sufficient because the opponent controls some choices.

### A tiny example by hand

Consider a complete binary tree of depth two, with leaf values [3,5,2,9]. The root is MAX, its children are MIN, and leaves are the final payoffs.

| Node | Children | Rule | Value |
|---|---|---|---:|
| left MIN | 3,5 | min | 3 |
| right MIN | 2,9 | min | 2 |
| root MAX | 3,2 | max | 3 |

> [!pause] Why does MAX choose the left branch even though the largest leaf is nine on the right?
> The second player controls the right branch's next decision.

If MAX chooses right, MIN chooses the leaf with score two. On the left, MIN can force the score down to three but no lower. MAX can guarantee three and cannot force a larger score.

### The precise version

Our demonstration input is a complete binary tree of a specified depth d, with 2^d terminal payoffs listed from left to right. Assume the root belongs to MAX and turns alternate down edges. Start with the vector of leaf values. Combine adjacent pairs according to the parent level: take max at even-numbered levels, min at odd-numbered levels, where the root is level zero. Replace the current level with the resulting parent values and continue until a single root value remains.

{{code: GAM-01/game.hpp region=tree}}

The function assumes d>=0 and exactly 2^d leaf values, with the count representable and allocated. When d=0 the root itself is a terminal, so return the single leaf value. Parents are written into the first half of the same vector; reading each pair before its position is overwritten makes the in-place reduction safe.

For an arbitrary finite tree, implement a recursive evaluation. At a terminal, return its stated payoff. At a MAX node, recursively evaluate every legal child and return their maximum. At a MIN node, return their minimum. When a node has no legal moves, apply the game's terminal rule rather than blindly taking min or max over an empty list.

{{code: GAM-01/game.hpp region=dag}}

For the binary win/lose version on a normal-play acyclic graph, using labels relative to the player to move is often simpler. With fixed-player utilities, MAX/MIN state ownership must be explicit. If the game includes draws, finite terminal draws can be assigned zero; cycles that might yield draws require a model beyond a finite-tree recursion.

### Why it works

At a terminal node, the assigned value is the actual outcome of the game, so it is correct. Assume every child of a nonterminal node has already been correctly evaluated as the payoff under optimal continuation.

At a MAX node, the chosen player controls which child is visited. They can choose a child with the largest value, and by the induction hypothesis can guarantee that value against the opponent's future moves. No larger value is achievable, because every allowed first move leads to some child whose optimal-continuation value is at most that maximum. Thus the node value equals the maximum of its children's values.

At a MIN node, the opponent controls the next decision and wants the chosen player's utility to be as small as possible. They can select a child attaining the minimum. The chosen player cannot force more than that child's value. Conversely, every legal child has value at least the minimum, so against an optimal subsequent strategy the chosen player can guarantee at least that minimum. The node value is therefore the minimum.

Induction from the leaves proves the value of every node in a finite game tree. At the root it is precisely the guaranteed payoff under alternating optimal play.

This proof relies on perfect information and a deterministic transition system, or at least on the tree representing every relevant chance outcome separately. Random events introduce expectation nodes rather than MAX or MIN. Hidden information can require strategy over information sets rather than states observed only by an omniscient evaluator. We are discussing deterministic perfect-information games here.

### Computing a strategy

To recover one optimal first move, keep the child index that attained the root maximum. To recover a complete contingent strategy, store a best child at every MAX node and a worst child at every MIN node if you want to simulate optimal play. Under ties, any maximising or minimising child is valid unless the problem requires a particular choice.

When the state graph contains transpositions, different move histories may reach the same complete game state. Memoise values using the full state and whose turn it is. The same induction on an acyclic state graph applies. If repeated states form cycles, introduce explicit rules about draws or other termination before assigning minimax values.

For a tree of numeric utilities, negamax is another representation when both players' payoffs are exact negatives of each other. Define a value relative to the player to move. Then value(s)=max over successors of -value(successor). This transforms alternating max/min into one max rule, because changing turns reverses the utility sign. Terminal values must also be expressed in the correct perspective. A fixed-player score such as "number of black stones minus white stones" must be negated appropriately when converting.

### What it costs

Evaluating every node of a finite tree once takes time proportional to the number of nodes. In a complete binary tree of depth d there are 2^d leaves and 2^(d+1)-1 total nodes. The bottom-up array algorithm performs 2^d-1 binary comparisons and shrinks the vector every level. Its time is O(2^d), and the vector uses O(2^d) element storage for the supplied leaf list.

If a state tree is implicit, a recursive traversal may use only O(d) stack depth while exploring all branches. It can still take exponential time in depth. Memoisation can improve time if many move sequences share states, but may use substantial memory for keys and values. Evaluate the number of distinct states rather than assuming that caching always makes a large game tractable.

For large branching factor b and depth d, a naive game tree can contain on the order of b^d leaves. A full minimax search may become infeasible. Alpha-beta pruning is an optimisation that can avoid examining branches proven irrelevant to the root result. It maintains bounds on outcomes already achievable by MAX and MIN. The exact savings depend strongly on move ordering. Its worst case can still inspect the full tree. Derive the pruning condition before trying to skip branches.

### Example problem E1: Three levels

Take depth three with ordered leaf payoffs [3,8,2,5,7,1,4,6]. At the lowest nonterminal level (level two), MAX chooses within adjacent pairs:
max(3,8)=8, max(2,5)=5, max(7,1)=7, max(4,6)=6.
At level one, MIN selects min(8,5)=5 and min(7,6)=6.
At root level zero, MAX selects max(5,6)=6.

The root guarantee is six. A common mistake is always applying min to the first layer above leaves regardless of depth. Here that layer belongs to MAX. The correct owner is determined by its level from the root. The implementation uses level%2 to distinguish the players.

If the root instead belonged to MIN, all operator choices reverse. Define the payoff perspective first, then set the rule for each node. Do not assume that the player who moves first must always be MAX.

### Example problem E2: Win/loss as a numeric game

Return to a finite stick-removal game and assign utility +1 when player A wins and -1 when player B wins. If A is to move, choose the maximum child utility; if B is to move, choose the minimum. A terminal state where A has no move under normal play has utility -1. A terminal where B has no move has utility +1.

If the current-player perspective is used instead and terminal no-move states have -1 for whoever is to move, the negamax recurrence gives the same outcome after translating the perspective. For a state winning for the player to move, a successor must have value -1 from the opponent's perspective. Negating it gives +1. If all successors have value +1 for the opponent, all negated values are -1, and the current state loses.

This relates the simple win/lose rule to minimax. The two methods are different representations of the same alternating choice structure when the conditions fit.

### Example problem E3: Pruning a branch safely

Suppose MAX has already evaluated left child at value five. It then starts evaluating a right MIN node. The first child of that MIN node gives utility three. Regardless of its remaining children, the final MIN value cannot exceed three because MIN may choose the known child with value three. The root could already guarantee five via the left branch. Therefore the remaining children of the right MIN node cannot alter the root's best choice.

This is a simple alpha-beta argument. It is valid because the bound is inherited from choices already available to the players. It is not valid to prune just because an early leaf looks bad for MAX when that leaf is under a MAX node that might have other, better choices. The node's owner and current bounds determine whether the unexplored outcomes can matter.

### Where the picture breaks

A negotiation may include compromise, cooperation, hidden information or random events. Minimax here models a deterministic zero-sum objective with alternating decisions and complete information. A numeric payoff must be consistently expressed from the chosen player's perspective.

### Mistakes and misconceptions

> [!watch] Taking the largest leaf
> The leaves are 3, 5, 2, 9, and you hope for 9. But on the right the opponent chooses, and takes 2. The left branch guarantees 3. A leaf counts only if **both** players would go there.

> [!watch] The same operation on every level
> With `max` everywhere the root gets 9, as if the opponent wanted to help you. With `min` everywhere it gets 2. The operation belongs to the player who moves at that level: yours `max`, the opponent's `min`.

> [!watch] Fixing the operation at the lowest level
> In a tree of depth two the opponent makes the last choice. In depth three you do. If the program always starts with `min` at the leaves, all odd depths are wrong. Decide by the distance from the root: even distance, `max`.

> [!watch] Mixing two points of view
> Either all values are from your point of view, then `max` and `min` alternate. Or each value is for the player to move, then every level takes the maximum of the **negated** values. If you negate and also alternate, signs are turned twice.

> [!watch] The maximum over no children
> At a finished game there is no move. A loop that starts with "minus infinity" returns exactly that, and the value climbs up the tree. Test for the end first and return the real payoff.

> [!watch] Cutting a branch without a reason
> On the left you have a safe 3. On the right, the first leaf is 2. Now you may stop, because the opponent will allow at most 2 there. If the first leaf had been 5, a later 2 would still be possible, and stopping would be wrong. Cut only when the bound shows it.

> [!watch] Underestimating the size of the tree
> With 30 possible moves and 6 half-moves there are 729 million leaves. "Only six moves ahead" is not little. Multiply before you start. Repeated positions can be stored, and good move ordering makes cutting effective.

### Check yourself

What operator does the chosen player use?

<details class="answer">
<summary>Fixed utility perspective</summary>

The maximum, since they pick the best of the successors for themselves.

</details>

What operator does the opponent use?

<details class="answer">
<summary>Zero-sum objective</summary>

The minimum. What is best for the opponent is worst for the chosen player.

</details>

Root MAX, child MIN with values 4 and 8: what child value?

<details class="answer">
<summary>Worst for MAX</summary>

Four. The opponent chooses there and takes the smaller payoff.

</details>

What is the bottom-up time for a binary tree with 2^d leaves?

<details class="answer">
<summary>Count all nodes</summary>

`O(2^d)`. There are `2^d` leaves and one fewer inner nodes, each handled once.

</details>

Why does negamax negate child values?

<details class="answer">
<summary>Change perspective</summary>

The successor's value is seen from the other player's side. What is worth `+4` to them is worth `-4` to you.

</details>

When can a MIN branch be pruned if MAX already guarantees five?

<details class="answer">
<summary>Upper bound</summary>

When a known child of that MIN branch has value at most five; it cannot improve the root's guarantee.

</details>

### Change one thing

In the first four-leaf example, change the right MIN node's first child from two to seven. Its value becomes min(7,9)=7, higher than the left value three. MAX now chooses the right branch and guarantees seven.

### Variants and extensions

Some games contain chance nodes, which combine child values using their probability-weighted expectation. Some permit hidden information, requiring a different state and strategy model. Those are distinct assumptions from the deterministic perfect-information setting used here.

### Verified program outputs

The finished program printed these outputs. Each input is small enough to check by hand.

{{trace: GAM-01/03.trace.md}}

### Quick recap

Assign terminal utilities from a consistent perspective. MAX takes the largest successor and MIN the smallest. Induction from leaves proves minimax values; track the choices to recover an optimal strategy.
