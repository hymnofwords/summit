---
id: GR-03.06
title: "Modelling a story as a graph"
level: L4
hard: false
prereqs: [GR-03.05]
cues: ["modelling a story as a graph", "turn a puzzle into a graph", "graph modelling", "situations are nodes and moves are edges", "implicit graph", "river crossing puzzle", "wolf goat cabbage", "combination lock", "fewest moves puzzle", "bitmask of who is where", "forbidden states", "choose BFS or 0-1 BFS or cycle check", "what are the nodes", "what are the edges", "which tool fits the question", "state graph of a game"]
---

> [!story] The board game of situations
> Maribel designs board games. To test a new puzzle she draws one big board with a square for **every situation** the puzzle can be in, and an arrow for every legal move from one situation to another. A situation that breaks the rules gets no square. Her question "What is the fewest number of moves to win?" now has a plain meaning: how short is the shortest road from the starting square to the winning square? She never plays the puzzle at all. She reads the answer off the board.

Most of the techniques in this topic work on a graph that is *given*: nodes, edges, maybe a grid. Many contest problems give you a story instead. Cabbages and goats, jugs and taps, locks and keys, robots and rooms. No graph is mentioned anywhere. The first and most important step is to see the graph yourself.

This section is that step. It gives a short routine for turning a story into a graph, and a table that says which of the tools from this topic fits which question. The two examples are small puzzles, chosen because their graphs are easy to draw and the search is easy to check.

### The picture: a board of situations

> [!picture] One square for every legal situation
> A story becomes a graph by listing its situations and its moves.
>
> | In the puzzle | In the graph |
> |---|---|
> | a complete description of "who is where" | a node: a **state** |
> | a legal move | an edge from one state to the next |
> | a situation that breaks a rule | a state that does not exist, or has no edges in |
> | the starting position | the source node |
> | "everyone is across the river" | the goal node, or a set of goal nodes |
> | "fewest moves" | the shortest path in edges |
> | "can it be done at all" | reachability of the goal |
> | "does the game ever repeat" | a cycle in the state graph |

![A chain of eight states for the wolf, goat and cabbage puzzle, each shown as the animals on the right bank and which bank the farmer is on. Seven arrows join them from the state with nobody across to the state with all three across. Below, two dashed boxes show that wolf and goat alone, and goat and cabbage alone, are not states and have been removed.](img/crossing.svg)

The picture shows the puzzle of the wolf, the goat and the cabbage as a graph. Of the 16 ways to place the farmer and three animals on the two banks, only 10 respect the rules. The shortest road through these 10 situations has 7 arrows, which is the answer to the puzzle.

The trace shows the same search as a table. Each row is one state along the shortest road, written out in words and as a mask of bits.

{{trace: GR-03/crossing.trace.md}}

### The idea in plain words

**Five questions turn a story into a graph.**

1. **What is a state?** Everything that decides which moves exist and whether the goal is reached. Write it as a short tuple or a bitmask.
2. **What is a move?** A legal step from one state to another. Write it as a rule that produces the next states from a given state.
3. **What does a move cost?** If every move counts as one, use BFS. If some moves are free, use [[GR-03.02]]. If other costs appear, use [[GR-04]].
4. **Where do we start and what is the goal?** One start state, and a goal that may be many states.
5. **How many states are there?** Multiply the sizes of the parts. If the number is small enough to store, the plan is feasible.

**Which tool for which question.**

| The question | The graph is | The tool |
|---|---|---|
| Can the goal be reached at all? | any | BFS or DFS from the start ([[GR-02]]) |
| Fewest moves, all moves equal | unweighted | BFS ([[GR-02.04]]) |
| Fewest moves, from several starts | unweighted | multi-source BFS ([[GR-03.01]]) |
| Cheapest, with free and paid moves | costs 0 and 1 | 0-1 BFS ([[GR-03.02]]) |
| Position is not enough | state graph | BFS over states ([[GR-03.03]]) |
| Can the process go on for ever, or is there a deadlock? | directed | cycle detection ([[GR-03.04]]) |
| Show the loop itself | any | parents and walking back ([[GR-03.05]]) |
| Other costs | weighted | Dijkstra and relatives ([[GR-04]]) |

**Remove illegal states early.** A state that breaks a rule is not a node. Test the rule on the new state when a move produces it, and skip it. For the river puzzle the test is "is a forbidden pair alone on a bank without the farmer?".

**Use a bitmask for yes-or-no parts.** A row of `n` items that are each on the left or on the right, a set of lamps that are on or off, keys held or not: each is a bit. A bitmask turns the state into a number from 0 to `2^n - 1`, and a flip is `s ^ (1 << i)`.

**Moves are generated, not stored.** You never build the graph. You write a function that, given a state, lists its neighbours. The search calls it when it takes a state from the queue.

**Check the model on a tiny case.** Draw the graph for the smallest input by hand, or write the plain program that relaxes every state until nothing changes. If the model and the story disagree, the model is wrong, not the story.

### A tiny example by hand

**The river crossing.** A farmer has a wolf, a goat and a cabbage. The boat holds the farmer and at most one of the three. The wolf must not be left with the goat, and the goat must not be left with the cabbage, unless the farmer is with them.

1. **State.** Four bits: wolf, goat, cabbage, farmer. Bit `i` is 1 if that one is on the right bank.
2. **Moves.** The farmer crosses alone, or takes one of those on his own bank. Every crossing flips the farmer's bit, and the passenger's bit if there is one.
3. **Legal states.** A state is legal if the wolf and goat are not together on a bank without the farmer, and the goat and cabbage are not together without the farmer. Of the 16 masks, 10 are legal.
4. **The road.** From `0000` (everything on the left): take the goat across (1), come back alone (2), take the wolf across (3), bring the goat back (4), take the cabbage across (5), come back alone (6), take the goat across (7). After seven crossings the mask is `1111`.

**The combination lock.** A lock has two wheels with digits 0 to 9 and starts at `00`. One move turns one wheel one step, and 9 and 0 are neighbours. The setting `01` is forbidden, and the target is `02`.

1. **State.** The pair of digits, 100 states.
2. **Moves.** Four from each state (two wheels, two directions), all legal unless the new setting is forbidden.
3. **Search.** Turning the second wheel up from `00` gives `01`, which is forbidden. Turning it down gives `09`, `08`, and so on, which is a long way round. A shorter way: turn the first wheel to `10`, turn the second wheel to `11` and `12`, then turn the first wheel back to `02`. That is 4 moves, the answer.

### The precise version

The river crossing, for `n` items and any list of forbidden pairs: the state is a mask of `n + 1` bits, the moves are "farmer alone" and "farmer with item `i`" for each item on his bank, and a new state is accepted only if it is safe.

{{code: GR-03/crossing.teach.cpp region=solve}}

The lock, for `w` wheels: the state is the number with `w` digits, a move changes one digit by plus or minus one with wrap-around, and forbidden settings are marked as blocked before the search.

{{code: GR-03/lock.teach.cpp region=solve}}

Rules to remember:

1. **Write the state in words** before writing code.
2. **Write the moves as a rule** that produces the next states from a state.
3. **Reject illegal states** the moment a move produces them.
4. **Use bitmasks** for sets of yes-or-no facts.
5. **Count the states** and compare with the limits.
6. **Choose the tool by the question:** reachability, fewest moves, costs, cycle.
7. **Test the model** with a plain program that relaxes every state, or with a hand-drawn graph, on small inputs.

### Why it works

**In one breath.** A legal sequence of moves is exactly a walk in the state graph, so questions about sequences become questions about walks.

**The full argument.** Define the state graph `G`: its nodes are all legal states, and there is an edge `s → t` exactly when one legal move turns `s` into `t`. *Every legal play is a walk.* A play starts at the start state, and each move goes along an edge, so the play is a walk from the start. *Every walk is a legal play.* An edge exists only for a legal move, and a node exists only for a legal state, so a walk from the start never leaves the rules. So plays and walks are in one-to-one correspondence, and the number of moves of a play equals the length of the walk. The shortest play is the shortest walk, which BFS finds; reaching the goal is reachability; a play that can go on for ever is a cycle. The only thing to take care of is that the *state is complete*: if two situations that differ in a way that matters were given the same state, the graph would allow walks that are not plays or forbid plays that are legal.

**Check on the tiny examples.** The river puzzle has 10 legal states, and the search reaches all 10, which the trace shows. The shortest road has 7 arrows. For the lock the search finds the four-move detour around the forbidden setting. The stress tests compare each search with a plain program that relaxes every legal move from every state until no distance changes, on a thousand random puzzles each.

### What it costs

The cost is the number of states times the number of moves per state. For the river puzzle with `n` items, that is `2^(n+1) * (n + 1)` moves, times the cost of the safety test (`O(p)` for `p` forbidden pairs). With `n = 12` that is a few hundred thousand operations. For the lock with `w` wheels it is `10^w * 2w`; five wheels give 100 000 states.

The risk in modelling is not the search but the size of the state. A good habit is to write the count of states first and check that it is at most about `10^7`.

### Example problem E1: river crossing

> **Problem.** A farmer and `n` items are on the left bank. The boat carries the farmer and at most one item. `p` pairs `a b` of items must never be left alone together on a bank without the farmer. Print the fewest crossings needed to bring everyone to the right bank, or `-1` if it is impossible.
>
> Limits: `1 ≤ n ≤ 12`, `0 ≤ p ≤ n (n - 1) / 2`.
>
> Example: three items (wolf 1, goat 2, cabbage 3) with the pairs `1 2` and `2 3` have answer 7.

**Plan.**
1. **State** as a mask of `n + 1` bits: bit `i` for item `i + 1`, bit `n` for the farmer; 1 means "on the right bank".
2. **Safe test** for a mask: for every forbidden pair, if both items are on the same bank and the farmer is on the other one, the mask is not safe.
3. **Moves** from a mask: flip the farmer bit alone, or flip it together with the bit of any item on the farmer's bank.
4. **BFS** from mask 0 to the mask with all bits 1.

{{code: GR-03/crossing.teach.cpp region=solve}}

The first state taken out of the queue that equals the goal mask gives the shortest answer. States not reachable by legal moves are never visited, even though they exist as masks. If no safe mask leads to the goal, the queue empties and the answer is `-1`, which happens, for example, when three items are all forbidden in every pair.

The program was compared with a plain one that relaxes every legal crossing from every state until no distance changes. The random inputs have up to 6 items and up to 4 forbidden pairs. The hand-made inputs include one item, two items with and without a forbidden pair, the chain wolf-goat-cabbage, three items that all clash (answer -1), four items in a chain and in a ring, five items with no pairs, and six items with five pairs.

**Cost.** `O(2^n * n * p)`.

**Contest version.**

{{code: GR-03/crossing.contest.cpp region=snippet}}

### Example problem E2: combination lock

> **Problem.** A lock has `w` wheels (`1 ≤ w ≤ 5`) with the digits 0 to 9. It starts at `00...0` and the target is a given setting. One move turns one wheel one step up or down, where 9 and 0 are neighbours. `f` settings are forbidden and may never be shown. Print the fewest moves, or `-1` if it is impossible (this includes a forbidden start or target).
>
> Limits: `0 ≤ f ≤ 10^w`.
>
> Example: `w = 2`, target `02`, forbidden `01`: the answer is 4.

**Plan.**
1. **State** as the number formed by the digits, from 0 to `10^w - 1`.
2. **Blocked array** for the forbidden settings. If the start or target is blocked, the answer is `-1`.
3. **Moves:** for each wheel `i` with place value `10^i`, change the digit to `(digit + 1) % 10` and to `(digit + 9) % 10`.
4. **BFS** from 0 to the target.

{{code: GR-03/lock.teach.cpp region=solve}}

The new setting is built by changing only the digit of the chosen wheel: `s + (newDigit - digit) * place`. A wheel moves in two directions, written as `+1` and `+9` modulo 10, which avoids a branch for the wrap-around.

The program was compared with a plain one that relaxes every move from every setting until nothing changes, using the settings as strings. The random inputs have 1 to 3 wheels, a random target and between 0 and half of all settings forbidden. The hand-made inputs include one wheel with no restriction, with the target 9 (one step round the end), with the digits 4 and 6 forbidden (answer -1), a forbidden start, a forbidden target, `55` on two wheels, a target behind a wall of forbidden settings, and four wheels with no restriction.

**Cost.** `O(w * 10^w)`.

**Contest version.**

{{code: GR-03/lock.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the board of situations stops helping
> The board explains the modelling. It leaves out some difficulties.
>
> | The board says | What to remember |
> |---|---|
> | draw a square for every situation | you cannot draw millions of squares; you generate neighbours on demand and store only the distance array |
> | the squares are all the situations | the count may be too large. A state with 40 yes-or-no parts has `2^40` values, and BFS cannot touch them all |
> | moves are reversible | many are not. A bit that only goes from 0 to 1, or a door that locks behind you, makes the graph directed |
> | the goal is a single square | often many. "No jug empty", "any key collected": the test is on a part of the state |
> | each arrow is one move | if arrows have costs, the shortest road in edges is not the cheapest. Check the costs with the table above |
> | a model always exists | some stories have no small state. Then the answer needs a different idea, such as a formula or a greedy rule |

### Mistakes and misconceptions

> [!watch] Putting too little in the state
> A robot with a key and one without are different states. If the key is left out, the model finds routes the story does not allow.

> [!watch] Checking the rule on the wrong bank
> In the river puzzle the rule applies to the bank the farmer has *left*. Testing only the bank he arrived at misses the dangerous one.

> [!watch] Counting the farmer's own bit as an item
> The farmer is not one of the items. With `n` items there are `n + 1` bits, and the goal mask has all of them set.

> [!watch] Forgetting that the start or the goal may be illegal
> A forbidden start or target makes the answer `-1` at once. Test for it before the search, or the loop may report a path to a state that should not exist.

> [!watch] Wrapping the digit the wrong way
> Turning a wheel down from 0 gives 9, not -1. Use `(digit + 9) % 10`, or add 10 before taking the remainder.

> [!watch] Choosing a tool from the topic and not from the question
> A problem that sounds like a BFS but has costs of 0 and 1 needs the deque, and one with several different costs needs Dijkstra. Read the question and the costs before choosing.

> [!watch] Treating every move as reversible
> From the number 3 you may go to 6 by doubling, but not from 6 back to 3. If you store such a move in both directions, the search uses steps that the story does not allow, and the answer is too small. The same care is needed if you search backwards from the goal: use the moves that lead **into** a state.

### Check yourself

**1. The state.** A robot walks on a grid and may carry a package, which it picks up at one cell and drops at another. What is the state for "fewest steps to deliver"?

<details class="answer">
<summary>Show answer</summary>

`(row, column, carrying)` with `carrying` 0 or 1. The same cell with and without the package has different futures: only the second can deliver.

</details>

**2. Count.** A puzzle has 15 lamps that are each on or off, and one robot on a 10 by 10 floor. How many states?

<details class="answer">
<summary>Show answer</summary>

`2^15 * 100 = 3 276 800`. That is small enough for a BFS with an array of distances.

</details>

**3. Hand run.** In the river puzzle with the wolf, the goat and the cabbage, only the pair (wolf, goat) is forbidden. What is the fewest number of crossings, and why is it smaller than 7?

<details class="answer">
<summary>Show answer</summary>

Five. Take the goat across, return alone, take the cabbage across, return alone, take the wolf across. The goat and the cabbage may stay together, so nobody has to be brought back. In the original puzzle the goat clashes with both, which forces the extra trip with the goat on the way back.

</details>

**4. Lock moves.** The lock has 3 wheels and shows `909`. What are the neighbouring settings?

<details class="answer">
<summary>Show answer</summary>

Six. The first wheel gives `009` (9 wraps to 0) and `809`. The second wheel gives `919` and `999` (0 wraps down to 9). The third wheel gives `900` and `908`.

</details>

**5. Which tool?** A graph has costs 0, 1 and 2 on its edges and you need the cheapest road. Which tool from this topic?

<details class="answer">
<summary>Show answer</summary>

None. The deque works only for costs 0 and 1. Costs 0, 1 and 2 need Dijkstra's algorithm ([[GR-04]]), or splitting every cost-2 edge into two cost-1 edges.

</details>

**6. Spot the bug.** A student tests the river rule only on the bank the farmer has arrived at. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

The danger is on the bank he leaves behind, where nobody watches. Testing the arrival bank accepts moves that leave the wolf with the goat on the old bank, and the model reports crossings that the story forbids.

</details>

### Variants and extensions

- **Printing the plan.** Store the parent state of each state and walk back from the goal, as in [[GR-02.05]]. The trace does exactly this.
- **Several goals and many starts.** Put all starts in the queue ([[GR-03.01]]), and stop at any goal state.
- **Games for two players.** Who wins from each state is a different question (win, lose, draw) and needs backward reasoning on the state graph; this is a topic of its own.
- **Counting plans.** The number of different shortest plans can be counted by adding a counter to each state during BFS ([[DP-01]]).
- **Large state spaces.** When the state graph is too big, search from both ends, or use a heuristic ([[SRC-07]]).

### What to practise next

- Move on to the Practice problems of this topic and to [[GR-04]] for weighted shortest paths.
- Model a puzzle of your own (three jugs, a sliding puzzle with four tiles) and write the state, the moves and the number of states before any code.
- Take three of the problems in this topic and write down, for each, the state, the move rule and the tool.

### Quick recap

- A story becomes a graph: states are nodes, legal moves are edges.
- Define the state first, count the states, and drop illegal states as moves create them.
- Use a bitmask for yes-or-no parts, and generate neighbours on demand.
- The tool follows the question: reachability, fewest moves, free and paid moves, extra information, cycles.
- Check the model against a plain program on tiny inputs.
- A good model fits the limits; if the state is too large, look for another idea.
