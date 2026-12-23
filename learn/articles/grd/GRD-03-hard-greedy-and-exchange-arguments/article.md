## The 60-second version

A greedy algorithm decides once and never looks back. That makes it short and fast, and dangerous: a wrong rule also prints an answer. This topic is about hard cases, where the rule is not the first one you think of and where a proof is part of the solution.

There are four ways in which these solutions are built:

- **Prove a rule by exchange.** Change any best solution into the greedy one without loss: [[GRD-03.01]]. If the pairwise comparison leads to a sort key, that is [[GRD-03.09]].
- **Allow regret.** Decide now, but keep the exact price of undoing the decision: [[GRD-03.02]], and for jobs with deadlines [[GRD-03.06]].
- **Use the structure.** In a tree the leaves have no choice, [[GRD-03.03]]. In a matroid "best first" is always right, [[GRD-03.04]]. In strings the first place decides, [[GRD-03.08]].
- **Combine it with something else.** Binary search with a greedy check, [[GRD-03.05]]. Contracting cycles, [[GRD-03.10]].

And for the question "why can it not be done with fewer steps?" there is the potential: [[GRD-03.07]].

## Use this when

- **You must choose or order things,** and `n` is too large for a DP over subsets or pairs.
- **One choice seems never to hurt,** for example the item that ends first, or the only option of a leaf.
- **A good early choice blocks a better late one,** but undoing it has a clear price.
- **The question is "as small as possible at most" or "as large as possible at least".**
- **You are asked for the fewest moves,** and each move changes little.

**Not this article:**

- Basic greedy algorithms and first proofs: [[GRD-01]] and [[GRD-02]].
- Items with weights **and** values and a limit: that is a knapsack, [[DP-02]].
- The slope trick and Lagrangian search in depth: [[DP-10]].

## When you're stuck on a problem like this

Work through these in order and stop at the first one that gives a next step.

1. **Write a brute force** for tiny inputs. You need it for everything that follows.
2. **List three possible rules:** by end, by size, by quotient, by deadline. Let the brute force reject the wrong ones. That takes minutes.
3. **Look at the counterexamples.** They often show the right rule, or which correction is missing.
4. **Swap two neighbours on paper.** Does everything else cancel? Then you have a key.
5. **Which element has only one option?** Decide it first.
6. **What would it cost to take back the last decision?** If that is one number, use a heap.
7. **Would the task be easy if the answer were given?** Then search for the answer.
8. **Can you find a number that each move changes by at most 1?** Then compute its start value.
9. **If nothing works, it may not be greedy.** Look at the limits: `n ≤ 5,000` suggests a DP, `n ≤ 500` perhaps a flow.

## Cheat card

| You see | Rule | Why it is safe |
|---|---|---|
| most intervals without overlap | earliest end first | leaves the most room |
| smallest largest lateness | earliest deadline first | swap neighbours |
| full cache, known requests | evict what is needed last | copy the rival's plan |
| buy and sell, one per day | min-heap, price goes in twice after a sale | the slip refunds exactly |
| unit jobs with deadlines and values | by deadline, evict the cheapest | matroid |
| most jobs on time, different lengths | by deadline, evict the longest | frees the most time |
| matching or guards on a tree | leaves first, choose the parent | the leaf has no other option |
| heaviest set without a "combination" | by weight, keep what is new | exchange rule |
| smallest largest block | binary search, fill each block | greedy stays ahead |
| smallest string after removals | monotone stack | the first difference decides |
| best order of all items | compare `xy` with `yx` | neighbours swap |
| cheapest directed tree | cheapest incoming edges, shrink rings | one incoming edge each |

**The mistakes that cost the most time**

1. Believing a rule after three examples.
2. Using a rule for equal values on a problem with different values.
3. A comparator that is not strict or not transitive.
4. Proving "at least" and forgetting "and it can be reached".

**Before you submit.** Run the rule against the brute force on 10,000 random inputs with `n ≤ 8` and very small values, so that many elements are equal. Add the cases: one element, all equal, already sorted, sorted backwards. If a proof step says "it does not get worse", ask what happens when the values are equal, zero or negative.

**An example of the whole process.** You must buy tickets for `n` shows. Each day you can buy one, each show has a last day for buying, and each unsold ticket costs a fee. The first idea is "highest fee first, on the first free day". The brute force rejects it for the shows (day 2, fee 9) and (day 1, fee 8). The counterexample shows what went wrong: the 9 took a day that the 8 needed. Two repairs offer themselves. Use the latest free day, or go by the last day and evict the cheapest. Both pass the brute force. The second is shorter, and its proof needs one sentence: at most `t` tickets can have a last day up to `t`. That is lesson [[GRD-03.06]], reached from a wrong first idea in four steps.

**What to write in your notes after solving.** The rule in one sentence, the counterexample that killed the runner-up, and the step of the proof that uses the special property of the problem. Those three lines are worth more than the code.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/GRD-03/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The fruit trader

Each day buy one unit, sell one unit or do nothing; any number may be held. Print the largest profit.

`n`, then n prices.

**Sample input**

```input
3
1 2 10

```

**Sample output**

```output
9
```

<details class="spoiler">
<summary>Hint for 01</summary>

Regret with a min-heap.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1
5

```

```output
0
```

**Test 2** — An edge case

```input
2
9 1

```

```output
0
```

**Test 3** — A random case

```input
4
1 2 10 9

```

```output
16
```

**Test 4** — A larger case

```input
4
3 3 3 3

```

```output
0
```

**Test 5** — Another large case

```input
4
1 3 2 8

```

```output
8
```

</details>

<details class="spoiler">
<summary>Task 02 · The moving vans</summary>

#### 02 · The moving vans

Split the array into at most k contiguous blocks so the largest block sum is smallest.

`n k`, then the array.

**Sample input**

```input
4 2
5 1 1 5

```

**Sample output**

```output
6
```

<details class="spoiler">
<summary>Hint for 02</summary>

Search the limit.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1 1
7

```

```output
7
```

**Test 2** — An edge case

```input
3 1
1 2 3

```

```output
6
```

**Test 3** — A random case

```input
3 3
1 2 3

```

```output
3
```

**Test 4** — A larger case

```input
5 9
2 2 2 2 2

```

```output
2
```

**Test 5** — Another large case

```input
5 2
2 2 2 2 2

```

```output
6
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The tailor</summary>

#### 03 · The tailor

Unit jobs have a deadline and a profit. Print the largest total profit.

`n`, then n lines `deadline profit`.

**Sample input**

```input
3
1 5
1 9
2 4

```

**Sample output**

```output
13
```

<details class="spoiler">
<summary>Hint for 03</summary>

Evict the cheapest.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1
1 5

```

```output
5
```

**Test 2** — An edge case

```input
3
2 10
1 1
2 10

```

```output
20
```

**Test 3** — A random case

```input
4
1 3
2 4
2 5
3 9

```

```output
18
```

**Test 4** — A larger case

```input
3
5 1
5 2
5 3

```

```output
6
```

**Test 5** — Another large case

```input
2
1 9
1 5

```

```output
9
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The name plate</summary>

#### 04 · The name plate

Print the lexicographically smallest subsequence of length k.

`s k`.

**Sample input**

```input
cba 2

```

**Sample output**

```output
ba
```

<details class="spoiler">
<summary>Hint for 04</summary>

Stack.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
ba 1

```

```output
a
```

**Test 2** — An edge case

```input
abc 2

```

```output
ab
```

**Test 3** — A random case

```input
aaaa 3

```

```output
aaa
```

**Test 4** — A larger case

```input
dcab 2

```

```output
ab
```

**Test 5** — Another large case

```input
bcda 1

```

```output
a
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The banner cards</summary>

#### 05 · The banner cards

Arrange the numbers so their concatenation is largest.

`n`, then n numbers.

**Sample input**

```input
2
3 30

```

**Sample output**

```output
330
```

<details class="spoiler">
<summary>Hint for 05</summary>

Compare both joins.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
1
5

```

```output
5
```

**Test 2** — An edge case

```input
3
12 121 9

```

```output
912121
```

**Test 3** — A random case

```input
4
1 10 100 11

```

```output
11110100
```

**Test 4** — A larger case

```input
3
7 7 7

```

```output
777
```

**Test 5** — Another large case

```input
3
9 80 8

```

```output
9880
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The water channels</summary>

#### 06 · The water channels

Print the cheapest set of directed edges reaching every vertex from vertex 0, or -1.

`n m`, then m lines `from to cost`.

**Sample input**

```input
3 4
0 1 10
0 2 10
1 2 1
2 1 1

```

**Sample output**

```output
11
```

<details class="spoiler">
<summary>Hint for 06</summary>

Contract cycles.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1 0

```

```output
0
```

**Test 2** — An edge case

```input
2 0

```

```output
-1
```

**Test 3** — A random case

```input
2 1
0 1 4

```

```output
4
```

**Test 4** — A larger case

```input
4 5
0 1 5
1 2 1
2 3 1
3 1 1
0 3 2

```

```output
4
```

**Test 5** — Another large case

```input
3 3
0 1 5
0 2 1
2 1 1

```

```output
2
```

</details>

</details>

### Where to return if you get stuck

- Task 01: [[GRD-03.02]].
- Task 02: [[GRD-03.05]].
- Task 03: [[GRD-03.06]].
- Task 04: [[GRD-03.08]].
- Task 05: [[GRD-03.09]].
- Task 06: [[GRD-03.10]].
