## The 60-second version

**A shortest path search that is told how far the goal still is.**

- A* orders states by **cost paid plus a guess** of the cost left.
- The guess must **never exceed** the truth. Then the first pop of the goal is optimal.
- IDA* runs depth first searches under a rising bound on the same sum, with almost no memory.
- Full lesson: [[RARE-17.01]].

## Use this when

**The state space is huge but the answer is shallow,** as in sliding puzzles, pancake sorting, or a few moves on a small board.

**There is an obvious lower bound** on the remaining cost, such as a distance, a count of misplaced pieces, or the answer to an easier version of the problem.

**Costs are not negative** and you need the exact optimum.

**Not this article:**
- All distances from one source, or no useful bound: plain Dijkstra.
- All steps cost 1 and the space is small: breadth first search.
- Only a good answer is needed, not the best: a heuristic search such as annealing.
- Negative edge costs: a different shortest path method.

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Count the states.** Under a few million, try breadth first search or Dijkstra first.
2. **Write what one move changes.** A move that changes only one piece or one pair gives an easy bound.
3. **Drop a rule** and solve the easier problem. Its cost is a safe guess.
4. **Too many states to store?** Use IDA*. Check that paths do not repeat states too often.
5. **Repeated states hurting IDA*?** Forbid the reverse of the last move, order commuting moves, or return to A*.
6. **Still too slow?** Strengthen the guess, take the maximum of several safe guesses, or search from both ends.
7. **Answer sometimes too large?** Your guess overestimates, or you return at push time.

## Cheat card

| You see | Think |
|---|---|
| fewest moves on a puzzle | IDA* with a distance or gap guess |
| one start, one goal, big map | A* with a geometric bound |
| small answer, huge branching | iterative deepening with pruning |
| moves at most about ten | try IDA* even without a clever guess |
| may be impossible | test parity or reachability first |

| Guess | Problem | Why it is safe |
|---|---|---|
| rows plus columns | four way grid | a step reduces it by at most 1 |
| larger of rows and columns | eight way grid | a diagonal step reduces both |
| sum of tile distances | sliding puzzle | a move shifts one tile by one |
| number of gaps | pancake flips | a flip changes one neighbour pair |
| zero | anything | always safe, no help |

**Skeleton of A*.** Push the start. Pop the smallest sum. Skip outdated copies. Return if it is the goal. Relax every edge and push improvements.

**Skeleton of IDA*.** Set the bound to the guess at the start. Search depth first. Cut when cost plus guess exceeds the bound. If nothing is found, raise the bound and repeat.

**Words to keep straight.** Admissible means never above the true remaining cost. Consistent means the guess drops by at most the edge cost on every step. Consistent and zero at the goal implies admissible. The reverse does not hold.

**Limits as hints.** A 3 by 3 puzzle has fewer than two hundred thousand reachable boards and fits any method. A 4 by 4 puzzle has about ten trillion, which forces IDA* with a strong guess. Stacks of up to about a dozen pancakes are comfortable for IDA* with the gap count.

**Testing.** Keep a brute force beside the clever search. Breadth first search gives the true distance on small inputs. Scramble from the goal with random moves to create solvable cases, and add a few impossible ones by swapping two tiles.

### Worked recognition examples

**A lock with four wheels.** Each move turns one wheel by one step, and some codes are forbidden. The states are the ten thousand codes, so breadth first search is enough. A guess would only add code. This is the first check: count the states before reaching for anything clever.

**A knight on a huge board.** The start and the target are far apart and every move costs 1. The number of cells is too large to sweep. A knight covers at most 2 in one direction and 3 in total per move, so both half the larger difference and a third of the sum of differences are safe guesses. Take the larger one and run A*.

**Sorting a short row by adjacent block moves.** The answer is small and the branching is large. Count the neighbour pairs that are wrong. One block move changes at most three pairs, so a third of the broken count, rounded up, is safe. IDA* with this bound explores few levels.

**Delivery with fuel.** The state is the town together with the fuel left. Distances ignoring fuel, computed once from the goal by a backward Dijkstra run, give a strong guess. Dropping the fuel rule only makes travel easier, so the promise holds.

### Debugging a wrong or slow search

**Wrong answer, too large.** Print the guess and the true remaining cost for a small case and look for a state where the guess is bigger. Also check that the goal test happens when a state is popped.

**Wrong answer, too small.** The guess is not the cause. Look for an illegal move, an edge of wrong cost, or a state that forgets part of the situation, so that two different positions are treated as one.

**Time limit in A*.** Count expansions. If many states are expanded more than once, the outdated copy check is missing or the guess is inconsistent. If most expansions share one score, add a tie break toward larger cost so far.

**Time limit in IDA*.** Print the number of nodes per bound. A factor close to the branching number per level is normal. A much larger factor suggests that move orders repeat positions. Skip the reverse move, and when two moves commute, allow only one order of them.

**Endless loop.** The goal cannot be reached. Test that before searching.

### Before you submit

Run four checks. A start that is already the goal must give 0. An unreachable goal must end and report failure. A case where the direct route is expensive and a detour is cheap must take the detour. The largest input must finish in time, measured with an optimised build. For puzzles, add the hardest position you know, since random scrambles are usually much easier than the worst case. Keep the breadth first checker beside the solution until both agree on a few thousand random inputs, and reread the guess once more for any route on which it could exceed the truth.

### Practice assignment

Three problems. Solve each without reopening the lesson, then compare. The files are in the topic's practice folder with a local checker.

#### Problem 1. The muddy district

A grid has `R` rows and `C` columns. Each cell is a wall or a digit from 1 to 9. Start at the top left, move up, down, left or right, and pay the digit of every cell you enter. Print the cheapest total to reach the bottom right, or -1.

Input is `R C` and then `R` rows. Sample:

```input
3 4
1911
11#1
9111

```

```output
5
```

#### Problem 2. Sliding tiles

Given a 3 by 3 board as nine numbers, 0 being the gap, print the fewest slides that reach 1 2 3 4 5 6 7 8 0, or -1 if it cannot be done. Sample:

```input
1 2 3 4 0 6 7 5 8

```

```output
2
```

#### Problem 3. The pancake stack

Given a permutation of 1 to `n` from the top of a stack, with `n` at most 9, print the fewest prefix reversals that sort it. Input is `n` and then the permutation. Sample:

```input
5
2 1 5 4 3

```

```output
4
```

### Where to return if you get stuck

- Problem 1: the precise version of A*.
- Problem 2: the Manhattan guess and the parity test.
- Problem 3: the gap count and the rising bound.
