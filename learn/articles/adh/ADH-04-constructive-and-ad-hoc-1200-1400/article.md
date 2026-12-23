## The 60-second version

A constructive or ad hoc problem has no famous algorithm behind it. It has a short idea, and once you see it the program is a few lines long. The idea usually comes from one of five habits. Ask what an operation changes, not what it does. Find something that no move changes. Tabulate small cases and read the table. Build the answer from a repeating piece and a tail. Prove "at least" and "at most" with the same number.

- Replace an awkward operation by one that has the same effect on the quantity the question looks at. "Add 1 to all but one" is "take 1 from one" as far as the gaps go ([[ADH-04.01]]).
- To bound objects that must keep apart, cut the board into pieces that hold one object each, then place one object in every piece ([[ADH-04.01]]).
- An invariant is a property that every move keeps. If start and goal differ in it, answer NO. If they agree, you still have to build the solution ([[ADH-04.02]]).
- For "exactly `K` moves", find the fewest moves, check the parity, and check that a pair of wasted moves exists ([[ADH-04.02]]).
- Write a slow, plainly correct program, tabulate it for small inputs, find the rule, and give a reason for it. Test the rule at the boundaries it mentions ([[ADH-04.03]]).
- The smallest answer in lexicographic order is a free prefix, a repeated block and a tail. Decide impossibility first ([[ADH-04.04]]).
- A lower bound that every move respects, together with a construction that reaches it, gives an exact answer. A forced shape follows from the necessary conditions of one object ([[ADH-04.05]]).

## Use this when

**The statement describes a process or a rule and the limits are huge** (`10^9`, `10^18`), so the answer must be a formula and not a simulation ([[ADH-04.01]], [[ADH-04.03]]).

**The question is "can we reach this state" or "can we do it in exactly** `K` **moves"** ([[ADH-04.02]]).

**You are asked to print an object** (a permutation, a string, a circle of numbers), often "the smallest in lexicographic order" ([[ADH-04.04]], [[ADH-04.05]]).

**The question asks for the fewest moves** of a simple kind (swaps of neighbours, adding to many numbers) and a counting argument seems possible ([[ADH-04.05]]).

**Not this article:**
- The first steps of constructive problems, such as checkers, small cases by hand and simple parity: [[ADH-03]].
- Constructions that need greedy proofs or more structure, at ratings 1400 to 1700: [[ADH-06]].
- Counting how many objects exist, not building one: [[CMB-01]].
- Hard problems with several invariants and impossibility proofs: [[ADH-12]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the idea.

1. **What does one operation change for the question?** Write the change down in one line. Cancel the part that is the same for every item ([[ADH-04.01]]).
2. **Is there something that never changes?** A sum, a parity, a remainder, a count of one colour. Try each against every kind of move ([[ADH-04.02]]).
3. **Can you write the slow program?** Write it, tabulate `n = 1..12`, and look at differences, remainders and where the answer jumps ([[ADH-04.03]]).
4. **Is there a case with no answer?** Find the counting condition and test it first ([[ADH-04.04]]).
5. **What would a smaller answer have to do at the first position where it differs?** That position tells you the shape ([[ADH-04.04]]).
6. **Do you have both halves?** "No answer is better than this" and "here is an answer that good" ([[ADH-04.05]]).
7. **Did you check the edges?** One item, zero ones, equal numbers, the largest limits, and `long long` for the answer ([[ADH-04.01]], [[ADH-04.04]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Make all numbers equal by adding to all but one | `sum(a_i - min)` (divide by the step if the step is `K`) |
| Most objects that must keep apart | `ceil(r / a) * ceil(c / b)`, from blocks of `a` by `b` |
| Can a goal be reached | compare the invariant of the start and the goal, then build the solution |
| Exactly `K` neighbour swaps | `K >= P` and `(K - P) % 2 == 0`, plus `n >= 2` when `K > P` |
| Distinct values of `n / k` | `2s` if `n >= s(s + 1)` else `2s - 1`, with `s` the integer square root |
| Open doors after `n` passes | the integer square root of `n` |
| Smallest permutation, no number in its place | swapped pairs, a rotation of three if `n` is odd, `-1` for `n = 1` |
| Smallest string with `k` separated ones | `n - (2k - 1)` zeros, then `10` repeated `k - 1` times, then `1` |
| Fewest neighbour swaps to sort bits | for each `0`, add the number of `1`s before it |

**Numbers to remember.** Most answers here are `O(1)` or `O(n)`, so the size of the numbers matters more than the speed. The answer of a pair-counting problem reaches `n² / 4`, which is `10^10` for `n = 2 * 10^5`. A product of two `10^9` values needs `long long`. A square root of a number near `10^18` is wrong by one in floating point: repair it with integer loops.

**The three most common bugs.** Trusting a formula that matched the samples, with no reason and no brute-force check. Proving only "at least" or only "at most". Forgetting the smallest cases (`n = 1`, `k = 0`, one box, one number) and the case where no answer exists.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a remainder that never changes (01), blocks that bound the number of objects (02), two conditions that together describe all reachable states (03) and a smallest answer built from blocks of three (04).

**Run your code locally.** Open `learn/work/ADH-04/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Lift the others

You are given `n` integers (`1 ≤ n ≤ 2 * 10^5`, each between `-10^9` and `10^9`) and a step `K` (`1 ≤ K ≤ 10^9`). In one operation you choose one of the numbers and add `K` to every *other* number. Print the smallest number of operations after which all `n` numbers are equal, or `-1` if that never happens.

The first line holds `n` and `K`, and the second line the numbers.

**Sample input**

```input
3 2
4 8 6

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 01</summary>

Suppose number `i` is the one left out `c_i` times, and `t` operations are made in total. Then number `i` ends at `a_i + K(t - c_i)`. For all numbers to be equal, the values `a_i - K c_i` must agree. So every `a_i` must leave the same remainder modulo `K`, and `c_i` must be a non-negative whole number. Find the value of the common level that makes the total `sum c_i` smallest.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A single number: nothing to do

```input
1 5
7

```

```output
0
```

**Test 2** — The remainders modulo `K` differ, so the answer is -1

```input
3 3
1 2 3

```

```output
-1
```

**Test 3** — Negative numbers

```input
2 4
-8 4

```

```output
3
```

**Test 4** — A big input: 200,000 numbers, all with the same remainder modulo 7

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 02 · Parking yard

A parking yard has `r` rows and `c` columns of spots (`1 ≤ r, c ≤ 10^9`). Two cars conflict when their rows differ by less than `a` **and** their columns differ by less than `b` (`1 ≤ a, b ≤ 10^9`). Print the largest number of cars that can park so that no two of them conflict.

The input is one line with `r`, `c`, `a` and `b`.

**Sample input**

```input
5 7 2 3

```

**Sample output**

```output
9
```

<details class="spoiler">
<summary>Hint for 02</summary>

Cut the yard into blocks of `a` rows and `b` columns, starting from the top-left corner. Any two spots in the same block conflict, so a block holds at most one car. Then show that one car per block can be placed. Blocks at the edge may be smaller, and they count too. Watch the size of the answer.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A yard with a single spot

```input
1 1 1 1

```

```output
1
```

**Test 2** — A spacing larger than the whole yard: one car

```input
3 5 10 10

```

```output
1
```

**Test 3** — Blocks that do not divide the yard

```input
7 4 3 2

```

```output
6
```

**Test 4** — A huge yard with `a = 1` and `b = 2`

```input
1000000000 999999999 1 2

```

```output
500000000000000000
```

</details>

#### 03 · Empty the boxes

There are `n` boxes (`1 ≤ n ≤ 2 * 10^5`) and box `i` holds `b_i` tokens (`0 ≤ b_i ≤ 10^9`). In one move you take one token from each of two *different* boxes. Print `YES` if all the boxes can be emptied and `NO` otherwise.

The first line holds `n` and the second line the numbers `b_1 … b_n`.

**Sample input**

```input
3
2 2 2

```

**Sample output**

```output
YES
```

<details class="spoiler">
<summary>Hint for 03</summary>

Every move removes two tokens, so something about the total never changes. Look also at the largest box: each move can take at most one token from it, and it needs a partner every time. Together the two conditions describe exactly the boxes that can be emptied. To see that they are enough, think about always taking from the two largest boxes.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Two equal boxes

```input
2
5 5

```

```output
YES
```

**Test 2** — An odd total

```input
3
1 1 1

```

```output
NO
```

**Test 3** — An even total, but one box is far too big

```input
3
6 1 1

```

```output
NO
```

**Test 4** — A big input: 200,000 boxes with an even total

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 04 · Two steps from home

Print the lexicographically smallest permutation `p` of `1..n` in which `p_i` is different from `i` and from `i - 1` for every position `i` (`1 ≤ n ≤ 10^5`). If there is no such permutation, print `-1`.

The input is the single number `n`. Print the permutation on one line, with spaces.

**Sample input**

```input
7

```

**Sample output**

```output
2 3 1 5 6 7 4
```

<details class="spoiler">
<summary>Hint for 04</summary>

Let a brute force list the answers for `n` from 1 to 9 and look at the pattern. Think of the answer as consecutive blocks, in each of which every number moves one place to the left and the first one goes to the end. A block of two does not work, so find out what happens at the end of the permutation when `n` is not a multiple of the block size.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — No answer for `n = 2`

```input
2

```

```output
-1
```

**Test 2** — One block of three

```input
3

```

```output
2 3 1
```

**Test 3** — One block of four

```input
4

```

```output
2 3 4 1
```

**Test 4** — A big input, `n = 99998`

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>
