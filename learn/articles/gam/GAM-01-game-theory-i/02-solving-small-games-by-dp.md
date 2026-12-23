---
id: GAM-01.02
title: "Solving small games by DP"
level: L4
hard: false
prereqs: [GAM-01.01]
cues: ["solving small games by DP"]
---

> [!story]
> A small board game has many states, but the pieces only move in directions that reduce a known distance measure. Both players make optimal moves. Enumerating every possible sequence of moves repeatedly reaches the same board positions by different routes. You need a method that evaluates each distinct state once and remembers its result.

### The picture

> [!picture] A notebook of solved puzzles
> For each complete position you write its answer in a notebook. If another move sequence reaches the exact same position, use the answer already recorded. Each new puzzle is solved from smaller solved puzzles, so the notebook fills in a consistent dependency order.
>
> | In the situation | In the method |
> |---|---|
> | puzzle description | state key |
> | answer in notebook | memoised winning or losing label |
> | smaller puzzle | successor with lower measure |
> | same puzzle reached twice | overlapping subproblem |

![Several move paths merge into one state; memoisation evaluates that shared state once.](img/02.svg)

### The idea in plain words

Many small games have a state-transition graph that is acyclic, but has overlapping subproblems. Dynamic programming evaluates each distinct state once using its already evaluated successors. You can fill states in a valid order or solve them recursively with memoisation.

The state must fully determine the future. If an omitted detail changes legal moves, terminal outcomes or whose turn it is, two different situations could collide in the same memo key and the stored answer would be unreliable.

### A tiny example by hand

Consider a game with two piles. A move removes one or two stones from exactly one pile. The player making the last move wins. A state is (a,b), the sizes of both piles. Each move reduces a+b, so no cycle is possible.

Fill states with pile sizes up to three. Here L means losing for the player to move, W means winning.

| a / b | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
| 0 | L | W | W | L |
| 1 | W | L | W | W |
| 2 | W | W | L | W |
| 3 | L | W | W | L |

> [!pause] Why is (2,2) losing?
> Its moves lead to (1,2),(0,2),(2,1),(2,0). Inspect their labels.

Every successor is winning. In contrast, state (2,1) can move to (1,1), which is losing. The table can be filled by increasing total a+b, or by nested increasing loops because each move decreases one coordinate without increasing the other.

### The precise version

For an explicitly numbered acyclic game graph, choose an order in which every outgoing edge leads to an earlier processed state. If the IDs themselves have this property, use an increasing loop. Define win[u] as true exactly when some outgoing neighbour is losing. An empty outgoing list gives false under normal play.

{{code: GAM-01/game.hpp region=dag}}

The subtraction-game DP from [[GAM-01.01]] is a compact special case.

{{code: GAM-01/game.hpp region=take}}

For a two-pile state, use a two-dimensional table or flatten the coordinates into one index. In top-down memoisation, first test whether the state has a recorded value. If yes, return it. Otherwise recursively evaluate legal successors, derive the current winner label, store it and return. The recursion must terminate according to a decreasing measure or a known acyclic dependency graph.

For a general acyclic graph, a topological ordering lists every vertex before vertices reachable from it by edges. Since our state value depends on outgoing successors, process that ordering in reverse. If edges are oriented from prerequisites towards dependent states, the processing direction reverses. Always inspect the direction rather than relying on the word topological alone.

### Why it works

The winning-state recurrence is the same as in [[GAM-01.01]]. In a state with no legal moves, the next player loses. Otherwise the state is winning if at least one legal move reaches a losing state; if all successors are winning, the current state is losing.

The new argument concerns evaluating the recurrence exactly once per state. In a bottom-up topological order, every successor of the current state has already been evaluated. By induction through the order, the recurrence uses correct successor labels and produces the correct current label. At the end every processed state is correct.

Top-down memoisation evaluates the same recurrence with a different schedule. When called on a previously uncomputed state, it visits smaller successors. Because the dependency graph is acyclic, no active recursive call can revisit itself through a path of legal moves. Thus all recursive calls eventually arrive at terminal states or memoised states. Each stored result is correct by induction on the decreasing measure. Returning a stored result is valid because all calls with that same complete state key face the same legal future game.

The notebook analogy highlights overlapping paths. Two different move sequences can reach the same (a,b). If the rules and player-to-move perspective are identical from that point onward, their winning labels agree. If history matters, for example a player may not repeat their previous move type, then (a,b) alone is insufficient. Add that previous move type to the key.

The perspective matters also when modelling partizan games, where players have different move sets. A state might include a flag for the player whose turn it is. If the game payoff is relative to a fixed player, the recurrence must account for which player is choosing; when computing only normal-play winning status relative to player to move, each transition changes that perspective.

### What it costs

For a state graph with V distinct states and E legal transitions, memoised or bottom-up evaluation costs O(V+E) time when each state lookup and transition has constant overhead. A bottom-up table requires O(V) state storage in addition to the graph. Top-down memoisation may only visit the reachable subset, which can save work, but also uses recursion stack space proportional to the longest dependency path.

For the two-pile example with initial sizes a and b, the state count is (a+1)(b+1), and each state has at most four transitions. Computing the full table takes O(ab) time and memory when both sizes are positive and large. With many piles, the product of possible sizes can become enormous. A state representation containing six piles of size up to one hundred gives 101^6 possible tuples. Even if individual transitions are cheap, the state space is too large to enumerate.

Sometimes symmetry reduces the number of distinct keys, such as sorting the sizes of indistinguishable piles before memoisation. This is valid only when relabelling leaves all legal moves and outcomes unchanged. It may replace several permutations of the same multiset by one key, but adds sorting or canonicalisation overhead. For large impartial games, a stronger theorem may eliminate full state enumeration.

### Example problem E1: Game on a directed acyclic map

A token starts at room 5. Moves may follow the directed edges from a room to a smaller numbered room. Room zero has no outgoing edge. Suppose edges are:

| Room | Successor rooms |
|---:|---|
| 0 | none |
| 1 | 0 |
| 2 | 0,1 |
| 3 | 1,2 |
| 4 | 2,3 |
| 5 | 1,4 |

Evaluate in numerical order. Room zero is losing. Rooms one and two are winning because each has an edge to zero. Room three is losing because both successors are winning. Room four is winning because it can move to three. Room five is losing because it can move only to rooms one and four, both winning.

This example shows that a state can have several outgoing paths even if they later merge. You do not need to enumerate all entire routes through the graph. The labels of each successor capture the only information needed for the current normal-play outcome.

If the graph contains a cycle, topological processing is impossible. A game may have winning states, losing states and draws under an assumption of optimal play or a rule about infinite repetition. Such games need a different graph-game analysis. Assigning every not-yet-computed state a default false label would be incorrect.

### Example problem E2: One move with two changing coordinates

A game state is represented by coordinates (x,y), where a token can move left by one, down by one, or diagonally down-left by one whenever valid. The terminal state is (0,0). Each move decreases x+y. The recurrence can be filled by increasing x then increasing y because every successor has smaller x or equal x and smaller y.

For state (1,1), the diagonal move reaches (0,0), so it is winning. If diagonal moves are removed, (1,1) has two successors (0,1) and (1,0), both winning, making it losing. The dependency order remains valid, but the labels change. This is a helpful test: it shows whether the DP really models the legal transition set rather than accidentally including forbidden moves.

For an arbitrary grid, blocked cells can be excluded from the state graph. A state with no legal outgoing move is losing under normal play even if it is not the original coordinate origin. Include every terminal circumstance specified by the problem.

### Example problem E3: Recover a strategy, not only a label

A problem asks for one winning first move. While computing win[u], store the first successor v whose label is losing and set win[u]=true. At the starting state, return that stored move. If the state is losing, print the specified sentinel. If the answer needs a complete strategy against any opponent behaviour, the table of winning moves provides a reply at every reachable winning state.

The stored move at a losing state should remain absent. It is possible that an imperfect opponent would make some poor decision after you move from a losing state. But a guaranteed winning strategy is defined against optimal or arbitrary legal opponent choices, and the losing label means such a strategy does not exist under this game's assumptions.

For a score-maximising game, the same state graph can store numeric values and best choices rather than Boolean labels. The recurrence becomes max/min depending on whose turn it is. The next lesson covers this generalisation.

### Where the picture breaks

The notebook only works when identical state keys have identical futures. If a rule depends on history, remaining move tokens, player-specific abilities or scores already accumulated, the key needs those details. Memoisation also cannot resolve a cyclic dependency without a separate treatment of cycles and outcomes.

### Mistakes and misconceptions

> [!watch] Storing a state that leaves something out
> Suppose that a player may not repeat the last move. With the pile sizes alone, (3, 2) is stored as won, although it was won only because "take 2" was still allowed. The next visit reads a wrong label. Everything that changes the legal moves belongs in the key.

> [!watch] Filling the table in any order
> The cell (2, 2) needs (1, 2), (0, 2), (2, 1) and (2, 0). If one of them is still empty, it reads as "lost", and (2, 2) is marked won by mistake. Go by rising `a` and `b`, or use recursion with memory.

> [!watch] Using recursion on a cyclic graph
> A token may go from square 1 to 2 and back. The value of 1 needs the value of 2, and that needs 1 again. The recursion never ends, or reads a half-finished entry. Use this method only if something shrinks in every move. For cycles, work backwards from the end positions ([[PRB-05.01]]).

> [!watch] Treating "lost" as "not computed"
> With `if (!memo[s]) compute(s);` each lost state is computed again at every visit, since lost is stored as 0. The result is right, but the time grows exponentially. Use three values: unknown, lost, won.

> [!watch] Counting a terminal as winning under normal play
> You may take 2 or 3. From pile 1 no move is possible, so its player loses. If the table says "won" there, pile 3 is called lost, although taking 2 leaves the opponent stuck. Set all states without a move to **lost**, unless the statement gives another rule.

> [!watch] Not counting the states
> Two piles up to 1,000 are a million states. Ten piles up to 9 are already `10^10`. "Only ten small numbers" sounds harmless. Multiply the ranges before you write code. If it is too much, look for symmetry or for Grundy values.

> [!watch] Printing any legal move as the winning one
> From a won state some moves throw the win away: from (1, 2) taking both stones of the second pile leaves (1, 0), which the opponent wins at once. Store the successor that is labelled **lost**, at the moment when you find it.

### Check yourself

Why is a+b a valid order for two-pile subtraction?

<details class="answer">
<summary>Strict decrease</summary>

Every legal move takes at least one stone, so `a + b` falls. All successors have a smaller sum and are finished.

</details>

Which table entry describes a terminal?

<details class="answer">
<summary>No successors</summary>

Lost under normal play: the player to move has no move.

</details>

How do you evaluate a graph whose moves go from u to v in topological order?

<details class="answer">
<summary>Read successors first</summary>

From the end to the beginning, so that all successors of a state are labelled before the state itself.

</details>

What is the total time for a finite explicit DAG?

<details class="answer">
<summary>Count vertices and transitions</summary>

`O(V + E)`: each state once and each move once, if a state can be looked up in constant time.

</details>

Why keep an unknown memo sentinel?

<details class="answer">
<summary>Three storage states</summary>

"Lost" is a result. Without a third value you cannot tell it from "not computed yet", and you compute it again.

</details>

What must be stored to output a winning move?

<details class="answer">
<summary>A witness transition</summary>

One move to a lost successor. Any single one is enough, because after it the opponent has already lost.

</details>

### Change one thing

Remove diagonal moves from the coordinate game. State (1,1) changes from winning to losing because both remaining successors are winning. The DP order by increasing x+y stays valid.

### Variants and extensions

Games with cycles may require classifying draws and propagating outcomes backwards from terminals. Impartial normal-play sums can sometimes avoid state-product enumeration with Grundy numbers, developed in the next games topic.

### Verified program outputs

The finished program printed these outputs. Each input is small enough to check by hand.

{{trace: GAM-01/02.trace.md}}

### Quick recap

Identify complete state keys and a terminating dependency order. Evaluate each distinct state once with the win/lose recurrence, retain a winning transition when requested, and account for the full state-space size.
