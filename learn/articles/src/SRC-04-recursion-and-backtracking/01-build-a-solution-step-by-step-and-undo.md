---
id: SRC-04.01
title: "Build a solution step by step and undo"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["build a solution step by step and undo", "backtracking", "choose explore undo", "recursion tree", "depth first search of choices", "partial solution", "state to restore", "generate all candidates", "pop_back after the recursive call", "forgot to undo", "count calls", "shared state versus copies", "complete search with recursion", "base case when the solution is complete", "try every choice"]
---

### Trying everything, in an orderly way

Some problems have no formula and no clever shortcut. They say *"find all the ways to …"* or *"does any arrangement exist such that …"*, and the number of candidates is small enough, perhaps a few million, that **trying them all** is fast enough. In [[SRC-01]] you tried candidates with loops. When the candidate is built from several choices in a row (which letter goes first, then second, then third), loops get awkward, because the number of nested loops depends on the input. **Recursion** solves this.

The method is called **backtracking**. You build a solution one choice at a time. After each choice you ask the same question again, on a slightly smaller problem: *what can I choose next?* When you run out of choices, or the solution is complete, you go **back** one step, change that choice, and carry on. The name says it: you walk forward making choices, and **back** when a branch is finished.

Three parts make every backtracking search:

1. **The state**: the partly built solution so far, and anything else you need to know to decide what may come next.
2. **The choices** at the current step: a loop over the options that are allowed.
3. **The undo**: after trying a choice, restore the state exactly as it was before, so that the next choice starts from the same place.

This section builds a first search from these three parts, counts how much work it does, and shows what goes wrong when the undo is forgotten. The next sections add the classic examples (queens, permutations, subsets) and the tool that makes the search fast (pruning).

> [!picture]
> **Everyday picture: a maze, a piece of chalk and a rubber.** You enter a maze with a piece of chalk. At each fork you pick a way and chalk an arrow on the wall, so you can see where you have been on the current path. If the path ends in a dead end, you walk back to the last fork, **rub out** the chalk you added since, and take the next unexplored way. When every way from a fork is explored, you rub out its arrow too and go back further. At any moment the chalk on the walls is exactly the path from the entrance to where you stand.
>
> | In the maze | In the search |
> |---|---|
> | the entrance | the empty solution |
> | a fork with several ways | a step with several allowed choices |
> | chalking an arrow on a way | making a choice: add it to the state |
> | walking down that way | the recursive call |
> | reaching the exit | a complete solution: record it |
> | a dead end | a state with no allowed choice left |
> | walking back to the fork | the recursive call returns |
> | rubbing out the chalk | the undo: `pop_back()`, `used[v] = false` |
> | the chalk shows the current path | the state always equals the choices made on the way here |

![A tree of choices for strings of length 3 with no two neighbouring ones. The current path 0, 01, 010 is highlighted. The choice 11 is shown as refused, and a note says chalk is added when stepping forward and rubbed out when stepping back.](img/chalk.svg)

### The idea in plain words

**A first problem.** List all binary strings of length `n` that never have two `1`s next to each other. For `n = 4` the answers are `0000 0001 0010 0100 0101 1000 1001 1010`, eight of them.

**The state.** The part of the string built so far, `current`. To decide what may come next we only need to know its last character.

**The choices.** At each step the next character is `0` or `1`. The choice `1` is allowed only if the last character is not `1`.

**The base case.** When `current` has length `n`, it is a complete answer: record it and return.

**The code shape.** Every backtracking function has the same three lines in the loop:

1. *choose*: `current.push_back(c);`
2. *explore*: `build();` (the recursive call)
3. *undo*: `current.pop_back();`

The undo is the line people forget. Without it the shared `current` keeps the choice, and the next sibling choice starts from a state that is no longer the one the parent had.

**The recursion tree.** Every call is a node, every choice is an edge to a child. The search visits the tree **depth first**: it follows one path all the way down, then returns and takes the next edge at the deepest fork that still has one. This is exactly how the call stack behaves ([[DS-03.01]]): the calls that are still running are a stack, and the chalk on the wall is the contents of that stack.

For `n = 4` the tree has 19 nodes (counting the root, and not counting the refused choices, which never become calls). The list of answers comes out in the order `0000, 0001, 0010, 0100, 0101, 1000, 1001, 1010`: since `0` is tried before `1` at each step, the answers appear in dictionary order, a handy property when a problem asks for the smallest answer or for answers in order.

**How much work?** The work is the number of nodes in the tree, times the work per node. A table for lengths 1 to 10 shows the pattern:

| length | answers | calls | all strings |
|---:|---:|---:|---:|
| 1 | 2 | 3 | 2 |
| 2 | 3 | 6 | 4 |
| 3 | 5 | 11 | 8 |
| 4 | 8 | 19 | 16 |
| 5 | 13 | 32 | 32 |
| 6 | 21 | 53 | 64 |
| 7 | 34 | 87 | 128 |
| 8 | 55 | 142 | 256 |
| 9 | 89 | 231 | 512 |
| 10 | 144 | 375 | 1024 |

The number of answers is 2, 3, 5, 8, 13, 21, …: each is the sum of the previous two (the Fibonacci numbers). This is a clue about why: a valid string of length `n` either ends in `0`, preceded by any valid string of length `n − 1`, or ends in `01`, preceded by any valid string of length `n − 2`. The calls grow at the same rate, and for large `n` the search has far fewer nodes than the `2^n` strings you would test by brute force, because it never builds a prefix that is already wrong. This idea, noticing a mistake early, is the subject of the **pruning** section ([[SRC-04.03]]).

**When only the count matters.** If the statement asks "how many", you do not need to build the strings. The state can shrink to the few facts that matter: here, *how many positions are left* and *was the last character a 1*. A function `count(left, lastWasOne)` returns the number directly. This is the first step towards dynamic programming, where such a function is computed once per state instead of once per path ([[DP-01]]).

**Shared state versus copies.** There are two ways to hand the state to the next call:

- *Share it and undo.* One `current` for the whole search, changed by `push_back` and restored by `pop_back`. This is fast, but you must not forget the undo.
- *Copy it.* Pass `current + c` by value. Each call has its own state, so there is nothing to undo. It is simpler, but each copy costs time proportional to the size of the state.

For small states copies are fine. For large ones (a board, a long string) share and undo.

### The precise version

The search for binary strings with no two neighbouring `1`s. Notice the three lines *choose / explore / undo*:

{{code: SRC-04/backtrack.cpp region=build-and-undo}}

The same search when only the count matters, with a tiny state:

{{code: SRC-04/backtrack.cpp region=count-only}}

The classic bug, with the undo line commented out:

{{code: SRC-04/backtrack.cpp region=forgot-to-undo}}

And a second opinion that tests every one of the `2^n` strings:

{{code: SRC-04/backtrack.cpp region=brute-masks}}

{{trace: SRC-04/backtrack.trace.md}}

The first block lists the eight strings for length 4 in the order the search finds them, with the number of calls, 19. The table shows answers 2, 3, 5, 8, … 144 and calls 3, 6, 11, 19, … 375 for lengths 1 to 10, next to `2^n`. The next line shows the careless version: without the undo it counts only 1 complete string for length 4, where the right count is 8. The last line says that the checked builder, the counting version and the loop over all `2^n` strings agree for every length from 1 to 10.

### Example 1 · Following the calls by hand

Run the search for `n = 3`. The state is written after each step.

| step | state | what happens |
|---:|---|---|
| 1 | `` | try `0` |
| 2 | `0` | try `0` |
| 3 | `00` | try `0` |
| 4 | `000` | complete: record `000`. Return, undo: state `00` |
| 5 | `00` | try `1` (last is `0`, allowed) |
| 6 | `001` | complete: record `001`. Return, undo: state `00` |
| 7 | `00` | both tried; return, undo: state `0` |
| 8 | `0` | try `1` |
| 9 | `01` | try `0` |
| 10 | `010` | complete: record `010`. Return, undo: state `01` |
| 11 | `01` | try `1`: refused (last is `1`). Return, undo: state `0` |
| 12 | `0` | both tried; return, undo: state `` |
| 13 | `` | try `1` |
| 14 | `1` | try `0` (the `1` is refused) |
| 15 | `10` | try `0`, then `1`: records `100` and `101` |

The answers in order are `000, 001, 010, 100, 101`: five strings, as the table says for length 3. Look at step 4 to step 5: after recording `000` the state is back to `00` **because the last character was removed**. If it were not, step 5 would try to append `1` to `000`, and the string would grow beyond length 3.

### Example 2 · What forgetting the undo does

Take the careless version for `n = 4`. The first path goes `0, 00, 000, 0000`: complete, counted. Now the loop at depth 4 tries its next choice, but the state is still `0000`, whose length is already 4. The deeper calls see a string that is too long and return. Every later branch starts from a string that is longer than it should be, so no later string is ever complete. The program reports 1 complete string instead of 8.

This bug has a recognisable look: *the first answer is right, and everything after it is wrong or missing*. The cure is always the same: whatever you changed before the recursive call, change back after it.

### Example 3 · Counting with a tiny state

Count the valid strings of length 5 without building any of them.

`count(left, lastWasOne)`: with 0 positions left there is exactly one (the empty continuation). Otherwise add the results of putting `0`, and, if the last character is not `1`, of putting `1`.

- `count(5, false) = count(4, false) + count(4, true)`.
- `count(4, true) = count(3, false)`, since after a `1` only `0` is allowed.

Continuing, `count(n, false)` follows `2, 3, 5, 8, 13, …`, which gives `count(5, false) = 13`, the number in the table. The function makes the same calls the string builder makes, minus the string. When the same `(left, lastWasOne)` pair appears many times, you can remember its answer in a table instead of recomputing it. That is the idea of dynamic programming, which grows directly out of the backtracking tree.

> [!why]
> **Why undoing keeps the search correct.** Each recursive call is promised the same thing: *I will be called with the state exactly as the parent had it when it chose me, and I will return it exactly as I received it.* If every call keeps this promise, the parent can try its next choice from an unchanged state, and by induction all calls are correct. The undo is not a detail: it is half of the promise. The same argument explains why depth-first order is natural: a path is built by adding choices on the end and removed by taking choices off the end, which is the behaviour of a stack.

### What it costs

| Part | Cost |
|---|---|
| number of calls | the number of nodes in the recursion tree (counts the partial solutions that are not refused) |
| work per call | the cost of the loop over choices plus the cost of the choose and undo steps (usually `O(1)`) |
| memory | the depth of the recursion, times the size of one frame: `O(depth)`; plus the answers if you store them |
| strings of length `n` over two letters | at most `2^n` leaves; with a rule, far fewer |

Depth matters: each call uses a little stack memory, and a depth of about `10^5` can crash the program. Backtracking searches are usually shallow (depth up to a few dozen), because the tree is too wide to finish anyway. Output size matters too: if you must print every answer, the printing can dominate.

For a rough limit, a search that visits `10^7` to `10^8` simple nodes fits in about a second.

### Where the picture breaks

- **Chalk is added to a wall, and a program changes memory.** In the maze the chalk of a different branch is on a different wall. In a program there is one shared state, and forgetting to rub out the chalk contaminates every later branch.
- **A maze explorer remembers where they have been.** A plain backtracking search does not: if two different paths reach the same state, it explores that state twice. Remembering results to avoid this is dynamic programming.
- **A maze has a map.** The recursion tree is not stored anywhere. It exists only as the calls that are running right now, so you cannot "look ahead" in the tree. Ideas that need the whole tree need something else.
- **A maze has one exit.** Backtracking often finds many complete solutions. Whether you stop at the first, count them all, or keep the best depends on the problem, and the stopping rule must be in the code.
- **Walking is cheap in the picture.** In a program every step costs time, and a tree with `10^9` nodes is too slow. The real skill of backtracking is keeping the tree small.

### Common mistakes

> [!watch]
> **Forgetting the undo.** Symptom: the first answer is correct, later ones are missing or too long. Cause: the choice made before the recursive call was never taken back. Fix: write the *choose* and *undo* lines together, one above and one below the recursive call, before you write anything else.

> [!watch]
> **Undoing in the wrong place.** Symptom: the state is correct on some paths and wrong on others. Cause: the undo sits inside an `if` or after an early `return`, so it is skipped on some paths. Fix: put the undo directly after the recursive call, and make sure no `return` or `continue` jumps over it.

> [!watch]
> **Recording a reference to the state.** Symptom: all stored answers look the same, or are empty at the end. Cause: the answer list holds the shared `current`, which is emptied by the undo steps. Fix: store a copy at the moment you find the answer (`found.push_back(current)` copies the string).

> [!watch]
> **A missing base case.** Symptom: a crash or an infinite recursion. Cause: no check for "the solution is complete", so the function keeps adding choices. Fix: the first lines of the function check whether the solution is complete (or there are no choices left) and return.

> [!watch]
> **Checking the rule too late.** Symptom: correct answers but a very slow search. Cause: the rule (no two neighbouring `1`s) is tested only on complete strings. Fix: test each choice **before** you add it, so wrong prefixes die immediately.

> [!watch]
> **Using a deep recursion for a long path.** Symptom: a crash (stack overflow) on large inputs. Cause: a recursion depth of hundreds of thousands. Fix: if the depth can be that large, rewrite the loop with an explicit stack ([[DS-03.01]]).

> [!watch] **Sharing one counter between two jobs.** Symptom: the number of solutions is far too large. Cause: `++count` stands at the beginning of the function, so it counts calls, not finished solutions. Fix: count only in the base case. If you want to know the number of calls, use a second variable with its own name.


### Check yourself

1. **Q1:** How many valid strings are there for length 6, and for length 7?

<details class="answer">
<summary>Show answer</summary>

There are 21 strings of length 6 and 34 of length 7. A valid string ends either in `0` after any valid shorter string or in `01` after a valid string two positions shorter. Those cases are disjoint. Using the counts 8 and 13 for lengths 4 and 5 gives `8 + 13 = 21`, then `13 + 21 = 34`.

</details>

2. **Q2:** In the three lines *choose / explore / undo*, which one is easiest to forget, and what does it break?

<details class="answer">
<summary>Show answer</summary>

The undo. Without it the state keeps choices from finished branches, so every later branch starts from the wrong state.

</details>

3. **Q3:** Why do the answers of the string search come out in dictionary order?

<details class="answer">
<summary>Show answer</summary>

Because at every step `0` is tried before `1`. The search finishes everything that starts with a smaller choice before trying a larger one, which is exactly dictionary order.

</details>

4. **Q4:** The state is a `string current` shared by all calls, and the code does `found.push_back(current)` when a string is complete. Is a copy made?

<details class="answer">
<summary>Show answer</summary>

Yes. `push_back` of a `string` into a `vector<string>` copies the characters, so later changes to `current` do not affect the stored answer. This would not be true if `found` held pointers or references.

</details>

5. **Q5:** Why is `count(left, lastWasOne)` allowed to forget the actual characters?

<details class="answer">
<summary>Show answer</summary>

The only thing that limits the future is whether the last character is a `1`. Two different prefixes with the same number of positions left and the same last-character fact have exactly the same set of possible continuations.

</details>

6. **Q6:** A search makes 3 choices at each of 12 levels. How many finished paths are there, and is that feasible? What about 20 levels?

<details class="answer">
<summary>Answer</summary>

`3¹² = 531,441`, which is fast. `3²⁰` is about 3.5 billion, which is too slow without cutting off branches.

</details>

### Variants and extensions

- **Other alphabets.** Strings over three letters, or over digits, change only the loop over choices.
- **Other rules.** "No three equal in a row", "at most two 1s": change only the test before the choice.
- **Stop at the first answer.** Make the function return `true` on success and `return true` up the chain ([[SRC-04.02]]).
- **Count instead of list.** Replace the recorded string by a counter, or by a function of a small state ([[DP-01]]).
- **Remember repeated states.** Memoisation turns the search into dynamic programming and is the next level up ([[DP-01]]).
- **Search a graph.** Depth-first search of a graph is backtracking on a tree of walks, with a "visited" array as the state ([[GR-02]]).

### What to practise next

- **Drill 1:** by hand, run the search for `n = 3` with the rule "no two neighbouring equal characters" over the letters `a` and `b`, and write the state after every step.
- **Drill 2:** write the search, remove the undo line on purpose, and compare the output with the correct version to see the bug first hand ([[CON-03.07]]).
- **Drill 3:** change the rule to "no three `1`s in a row" and compare the answers with a loop over all masks ([[BITS-01.07]]).

### Quick recap

- Backtracking builds a solution one choice at a time, with a state, a loop over allowed choices and an undo.
- Every call is promised the state as its parent had it, and must give it back unchanged.
- The search is a depth-first walk of a recursion tree, and the call stack is the current path.
- Checking the rule before adding a choice keeps the tree small.
- When only the count is needed, shrink the state to the facts that matter.
- Store a copy of the state when you find an answer, never the shared object itself.
