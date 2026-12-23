---
id: GAM-01.01
title: "Winning and losing positions"
level: L4
hard: false
prereqs: [LNG-18]
cues: ["winning and losing positions"]
---

> [!story]
> Two players share a pile of sticks. On a turn you may remove one, two or three sticks, provided enough remain. The player who removes the final stick wins. If the pile contains ten sticks, you might try a move and hope the opponent makes a mistake. Instead, can you determine whether a player can force a win regardless of the opponent's choices?

### The picture

> [!picture] A map of rooms without a return route
> Each room is a game state. Doors are legal moves, and the players take turns choosing a door. A room with no exit is a loss for the player whose turn it is under normal-play rules. If one exit leads to a losing room for the other player, the current room is winning. If every exit leads to a winning room for the other player, the current room is losing.
>
> | In the situation | In the method |
> |---|---|
> | room | complete game state |
> | door | legal move |
> | room with no door | terminal loss for player to move |
> | exit to a losing room | winning strategy move |

![A game-state graph labels a state winning when it can move to a losing successor.](img/01.svg)

### The idea in plain words

In a finite two-player game of perfect information without chance or draws, label each state from the perspective of the player about to move. Under normal play, a player with no legal moves loses. A winning state has at least one move that hands a losing state to the opponent. A losing state has no such move; every legal move gives the opponent a winning state.

The assumption that games finish matters. If positions can repeat forever and a draw is possible, this binary recurrence alone may not classify them correctly.

### A tiny example by hand

For removal of one, two or three sticks, label pile sizes in increasing order.

| Remaining | Legal smaller states | Label | One winning move |
|---:|---|---|---|
| 0 | none | L | none |
| 1 | 0 | W | remove 1 |
| 2 | 1,0 | W | remove 2 |
| 3 | 2,1,0 | W | remove 3 |
| 4 | 3,2,1 | L | none |
| 5 | 4,3,2 | W | remove 1 |
| 6 | 5,4,3 | W | remove 2 |
| 7 | 6,5,4 | W | remove 3 |
| 8 | 7,6,5 | L | none |
| 9 | 8,7,6 | W | remove 1 |
| 10 | 9,8,7 | W | remove 2 |

> [!pause] Why is pile four losing despite the player having three legal moves?
> Examine what the opponent receives after each possible removal.

Each possible successor is winning for the next player. A losing position is not necessarily a terminal one. It is a position from which every legal action gives the opponent a way to force a win.

### The precise version

Represent a state by enough information to determine the legal future moves and terminal outcomes. In this stick game, the number of remaining sticks is sufficient because both players have the same removal rules and there is no extra history. If players have different legal moves, or a previous move changes future options, include that information in the state.

Define win[s] as true if the player to move can force victory from state s. For normal-play stick removal, win[0] is false. For every larger s, inspect the permitted positive removal amounts. A move is legal when its amount is at most s. If an allowed move reaches a losing smaller state, mark s winning. Otherwise it remains losing.

{{code: GAM-01/game.hpp region=take}}

The function expects n>=0 and positive move sizes. A zero-size move could create a cycle and invalidate the increasing-state order. The winning_move helper finds a legal amount whose successor is losing, or returns -1 if no winning move exists. Its precomputed table must correspond to the same rules.

For a more general finite acyclic state graph, label vertices in an order so that every legal move goes to an already processed vertex. Our tested helper for this setting assumes a numbering where every move goes to a strictly smaller index.

{{code: GAM-01/game.hpp region=dag}}

### Why it works

Prove the recurrence by induction along an order in which every possible move decreases a well-founded measure. In the stick game, the measure is the number of remaining sticks. Every positive removal strictly reduces it, and the measure cannot become negative on a legal move. All play therefore terminates.

At s=0 the player to move has no legal move and loses under normal play. Suppose all smaller states are correctly labelled.

If there exists a move from s to a losing state t, the current player makes that move. The opponent becomes the player to move at t. By the induction hypothesis, the player to move at t cannot force a win against optimal opposition. In our finite two-outcome setting, the other player can force a win. Thus the original current player can win from s.

If every legal move reaches a winning state, no matter what the current player chooses, the opponent receives a winning state. By induction, the opponent has a strategy guaranteeing victory. Hence the current player cannot force a win. This makes s losing.

There is no other possibility because the set of legal moves is finite: either at least one successor is losing or all successors are winning. The induction classifies every state.

A strategy is a rule describing what to do after every possible opponent move, not merely a lucky sequence of moves. At a winning state, choosing a losing successor and then continuing according to the classification gives a strategy. When the opponent moves from a losing state, the resulting state is winning for you, so repeat. Termination ensures that eventually the opponent reaches or is left in a terminal loss.

### What it costs

For n+1 pile sizes and m distinct allowed moves, computing the table costs O(nm) worst-case time and O(n) memory. Some states can be labelled early after finding one losing successor, which may reduce actual work. If n is very large, look for a proven periodic pattern or a mathematical strategy rather than blindly allocating n entries.

For an explicitly represented acyclic game graph with V states and E legal transitions, processing in valid dependency order costs O(V+E) time. Storage depends on the representation of the graph and states. This complexity does not mean every board game is easy: the number of complete states may be exponential in the board size.

If the game has a misere rule, where the player taking the last item loses, the normal-play base changes. A last move has an immediate loss consequence. One can model terminal states with the correct payoff, or handle last-item moves specially. Do not reuse a normal-play classification without adapting the terminal convention.

### Example problem E1: Force a win at ten

For the original game of one to three removals, the table suggests that multiples of four are losing and other pile sizes are winning. We can prove this pattern for every n.

From a positive multiple of four, removing one, two or three leaves a number not divisible by four. From a nonmultiple of four, remove its remainder when divided by four; that remainder is one, two or three and leaves a multiple of four. Zero is a losing terminal state. Induction establishes the classification.

At ten, remove two and leave eight. If the opponent removes x, reply with 4-x. Since x is one, two or three, the reply is legal and positive. Together the pair of turns removes four, returning to a multiple of four after your reply. When the opponent faces four, their move leaves between one and three; your reply takes all remaining sticks. You win.

This strategy proof is stronger than noticing a repeated pattern in a finite computed table. The table helped discover the pattern, while the modular argument establishes it for all n.

### Example problem E2: Different moves change the pattern

Suppose the allowed removals are one, three and four. The losing pile sizes at the beginning are different from multiples of four. Compute:
- 0 is losing.
- 1 is winning via 0.
- 2 is losing because its only legal move reaches 1.
- 3 is winning via 0.
- 4 is winning via 0.
- 5 is winning via 2 by removing three.
- 6 is winning via 2 by removing four.
- 7 is losing because moves go to 6,4,3, all winning.

This illustrates why copying a modular strategy from one set of moves to another is unsafe. The general recurrence works for any positive removal set. A simplified formula needs its own proof.

If m is small and the largest possible removal is M, the next table entry depends only on the preceding M labels. For an unrestricted sequence of pile sizes, the vector of the last M Boolean labels evolves deterministically after all removals become legal. Since there are finitely many such vectors, it must eventually repeat and then become periodic. The period and preperiod may be large. Detecting a repeated complete state vector gives a sound reason to accelerate huge-n queries; merely observing the same one or two labels is not enough.

### Example problem E3: State must include turn-related information

A game has one pile, but player A may remove one or two while player B may remove one or three. If you store only the remaining size n and use one set of moves, you lose information about whose turn it is. Define two state labels, one for each player to move, with transitions to the other player's state at a smaller pile size.

Alternatively define a value relative to a fixed player such as A, rather than relative to the player to move. The recurrence then distinguishes A's choices from B's. The simple win-or-lose perspective still works when the full state includes whose move it is. The important condition is that legal transitions and terminal outcomes are fully determined by your representation.

### Where the picture breaks

The rooms metaphor assumes doors cannot lead around a cycle indefinitely. If the game repeats positions or offers draws, ordinary induction on a decreasing measure fails. Winning and losing labels also depend on the exact terminal rule and whether the next player uses the same move set.

### Mistakes and misconceptions

> [!watch] Marking the end as won
> With no sticks left, the player to move cannot move and loses. If you mark 0 as won, all labels shift: 1 becomes lost, and so on. Only under the reversed rule, "the last one loses", is the end a win. Fix the end state first.

> [!watch] Mixing up whose turn it is
> From 5 sticks you take 1 and leave 4, a lost state. Lost for whom? For the opponent, who moves next. So 5 is won for you. Read every label as "for the player whose turn it is", never as "for player one".

> [!watch] Demanding that all moves lead to lost states
> From 6 you can reach 5, 4 and 3, and only 4 is lost. That is enough, because **you** choose. A program with "all" instead of "one" marks 6 as lost. For a lost state it is the other way round: there, all successors must be won.

> [!watch] Assuming a losing state has no moves
> With removals 1, 2 and 3, the pile 4 has three legal moves. They lead to 3, 2 and 1, and from each of them the opponent takes everything. So 4 is lost, although you can move. Mark a state as lost when **every** move leads to a won one. "No move" is only the smallest case.

> [!watch] Allowing a move of zero sticks
> The state then leads to itself. A recursive program never ends, and a loop reads a label that is not computed yet. A move must take at least one stick; start the loop at 1.

> [!watch] Copying a pattern from a few rows
> For the removals 1, 3 and 8 the labels alternate L, W, L, W up to 7, and at 8 the pattern breaks. Compute far beyond the largest removal, and then prove the rule: from each lost state all moves lead to won ones, and from each won state one leads to a lost one.

> [!watch] Different moves for the two players
> If one player may take 1 or 2 and the other 1 to 3, the state "5 sticks" is not enough. It may be won for one and lost for the other. Store the pair (sticks, whose turn).

### Check yourself

What is win[0] for normal play?

<details class="answer">
<summary>No legal move</summary>

False. No move is left, and the player who must move loses.

</details>

What makes a state winning?

<details class="answer">
<summary>Existential choice</summary>

One legal move to a state that is lost for the opponent. A single one is enough, because you choose the move.

</details>

What makes a nonterminal state losing?

<details class="answer">
<summary>Every option leads to opponent victory</summary>

Every legal move leads to a state that is won for the opponent. So there is no good choice.

</details>

With removals 1,2,3, which pile sizes are losing?

<details class="answer">
<summary>Pair removals to four</summary>

The multiples of four. Whatever the opponent takes, you complete it to four.

</details>

How does misere play change the argument?

<details class="answer">
<summary>Terminal convention</summary>

Taking the last item loses, so adapt terminal outcomes before applying recurrence.

</details>

Why is a full strategy stronger than one sequence of moves?

<details class="answer">
<summary>Opponent freedom</summary>

It must give an answer for every legal opponent choice.

</details>

### Change one thing

Change the initial pile from ten to eight in the original game. Every starting removal gives a nonmultiple of four to the opponent, who can restore a multiple of four. Eight is losing under optimal play.

### Variants and extensions

For games with scoring rather than only win/loss, use minimax values as in [[GAM-01.03]]. For sums of independent impartial normal-play games, XOR-based Nim theory and later Grundy numbers provide powerful classifications.

### Verified program outputs

The finished program printed these outputs. Each input is small enough to check by hand.

{{trace: GAM-01/01.trace.md}}

### Quick recap

Classify finite terminating normal-play states from the player-to-move perspective. A winning state has a losing successor; a losing state has only winning successors. Prove that every move decreases a well-founded measure.
