---
id: GAM-02.01
title: "The Sprague–Grundy theorem"
level: L5
hard: false
prereqs: [GR-03]
cues: ["the Sprague–Grundy theorem"]
---

> [!story]
> Two players take turns moving a token through a finite directed maze. They can choose any outgoing arrow from its current square, and a player with no move loses. If we only ask who wins from one square, the winning-losing DP from Game Theory I suffices. But suppose several independent tokens are played together and a turn moves exactly one token. Knowing only whether every token is individually winning or losing no longer contains enough information.

### The picture

> [!picture]
> Imagine labelling each game position with the size of an imaginary Nim heap. A label of zero describes a losing position by itself. Positive labels distinguish different winning positions because they behave differently when combined with another game. The label is determined by the set of labels available in one legal move.
>
> | In the situation | In the method |
> |---|---|
> | Token position | Game state |
> | One outgoing arrow | Legal move |
> | Imaginary Nim heap size | Grundy number or nimber |
> | Smallest unavailable nonnegative label | mex of successor Grundy numbers |

![A finite state DAG with each vertex labelled by the mex of the Grundy numbers of its immediate successors.](img/01.svg)

### The idea in plain words

The Sprague-Grundy theorem gives a way to describe finite impartial normal-play games by nonnegative integers.

An impartial game has the same legal moves for whichever player is about to move. Normal play means a player with no move loses. We also require a finite state graph with no directed cycles, so every sequence of legal moves eventually ends. Both players have complete knowledge of the position, and moves are deterministic.

For each state, calculate its Grundy number. First calculate the numbers of all states you can move to in one legal move. Then choose the smallest nonnegative integer missing from that collection. This operation is called mex.

A terminal state receives zero because it has no successors. A state that can move only to a state of zero receives one. A state that can move to states of zero and one receives two.

The theorem states that a position of Grundy number g behaves, under independent normal-play sums, like a Nim heap of size g. The integer captures more than a single game's winning status. It tells us how that position interacts with other independent games.

### A tiny example by hand

Consider five positions numbered 0 through 4. The legal moves are:

| State | Possible next states |
|---|---|
| 0 | none |
| 1 | 0 |
| 2 | 0,1 |
| 3 | 1 |
| 4 | 2,3 |

Process from the bottom of this directed acyclic graph. State 0 is terminal, so g[0]=0. State 1 sees successor number zero. The smallest missing number is one, so g[1]=1.

State 2 sees zero and one. Its mex is two. State 3 sees only one. Zero is missing, so g[3]=0 even though it has a legal move.

State 4 sees values g[2]=2 and g[3]=0. The smallest absent number is one, so g[4]=1.

| State | Successor Grundy numbers | Grundy number | Outcome alone |
|---|---|---:|---|
| 0 | empty | 0 | Losing |
| 1 | {0} | 1 | Winning |
| 2 | {0,1} | 2 | Winning |
| 3 | {1} | 0 | Losing |
| 4 | {0,2} | 1 | Winning |

Notice that states 1 and 4 have the same Grundy number, despite having different legal moves. State 4 can move to number two, which is larger than its own number. This does not correspond to an ordinary Nim heap literally increasing in size, but it does not invalidate the equivalence for independent normal-play sums.

> [!pause] Why can state 3 be losing when it has an available move?

Its only move leads to state 1, which is winning for the opponent. Losing describes the result with optimal play, not the absence of a legal move.

### The precise version

Let the game state graph be a finite directed acyclic graph. Each vertex u has a list next[u] of legal successor vertices. Define g[u] recursively by g[u]=mex({g[v] for v in next[u]}).

The mex of a set of nonnegative integers is the least nonnegative integer absent from that set. In particular, if g[u]=x, then every integer from zero through x-1 occurs among the successor values, and x itself does not occur.

For a state with d outgoing edges, the mex is at most d. If all integers zero through d occurred, that would require at least d+1 distinct successor values, which is impossible with only d successors.

To compute all Grundy numbers, obtain a topological ordering of the graph. In that order, every edge points from an earlier vertex to a later vertex. Process the order backwards, so every successor value is already computed when you evaluate the current state.

If the graph contains a directed cycle, this implementation reports that no topological order exists. The ordinary finite normal-play theorem does not directly solve games where legal moves may continue indefinitely or draw rules are needed.

### Why zero means losing

We prove the winning-losing criterion by induction in reverse topological order.

For a terminal position, the mex of the empty set is zero. The player to move has no move and loses under normal play.

Now assume all successors have correct winning-losing classifications. If g[u]=0, then no successor has Grundy number zero by the defining property of mex. Every legal move leads to a positive Grundy number, hence to a winning position for the opponent. Therefore u is losing.

If g[u]>0, then zero is smaller than g[u] and must occur among the successor values. The current player can move to a losing successor. Therefore u is winning.

The induction establishes that exactly the zero-Grundy states are losing. This matches the Boolean DP in Game Theory I, but the integer provides additional information.

### Why the Nim-heap interpretation is meaningful

An ordinary Nim heap of size x can be reduced in one move to any size from zero through x-1. Its Grundy number is therefore x, by induction on heap size.

A general position with g[u]=x has a move to every smaller number. It has no move to a position of exactly x, but it may have a move to a larger number.

Consider pairing this game with a separate Nim heap of size x. Initially both components have the same Grundy number. If the opponent decreases the Nim heap to h < x, the game component has a move to a successor of Grundy h, restoring equality. If the opponent moves the game component to h < x, reduce the Nim heap to h. If the opponent moves the game component to h > x, that new game position has a move to one of Grundy x, since x is smaller than h. Take that move and restore equality with the unchanged Nim heap.

Every response is legal and restores equal Grundy values. The combined game is finite, so the response player never gets stuck immediately after a valid opponent move. Eventually the opponent cannot move and loses.

This explains why even a move to a larger Grundy number can be neutralised. The full sum theorem in [[GAM-02.03]] proves that the xor of all independent component Grundy numbers is the Grundy number of their combined game.

The crucial assumption throughout is normal play. Under misère rules, where the player with no move wins, the zero-Grundy terminal base case no longer represents a loss. Misère Nim has a separate strategy, covered later.

### What it costs

For a game graph with V states and E legal transitions, a topological order can be found in O(V+E). Processing states backwards examines each outgoing edge once to collect successor values.

The mex helper creates a Boolean vector of d+1 entries for a state with d outgoing edges. Filling and scanning it costs O(d+1). Summing over all states gives O(V+E) total computation time. The largest temporary mex vector is proportional to the maximum outdegree.

The persistent graph, indegree array, topological order and Grundy array use O(V+E) memory. If the game has a natural numeric processing order, such as strictly decreasing stone count, you may compute g in ascending stone count without storing the entire graph.

Notice that this bound depends on the number of distinct game states and legal transitions. A rule set with exponentially many configurations can still be expensive to model explicitly. The theorem does not magically make every impartial game small.

### C++20 code

{{code: GAM-02/grundy.hpp region=mex}}

The mex routine allocates one Boolean mark per candidate integer from zero through the number of options. It ignores larger values because the mex cannot exceed the number of options. Repeated successor numbers mark the same entry. The scan returns the first unset position.

{{code: GAM-02/grundy.hpp region=dag}}

The game graph is passed as adjacency lists. The function constructs a topological order by counting incoming edges and repeatedly processing vertices whose current indegree is zero. If fewer than n vertices are processed, a cycle exists and the function returns std::nullopt.

For a valid order, initialise the Grundy array to zero. Iterate backwards through the order and gather g[v] for every successor. Calling mex assigns the current state. Because the graph edge points from current state to successor, every successor appears later in the forward topological order and earlier in the reverse iteration.

### Example problem E1

A game is played on a directed acyclic graph with 100,000 vertices. The player chooses one outgoing arrow from the current token position and moves the token to its destination. The player with no available move loses. Many queries ask for the Grundy number of different starting positions.

Read the legal directed edges, call grundy_dag once, and save the resulting array. Each query for a vertex is then answered in O(1). If asked whether the first player wins, test whether its value is positive.

If the game graph includes two identical outgoing edges, their successor Grundy values are repeated. Mex depends on the set of available values, so duplicates do not affect the answer.

Suppose a state u can move into positions of Grundy numbers 0,1,1,4. Its Grundy number is two, because zero and one are available while two is absent. A winning move for the standalone game is any edge to the zero-valued successor. In a sum of games, you may instead need a successor of value one to cancel the xor of the other components.

A simple direct test is an ordinary heap removal game with moves 1,2,...,k. For n between zero and k, each heap can reach every smaller heap, so its Grundy number is n. For larger heaps the sequence repeats modulo k+1. The next lessons show how to derive and test such patterns.

The game graph abstraction also handles a token moving left or upwards on a maze with blocked squares, provided every legal move strictly decreases a coordinate or another potential. This ensures a DAG. The legal destinations may vary by square, but the mex recurrence is unchanged.

### When the theorem does not apply

In a partisan game, the set of legal moves depends on which player is moving. The same board configuration may have different moves for the two players. One impartial nimber does not capture that distinction.

A game with random outcomes, hidden cards or cycles with draw possibilities also requires additional analysis. For a finite impartial scoring game, the winning convention may depend on accumulated scores rather than whether the player has a legal move. Check the objective and state definition before using a Grundy number.



### Where the picture breaks

The imaginary heap analogy describes the behaviour of a finite impartial game in independent normal-play sums. A general legal move can increase its Grundy number even though an ordinary Nim move always decreases a pile. The equivalence follows from the mex properties and available responses, not identical move lists.

### Mistakes and misconceptions

> [!watch] Using mex on successor vertex labels
> From a position you can move to the vertices 2 and 3. Both have no further move, so both have the value 0. The mex of the labels `{2, 3}` is 0, "lost". The mex of the **values** `{0, 0}` is 1, "won", and that is right. Collect `g[to]`, not `to`.

> [!watch] Treating every nonterminal state as winning
> You may take exactly one stone. In a pile of 2 there is a move, but it leads to a pile of 1, and the opponent takes the last stone. So 2 is lost, although it is not an end position. A state is won only if some successor has the value 0.

> [!watch] Assuming every legal move decreases the Grundy number
> State 4 of value one can move to state 2 of value two. The theorem still holds.

> [!watch] Computing the numbers from the start to the end
> State 3 leads to 1. If 3 is handled first, the number of 1 is still 0 by default, and 3 gets 1 instead of 0. Every number needs its successors. Go through the topological order backwards, or use recursion with memory.

> [!watch] Applying the recurrence to a cyclic graph without a termination proof
> Position A has a move to B, and B has one to A. `g(A)` needs `g(B)`, and `g(B)` needs `g(A)`. The recursion does not end, or an unfinished 0 is used. Name something that gets smaller in every move, such as the number of stones. Without it, use another method.

> [!watch] Using the numbers when the last one loses
> For two heaps of size 1 the XOR is 0, "lost". Under the reversed rule the first player wins: take one, and the opponent must take the last. The theorem starts from "no move means lost". If that changes, only special cases can be saved.

> [!watch] Using the largest successor value plus one
> A missing smaller value may exist. For {0,2}, mex is one, not three.

### Check yourself

What is the Grundy number of a terminal state?

<details class="answer">
<summary>Mex of an empty set.</summary>

Zero. There are no successors, and 0 is the smallest number that is missing.

</details>

If successor numbers are {0,1,4}, what is the current Grundy number?

<details class="answer">
<summary>Find the first gap.</summary>

Two. 0 and 1 occur, 2 does not; the 4 plays no role.

</details>

Why does a positive value guarantee a move to zero?

<details class="answer">
<summary>Use the mex definition.</summary>

Zero is smaller than the missing positive number, so it occurs among successors.

</details>

Can an impartial game have different move lists for the two players?

<details class="answer">
<summary>Check the game type.</summary>

No, for the same state both players have the same legal moves.

</details>

What happens when a state of Grundy x moves to a larger Grundy h?

<details class="answer">
<summary>Think of the available smaller numbers at h.</summary>

The new state has a move to a state of Grundy x.

</details>

What is the bound on the Grundy number with d outgoing moves?

<details class="answer">
<summary>There are at most d distinct values.</summary>

At most `d`. With `d` moves, at most `d` different numbers occur, so one of 0 to `d` is missing.

</details>

### Change one thing

Add an edge from state 3 to state 0 in the earlier example. Its successor values become {1,0}, so g[3] changes from zero to two. State 4 now sees {2,2}, whose mex is zero. This changes both states' standalone winning status.

### Variants and extensions

For a game defined recursively by a decreasing potential such as remaining stones, use memoised recursion or bottom-up numeric DP instead of explicit graph construction. If a move splits a position into independent subgames, calculate the xor of their Grundy numbers as the successor value before applying mex.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: GAM-02/01.trace.md}}

### Quick recap

Grundy numbers are mex values of immediate successor Grundy numbers in finite impartial normal-play games. Zero means losing and positive means winning. The number also provides the Nim-equivalent information needed to combine independent games.
