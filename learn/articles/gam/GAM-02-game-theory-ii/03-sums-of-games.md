---
id: GAM-02.03
title: "Sums of games"
level: L5
hard: false
prereqs: [GAM-02.02]
cues: ["sums of games"]
---

> [!story]
> Two separate games are being played together. On every turn, a player chooses exactly one of them and makes one legal move in it. Suppose both components are individually winning. Does their combination have to be winning? Two one-stone Nim heaps already show the answer can be no: the next player removes one stone, the opponent removes the other and wins. The Grundy numbers of the components contain the information necessary to determine the combined result.

### The picture

> [!picture]
> Imagine a collection of imaginary Nim heaps, one standing for each independent game. Each component contributes its Grundy number. Combine those numbers with bitwise XOR, as you would combine the sizes of ordinary Nim heaps. A move affects one component's number, while all other contributions stay unchanged.
>
> | In the situation | In the method |
> |---|---|
> | Separate game board | Independent subgame |
> | Imaginary heap size | Component Grundy number |
> | Combination of boards | Disjunctive sum of games |
> | Combined nimber | XOR of component Grundy values |

![Independent component Grundy numbers combine by XOR; a winning move changes one contribution so the total becomes zero.](img/03.svg)

### The idea in plain words

For a finite impartial normal-play game, the Grundy number of a state records the smallest unavailable Grundy value among its successors.

When multiple such games are played together, one move changes exactly one component and the game ends only when every component has no legal move. This is called a disjunctive sum.

The Sprague-Grundy sum theorem says that the Grundy number of this combined state is the bitwise XOR of the component Grundy numbers. It is the same operation that combines ordinary Nim heap sizes.

If the xor total is zero, the entire position is losing. If it is nonzero, there is a winning move that makes it zero. To identify one, look for a component with current Grundy value g such that target=g XOR total is smaller than g. The mex property guarantees a legal successor with that target value. Change the selected component to that successor.

The independence assumption matters. A move must change only one component, and the moves in that component must not depend on the states of other components. If the games interact, xoring their separately calculated values may fail.

### A tiny example by hand

Use the five-state game from the first lesson, whose Grundy values are [0,1,2,0,1]. Suppose three independent tokens begin at states 2,1,4. Their Grundy numbers are 2,1,1.

Write them in binary.

| Component | Grundy | Binary |
|---|---:|---|
| State 2 | 2 | 10 |
| State 1 | 1 | 01 |
| State 4 | 1 | 01 |
| XOR total | 2 | 10 |

The total is two, so the position is winning. For the first component, current number two xor total two equals zero. Zero is smaller than two, so the mex property guarantees a successor of value zero. State 2 has an edge to state 0, which has Grundy number zero.

Move that token to state 0. The combined numbers become [0,1,1]. Their xor is zero, a losing position for the opponent.

If the opponent changes the token at state 4 to its successor state 2, the numbers become [0,1,2], xor three. We can respond by moving that token from state 2 to state 1, changing its value from two to one and restoring [0,1,1]. Even though the opponent increased a component's Grundy number, an appropriate response exists.

> [!pause]
> If the current components have numbers 1,1, should the first player expect to win because both are individually winning?

No. Their xor is zero. By the sum theorem, the combined position is losing even though either game alone would be winning.

### The precise version

Let G1,...,Gt be independent finite impartial normal-play games. A combined state is a tuple (s1,...,st). A legal move chooses an index i and replaces si by one of its legal successors, leaving all other states unchanged.

Let gi be the Grundy number of current component si. Define S=g1 XOR g2 XOR ... XOR gt.

The sum theorem states that the combined state's Grundy number is S.

For a winning move, when S is nonzero choose an index i such that ti=gi XOR S is strictly smaller than gi. Find a legal successor of that component with Grundy number ti. Replacing gi by ti changes the total to S XOR gi XOR ti, which equals zero.

If S=0, no winning move exists under optimal normal play. Return an absent-move marker if the task requests one. An empty list of components has xor zero and is terminal.

### Why the xor is the combined Grundy number

We prove the full mex statement, rather than only classifying zero and nonzero.

The combined state graph is finite and acyclic because every move advances in one finite component DAG while leaving the other components unchanged. Induct on any quantity that decreases along legal combined moves, such as the sum of component topological distances to termination.

Assume the xor formula is correct for every immediate successor of the combined state. Let the current xor be S.

First show that no immediate successor has combined Grundy S. A move changes one component from gi to hi. The mex property of that component gives hi!=gi. The new combined xor is S XOR gi XOR hi. If this equalled S, cancelling S would imply gi XOR hi=0, hence gi=hi, a contradiction.

Next show that every nonnegative integer T < S is achieved as a successor combined Grundy number. Consider the most significant bit at which S and T differ. Since T < S, S has bit one and T has bit zero at that position.

Because the xor of the component numbers is S, some gi has bit one there. Define hi=gi XOR S XOR T. At every more significant bit, S and T agree, so hi and gi agree. At the chosen differing bit, hi flips gi's one to zero. Therefore hi < gi.

The mex property of component i guarantees a move to a successor of Grundy hi. The new combined xor is S XOR gi XOR hi = S XOR gi XOR gi XOR S XOR T = T.

Thus every integer smaller than S occurs among the successor Grundy values, while S itself is absent. By definition their mex is S. The induction proves the theorem.

For a terminal combined position, all component numbers are zero and no move is possible. Its mex is zero, matching the xor formula and supplying the induction base.

The special target T=0 gives the winning-move rule. When S>0, zero is smaller than S, so the proof supplies a component that can be changed to make the new xor exactly zero. This is the analogue of ordinary Nim's highest differing bit argument.

### What it costs

If the games share a state DAG, compute Grundy values once in O(V+E) time. For a combined position with t components, the xor takes O(t) time and O(1) extra storage beyond the given states.

Recovering a move first checks candidate targets gi XOR S. Once a component has a smaller target, scan its legal outgoing edges to find a state with the required Grundy number. If its outdegree is d, this search costs O(t+d). The mex theorem guarantees at least one matching edge.

The positions themselves can have different graph structures. In that case compute each component's table separately. The final combination still requires only the list of current nimbers.

If a legal move splits one component into multiple independent subgames, its successor value is the xor of the new components' Grundy values. To compute the whole original component's Grundy number, take the mex over those successor xor values. This is why some game states require both mex and xor in one recurrence.

### C++20 code

{{code: GAM-02/grundy.hpp region=sums}}

nimber_sum looks up the Grundy number of each selected state and xors them together. The states vector can contain the same vertex label more than once because several independent tokens may occupy identical game states.

winning_option first calculates the current xor. If zero, it returns {-1,-1}. Otherwise it examines each component and computes its target. If the target is not smaller than the current value, skip that component. On a component with smaller target, its option list must contain at least one matching value, so return that component index and successor label.

{{code: GAM-02/grundy.hpp region=split}}

This routine demonstrates a game in which splitting a heap creates independent components. A heap of size s can be split into two unequal positive sizes a and s-a. The loop enumerates every unordered unequal split exactly once by requiring a < s-a. Since both parts are smaller than s, their values were already computed. The xor g[a]^g[s-a] represents the combined successor game.

### Example problem E1

Several heaps of stones are placed on a table. A player chooses a single heap and splits it into two nonempty heaps of unequal size. Play ends when no heap can be split, and the player who makes the last split wins.

A single heap of size one or two has no legal unequal split and therefore Grundy zero. Size three can split into 1+2, whose xor is zero, giving Grundy one. Size four can split into 1+3, whose xor is one, giving Grundy zero. Size five can split into 1+4 (value zero) or 2+3 (value one), giving Grundy two.

Continuing the calculation gives g[6]=1, g[7]=0, g[8]=2 and g[9]=1.

| Size | Legal split successor values | Grundy |
|---|---|---:|
| 3 | 0 | 1 |
| 4 | 1 | 0 |
| 5 | 0,1 | 2 |
| 6 | 2,0 | 1 |
| 7 | 1,2,1 | 0 |
| 8 | 0,1,3 | 2 |
| 9 | 2,0,0,2 | 1 |

For size eight, the splits are 1+7, 2+6, and 3+5. Their xor values are respectively zero, one and three, so mex is two. For size nine, the splits give values two, zero, zero and two; mex is one.

Now start with heaps of sizes eight and five. Their Grundy numbers are two and two, total xor zero. The position is losing. Although each heap individually has a winning splitting move, their combination does not.

For heaps of sizes nine and five, the numbers are one and two, total xor three. Choose the five-sized heap, whose target value is one. Splitting five as 2+3 yields xor 0 XOR 1=1, leaving the combined numbers 1,0,1, total zero.

The bottom-up calculation through size N performs O(N^2) split iterations. Store the values in one array and reuse them for every actual heap. The number of possible whole-game configurations may be enormous, but we avoid building the full state product.

### When independence fails

Suppose two tokens move on a common board, and a token is not allowed to enter a square occupied by the other. The legal moves of one token depend on the other token's position. This couples the components, so their individual Grundy numbers cannot automatically be xored.

Similarly, if each player must move both tokens simultaneously, the successor relation changes multiple components at once. The sum theorem describes exactly one component move per turn.

In such cases, a full combined state or a different decomposition is necessary. The theorem applies only after establishing that the component moves are independent.



### Where the picture breaks

The imagined Nim heaps are independent components played one at a time. If moving one component changes the legal moves available in another, their separately calculated Grundy numbers may no longer combine by xor. Check the actual move rule.

### Mistakes and misconceptions

> [!watch] Adding the numbers
> Two parts with the number 1 add up to 2, "won". But the second player answers every move in the other part and wins. `1 XOR 1 = 0` is right. Use `^`, and also in the search for a move.

> [!watch] Xoring winning-losing Booleans
> All positive values are winning alone, but 1 and 2 have different nimbers. Retain full Grundy numbers.

> [!watch] Moving in two parts at once
> To bring the XOR to 0 you may think of changing two heaps. One turn allows one part only. The theorem promises that a **single** suitable move exists: find a part with `g XOR S < g`, and move it to this number.

> [!watch] Using a larger target when searching for a move
> The parts have the values 1, 2 and 7, and the XOR is 4. The first part would need the value `1 XOR 4 = 5`. The mex promises only that all **smaller** values can be reached, and 5 may not exist. The third part needs `7 XOR 4 = 3`, and that is certain. Look for a target below the present value.

> [!watch] Forgetting that a move can create two parts
> Splitting a heap of 5 into 2 and 3 gives one successor, and its number is `g(2) XOR g(3)`. If you put `g(2)` and `g(3)` into the mex separately, you describe a different game. First XOR, then mex.

> [!watch] Including equal splits in Grundy's unequal-split game
> The rule forbids splitting 4 into 2+2. Stop the loop before a equals s-a.

> [!watch] Using the theorem for a misère sum
> There are two heaps with one stone, and whoever takes the last stone **loses**. The XOR is 0 and says "lost". But you take one, and the opponent must take the last one. So you win. The theorem is proved for "no move means lost". Read the final rule before you use it.

### Check yourself

What is the xor of Grundy values 3,3,1?

<details class="answer">
<summary>Equal values cancel.</summary>

One: the two 3s cancel each other.

</details>

If S=5 and gi=7, what is the target?

<details class="answer">
<summary>XOR current with total.</summary>

2, since `7 XOR 5 = 2`, and that is smaller than 7. So a move to a state with number 2 exists.

</details>

Why does no successor have the same combined xor?

<details class="answer">
<summary>One component changes to a different value.</summary>

A move changes one part from `g` to a different value `h`. The total changes by `g XOR h`, and that is not 0.

</details>

Why can a target smaller than the combined xor always be achieved?

<details class="answer">
<summary>Look at the highest differing bit.</summary>

Some part has the highest changed bit set. Its new target is smaller than its value, and the mex promises that every smaller value can be reached.

</details>

What is the value of a split into subgames of Grundy 2 and 3?

<details class="answer">
<summary>Combine independent subgames.</summary>

`2 XOR 3 = 1`. The two new parts are one successor together.

</details>

Can two identical winning components form a losing combined position?

<details class="answer">
<summary>Use x XOR x.</summary>

Yes. Equal numbers cancel, and the second player copies each move in the other part.

</details>

### Change one thing

Start with two independent states of Grundy two and one. The combined xor is three. Choose the value-two component and target value one, since 2 XOR 3=1. The resulting two values one and one cancel to zero.

### Variants and extensions

A disjunctive sum may contain components governed by different impartial rule sets, as long as they share normal play and moves affect one component independently. Calculate each Grundy number by its own recurrence before xoring the results.

A collection of games with known values, from Kayles to Hackenbush, is in [[GAM-02.07]].

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: GAM-02/03.trace.md}}

### Quick recap

The Grundy number of independent normal-play components is their xor. The mex proof guarantees a winning move changes one component to the required smaller target. If a move splits a game into subgames, xor the new components before taking the mex over choices.
