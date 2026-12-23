---
id: GRD-02.06
title: "When greedy fails"
level: L3
hard: false
prereqs: [GRD-02.05]
cues: ["when greedy fails", "greedy counterexample", "local choice versus global answer", "greedy choice property", "optimal substructure", "coin change greedy fails", "canonical coin system", "smallest counterexample", "knapsack by value density fails", "weighted interval scheduling fails", "greedy needs a proof", "switch to dynamic programming", "stuck on a small peak", "test a greedy against a slow method"]
---

> [!story] The hiker in the fog
> A hiker wants to reach the top of a hill. The fog is so thick that she sees only the ground within a few steps. Her rule is simple: at every step, move to the highest point within reach. On a hill with one peak this takes her to the top. On a hill with two peaks, she climbs the nearer one, reaches a spot from which every step goes down, and stops there, thinking she is at the top. The real summit is across a valley that she never crossed.
>
> A greedy algorithm is that hiker. It takes the best-looking step now and never goes back. Whether it reaches the real summit depends on the shape of the hill, and the shape is the problem.

Most of the work on greedy methods is in knowing when **not** to use them. The previous sections gave proofs for problems where greedy is right. This section is about telling the other kind of problem early, proving that a greedy rule fails with a small example, and checking systematically whether a rule is safe ([[book:CPH:67|(CPH ch. 6, coin problem)]], [[book:CLRS:563|(CLRS §15.2)]]).

### The picture: a small peak and a high one

> [!picture] A local choice that is not a global one
> The hill has a small peak on the left and a higher one on the right, with a valley between. Every step to the highest point in reach is uphill until the small peak. There, every neighbouring point is lower, so the rule stops. To reach the summit the hiker must first go **down**, and a rule that never accepts a worse step cannot do that.
>
> | On the hill | In a greedy algorithm |
> |---|---|
> | the hiker's position | the partial solution built so far |
> | the highest point within reach | the choice that looks best right now |
> | stepping uphill, never back | never undoing a choice |
> | the small peak | a solution that no single step can improve, but that is not optimal |
> | the real summit | the optimal solution |
> | a hill with a single peak | a problem with the **greedy-choice property** |
> | fog | not seeing the later consequences of a choice |

![A hill profile with a small peak on the left and a higher peak on the right. A hiker on the small peak is stuck because every step from there goes down. The real summit is on the right.](img/fog.svg)

### The idea in plain words

**Two properties make a greedy method correct** ([[book:CLRS:563|(CLRS §15.2)]]):

1. **The greedy-choice property.** Some optimal solution contains the greedy choice. This is what a stays-ahead proof ([[GRD-02.01]]) or an exchange proof ([[GRD-02.02]]) establishes.
2. **Optimal substructure.** After the greedy choice, what remains is a smaller problem of the same kind, and an optimal solution to it, combined with the choice, is optimal for the whole.

When the first property fails, the hiker is stuck on a small peak. A counterexample is the cleanest proof of that: one small input where the greedy rule gives a worse answer than another solution. For the record, a counterexample is a proof that the rule is wrong, whereas passing the sample tests proves nothing.

**Four classic failures.**

- **Coins** `1, 3, 4`**, amount** `6`. The cashier hands over the largest coin that fits: `4 + 1 + 1` is three coins, but `3 + 3` is two ([[book:CPH:67|(CPH ch. 6)]]).
- **The whole-item bag.** Choose items to maximise value within a weight limit, taking each item whole, by the highest value per kilo. Items `(weight, value)`: `(6, 30)`, `(5, 24)`, `(5, 24)` with room for 10. The densities are 5, 4.8 and 4.8. The rule takes the first, then nothing else fits: value 30. Taking the other two gives 48. (If items can be cut, the density rule is right: [[GRD-01.02]].)
- **Weighted events on one stage.** Choose events to maximise the total pay, not the number. Earliest end first picks two small events worth 1 each and misses one big event worth 100 ([[GRD-02.01]]).
- **Nearest-neighbour tours.** Visit every town and come back, always going to the nearest unvisited town. A town a little off the route is left for last, and the way back to the start is very long.

A fifth is worth remembering because it is the opposite: **shortest paths with non-negative road lengths** is solved by a greedy method (Dijkstra's algorithm, [[GR-04]]), but with negative lengths the same rule fails.

**How often does a plausible rule fail?** A run on random small cases gives a sense.

{{code: GRD-02/greedy-fails.run.md}}

For the whole-item bag, the density rule reached the optimum in 4,143 of 5,000 sampled instances. For the coin test, each of 3,000 draws contained 1 and three distinct denominations from 2 to 15. Only 592 draws passed every amount up to the sum of their two largest coins. These percentages describe the generator’s samples. One failing input already disproves a rule.

### A tiny example by hand

Coins `1, 3, 4`. For each amount from 1 to 9, compare the cashier with the fewest possible coins.

{{trace: GRD-02/coins.trace.md}}

In the table through 9, the only failure is 6. The cashier uses `4 + 1 + 1` instead of `3 + 3`. The rule succeeds again at 7, 8 and 9, but try 10. Greedy uses `4 + 4 + 1 + 1`, while `4 + 3 + 3` needs just three coins. So 6 is the **first** failure.

### The precise version

**The cashier.**

{{code: GRD-02/snippets.cpp region=greedy-coins}}

**The true fewest coins.** The usual table, where `best[x]` is one more than the best of `best[x - coin]` over the coins that fit. (The method is the subject of the dynamic programming articles, [[DP-01]]; here it serves as the judge that the cashier is checked against.)

{{code: GRD-02/snippets.cpp region=best-coins}}

For the euro coins `1, 2, 5, 10, 20, 50, 100, 200` the two agree on every amount up to 400, and the cashier pays 520 with four coins, as the textbook says. For `{1, 3, 4}` and 6, the cashier gives 3 and the table gives 2.

**The bag by density.**

{{code: GRD-02/snippets.cpp region=density-greedy}}

On the three items above with room 10, the function returns 30, and a search over all subsets gives 48.

### Why it works (and why it fails)

**Why a counterexample settles it.** A greedy rule is a claim: "for every input, the rule's answer is optimal". One input where it is not optimal disproves the claim. No amount of passing tests proves the claim, which is why this article puts the weight on finding counterexamples.

**Why the bounded search works.** Assume unlimited positive integer coins including 1. Let `L` and `S` be the largest and second-largest denominations. Suppose the smallest failing amount `x` satisfies `x ≥ L + S`. No optimal payment for `x` can contain `L`. Otherwise greedy could take `L` and pay `x − L` optimally by minimality of `x`. Now remove any coin `b` from an optimal payment. Since `b ≤ S`, the remainder `x − b` is at least `L`. Greedy pays that smaller amount optimally and starts with `L`. Put `b` back and we have an optimal payment for `x` containing `L`, a contradiction. Thus any first failure is below `L + S`. This is the upper bound in the Kozen–Zaks result.

**Why the euro coins are safe.** CPH's argument: each of the coins 1, 5, 10, 50, 100 appears at most once in an optimal payment (two of them could be replaced by one larger coin), the coins 2 and 20 at most twice (three could be replaced by two others), and `2 + 2 + 1` and `20 + 20 + 10` are replaced by 5 and 50. With these rules, the sum of the smaller coins is always less than the next coin, so taking the largest coin is never a mistake.

**What the fix is.** When greedy fails, the problem usually has **overlapping smaller problems** that a table can solve (dynamic programming), or a search with pruning. The greedy rule is still useful as a quick **upper bound** or as the first idea to test against a correct method.

**Check on the tiny example.** The trace has one row marked "NO", at amount 6. That row is the counterexample that rules out the cashier for `{1, 3, 4}`.

### What it costs

| Step | Cost |
|---|---|
| the cashier for one amount | `O(n)` for `n` coins |
| the table of fewest coins up to `X` | `O(n X)` |
| the check of a whole coin set (every amount up to `c_{n-1} + c_n`) | `O(n (c_{n-1} + c_n))` |
| a brute force over all subsets of items | `O(2^n · n)`, fine for `n` up to about 20 |

### Example problem E1: is the cashier safe?

> **Problem.** You are given `n` distinct coin values in increasing order, and the first one is 1. The cashier pays an amount by repeatedly handing over the largest coin that still fits. Print the smallest amount for which the cashier uses more coins than the best possible payment, or `-1` if there is none.
>
> Limits: n up to 50, coin values up to 1000.

**Plan.**
1. If there are fewer than three coins, answer `-1`: with the coins 1 and `c`, the cashier gives `x / c` large coins and `x mod c` ones, which is optimal.
2. Let `limit = c[n-2] + c[n-1]`. Fill the table of the fewest coins for every amount up to `limit`.
3. Run the cashier on every amount from 1 to `limit`, and print the first amount where the cashier uses more coins than the table says. If none, print `-1`.

{{code: GRD-02/coins.teach.cpp region=solve}}

The program was checked against a brute-force program that does not use the bound. For each amount up to four times the largest coin it finds the fewest coins by a breadth-first search over amounts and compares it with the cashier. The random inputs have three kinds of coin sets: 1 to 6 coins up to 12, 1 to 6 coins up to 30, and 1 to 4 coins up to 100. 1,000 random inputs and 8 hand-made inputs agreed. The hand-made ones cover a single coin, `1 5`, `1 3 4`, `1 5 10 25`, the euro coins, `1 5 8` (fails at 10), `1 2 4 5` (fails at 8), and `1 5 10 20 25` (fails at 40).

**Cost.** `O(n · limit)` time, with `limit` below 2000: well under a millisecond for the limits above.

**Contest version.** This version checks through twice the largest coin. It uses the same proof because `L + S ≤ 2L`. The extra checks simplify the limit without changing the first failure.

{{code: GRD-02/coins.contest.cpp region=snippet}}

It passed the same tests.

### Where the picture breaks

- **A hill has a shape; a problem has many.** The same greedy rule can be right on one version of a problem and wrong on a nearby version (cutting items, weights on events, negative road lengths). Always check the version in front of you.
- **Greedy can still be a good answer.** Some problems have no exact greedy method but a greedy method with a guarantee, for example choosing sets to cover all elements, where the greedy answer is within a known factor of the best. This is the rule of an **approximation**, and it is a different claim from "optimal".
- **The fog is not always the problem.** Sometimes the rule fails because of a single missing tie-break, not because the idea is wrong. A counterexample with ties should make you check the tie rule before you give up on the idea.
- **A table is not always available.** Dynamic programming needs a small number of states. For large values (say coins up to 10^9), the table does not fit, and you need the structure of the coin set (or a different method).

### Mistakes and misconceptions

> [!watch] Trusting the sample tests
> A wrong greedy rule often passes every sample, because samples are small and chosen to show the idea. Test the rule against a slow method on thousands of tiny inputs ([[GRD-01.07]]).

> [!watch] Testing only random inputs
> The cashier is wrong on only 1 of the 9 amounts in the example, and random inputs on large ranges can miss it. Test **all** small inputs, not only random ones, when you can.

> [!watch] Proving the wrong sentence
> "The coin 4 is the largest that fits, so it is best." That only describes the choice. To be shown is: there is a **best solution that contains the 4**. For the coins 1, 3, 4 and the sum 6 there is none (`3 + 3`).

> [!watch] Believing that a counterexample must be large
> You test the greedy choice with 1,000 random numbers and find an error, but you cannot see why. Small cases show the same thing: coins 1, 3, 4 and the sum 6 are enough (`4 + 1 + 1` against `3 + 3`). Try all small inputs in order of size.

> [!watch] Stopping at the first failure
> When a rule fails, ask what extra information the rule needs (a tie-break, a different key) before you throw it away. Sometimes a different greedy key works.

> [!watch] Using the bound without the base case
> The bound `c_{n-1} + c_n` works for coin sets that start with 1. If the smallest coin is larger than 1, some amounts cannot be paid at all, and the check changes.

> [!watch] Calling every loop "greedy"
> A table tries each coin for each sum and keeps the best. Nothing is decided for good, so no exchange proof is needed. Greedy chooses **once** and never looks back. If you mix up the words, you look for the wrong proof.

### Check yourself

**1. Predict.**
Coins `1, 6, 10`. What is the smallest amount for which the cashier fails?

<details class="answer">
<summary>Show answer</summary>

12: the cashier pays `10 + 1 + 1`, three coins, while `6 + 6` is two. Smaller amounts are fine: 7 is `6 + 1`, 8 is `6 + 1 + 1`, 11 is `10 + 1`.

</details>

**2. Find the bug.**
A solution tests the cashier only on the amounts that appear in the problem's samples and says it is safe. What is wrong?

<details class="answer">
<summary>Show answer</summary>

A pass on some amounts proves nothing about the others. The rule must be checked on every amount up to the bound (the sum of the two largest coins), or proved correct.

</details>

**3. Is it safe?**
Coins `1, 2, 4, 8`. Is the cashier always optimal? Why?

<details class="answer">
<summary>Show answer</summary>

Yes. Two 1s, two 2s or two 4s can each be replaced by one larger coin. In a minimum payment the coins below 8 therefore sum to at most `1 + 2 + 4 = 7`. The number of 8s must be `⌊x / 8⌋`, and the remaining amount has a unique binary expansion using 4, 2 and 1. For 19 the payment is `8 + 8 + 2 + 1`.

</details>

**4. Bag.**
Items `(weight, value)`: `(3, 7)`, `(2, 4)`, `(2, 4)` and room for 4. What does the density rule give, and what is the best?

<details class="answer">
<summary>Show answer</summary>

Densities are 2.33, 2 and 2. The rule takes `(3,7)`, and then neither of the others fits (2 > 1): value 7. The best is the two items of weight 2: value 8.

</details>

**5. What fails?**
Which of the two properties of a greedy method fails in the weighted-events example, and what is the counterexample?

<details class="answer">
<summary>Show answer</summary>

The greedy-choice property: choosing the event that ends earliest is not part of any optimal solution when weights differ. Events `(0, 5)` with weight 1, `(5, 10)` with weight 1, `(0, 10)` with weight 100: the earliest-end event is in no optimal solution.

</details>

**6. Fix it.**
For coins `1, 3, 4` and amount 6, which method gives the right answer, and what does it compute?

<details class="answer">
<summary>Show answer</summary>

The table of the fewest coins: `best[x]` is one plus the smallest of `best[x - coin]` over the coins that fit. For the amount 6 it gives `best[6] = 2` (from `best[3] + 1`).

</details>

### Variants and extensions

- **Canonical coin systems.** A system is canonical if largest-first always minimises the coin count. With 1 present, the bound above gives a finite check. Its running time depends on the coin values, so very large denominations may make this table impractical.
- **Fractional versus whole items.** Cutting items makes the density rule exact. Taking them whole makes it a hard problem in general (dynamic programming handles moderate weights).
- **Greedy as a heuristic.** Hill climbing and nearest-neighbour rules are used when an exact method is too slow. They come with no guarantee, unless a proof says so.
- **Greedy with a proof from a general principle.** Some families (spanning trees, matroids) have a theorem that says greedy always works ([[GRD-03.04]]). Knowing the family saves the proof.
- **Search for the smallest counterexample.** Enumerate inputs in order of size, and stop at the first failure. The smallest one is the best to understand.

### What to practise next

- **Drill 1:** write the cashier and the table, and for every coin set with the coin 1 and three coins up to 12 (all combinations), print the sets where the cashier fails and the smallest failing amount.
- **Drill 2:** take the weighted-events example and write a stress test that finds the counterexample by brute force over subsets.
- **Drill 3:** for each problem of [[GRD-01]] and this article, write one sentence: "greedy works because ..." or "greedy fails on ...".

### Quick recap

- A greedy rule needs the **greedy-choice property** (some optimal solution contains the choice) and **optimal substructure** (the rest is a smaller problem of the same kind).
- A rule that passes the samples can still be wrong. One small counterexample is a complete proof of failure.
- Classic failures: coins `1, 3, 4`, whole-item bags by density, weighted events by earliest end, nearest-neighbour tours.
- For a coin set, the cashier fails somewhere if and only if it fails below the sum of the two largest coins, so a bounded check decides it.
- Compare every greedy with a slow, certain method on all small inputs.
- When greedy fails, the next tool is usually a table (dynamic programming) or a search.
