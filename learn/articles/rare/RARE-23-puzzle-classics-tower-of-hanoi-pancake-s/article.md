## The 60-second version

The Tower of Hanoi, pancake sorting and egg dropping are classic exercises in modelling optimal decisions. Three-peg Hanoi has an exact recurrence: the smaller tower must be moved aside before the largest disk moves, and then moved on top of it. This forces at least twice the smaller optimum plus one move, and the recursive construction achieves that bound. The answer for n disks is 2^n-1.

Pancake sorting allows only reversals of a prefix in top-to-bottom array order. A constructive method puts the largest remaining pancake in place using at most two flips. If the problem asks for a minimum flip count, search the state graph of permutations. Each prefix flip is reversible and has unit cost, so BFS or bidirectional BFS finds optimal distances.

Egg dropping asks for a strategy that succeeds for every possible highest safe floor. Direct DP minimises the maximum of the break and survive branches. For large buildings, reverse the question: with d drops and k eggs, how many floors can be resolved? The capacity satisfies C(d,k)=C(d-1,k-1)+1+C(d-1,k). Its binomial sum is monotone in d, which supports binary search for the smallest sufficient drop budget.

## Use this when

- An operation count depends on a forced smaller instance: seek a recurrence and prove both directions.
- A puzzle allows reversible local moves and has a manageable state space: interpret states as graph vertices and moves as unit edges.
- A decision must succeed under both outcomes of a test: use a worst-case recurrence.
- A minimax DP has monotone feasibility in the answer: try bounding capacity instead of directly optimising every interval.

A constructive upper bound and a minimum can be different quantities. Always inspect whether the output merely needs a valid move sequence or the shortest possible one.

## When you're stuck on a problem like this

For Hanoi, split the problem at the largest disk. It cannot move while the smaller disks occupy the source or destination peg. In a three-peg setup those smaller disks must form the same kind of tower on the third peg. This gives the recursive lower bound and matching legal construction. If only the move count is needed, compute the formula without printing exponentially many moves.

For pancake sorting, decide the array orientation before coding. In the lesson and practice tasks the first element is on top, and a flip of length k reverses the first k elements. If you use bottom-to-top order, the same operation becomes a suffix reversal. A correct greedy algorithm returns a useful legal sequence, but shortest-path search is required for the exact small-state problem.

For egg dropping, consider the effect of losing an egg. A break leaves one fewer egg and a lower interval, while a survival leaves the same number of eggs and an upper interval. Both outcomes count toward the worst case. Measuring the maximum solvable floors under a drop budget is often simpler, because the capacities of the two branches add. The chosen test floor contributes one additional floor.

## Cheat card

| Puzzle | State or recurrence | Result |
|---|---|---|
| Hanoi count | T(n)=2T(n-1)+1 | 2^n-1 |
| Hanoi moves | Three pegs and tower size | Recursive construction |
| Pancake greedy | Unsorted prefix | At most two flips per placement |
| Pancake exact | Distinct rank permutation | BFS shortest distance |
| Egg minimax | Unknown floors, eggs | Min of worst branch |
| Egg capacity | Drops, eggs | Sum of previous capacities plus one |

Hanoi's formula fits unsigned 64-bit arithmetic up to n=64, with a special case for shifting by 64. Pancake state enumeration can be factorial. Egg-dropping binomial arithmetic must be capped at the required floor count before huge values grow unnecessarily.

### Book shelf

CP4-2 covers the three-peg Hanoi recurrence and move construction, constructive and exact pancake sorting, and a sequence of egg-dropping DP optimisations from interval states to capacity binomial sums. Concrete Mathematics develops the Hanoi recurrence as a model for solving recurrent problems and proving an exact formula.

When comparing solutions, record whether a number is an upper bound, lower bound or exact optimum. For the greedy pancake solver, the returned list of flips certifies only an achievable count. For exact search, BFS layers exclude shorter routes. For egg dropping, the capacity proof rules out every smaller drop budget and provides a feasible strategy at the chosen budget. This distinction helps avoid accepting a correct construction as evidence that no better solution exists.

### Before practice

Use small independent checks. For Hanoi, simulate the emitted moves and verify legality before counting the final result. For pancake sorting, apply every proposed flip to the original permutation, check its range, and verify the sorted result. An exact BFS on small permutations can check a more efficient bidirectional search. For egg dropping, fill the direct minimax table for small N and compare against binary search on capacity. Large cases should test arithmetic boundaries rather than attempt to enumerate the strategies.

### Boundary cases worth testing

For Hanoi, n=0 produces zero moves, n=1 produces one, and n=64 produces the maximum unsigned 64-bit value. The recursion base case means no move is emitted for zero disks. For pancakes, an already sorted stack needs zero flips, while a reversed stack can be sorted with a single full-stack flip. A one-element prefix reversal changes nothing and is excluded from the nontrivial state graph.

For egg dropping, zero floors requires zero drops regardless of the positive egg count. With one egg and N floors, the worst case is N. With enough eggs, capacity doubles plus one each drop, reducing the needed count to the familiar binary-search depth. A test with two eggs and an enormous floor count is particularly useful because the optimum can be much larger than a 32-bit integer and must be computed without iterating through every drop.

### Practice assignment

#### Task 01: Count Hanoi moves

Read n and print the minimum number of legal moves to transfer a three-peg tower.

**Constraints.** 0 ≤ n ≤ 64.

**Output.** One unsigned integer.

**Sample input**

```input
3

```

**Sample output**

```output
7
```

A three-disk tower requires seven moves.

<details class="spoiler">
<summary>A hint for task 01</summary>

Use the recurrence's closed form; take care with shifts by 64.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0

```

```output
0
```

```input
1

```

```output
1
```

```input
2

```

```output
3
```

```input
63

```

```output
9223372036854775807
```

</details>

<details class="spoiler">
<summary>Task 02: Sort with legal flips</summary>

Read n and n distinct pancake sizes in top-to-bottom order. Print a sequence of prefix reversals sorting the stack in ascending order using at most 2(n-1) flips.

**Constraints.** 1 ≤ n ≤ 500, sizes between 1 and 10^9.

**Output.** Number of flips, followed by that many prefix lengths from 2 through n.

**Sample input**

```input
4
3 1 4 2

```

**Sample output**

```output
4 3 4 2 3
```

Any sequence within the flip budget is accepted if it sorts the stack.

<details class="spoiler">
<summary>A hint for task 02</summary>

Put the largest remaining pancake at the end of the unfixed prefix.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1
1

```

```output
0
```

```input
4
1 2 3 4

```

```output
0
```

```input
4
4 3 2 1

```

```output
1 4
```

```input
5
8 2 9 1 5

```

```output
6 3 5 3 4 2 3
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Minimum pancake flips</summary>

Read n and n distinct pancake sizes, top to bottom. Return the minimum prefix reversals to sort them ascending.

**Constraints.** 1 ≤ n ≤ 10, sizes between 1 and 10^9.

**Output.** One minimum flip count.

**Sample input**

```input
4
3 1 4 2

```

**Sample output**

```output
4
```

A constructive greedy sequence gives only an upper bound for this objective.

<details class="spoiler">
<summary>A hint for task 03</summary>

Treat the permutations as states and prefix reversals as undirected unit edges.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1
1

```

```output
0
```

```input
4
1 2 3 4

```

```output
0
```

```input
4
4 3 2 1

```

```output
1
```

```input
5
8 2 9 1 5

```

```output
5
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Guaranteed egg threshold</summary>

Read N and K. Determine the minimum worst-case drops to identify the highest safe floor.

**Constraints.** 0 ≤ N ≤ 10^18, 1 ≤ K ≤ 64.

**Output.** One integer.

**Sample input**

```input
10 2

```

**Sample output**

```output
4
```

With two eggs and ten floors the capacity table gives four drops.

<details class="spoiler">
<summary>A hint for task 04</summary>

Evaluate capped binomial capacity and binary search the first feasible drop budget.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0 1

```

```output
0
```

```input
1 64

```

```output
1
```

```input
15 2

```

```output
5
```

```input
40 6

```

```output
6
```

</details>

</details>

### Where to return if you get stuck

Return to the largest-disk lower bound.

Return to the constructive greedy method.

Return to exact pancake sorting and complete BFS layers.

Return to the capacity recurrence and the overflow bound.
