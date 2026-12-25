---
id: GR-01.05
title: "Implicit graphs"
level: L3
hard: false
prereqs: [GR-01.02]
cues: ["implicit graph", "graph defined by rules", "states as nodes", "moves as edges", "neighbour function", "generate neighbours on the fly", "state space", "visited table", "grid neighbours with direction arrays", "bitmask states", "number transformation graph", "puzzle as a graph", "no adjacency list needed", "reachable states count", "toggle buttons", "xor basis rank", "huge graph that is never stored", "reachable numbers"]
---

> [!story] The combination lock
> Isla has a lock with four wheels, each showing a digit, and a rule on its side: one move turns one wheel up or down by a step. Nobody has written down all ten thousand settings, and nobody has drawn the lines between settings that are one move apart. She does not need to. Given any setting, say 4172, she can say at once what its neighbours are: 5172, 3172, 4272, 4072, and so on. If you ask her whether 0000 can reach 9999, she explores by trying moves from the settings she has found, and she keeps a tick sheet of settings already seen. The graph exists, with ten thousand nodes and eighty thousand edges, but only the rule and the tick sheet are ever written down. An **implicit graph** is a graph given by its rules.

In many contest problems the graph is never in the input. The statement gives a *state* (a board, a number, a set of switches) and a list of *moves*. The nodes are all the states, an edge joins two states one move apart, and the question is a graph question: can this state be reached, how many states can be, how many moves does it take. Writing the graph down would be impossible or wasteful, so you write a function that computes the neighbours of a state when it is asked for.

### The picture: a lock and a tick sheet

> [!picture] States, moves and a tick sheet
> The rule produces neighbours on demand; the only stored thing is which states have been seen.
>
> | In the lock story | In the program |
> |---|---|
> | a setting of the wheels | a state: a number, a mask, a pair `(row, column)`, a board |
> | a move of one wheel | an edge to a neighbouring state |
> | the rule on the side of the lock | the neighbour function: state in, list of states out |
> | "which settings have I tried?" | the `seen` table, indexed by state |
> | ten thousand settings | the number of nodes; it decides the size of `seen` |
> | exploring by trying moves from found settings | a search (depth-first or breadth-first, see [[GR-02]]) |
> | a setting nobody can reach | a node that never enters the stack or queue |

![Starting from the number one, the rules double a number or add three. The first layers are one; two and four; five, eight and seven; ten, sixteen, eleven, fourteen. Arrows show only first discoveries.](img/lock.svg)

Why is there no arrow from 2 to 4? Doubling 2 is legal, but 1 already discovered 4 by adding 3. Arrows here show the first discovery of each number. From 8, doubling discovers 16 and adding 3 discovers 11.

The trace explores the numbers that can be made from 1 with the two moves "double" and "add 3", never going above 20. It takes a number from a queue, computes its neighbours at that moment, and marks the new ones.

{{trace: GR-01/implicit.trace.md}}

Fourteen numbers are reached, and six (3, 6, 9, 12, 15, 18) are not. All of them are multiples of 3, and none can be made from 1: doubling or adding 3 never turns a non-multiple of 3 into a multiple. The explorer found this without being told, as a side effect of the rule.

### The idea in plain words

**Three things define an implicit graph.**

1. *A way to name states.* A number, a bitmask, a coordinate pair, a short string. The name must be exact, so that two equal states have equal names, and it should be cheap to compare, because the `seen` table is indexed by it.
2. *A neighbour function.* Given a state, it lists the states one move away, and it checks the rules (stay on the board, stay below the limit, do not cross a wall).
3. *A visited structure.* An array or a hash set telling you whether a state has been found already. It is the only memory the graph needs.

**Grids are implicit graphs.** A grid cell `(r, c)` has up to four neighbours. Instead of an adjacency list, use two small arrays of row and column steps and test the bounds:

{{code: GR-01/snippets.cpp region=neighbour-fn}}

Everything in this article, and all of [[GR-02.03]], rests on this function. Writing the four directions as a loop avoids copying four near-identical lines, which is where typing errors hide.

**Masks are states.** A set of switches, each on or off, is a number below `2^n`; a move that toggles some of them is `state ^ button`. For `n` up to about 20 you can keep a `seen` array of size `2^n`.

**Choosing the state is the real skill.** The state must hold exactly what the question depends on, and nothing more. In a puzzle where the position and the number of moves matter, add the moves to the state only if the rules change with them. A state that holds too little merges situations that should be different, and the answer is wrong. One that holds too much has too many nodes, and the program is slow.

**The size of the graph is the product of the options.** Ten wheels with ten digits each is `10^10` states: too many to tick. Count the states before you write code. If the count is a few million, the plain search works. If it is far larger, either the structure gives a shortcut (the example with lamps below) or the problem wants a different idea.

### A tiny example by hand

The numbers up to 12 reachable from 1 with "double" and "add 3".

- Start: found `{1}`. Take 1: neighbours 2 and 4, both new. Found `{1, 2, 4}`.
- Take 2: neighbours 4 (seen) and 5 (new). Found `{1, 2, 4, 5}`.
- Take 4: neighbours 8 and 7, both new. Take 5: neighbours 10 and 8; 10 is new.
- Take 8: neighbours 16 (over the limit) and 11 (new). Take 7: neighbours 14 (over) and 10 (seen).
- Take 10 and 11: both have neighbours above 12, nothing new.
- Found: `1, 2, 4, 5, 7, 8, 10, 11`, eight numbers. The multiples of 3 up to 12 (3, 6, 9, 12) are missing, as in the trace.

### The precise version

The skeleton is the same every time: a table of seen states, a worklist, and a loop that asks the neighbour function. The rules of the problem live only in the neighbour function.

{{code: GR-01/reach.teach.cpp region=solve}}

Rules to remember:

1. **Test the limit before you build the neighbour.** `2 * x` can overflow a 32-bit `int` when `x` is large; compare in `long long`, or test `2LL * x <= limit`.
2. **Mark a state when you add it, not when you take it.** Then it can enter the worklist at most once.
3. **Size the** `seen` **table by the number of states,** and check that the memory fits (`2^20` flags is a megabyte; `2^30` is not).
4. **Index states from zero,** or shift them, when a coordinate can be negative.
5. **Count the states first.** If there are `10^9` of them and the time limit is a second, a visited table is the wrong tool.
6. **Write the neighbour function once** and keep every rule of the problem inside it.

### Why it works

**In one breath.** A search that marks each state when it is first found visits every reachable state exactly once, because each state is put into the worklist once and each put is followed by one look at its neighbours.

**The full argument.** We show that the search reaches exactly the states reachable from the start.

*Nothing unreachable is found.* A state enters the worklist only as a neighbour of a state already taken out of it, so it is one move from a state that is reachable (by induction on the order of discovery, starting with the start state). So every found state is reachable.

*Every reachable state is found.* Suppose a state `t` is reachable through the moves `s = x₀, x₁, …, x_k = t`, and suppose `t` is never found. Let `x_i` be the first state on this chain that is never found (it exists, and `i ≥ 1` since `x₀` is found at the start). Then `x_{i-1}` was found, so it was put into the worklist, and the loop only stops when the worklist is empty, so it was also taken out and its neighbours examined. `x_i` is one of its neighbours, so `x_i` was found: a contradiction.

*The cost.* Each state is added once and taken out once. Taking a state out costs the time of the neighbour function, which is a constant here (two or four neighbours). The total is `O(states × cost of the function)`, plus the cost of building `seen`.

**Check on the tiny example.** Eight numbers are found, in a graph where a state's neighbours are computed twice at most, so 16 neighbour tests in all. The unreached numbers are all multiples of 3, and no move produces a multiple of 3 from a non-multiple.

### What it costs

If there are `S` states and the neighbour function costs `c`, the search costs `O(S · c)` time and `O(S)` memory for the table. For a grid with `R × C` cells and four directions, that is `4RC`. For `n` switches it is `2^n` times the number of buttons. If `S` is too large to store, you need a smaller state or a formula. The lamp problem below is such a case: the states number `2^20`, but a short argument counts them without visiting any.

### Example problem E1: reachable numbers

> **Problem.** Given `N` (`1 <= N <= 10^6`), start from the number 1. A move takes `x` to `2x` or to `x + 3`, but never above `N`. How many different numbers (including 1) can be reached?
>
> Sample input: `20`. Sample output: `14`.

**Plan.**
1. **States:** the numbers `1..N`. **Neighbour function:** the two moves, with the bound.
2. **Worklist and** `seen`, as in the skeleton above, starting with 1.
3. **Count** the states as they are found.

{{code: GR-01/reach.teach.cpp region=solve}}

The program was compared with a brute-force program that repeats a sweep over all numbers, adding any number that is one move from a number already known, until nothing changes. The random inputs have `N` mostly between 1 and 400 and sometimes between 1 and 12. The hand-made inputs include `N` from 1 to 7, and then 10, 100, 1000, 999,999 and 1,000,000.

**Cost.** `O(N)`: each number is added once, and has two neighbours.

**Contest version.** The same loop with a queue and the two neighbours written in a loop over a braced list. The multiplication is done in `long long`.

{{code: GR-01/reach.contest.cpp region=snippet}}

### Example problem E2: the lamp panel

> **Problem.** A panel has `n` lamps (`1 <= n <= 20`), all off at the start, and `k` buttons (`1 <= k <= 20`). A button is given as a string of `n` digits; a `1` in position `i` means that pressing the button toggles lamp `i`. Buttons may be pressed any number of times, in any order. How many different on-off patterns can the panel show?
>
> Sample input: `4 3`, then the buttons `1100`, `0110`, `0011`. Sample output: `8`.

The three buttons are independent, so each can be pressed or not: `2³ = 8` patterns (pressing a button twice cancels it).

**Plan (the graph way).**
1. **State:** the lamp pattern as a mask below `2^n`. **Neighbours:** `state ^ b` for each button mask `b`.
2. **Search from 0** (all off) and count the patterns found.

{{code: GR-01/lamps.teach.cpp region=solve}}

The program was compared with a brute-force program that tries every subset of the buttons, `2^k` of them, and counts the different XOR totals. The random inputs have 1 to 8 lamps and 1 to 9 buttons. The hand-made inputs include one lamp with a button that does nothing, one lamp with a button that toggles it, three lamps with two buttons that act on different lamps, four identical buttons, three overlapping buttons, a panel of 20 lamps with 20 single-lamp buttons (`2^20` patterns), 20 buttons that each toggle two neighbouring lamps in a ring (`2^19` patterns), 20 buttons that all toggle every lamp, a random panel of 20 buttons, and 20 lamps with three buttons.

**Cost.** `O(2^n · k)`: up to 20 million neighbour tests, which is fine in a second.

**Contest version.** The graph is huge, but the answer has a pattern. Pressing buttons means adding the masks with XOR, so the reachable patterns are exactly the XOR-combinations of the buttons. If the buttons are *independent*, every subset gives a different pattern, so there are `2^k` of them. If some button can be made from the others, it adds nothing new. So the answer is `2^rank`, where the rank is the number of buttons in a maximal independent set. A **basis** finds it: keep a list of masks, and reduce each new button against them with `b = min(b, b ^ x)`. If the result is not zero, the button is independent: keep it. The answer is `2^(basis size)`.

{{code: GR-01/lamps.contest.cpp region=snippet}}

**Why does each independent button double the count?** Suppose the first two buttons are `101` and `011`. They produce `000`, `101`, `011` and `110`. Another button `110` adds nothing because the first two together already do its job. A button `001` is different. Pressing it on those four patterns gives `001`, `100`, `010` and `111`. None was in the old set. If even one new pattern matched an old one, combining those two old patterns with XOR would reproduce the button, contradicting independence. Each independent button therefore doubles the number of patterns.

**Check the width before reusing the code.** This program uses an `int` mask, `1 << j` and a 32-byte input buffer for the stated limit of 20 lamps. The method extends to 60 lamps only after changing the representation. Use a string for the row, 64-bit unsigned masks throughout and `1ULL << j`. Check that the final count fits too.

### Where the picture breaks

> [!picture] Isla's lock has a small, nice state space
> The lock has ten thousand settings and a rule that is simple to apply. Real problems break that comfort in several ways.
>
> | The lock says | The problem can also say |
> |---|---|
> | ten thousand settings is small | the state space can be `10^9` or larger: you cannot tick a table |
> | the rule is the same everywhere | moves may depend on more than the state: time, a counter, a keys-held set; these must go into the state |
> | settings are numbers | a state can be a board, a string or a set: it needs a hash or an encoding |
> | moves undo each other | moves may be one-way; then a state can be reachable but unable to return |
> | the tick sheet shows reachability | the question may need distances or paths; a plain tick sheet does not give them ([[GR-02.04]]) |

### Mistakes and misconceptions

> [!watch] A state that forgets something
> If the rules depend on how many moves have been made, or on which keys are held, and the state does not include that, two different situations get one name and the search skips one of them.

> [!watch] A state that remembers too much
> A robot walks on a grid of 1000 × 1000 cells, and you store (cell, number of moves), with up to 1000 moves. That can be 10^9 states instead of 10^6. The rules never ask for the number of moves, and the BFS knows the distance anyway. Keep in the state only what changes the **future** moves.

> [!watch] Marking on removal instead of insertion
> If `seen` is set only when a state leaves the worklist, the same state can enter several times, and the worklist can grow beyond the number of states.

> [!watch] Overflow before the bound test
> At `x = 2^30`, `2 * x` already exceeds a signed 32-bit integer. The comparison with `N` comes too late. Use `2LL * x <= N`.

> [!watch] Grid bounds written four times
> You copy the block for "up" three times and forget one sign: "left" tests `c + 1 >= 0`. The search now reads column −1, but only when it reaches the left border. Such an error hides well. Keep two arrays, `dr` and `dc`, with four entries, and write the test for the border once.

> [!watch] Building the whole graph "to be safe"
> Creating the adjacency list of a graph with `10^7` nodes in memory first is wasteful and may not fit. Compute the neighbours on demand.

> [!watch] Not marking the start
> The start has distance 0. If only new neighbours are marked, pressing the same button twice leads back to it, and it gets the distance 2. It also goes through the worklist again. Mark the start and set its distance **before** the loop.

### Check yourself

**1. States.** A 3×3 sliding puzzle has eight numbered tiles and a gap. How many states does it have, and is a visited table feasible?

<details class="answer">
<summary>Show answer</summary>

`9! = 362,880` arrangements. A table is easy to hold, though only half of them (181,440) can be reached from a given start. A hash set or a table indexed by a permutation number works.

</details>

**2. Neighbours.** On an `R × C` grid with walls, how many neighbours does a cell in a corner have, at most?

<details class="answer">
<summary>Show answer</summary>

Two: the corner cell has two sides on the border, so only two of the four directions stay on the grid, and a wall can reduce it further.

</details>

**3. Which state?** You may press a button at most once, and the panel shows lamps. Is the lamp pattern enough as a state?

<details class="answer">
<summary>Show answer</summary>

No. A pattern says nothing about which buttons were used, and the rule depends on that. The state must include the set of pressed buttons (a mask of `k` bits), and the lamp pattern is then a function of it.

</details>

**4. Counting.** The lamps have 3 buttons: `110`, `011`, `101`. How many patterns, and why not `2^3`?

<details class="answer">
<summary>Show answer</summary>

Four. The XOR of all three is `000`, so the third button equals the XOR of the first two. The rank is 2 and the number of patterns is `2^2 = 4`: `000`, `110`, `011`, `101`.

</details>

**5. Overflow.** For `N = 1.5 · 10^9`, what goes wrong with `int y = 2 * x; if (y <= N)`?

<details class="answer">
<summary>Show answer</summary>

At `x = 1,073,741,824`, doubling gives `2,147,483,648`, one above the maximum signed 32-bit value. Computing `2 * x` in `int` has undefined behaviour. If a negative value happens to appear, it can pass `y <= N` and lead to an invalid index. Compute `long long y = 2LL * x;` before checking the bound.

</details>

**6. Memory.** About how many bytes does a visited table need for `n = 24` lamps, as a `vector<bool>` and as a `vector<char>`?

<details class="answer">
<summary>Show answer</summary>

`2^24` is about 16.8 million states: 2 MB as `vector<bool>` and 16.8 MB as `vector<char>`. Both fit, but the search then costs `2^24 × k` steps.

</details>

### Variants and extensions

- **Search on grids and boards** is the standard use: [[GR-02.03]] (flood fill) and [[GR-02.04]] (shortest paths on a grid) both use the neighbour function above.
- **States with extra information:** `(position, keys held)`, `(position, time modulo p)`, `(position, direction)`. They multiply the number of states.
- **Bidirectional search** starts from both ends of a huge implicit graph and meets in the middle, as in [[SRC-07]].
- **Hash sets of states** replace the table when states are boards or strings. Encode the state as an integer or a string and insert it into an `unordered_set`.
- **Heuristic search** (A star, IDA star) adds a guide to the worklist so that states near the goal are taken first. It is also in [[SRC-07]].

### What to practise next

- Continue with [[GR-01.06]]: reading graph input correctly, the last practical piece.
- Pick a small puzzle (the wheels of a lock, a sliding puzzle) and write the neighbour function and the `seen` table.
- Read [[GR-02.01]] to see the search loop as a recursive function.

### Quick recap

- In an implicit graph you generate neighbours from the current state. You save the edge lists, but still budget for the pending states and any visited, distance or parent tables.
- Write one neighbour function that holds every rule; keep the loop the same for every problem.
- Choose the state to hold exactly what the rules and the question depend on.
- Count the states before coding; the search costs the number of states times the work per state.
- Mark a state when you add it, and test limits before computing or in a wide integer type.
- When the state space is huge, look for structure: the lamp panel needs only the rank of the buttons.
