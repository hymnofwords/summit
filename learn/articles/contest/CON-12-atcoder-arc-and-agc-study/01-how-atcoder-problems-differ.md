---
id: CON-12.01
title: "How AtCoder problems differ"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["AtCoder ARC", "AtCoder AGC", "how AtCoder problems differ", "bit contribution", "small constraints as hints"]
---

> [!story] A statement of four lines
> You open a problem. It says: "Given `n` numbers, print the sum of `a_i xor a_j` over all pairs." That is all. No story, no hint, no graph. You write two loops, and the time limit is exceeded. You look for the data structure you must have overlooked. There is none.
>
> The whole difficulty was one single thought. This is typical for the harder AtCoder contests (**ARC**, AtCoder Regular Contest, and **AGC**, AtCoder Grand Contest). The code at the end often has 20 lines. The way to it can take two hours. This section is about what is different there, and about the thought that helps most often: **count what each small thing contributes.**

### The picture: sorting a jar of coins

> [!picture] One kind of coin at a time
> A full jar is counted coin type by coin type, and not by taking out handfuls.
>
> | With the coins | In the problem |
> |---|---|
> | the mixed jar | the xor values of all pairs |
> | one kind of coin | one binary digit |
> | "how many of this kind?" | in how many pairs do the two numbers differ at this digit? |
> | number times value | `count·2^b` |
> | adding up the kinds | the sum over all digits |

![Each bit can be solved without looking at any other bit.](img/xorsum.svg)

### The idea in plain words

The question asks for a **total**. The single pairs do not interest anybody. So exchange the order: not "for each pair, all its digits", but "for each digit, all its pairs". For one digit, the numbers fall into two groups: those with a 1 and those with a 0. The xor has a 1 exactly when the two come from different groups. And the number of such pairs is a simple product.

### A tiny example by hand

The values 1, 2, 3:

{{trace: CON-12/xorsum.trace.md}}

Directly: `1 xor 2 = 3`, `1 xor 3 = 2`, `2 xor 3 = 1`. Together 6 ✓.

> [!pause] Predict first
> All numbers are equal. What is the sum, and what does the formula say?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 0. Each digit has either `n` ones or `n` zeros, and one of the two factors is 0.
>
> </details>

### The precise version

For the digit `b`, let `c` be the number of values with a 1 there. Then the answer is

`Σ_b c·(n − c)·2^b`.

{{code: CON-12/xorsum.teach.cpp region=solve}}

Why is this right? A pair has a 1 in digit `b` of its XOR exactly when one value has a 1 there and the other has a 0. There are `c` choices for the first and `n − c` for the second. Each such pair adds `2^b`, and the digits do not influence each other.

Check it with the values 1, 2, 3. Digit 0 is set in two of them: `2·1·1 = 2`. Digit 1 is also set in two of them: `2·1·2 = 4`. The sum is 6. By hand: `1 xor 2 = 3`, `1 xor 3 = 2`, `2 xor 3 = 1`, and together 6 ✓.

### Why it works

**The digits do not influence each other.** `x xor y` is the sum of `2^b` over all digits at which `x` and `y` differ. A sum over pairs of a sum over digits may be exchanged: each combination (pair, digit) is counted once, no matter in which order.

**The number of pairs.** One number from the group with 1, one from the group with 0: `c·(n − c)`. No pair is counted twice, since the groups are different.

**In one breath.** Ask what contributes, and how often.

**Check on the tiny example.** Digit 0: `2·1·1 = 2`. Digit 1: `2·1·2 = 4` ✓.

### What it costs

`O(30·n)` in place of `O(n²)`. For `n = 2·10^5`: 6 million steps in place of 2·10^10. The size of the answer: up to `n²/4` pairs differ per digit, so the sum can reach `10^10·2^30 ≈ 10^19`. That is more than `long long` can hold. So read what the statement says about the size, or whether it asks for a remainder.

### Example problem E1: xor over all pairs

> **Problem.** Given `n` integers, print the sum of XOR over all pairs.
>
> Limits: `n ≤ 40` in the tests.
>
> Example: `1 2 3` gives 6.

**From first reading to a plan.** "Sum over all pairs": exchange the order. Count ones per bit.

**Testing.** Compared with the double loop on random inputs.

{{code: CON-12/xorsum.contest.cpp region=snippet}}

### What is different at AtCoder?

| | what you notice | what follows for you |
|---|---|---|
| statement | short, exact, hardly any story | each word matters; read the limits as part of the statement |
| samples | few but well chosen, often explained | calculate them by hand, all of them |
| difficulty | in the thought, rarely in the code | paper first, keyboard later |
| points | each problem has a value that shows its difficulty | choose by points, not by letters alone |
| testing | the full test runs at once; there are no hacks | an accepted solution stays accepted |
| wrong attempts | a time penalty, counted for problems you solve in the end | testing before sending is worth it |
| answers | often "modulo 998244353" | counting problems are frequent; have your modular tools ready ([[NT-04]]) |

The names of the contests tell the level: **ABC** for beginners and as speed training, **ARC** in the middle and above, **AGC** for the hardest and purest ideas. Before you take part, look at the contest page. It says for whom the contest counts and how long it lasts. These rules change from time to time.

**Typical for the hard ones:** knowledge from books helps little. A problem of the type "segment tree with a complicated lazy mark" is rare there. "What stays the same under this operation?" is frequent.

### Reading the limits as hints

The authors choose the limits so that the intended solution passes and the next worse one does not. So they tell you something:

| Limit | Often means |
|---|---|
| `n ≤ 20` | subsets as a mask |
| `n ≤ 50`, small values | a DP with three or four dimensions |
| `n ≤ 2000` or 5000 | `n²`: pairs or a table |
| `n ≤ 2·10^5` | sorting, one pass, contributions |
| `n ≤ 10^18` | a formula, digits, or a matrix |
| "the sum of all `n` is at most …" | the cost per case may depend on `n`, but not on the largest value |
| a strange small limit such as `k ≤ 10` | an exponent sits on `k` |

If `n` is only 300, but you know a solution in `n log n`: stop. You have probably misunderstood something.

### Contributions: three more examples

**The sum of the maxima of all connected pieces.** For 2 1 3: the pieces are 2, 1, 3, 2 1, 1 3, 2 1 3 with the maxima 2, 1, 3, 2, 3, 3: together 14. The other way: for how many pieces is this element the maximum? The 2: two pieces. The 1: one. The 3: three. `2·2 + 1·1 + 3·3 = 14` ✓. The number of pieces is found with the nearest larger elements to both sides ([[DS-12.01]]).

**Largest minus smallest, over all subsets.** For 1, 3, 6: the subsets with at least two elements give 2, 5, 3, 5: together 15. The other way: sorted, the element with the index `i` (from 0) is the largest in `2^i` subsets and the smallest in `2^{n−1−i}`. So `Σ a_i·(2^i − 2^{n−1−i})`: `1·(1 − 4) + 3·(2 − 2) + 6·(4 − 1) = 15` ✓.

**The sum of all distances in a tree.** Not the pairs, but the **edges**: an edge with `s` vertices on one side lies on `s·(n − s)` paths ([[TR-05]]).

All three times, the question changes from "what is the value of this object?" to "in how many objects does this element count?".

> [!pause] Quick check
> "Over all permutations of 1 … n: the total number of places `i` with `p_i = i`." What contributes?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The place `i`. It is fixed in `(n − 1)!` permutations. So `n·(n − 1)! = n!` in total.
>
> </details>

### A second look at the maxima

The example 2 1 3 was small enough to count by hand. How does a program find "for how many pieces is this element the maximum"? For the element at place `i`, let `L` be the number of steps one can go to the left before a larger element stops you, counting the place itself, and `R` the same to the right. Every piece that contains `i` and stays inside these limits has its maximum there. There are `L·R` of them.

For 2 1 3: the 2 has `L = 1`, `R = 2`: 2 pieces. The 1 has `L = R = 1`: 1 piece. The 3 has `L = 3`, `R = 1`: 3 pieces ✓.

**And with equal values?** For 5 5, the piece "5 5" would be counted for both. So make a rule: on the left, stop at values that are **larger or equal**; on the right, only at **larger** ones. Then exactly one of them owns the piece. The first 5 has `L = 1`, `R = 2`; the second has `L = 1`, `R = 1`. Together 3 pieces, and there are 3 ✓.

This is the general danger of contributions: each object must belong to **exactly one** contributor. Whenever equal values are possible, write down the rule for ties before you write the code.

### The working loop

1. **Understand it by hand.** `n = 1, 2, 3` completely.
2. **Brute force** as a program, however slow.
3. **Print a table** of answers for small `n`, and look at it: differences, quotients, remainders.
4. **Guess** a rule, and let the program test it for hundreds of small cases.
5. **Prove** it, or at least understand why it holds.
6. **Then code.**

**Example.** "How many permutations of 1 … n move no element by more than one place?" The table for `n = 1 … 7`: 1, 2, 3, 5, 8, 13, 21. Each number is the sum of the two before it. Why? The last element either stays, or it changes places with its neighbour. After that, `n − 1` or `n − 2` elements are left. So the table has not only given the rule, but also shown where to look for the reason.

### Where the picture breaks

> [!picture] Where the coins differ
> With coins, the kinds are visible. In a problem, you have to find them.
>
> | The picture suggests | What is true |
> |---|---|
> | the kinds are given | finding what one can count separately is the real work |
> | kinds never influence each other | true for xor; for **sums**, a carry connects the digits |
> | every total can be split | a maximum over pairs cannot, only sums |
> | counting is enough | in counting problems each object must be counted exactly once |

### Mistakes and misconceptions

> [!watch] Splitting a product or a maximum in the same way
> "The largest xor of a pair" cannot be found digit by digit and independently. The best pair for one digit can be bad for another. That needs a trie ([[STR-03]]).

> [!watch] Using the digit trick for `a_i + a_j` with a condition on digits
> Carries connect the digits. For single digits of a sum, one has to look at the lower digits as well.

> [!watch] Counting pairs twice or half
> For 3 red and 2 blue balls there are 6 mixed pairs. If the statement says "pairs (i, j) with i < j", 6 is right. If it counts (i, j) and (j, i), it is 12. Compute the smallest sample by hand for both readings.

> [!watch] `1 << b` in 32 bits
> `ones·(n − ones)` can be 10^10. The product must be calculated in `long long` before shifting.

> [!watch] Reaching for a data structure at once
> Two lines of statement, `n = 200,000`, and you begin a segment tree. The solution is: sort, and look at the middle. In short statements ask first: what may I exchange? What happens after sorting? What does the last step look like?

> [!watch] Ignoring the last sample
> It often shows the unpleasant case: the number 0, equal elements, an answer above 2^32.

> [!watch] Trusting a pattern from three values
> 1, 2, 4 can continue with 8 or with 7. Calculate at least six or seven, and test the rule on inputs that did not serve to find it.

### Check yourself

**1. Compute by hand.** The sum of xor over all pairs for 1, 1, 2?

<details class="answer">
<summary>Answer</summary>

Digit 0: two ones, one zero: 2. Digit 1: one one, two zeros: `2·2 = 4`. Together 6. Directly: 0 + 3 + 3 ✓.

</details>

**2. Compute by hand.** The sum of `a_i and a_j` over all pairs of 1, 2, 3?

<details class="answer">
<summary>Answer</summary>

Digit 0: two ones, one pair: 1. Digit 1: two ones, one pair: 2. Together 3. Directly: 0 + 1 + 2 ✓.

</details>

**3. Predict.** What changes in the formula for "or"?

<details class="answer">
<summary>Answer</summary>

A digit counts if at least one has a 1: all pairs minus those with two zeros: `n(n − 1)/2 − z(z − 1)/2`, with `z = n − c`.

</details>

**4. True or false.** If the limits allow `n²`, there can be no faster solution.

<details class="answer">
<summary>Answer</summary>

False. The limits say only what is **enough**. A faster way may exist, but you do not need it, and a simple solution is safer.

</details>

**5. Find the bug.** A program adds `ones * zeros * (1 << b)` with all variables as `int`.

<details class="answer">
<summary>Answer</summary>

For `n = 10^5`, the product `ones·zeros` alone can be 2.5·10^9 and overflows.

</details>

**6. What changes if.** only pairs with `i < j` and `j − i ≤ k` count?

<details class="answer">
<summary>Answer</summary>

The groups must be counted within a window: go through `j`, and keep the number of ones among the last `k` values for each digit.

</details>

**7. Explain it back.** Why may one exchange the two sums?

<details class="answer">
<summary>Answer</summary>

Both add up the same finite set of numbers: one for each combination of pair and digit. The order of adding does not change a sum.

</details>

### Change one thing

You want the sum of `(a_i xor a_j)²` over all pairs. Predict what happens to the independence of the digits.

It is lost, but only a little. The square of a sum of digits is a sum over **pairs of digits** `b, d`: how many pairs of numbers differ at both? Count for each pair of digits the four groups 00, 01, 10, 11. Pairs differing at both digits: `n00·n11 + n01·n10`. So 900 combinations in place of 30, and still no pair of numbers.

### Quick recap

- Short statements, one thought, short code.
- Limits and samples belong to the statement: use them.
- Total over many objects: ask what contributes how often.
- Work with small cases, a table, a guess, a test, and a proof.
- Check the size of the answer.
