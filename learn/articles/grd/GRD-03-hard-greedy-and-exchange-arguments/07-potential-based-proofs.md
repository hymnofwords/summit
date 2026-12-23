---
id: GRD-03.07
title: "Potential-based proofs"
level: L8
hard: false
prereqs: [GRD-03.06]
cues: ["potential function", "lower bound proof", "balancing by adjacent moves", "invariant", "prefix flow"]
---

> [!story] The water carriers
> Three people stand in a line with 3, 0 and 0 jugs of water. In one move, a person hands one jug to a neighbour. How many moves are needed until each has one jug?
>
> You can find a way with 3 moves. Is there one with 2? Trying is no proof: there are many ways, and perhaps you missed the clever one. We need an argument that covers **all** ways at once, also those nobody has thought of.

The trick is to look at a single number that measures how far away the goal is, and to show that a move can change it only a little.

### The picture: count what must cross each gap

> [!picture] Stand at a gap and watch
> Do not follow the jugs. Stand between two people and count how many jugs must pass you in total.
>
> | In the line | In the proof |
> |---|---|
> | the gap between person `i` and `i + 1` | a boundary |
> | too many jugs on the left side | `carried`, the surplus of the first `i` people |
> | one move | one jug crosses one gap |
> | the sum of all surpluses, without signs | the **potential** |
> | the goal | potential 0 |

![One move changes the surplus at one gap by one](img/potential.svg)

### The idea in plain words

A **potential** is a number computed from the current state. You choose it so that three things hold: it is 0 exactly at the goal, one move can lower it by at most 1, and in every other state there is a move that does lower it by 1. Then the start value of the potential **is** the answer. The second property gives "not fewer moves", the third gives "not more".

### A tiny example by hand

The holdings are 3, 0, 0, and the average is 1.

{{trace: GRD-03/potential.trace.md}}

The first person has 3 and may keep 1. So 2 jugs must cross the first gap. The first two together have 3 and may keep 2. So 1 jug must cross the second gap. The sum is 3.

> [!pause] Predict first
> What is the answer for `0, 3, 0`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 2. At the first gap, the surplus of the left side is −1: one jug must come **from the right**. At the second gap it is `3 − 2 = 1`. Without the signs, `1 + 1 = 2`.
>
> </details>

### The precise version

Let `a[0..n−1]` be the holdings, with a total divisible by `n`, and let `m` be the average. For each gap `i` put

`P_i = (a[0] + … + a[i]) − (i + 1)·m`.

In words: how much more the left side has than it should have. The answer is `Σ |P_i|`.

{{code: GRD-03/potential.teach.cpp region=solve}}

`carried` is `P_i`. After the last person it is 0, because the total is right.

### Why it works

**Not fewer.** Let `Φ = Σ |P_i|`. A move between the persons `i` and `i + 1` changes the sum of the first `i + 1` holdings by 1. All other sums stay the same, since both persons are on the same side of every other gap. So exactly one `P_i` changes by 1, and `Φ` falls by at most 1. At the goal, `Φ = 0`. So at least `Φ` moves are needed, whatever they are.

**Not more.** As long as `Φ > 0`, we must find a move that lowers it. Suppose some gap has `P_i > 0`: the left side has too much. Take the **first** such gap in a row of positive gaps, so `P_(i−1) ≤ 0`. Then `a[i] = P_i − P_(i−1) + m ≥ 1 + m ≥ 1`. So person `i` has a jug and can hand it to the right. This lowers `P_i` by 1. If all nonzero gaps are negative, the same argument works from the other side.

**In one breath.** Each move pays for one unit of the debt, and as long as there is debt, someone can pay.

**Check on the tiny example.** `3, 0, 0`, then `2, 1, 0`, then `1, 2, 0`, then `1, 1, 1`. The potential is 3, 2, 1, 0. ✓

### Potentials as a proof method for greedy

Many greedy algorithms are proved in this way:

1. Choose a function `Φ` of the state.
2. Show how much **any** step can improve it at best.
3. Show that the greedy step reaches this best.

Then no sequence of steps can be faster than greedy.

**Example: removing inversions.** In one step you may swap two neighbours in a list. How many steps are needed to sort it? An **inversion** is a pair in the wrong order. A swap of neighbours changes only the order of this one pair, so it removes at most one inversion. As long as the list is not sorted, some neighbours are in the wrong order, and swapping them removes one. So the answer is the number of inversions. For `3 1 2` there are two: (3, 1) and (3, 2).

**Example: doubling and adding.** You start with 0 and may add 1 or double. How many steps to reach 13? Go backwards: from an even number halve, from an odd one subtract 1. The binary form of 13 is `1101`. The potential is (number of ones) + (number of digits − 1) `= 3 + 3 = 6`. An addition without a carry raises the number of ones by 1, a doubling raises the number of digits by 1. Neither can raise the sum by more. So 6 is the minimum: 1, 2, 3, 6, 12, 13.

### Potentials for running times

The same idea explains costs that are spread unevenly. In a stack where one operation pushes one element and removes any number of others, a single step can take long. Let `Φ` be the size of the stack. An operation that removes `k` elements takes `k + 1` time and changes the size by `1 − k`. Time plus change of `Φ` is 2, always. Added up over `n` operations, the time is at most `2n`, since `Φ` begins at 0 and is never negative. [[CPX-02]] uses this for vectors, stacks and two pointers.

> [!pause] Quick check
> In the running-time version, why must `Φ` never fall below its start value?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The sum of "time + change" equals the total time plus (`Φ` at the end − `Φ` at the start). If `Φ` could end below the start, the real time could be larger than the bound.
>
> </details>

### How to find a potential

- **Ask what the goal state has.** All equal, sorted, empty? Measure the distance to it.
- **Look at one step.** What does it change, and what does it leave alone? A good potential is made of parts of which one step touches only one.
- **Try simple candidates:** the number of wrong pairs, the sum of distances, the number of ones in binary, the number of components, the sum of squares.
- **Compute the shortest number of steps for small cases** with a breadth-first search and compare with your candidate. A mismatch shows at once that a move can do more than you thought.

A sum of distances is often a trap. For the jugs, "sum of `|a_i − m|`, halved" is also 0 at the goal. For `3, 0, 0` it is `(2 + 1 + 1)/2 = 2`, less than 3. It is a valid lower limit, but it is not reached, because it ignores how far the jugs must travel.

### What it costs

For the jugs, `O(n)` time and `O(1)` extra memory. The sum can be large: for `n = 10^5` people and `10^9` jugs at one end, about `n/2` gaps on average with `10^9`, so near `5·10^13`. Use 64 bits.

### Example problem E1: the water carriers

> **Problem.** `n` people in a line hold jugs, and the total is divisible by `n`. In one move a person hands one jug to a neighbour. Print the fewest moves until all have the same number.
>
> Limits in the local tests: small lines, checked by breadth-first search.
>
> Example: `3 0 0` gives `3`.

**From first reading to a plan.** "Neighbour", "one at a time", "fewest moves". Any simulation would need up to `10^14` steps. So look for a formula: which moves are unavoidable? Those across each gap.

**Testing.** The breadth-first search goes through all states of small lines and finds the true minimum. This checks both halves of the proof.

{{code: GRD-03/potential.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the carriers differ
> The potential depends on the shape: a line, neighbours, one jug.
>
> | The picture suggests | What is true |
> |---|---|
> | people in a circle change little | in a circle one unknown amount `x` flows round; the sum `Σ|P_i − x|` is smallest when `x` is the **median** of the `P_i` |
> | handing over several jugs at once is the same | then the answer is the number of gaps with `P_i ≠ 0`, if the order of moves is chosen well |
> | the order of the moves does not matter | the number is fixed, but a person cannot give a jug they do not have |
> | every process has a potential | some go up and down; a proof needs another idea then |

### Mistakes and misconceptions

> [!watch] Giving only an example with few moves
> "I found 3 moves for `3 0 0`" shows that 3 is enough. It does not show that 2 is not. The lower limit needs the argument about all possible moves.

> [!watch] Proving only the lower limit
> "At least `Φ` moves" is no solution if no way with `Φ` moves exists. With the halved sum of distances, the limit 2 for `3 0 0` is true and useless.

> [!watch] Adding the surpluses with their signs
> For `0, 3, 0` the surpluses are −1 and +1, with the sum 0. Two moves are needed. Jugs that go left do not cancel jugs that go right.

> [!watch] Forgetting that the total must fit
> For `1, 1, 0`, the average is not a whole number. The integer division gives 0, and the program prints a number for an impossible task. Check the divisibility.

> [!watch] A potential that a move can lower by 2
> "Number of people with the wrong amount" falls by 2 in the move from `2, 0` to `1, 1`. Then the bound is only `Φ/2`. Examine **every** kind of move.

> [!watch] A potential that can get stuck
> If there is a state with `Φ > 0` in which no move lowers `Φ`, the greedy rule stops before the goal. Prove that such a state does not exist.

> [!watch] Using a different average for each part
> The surplus of the left side uses the average of the **whole** line. With the average of the first `i` people, the surplus would always be 0.

### Check yourself

**1. Compute by hand.** The answer for `4, 0, 2, 2`?

<details class="answer">
<summary>Answer</summary>

The average is 2. The surpluses are `2, 0, 0`, so 2 moves.

</details>

**2. Compute by hand.** How many swaps of neighbours sort `4 3 2 1`?

<details class="answer">
<summary>Answer</summary>

6. All `4·3/2` pairs are in the wrong order.

</details>

**3. True or false.** If the potential is 7 and each move lowers it by at most 2, at least 4 moves are needed.

<details class="answer">
<summary>Answer</summary>

True. Three moves lower it by at most 6. It says nothing about whether 4 moves are enough.

</details>

**4. Find the bug.** A program computes `moves += carried` without the absolute value.

<details class="answer">
<summary>Answer</summary>

Surpluses of opposite sign cancel. `0, 3, 0` gives 0 instead of 2.

</details>

**5. What changes if.** the people stand in a circle?

<details class="answer">
<summary>Answer</summary>

Jugs can go round the other way. Choose how many go across the gap between the last and the first person. The best choice is the median of the surpluses, as the table above says.

</details>

**6. Explain it back.** Which part of the proof covers "all possible ways"?

<details class="answer">
<summary>Answer</summary>

The statement that **no** move lowers `Φ` by more than 1. It speaks about single moves and so about every sequence made of them.

</details>

### Change one thing

You may swap **any** two elements of a list, not only neighbours, and want to sort it. Predict a potential.

Draw an arrow from each position to the position where its element belongs. The arrows form cycles. A swap changes the number of cycles by exactly 1, up or down. A sorted list has `n` cycles of length 1. So the fewest swaps are `n − (number of cycles)`. For `3 1 2` there is one cycle, so 2 swaps.

### Quick recap

- A potential measures the distance to the goal with one number.
- "No move lowers it by more than 1" gives the lower limit.
- "Some move always lowers it by 1" shows that the limit is reached.
- Good potentials split into parts of which a move touches one.
- The same idea, applied to time, gives amortised costs.
