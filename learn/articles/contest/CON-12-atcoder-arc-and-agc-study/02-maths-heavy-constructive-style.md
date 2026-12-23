---
id: CON-12.02
title: "Maths-heavy constructive style"
level: L8
hard: true
prereqs: [CON-12.01]
cues: ["constructive algorithms", "maths-heavy construction", "greedy construction with bounds", "sum of distinct numbers", "necessary and sufficient condition"]
---

> [!story] The raffle
> The tickets have the numbers 1 to `n`. A host has to give away exactly `k` tickets whose numbers add up to `s`. Or say that this is impossible. With ten tickets, one can try. With a million, one must know beforehand **whether** it is possible, and then find a way that never runs into a dead end.
>
> Problems of this kind are called **constructive**: the answer is an object and not a number. At AtCoder, they are found in nearly every contest. They have two halves: when does the object exist? And how is it built? Whoever solves the first half properly usually gets the second one as a present.

### The picture: raising the water step by step

> [!picture] From the smallest to the largest
> If you can get from the lowest to the highest level in steps of one, every level in between is possible.
>
> | In the raffle | In the problem |
> |---|---|
> | the `k` smallest tickets | the smallest sum `L = k(k + 1)/2` |
> | the `k` largest tickets | the largest sum `U` |
> | exchanging a ticket for the next higher one | the sum rises by exactly 1 |
> | all levels in between | every `s` with `L ≤ s ≤ U` |
> | always giving the largest that still fits | the greedy construction |

![Proving the range comes before writing the builder.](img/pick.svg)

### The idea in plain words

First look for **necessary** conditions: what must hold at least? Here `s` must not be smaller than the smallest sum and not larger than the largest. Then ask: is that already **enough**? If you can walk from the smallest to the largest in steps of one, yes.

For the building: take the largest number that still leaves enough for the others. "Enough" means the smallest possible sum of the rest.

### A tiny example by hand

`n = 6`, `k = 3`, `s = 11`:

{{trace: CON-12/pick.trace.md}}

6 + 4 + 1 = 11 ✓. The first number may be at most `11 − (1 + 2) = 8`, but there are only 6.

> [!pause] Predict first
> Which sums are possible for `n = 6`, `k = 3`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> From `1 + 2 + 3 = 6` to `4 + 5 + 6 = 15`, all of them.
>
> </details>

At each step you ask one question: how large may this number be so that the rest can still be filled? After the first number, two more must follow, and they need at least `1 + 2 = 3`. That leaves room for 8, but no number is above 6. So take 6. Now 5 is missing and one more number must follow after this one, which needs at least 1. So take 4. The last number takes the 1 that is left.

### The precise version

A set exists exactly when `k(k + 1)/2 ≤ s ≤ k(2n − k + 1)/2`.

Building it: `limit = n`. For `left = k, k − 1, …, 1`:
- `rest = (left − 1)·left/2`, the smallest sum of the numbers still to come after this one,
- `x = min(limit, s − rest)`,
- take `x`, `s −= x`, `limit = x − 1`.

{{code: CON-12/pick.teach.cpp region=solve}}

### Why it works

**Every sum in the range is possible.** Begin with `{1, …, k}`. As long as the set is not `{n − k + 1, …, n}`, some element has a free number directly above it. Raise it by 1. The sum rises by exactly 1. So all values from `L` to `U` are passed.

**The builder never gets stuck.** After choosing `x`, the rest `s − x` must again lie in the range for `left − 1` numbers below `x`.

- *Not too small:* `x ≤ s − rest`, so `s − x ≥ rest` ✓.
- *Not too large:* if `x = s − rest`, exactly the minimum is left ✓. If `x = limit`, the largest possible number was taken. `s` was at most the sum of the `left` largest numbers up to `limit`. Without `limit`, that is the sum of the `left − 1` largest ones below it ✓.

**In one breath.** Keep the rest within its possible range, and the walk cannot fail.

**Check on the tiny example.** After 6: two numbers below 6 with the sum 5. The range is 3 to 9 ✓.

### What it costs

`O(k)`. For `n = 10^6`, the largest sum is about 5·10^11: `long long`.

Each chosen number costs one subtraction and one comparison. The program never goes back to change an earlier choice, so nothing is tried twice. Trying all choices would be hopeless soon: choosing 20 of 40 numbers can be done in about 1.4·10^11 ways.

### Example problem E1: the raffle

> **Problem.** Choose `k` different numbers from `1..n` with sum `s`, largest first, or print NO.
>
> Limits: `n ≤ 12` in the tests.
>
> Example: `6 3 11` gives `YES 6 4 1`.

**From first reading to a plan.** "Or print NO": so first the condition. Check the range, then take the largest that fits.

**Testing.** Compared with all subsets, choosing the lexicographically largest.

{{code: CON-12/pick.contest.cpp region=snippet}}

### The same scheme: inversions

"Give a permutation of 1 … n with exactly `k` inversions." An inversion is a pair in which the larger number stands first.

- *Necessary:* `0 ≤ k ≤ n(n − 1)/2`, since there are no more pairs.
- *Steps of one:* exchanging two neighbours changes the number by exactly 1. From sorted (0) to reversed (the maximum), all values are passed. So the condition is enough.
- *Building:* the first number `x` causes as many inversions as there are smaller numbers left. Take the largest possible: the one with `min(k, number left − 1)` smaller ones.

For `n = 5`, `k = 7`: the first may cause up to 4: take 5, `k = 3`. Left are 1 2 3 4: take the one with 3 smaller ones: 4, `k = 0`. Then 1 2 3. The result: 5 4 1 2 3, with `4 + 3 = 7` inversions ✓.

Exactly the same three sentences as for the tickets.

### Where the condition is not so simple

"Give a permutation of 1 … n whose longest rising subsequence has the length `a` and whose longest falling one has the length `b`."

**Necessary, first condition:** `a + b − 1 ≤ n`. A rising and a falling subsequence have at most one element in common.

**Necessary, second condition:** `n ≤ a·b`. Give each element the pair (longest rising ending here, longest falling ending here). Two elements never have the same pair: the later one is larger or smaller, and so one of the two numbers is larger. There are only `a·b` pairs.

**Enough:** divide 1 … n into `a` blocks of consecutive numbers, each at most `b` long, at least one of them exactly `b` long. Write each block backwards. A falling subsequence stays within one block. A rising one takes at most one element per block.

For `n = 7`, `a = 3`, `b = 3`: the blocks 1 2 3, 4 5 6, 7 give 3 2 1 6 5 4 7. Rising: 3 6 7. Falling: 3 2 1 ✓. For all `n ≤ 6`, a program has compared the pairs `(a, b)` that occur with the two conditions: they agree.

Here one sees the normal way in hard problems: the first condition comes at once. The second one needs a thought. And only when the building succeeds do you know that no third one is missing.

> [!pause] Quick check
> Is there a permutation of 1 … 10 with `a = 3` and `b = 3`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> No: `10 > 9`.
>
> </details>

### Tools for building

| Tool | Example |
|---|---|
| from the smallest to the largest in steps of one | sums, inversions |
| largest or smallest first, with a test of the rest | here; also [[CON-13.01]] |
| from `n` to `n + 1` or `n + 2` | extend a solution by a border or a pair |
| blocks | the example with `a` and `b` |
| symmetry: `x` with `n + 1 − x` | pairs with equal sums |
| remainders | give the place `i` the value `(k·i) mod n` |
| powers of two | sets in which all sums are different |
| start with the extreme case and repair it | "almost right", then exchange two |
| solve it backwards | undo the operations from the goal |

**Remainders, an example.** "Arrange 1 … n so that neighbours differ by at least 2." Write first all even numbers, then all odd ones: 2 4 6 1 3 5. Within a group the difference is 2. At the seam it is `6 − 1 = 5`. For `n = 4`: 2 4 1 3 ✓. For `n = 2` and `n = 3` it is impossible: in 3, the 2 has no permitted neighbour. A small brute force reveals such exceptions at once.

### Building backwards, an example

"Begin with the pair (1, 1). In one step, `(x, y)` becomes `(x + y, y)` or `(x, x + y)`. Can (7, 5) be reached, and how?"

Forwards, there are `2^k` ways after `k` steps. Backwards, there is no choice at all: the larger number must have been the sum, so subtract the smaller one: (7, 5), (2, 5), (2, 3), (2, 1), (1, 1) ✓. That is the Euclidean algorithm. So the condition is `gcd(x, y) = 1`, and the builder writes the steps down in reverse order. For (6, 4), the way back ends at (2, 2): impossible.

Whenever the last step can be recognised from the result, go backwards. The search tree becomes a line.

### If you find no condition

1. Let a program decide for small `n` which inputs are solvable. Print the **impossible** ones: usually they are few, and their pattern is the condition.
2. Among the solvable ones, print **all** solutions, not just the first. Look for one that has a regular form for every `n`.
3. Ask for quantities that every construction must respect: the sum, the parity, the number of ones.
4. Simplify: what if all numbers are 0 or 1? What if `k = 2`?

### Always write a checker

For a constructive problem, comparing with the expected output is useless, as there are many right answers. Write a small function that tests the **conditions**: right number of elements, all different, right sum. And for "impossible", compare with the brute force. Ten lines, and they find nearly everything.

### Where the picture breaks

> [!picture] Where the water differs
> Water rises evenly. Other quantities can jump.
>
> | The picture suggests | What is true |
> |---|---|
> | every value between is reachable | only if there is a step of size 1; with steps of 2, half of them are missing |
> | the lowest and highest level are obvious | finding the true maximum is sometimes the hard part |
> | building goes only in one direction | often one begins at the end or in the middle |
> | one solution is enough to understand it | the **regular** one is needed, and it may not be the first you find |

### Mistakes and misconceptions

> [!watch] Taking a necessary condition for a sufficient one
> "The sum must be even": true. But for the numbers 1, 1, 4 the sum is 6, and no two groups have equal sums. A brute force for `n` up to 6 shows within a minute whether your condition is enough.

> [!watch] Greedy without looking at the rest
> For `6 3 11`, take 6, then 5, and 0 is left for the third: a dead end.

> [!watch] Forgetting that the numbers must be different
> `limit = x − 1` takes care of this. With `limit = x`, 5 + 5 would appear.

> [!watch] Small exceptions
> For the neighbours with a difference of 2, `n = 2` and `n = 3` fail, and `n = 1` works.

> [!watch] A random search as the solution
> It works for `n = 10` and fails for `n = 10^5`. As a tool for experimenting it is good.

> [!watch] Printing values where positions are asked
> "Any solution is accepted", and still the answer is wrong. You print the chosen **values** 3 and 5, but the task asks for their positions. "Any" speaks about which solution, not about the form. Read the output section again.

> [!watch] The sum formula in `int`
> For `n = k = 10^6` the sum is about 5 · 10^11. In `int` it overflows already in the product, and "is the target reachable?" is answered at random. Declare `n` and `k` as `long long`.

### Check yourself

**1. Compute by hand.** `n = 5`, `k = 2`, `s = 6`: what does the builder choose?

<details class="answer">
<summary>Answer</summary>

First `min(5, 6 − 1) = 5`, then 1. So 5 1.

</details>

**2. Compute by hand.** The range of the sums for `n = 5`, `k = 4`?

<details class="answer">
<summary>Answer</summary>

From 10 to 14: `1 + 2 + 3 + 4` and `2 + 3 + 4 + 5`.

</details>

**3. Predict.** How many sets have the sum `L`?

<details class="answer">
<summary>Answer</summary>

Exactly one, `{1, …, k}`: every other choice contains a larger number.

</details>

**4. True or false.** If the smallest and the largest sum are possible, every sum in between is.

<details class="answer">
<summary>Answer</summary>

False in general, for example if only even numbers may be chosen. Here it is true, because steps of 1 exist.

</details>

**5. Find the bug.** A builder computes `rest = left·(left + 1)/2`.

<details class="answer">
<summary>Answer</summary>

That is the minimum of `left` numbers and not of `left − 1`. For `6 3 11`: `11 − 6 = 5` in place of 6; the result is no longer the largest, and for `s = L` it goes wrong.

</details>

**6. What changes if.** the numbers may be chosen from `a … b` in place of `1 … n`?

<details class="answer">
<summary>Answer</summary>

Subtract `a − 1` from each number: then it is the old problem with `n' = b − a + 1` and `s' = s − k(a − 1)`.

</details>

**7. Explain it back.** Why do proof and builder belong together?

<details class="answer">
<summary>Answer</summary>

The proof says which rests are possible. The builder uses just this knowledge at each step to avoid the impossible ones.

</details>

### Change one thing

The smallest solution in dictionary order is wanted, with the numbers rising. Predict the change.

Choose from the front the **smallest** number that still allows the rest to reach `s`: the others can together contribute at most the largest `left − 1` numbers. So `x = max(last + 1, s − (sum of the left − 1 largest numbers up to n))`. That is the mirror image of the builder.

### Quick recap

- First necessary conditions, then the question whether they are enough.
- Steps of size 1 from the minimum to the maximum prove a whole range.
- Build greedily, and keep the rest within its range.
- Brute force finds exceptions and regular solutions.
- Test with a checker, not by comparing outputs.
