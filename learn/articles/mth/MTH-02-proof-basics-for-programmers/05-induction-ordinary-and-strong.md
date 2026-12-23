---
id: MTH-02.05
title: "Induction (ordinary and strong)"
level: L2
hard: false
prereqs: [MTH-02.04]
cues: ["induction", "mathematical induction", "base case", "inductive step", "induction hypothesis", "strong induction", "complete induction", "sum of odd numbers", "coins of 3 and 5", "faulty induction", "all horses same colour", "recursion and induction", "dominoes", "prove a formula for all n", "loop and recursion correctness"]
---

### A claim for every n, one step at a time

Take the sum of the first `n` odd numbers: `1`, `1 + 3 = 4`, `1 + 3 + 5 = 9`, `1 + 3 + 5 + 7 = 16`. The totals are 1, 4, 9, 16: squares. It is tempting to say "the sum of the first `n` odd numbers is `n²`", and that happens to be true. But how would you prove it for *all* `n`, including `n = 10⁹`? You cannot check them one by one, and a case split ([[MTH-02.03]]) has infinitely many cases.

What you can do is notice a **chain**. If the claim is true for `n`, then adding the next odd number gives the claim for `n + 1`. And it is true for `n = 1`. Put together, the claim holds for 1, so for 2, so for 3, and so on without end. Proving the first link and the rule that passes from each link to the next proves them all. That is **induction**.

> [!picture]
> **Everyday picture: a long row of dominoes.** You want every domino to fall. You do not push each one. You do two things. First, you push the first domino. Second, you check that the dominoes are spaced so that **if any domino falls, it knocks down the next one**. Now the first falls, which makes the second fall, which makes the third fall, and so on to the end of the row, however long it is. The two parts are not optional. Without the push, nothing moves. Without the spacing, the chain stops at the first gap.
>
> | In the row | In the proof |
> |---|---|
> | the first domino is pushed | the **base case**: the claim holds for the first `n` |
> | "if domino `k` falls, then domino `k + 1` falls" | the **inductive step**: if the claim holds for `n`, it holds for `n + 1` |
> | the assumption "domino `k` has fallen" | the **induction hypothesis** |
> | all dominoes fall | the claim holds for every `n ≥` the base |
> | a domino placed too far from the next | a step that fails for one `n`: the chain stops |
> | a row that nobody pushed | a step proved with no base case |
> | "any earlier domino that fell" can help | **strong induction**: assume the claim for *all* smaller values |

![A row of dominoes tilting one after another. The first is pushed, labelled base case, and each knocks the next, labelled step. All fall.](img/dominoes.svg)

### The idea in plain words

To prove "P(n) holds for all whole numbers `n ≥ n₀`" by **ordinary induction**:

1. **Base case.** Show P(`n₀`).
2. **Inductive step.** Take any `n ≥ n₀` and *assume* P(`n`) (this assumption is the induction hypothesis). Prove P(`n + 1`).
3. **Conclude.** By induction, P(`n`) holds for all `n ≥ n₀`.

The step is a small proof of an implication: "if P(`n`) then P(`n + 1`)". Notice what you are allowed to use: the hypothesis P(`n`), for this one `n`. You are not assuming the thing you want, which is P for *all* `n`.

**Strong induction** gives you more to work with. In the step you assume P(`k`) for *every* `k` from the base up to `n`, and prove P(`n + 1`). It is the same domino argument, except that your domino may be knocked over by *any* earlier one, not only the one right before. Strong induction proves exactly the same things as ordinary induction. It is a convenience: use it when the step needs a value that is not the immediate predecessor.

### The precise version

The sum of odd numbers is the standard first example. Let P(`n`) be: `1 + 3 + 5 + … + (2n − 1) = n²`.

- **Base case,** `n = 1`. The left side is `1`, the right side is `1²`. They agree.
- **Step.** Assume P(`n`): the sum of the first `n` odd numbers is `n²`. The next odd number is `2(n + 1) − 1 = 2n + 1`. Add it to both sides: the sum of the first `n + 1` odd numbers is `n² + (2n + 1) = (n + 1)²`. That is P(`n + 1`).
- **Conclusion.** By induction, P(`n`) holds for every `n ≥ 1`. ∎

The heart of the step is one identity, `n² + (2n + 1) = (n + 1)²`. A program can check this identity directly, for a million values of `n`. That is not the proof (the proof is the algebra above), and it is a useful guard against an algebra slip:

{{code: MTH-02/induction.cpp region=step-check}}

The function takes the value that P(`n`) promises (`n²`), adds the next term, and compares it with what P(`n + 1`) promises. The base case and the step together are what the whole proof contains.

For strong induction the standard example is making change. Claim: **every amount from 8 up can be paid exactly with coins of 3 and 5.** Look at the first few: 8 = 3 + 5, 9 = 3 + 3 + 3, 10 = 5 + 5. Then 11 = 8 + 3, 12 = 9 + 3, 13 = 10 + 3. Every new amount is an old amount plus one more 3-coin. The proof by strong induction has three base cases, since each step reaches back by 3:

- **Base cases:** 8, 9 and 10, shown above.
- **Step:** let `n ≥ 11` and assume the claim for every amount from 8 up to `n − 1`. Then `n − 3 ≥ 8`, so it can be paid. Add one 3-coin.

The code is the proof, and the recursion is the induction:

{{code: MTH-02/induction.cpp region=coins}}

{{trace: MTH-02/induction.trace.md}}

The first line of the output is the check of the odd-sum step. The table shows how each amount is paid: 58 is sixteen 3-coins and two 5-coins. The last line says every amount from 8 to 3,000 was paid exactly. Notice that the recursive function `pay(n)` does what the proof does: it handles the base cases and calls itself on `n − 3`.

### Example 1 · The odd-sum formula, written up cleanly

Proofs by induction have a standard layout. Using it makes errors visible:

*Claim.* For every whole number `n ≥ 1`, `1 + 3 + … + (2n − 1) = n²`.

*Proof.* By induction on `n`. Let P(`n`) be the statement of the claim.

*Base case.* P(1) says `1 = 1`, which is true.

*Inductive step.* Let `n ≥ 1` and assume P(`n`). Then
`1 + 3 + … + (2n − 1) + (2n + 1) = n² + (2n + 1) = (n + 1)²`,
which is P(`n + 1`).

By induction, P(`n`) holds for every `n ≥ 1`. ∎

Three habits keep induction honest. Name the statement P(`n`), so that "what is being proved" is never vague. Say which variable is the induction variable if there are several. And mark where you use the hypothesis: in the sample above, it is the replacement of the first `n` terms by `n²`.

### Example 2 · Coins by strong induction

The proof above relies on `n − 3 ≥ 8`. That is the reason for **three** base cases: the step jumps back by 3, so it needs the claim for three consecutive starting values (8, 9, 10) before the step can take over. If you wrote only the base case 8, then the step at `n = 9` would ask for `n − 3 = 6`, which is not covered. The proof would have a hole.

This is the most frequent error in strong induction: **too few base cases**. A quick rule: if the step uses `P(n − k)`, you need at least `k` base cases. The same rule applies to recursive functions: if `f(n)` calls `f(n − 3)`, you need three base values, and without them the recursion runs off the end ([[LNG-16.01]]).

Also check that the claim is true for the base, and false right below it. "Every amount from 8 up" is the best possible range: 7 cannot be paid with 3s and 5s (the options are 0, 3, 5, 6, so 7 is out). That is a finite check that shows the range is not improvable.

### Example 3 · A faulty induction

Not every chain of reasoning that *looks* like induction is a proof. The standard warning: "all horses in any group of `n` horses have the same colour."

*"Proof".* Base case `n = 1`: one horse has one colour. Step: assume it for `n`. Take `n + 1` horses. Remove one, and the remaining `n` have the same colour. Put it back and remove a different one: again the remaining `n` have the same colour. The two groups overlap, so all `n + 1` have the same colour as the overlap.

The conclusion is absurd, so the proof is wrong, and finding the error is a good exercise. The overlap argument needs the two groups of `n` to *share at least one horse*. Take `n + 1 = 2`. Remove one horse: one horse remains. Put back, remove the other: the other remains. The two groups of one horse **do not overlap**, so nothing links their colours. The step is false for `n = 1`, and the chain breaks at the very first link.

Lesson: **the step must be proved for every** `n` **from the base on, including the smallest ones.** A general argument that silently assumes "the groups overlap" is not valid when the groups are tiny. When you write a step, test it on the smallest case it covers.

> [!why]
> **Why induction works, and what it is secretly about.** The reason is how whole numbers are built. They start at a first number and every number has a next one. A set of whole numbers that contains the first number and is closed under "next" contains all whole numbers. That is the **principle of induction**, and it is really part of what "whole number" means. A related fact, proved in [[MTH-02.06]], is that every non-empty set of whole numbers has a smallest element, and the two facts imply each other. For programmers, induction is also the logic of **recursion**: a recursive function has base cases and a step that calls itself on smaller input, and the proof that it is correct has the same two parts. A loop is the same: "true before the loop, and each round keeps it true" is induction on the number of rounds ([[MTH-02.07]]). When you can see recursion, loop and induction as one idea, program correctness stops being mysterious.

### What it costs

An induction proof is short, and its cost is in finding the right P(`n`). Often the claim you want is too weak to carry the step, and you must **strengthen** it: prove something more general, so that the hypothesis gives you enough. This is a skill that comes with practice and with reading many proofs.

In programs, the cost shows as the amount of state a recursive function must carry. A recursive solution whose step needs information that the function does not return has to return more. That is the same fix as strengthening an induction hypothesis.

### Where the picture breaks

Dominoes are a good picture and simplify four things:

- **Dominoes fall in time.** In a proof, "n + 1" does not come after "n" in time. The proof is a static argument about all `n` at once.
- **Dominoes are physical.** The step is a statement you prove with algebra, and it can be false for a single `n`, as in the horse example.
- **A row has an end.** The row of whole numbers has no end, and each domino is only reached after finitely many steps. This is why induction never proves anything about "infinity" itself, only about each finite `n`.
- **Dominoes cannot go backwards.** Some inductions run *downwards* (from `n` to `n − 1`) or on other structures such as trees and strings. The idea carries over, and the picture needs an extra row.

### Common mistakes

> [!watch]
> **No base case.** Symptom: a step that is proved and a conclusion for all `n`. Cause: forgetting the push. Fix: a proof without a base case proves nothing. Take P(`n`): "`n + 1 = n + 2`". The step is flawless (add 1 to both sides of P(`n`) to get P(`n + 1`)), and the claim is false for every `n`, because it has no base.

> [!watch]
> **Assuming what is to be proved.** Symptom: the step starts with "assume P(`n`) for all `n`". Cause: confusing the hypothesis with the goal. Fix: in ordinary induction you assume P for **one** `n`; in strong induction, for every `k` up to `n`, never beyond.

> [!watch]
> **Too few base cases in strong induction.** Symptom: the step uses `P(n − 3)` and only one base case is written. Cause: copying the template. Fix: count how far back the step reaches, and write that many bases.

> [!watch]
> **A step that is false for small** `n`. Symptom: the horse proof. Cause: an argument that assumes the objects are large enough. Fix: test the step at the smallest `n` it claims to cover.

> [!watch]
> **Using a different** `n` **in the step.** Symptom: a hypothesis used at `n` and a conclusion drawn about `n + 2`. Cause: loose notation. Fix: write P(`n`) and P(`n + 1`) explicitly and check that the step connects exactly these.

> [!watch]
> **Proving P(n+1) from P(n) with the wrong direction.** Symptom: algebra that starts from the result and works backwards to the hypothesis, with steps that are not reversible. Cause: "checking" instead of deriving. Fix: start from the left side of P(`n + 1`) and rewrite it until it equals the right side, using the hypothesis once.

> [!watch]
> **Building the larger case instead of taking any larger case.** Symptom: a "proof" that every graph in which each vertex has a neighbour is connected. Cause: you take a connected graph and add one vertex with an edge. But two separate edges are never built like this. Fix: start with an **arbitrary** object of size `n + 1`, and remove something from it.

### Check yourself

1. **Q1:** What are the two parts of an ordinary induction proof?

<details class="answer">
<summary>Show answer</summary>

First prove the claim at the starting value. Then take an arbitrary allowed `n`, assume the claim for that `n` and prove it for `n + 1`. The base case starts the chain, and the step lets you extend it as far as needed. Checking the next few values alone cannot replace that step.

</details>

2. **Q2:** In the proof that every amount from 8 up can be paid with 3-coins and 5-coins, why are there three base cases?

<details class="answer">
<summary>Show answer</summary>

The step uses the amount `n − 3`, which reaches back three places. Amounts 8, 9 and 10 start the chain, and every later amount is three above one already covered.

</details>

3. **Q3:** Prove by induction that `1 + 2 + … + n = n(n + 1)/2`.

<details class="answer">
<summary>Show answer</summary>

Base: for `n = 1` both sides are 1. Step: assume the formula for `n`. Then `1 + … + n + (n + 1) = n(n + 1)/2 + (n + 1) = (n + 1)(n + 2)/2`, which is the formula for `n + 1`.

</details>

4. **Q4:** Where does the "all horses have one colour" proof fail?

<details class="answer">
<summary>Show answer</summary>

In the step from `n = 1` to `n = 2`. The two groups of one horse do not overlap, so the argument that links their colours has nothing to link.

</details>

5. **Q5:** How is a recursive function like `pay(n)` related to a proof by strong induction?

<details class="answer">
<summary>Show answer</summary>

The base cases of the function are the base cases of the proof, and the recursive call on a smaller value is the use of the induction hypothesis. If the proof works, the recursion ends and returns a correct answer.

</details>

6. **Q6:** You have proved P(1), and also "if P(`n`) then P(`n + 2`)". For which numbers does P hold?

<details class="answer">
<summary>Answer</summary>

For the odd ones: 1, 3, 5 and so on. No step ever leads to an even number. For all numbers you also need P(2).

</details>

### Variants and extensions

- **Starting elsewhere.** The base need not be 0 or 1. "For all `n ≥ 5`" starts at 5, and so does `2ⁿ > n²`, which is false for `n = 3, 4` and true from 5.
- **Induction on structures.** Trees, strings, expressions: prove the claim for the smallest ones and show that building a bigger one from smaller ones keeps the claim.
- **Strengthening the hypothesis.** To prove P(`n`) you may need to prove a stronger Q(`n`) that implies P(`n`) and gives the step enough to work with.
- **Induction in algorithm analysis.** Recurrences such as `T(n) = 2T(n/2) + n` are solved by guessing a bound and proving it by induction ([[CPX-01.07]] uses induction for the amortised count of a binary counter).
- **Downward induction.** Prove P for a large value and the step from `n` to `n − 1`. Used when the natural boundary is at the top, for example the last element of an array.
- **Well-founded induction.** The same idea on any ordering with no infinite descent. [[MTH-02.06]] states when it works.

### What to practise next

- **Drill 1:** prove by induction that `2ⁿ ≥ n + 1` for all `n ≥ 0`.
- **Drill 2:** find the smallest amount above which every amount can be paid with 4-coins and 7-coins. Use the coin program as a model.
- **Drill 3:** write a recursive function that returns the number of ways to climb `n` stairs taking 1 or 2 steps, and prove its recurrence by induction.

### Quick recap

- Induction proves a claim for all `n ≥ n₀` with a base case and an inductive step.
- In the step you assume P for one `n` (ordinary) or for all earlier values (strong), and prove P for the next.
- Strong induction needs as many base cases as the step reaches back.
- A step that fails for one small `n` breaks the whole chain, as in the horse argument.
- Recursion and loops are induction in code: base case, step, and a smaller input each time.
- Name P(`n`), mark where the hypothesis is used, and test the step on the smallest case.
