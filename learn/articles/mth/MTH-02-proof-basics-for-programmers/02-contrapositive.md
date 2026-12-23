---
id: MTH-02.02
title: "Contrapositive"
level: L2
hard: false
prereqs: [MTH-02.01]
cues: ["contrapositive", "prove the contrapositive", "if not Q then not P", "converse is not equivalent", "if and only if", "n squared even implies n even", "guard clause", "sortedness check", "adjacent pair out of order", "De Morgan on the conclusion", "equivalent statements", "backwards reasoning"]
---

### The same claim, easier to reach

Suppose you must show: "if `n²` is even, then `n` is even." Where do you start? You know only that `n²` is even. That tells you `n · n = 2k` for some whole number `k`, and from there it is not clear how to get to `n` at all. The square is a wall between you and `n`.

Now turn the sentence around. "If `n` is **not** even, then `n²` is **not** even." This one starts from `n` odd, which you can write down: `n = 2k + 1`. Squaring is a plain calculation, and the result `4k² + 4k + 1` is visibly odd. The two sentences say the same thing, and the second is easy. That reversal is the **contrapositive**, and it is the first proof tool worth having in your pocket.

> [!picture]
> **Everyday picture: lit windows on a night street.** The rule of a street is: "if a shop is open, its window light is on." Walk down it at night. A dark window tells you something at once: the shop is **closed**, because an open shop would have its light on. You did not need to knock. A lit window tells you almost nothing: the shop may be open, or the owner may have left the light on. The rule "open implies lit" and the reading "dark implies closed" are two ways to say the same fact. The false reading is the opposite one: "lit implies open".
>
> | On the street | In logic |
> |---|---|
> | "shop is open" | P |
> | "light is on" | Q |
> | the rule "open implies lit" | P implies Q |
> | a dark window means closed | not Q implies not P (the contrapositive) |
> | a lit window means open | Q implies P (the converse: **not** guaranteed) |
> | a lit window with a closed shop | allowed; it breaks only the converse |
> | an open shop with a dark window | the one forbidden picture; it breaks both forms |

![Four shop windows: open and lit, closed and dark, closed and lit, and an open shop with a dark window crossed out. The rule open implies lit has the same meaning as dark implies closed.](img/windows.svg)

### The idea in plain words

Every implication "if P then Q" has a twin: "if not Q then not P". The twin is called the **contrapositive**. The two are true in exactly the same situations. So:

- To prove "P implies Q", you may prove "not Q implies not P" instead.
- To refute "P implies Q", you may look for a case where Q fails and P still holds, which is the same hunt as before.

The reason is the table from [[MTH-02.01]]. "P implies Q" fails only when P is true and Q is false. "Not Q implies not P" fails only when "not Q" is true and "not P" is false, which means Q is false and P is true. That is the same situation. The two sentences fail together or not at all.

The contrapositive is **not** the converse and **not** the inverse. Those two are different claims, and they can be false when the original is true.

### The precise version

Here is the full comparison, computed by a program that tests two claims on the integers from -50 to 50:

{{trace: MTH-02/contrapositive.trace.md}}

The program that produced the table is short. It tests each statement with the `implies` function from [[MTH-02.01]] and counts:

{{code: MTH-02/contrapositive.cpp}}

Claim A, "if `n²` is even then `n` is even", is true for all 101 integers, and so is its contrapositive: the program counted that the two sentences agree on every integer. Its converse, "if `n` is even then `n²` is even", happens to be true as well. That is a coincidence of this claim, and not a rule.

Claim B shows the usual case. "If 4 divides `n` then `n` is even" is true for all 101 integers. The converse "if `n` is even then 4 divides `n`" is true for only 75 of them, and the first failure is `n = 2`. One claim, two directions, two different answers.

To prove an implication by its contrapositive, write exactly this:

1. State the claim: "If P then Q."
2. Say: "We prove the contrapositive: if not Q, then not P."
3. Assume "not Q". Derive "not P". Stop.

Two warnings. First, when P or Q contain *and* or *or*, the negation needs De Morgan's laws: "not (A or B)" is "(not A) and (not B)", and "not (A and B)" is "(not A) or (not B)". Second, if P or Q contain "for all" or "there is", the quantifier flips on negation ([[MTH-02.01]]).

In code, the two forms look like two different functions that always return the same value. Here they are for Claim A:

{{code: MTH-02/snippets.cpp region=contra-pair}}

The `assert(claim(n) == contrapositive(n))` loop in the test file runs over 201 integers and never fails. That does not prove the equivalence (the truth table did), but it shows what "equivalent" means for a program: you can swap one function for the other anywhere.

### Example 1 · If n² is even then n is even

*Claim.* For a whole number `n`: if `n²` is even, then `n` is even.

*Proof.* We prove the contrapositive: if `n` is odd, then `n²` is odd. Let `n` be odd, so `n = 2k + 1` for some whole number `k`. Then `n² = 4k² + 4k + 1 = 2(2k² + 2k) + 1`, which is twice a whole number plus one. So `n²` is odd. This proves the contrapositive, and so the claim. ∎

Notice the shape: three sentences, one calculation. The direct route would have started at `n² = 2m` and had nowhere to go. This tiny lemma is used all over number theory, including the proof that √2 is irrational in [[MTH-02.04]].

### Example 2 · A sum of two numbers that reaches 10

*Claim.* For whole numbers `a` and `b`: if `a + b ≥ 10`, then `a ≥ 5` or `b ≥ 5`.

The conclusion has an "or", which is awkward to prove directly: which one should you show? The contrapositive removes the problem. The negation of "`a ≥ 5` or `b ≥ 5`" is "`a < 5` and `b < 5`", by De Morgan. So the contrapositive reads: if `a < 5` and `b < 5`, then `a + b < 10`.

*Proof.* We prove the contrapositive. Suppose `a < 5` and `b < 5`. For whole numbers this means `a ≤ 4` and `b ≤ 4`. So `a + b ≤ 8`, and `8 < 10`. ∎

Here the contrapositive turned an "or" in the conclusion into an "and" in the assumption, and an "and" is a gift: you get both pieces of information to use.

### Example 3 · The sortedness check, justified

Programs check "is this array sorted?" with a single loop over adjacent pairs, in `O(n)`:

```text
for i in 0 .. n-2:
    if a[i] > a[i+1]: return false
return true
```

Why is that enough? The definition of "sorted" talks about *all pairs* `i < j` with `a[i] ≤ a[j]`, and there are about `n²/2` of them. The loop looks at only `n - 1` pairs. The justification is a contrapositive.

*Claim.* If `a` is not sorted, then some adjacent pair is out of order.

The contrapositive is the form you would use in the loop: *if no adjacent pair is out of order, then `a` is sorted.* That is the statement that lets the loop return `true`. To show it, one needs induction (the chain `a[0] ≤ a[1] ≤ … ≤ a[n-1]` is built one link at a time, see [[MTH-02.05]]). The point for now is the reading: every time you write an early-exit check, you rely on a statement of the form "if the check finds nothing, then the property holds", which is the contrapositive of "if the property fails, the check finds something". The check in [[CON-03.05]] for `unique-sorted` uses exactly this idea.

> [!why]
> **Why proofs by contrapositive are so common.** Many useful claims have a conclusion that is *negative* or *complicated* ("is not divisible", "has no solution", "is not sorted") and a condition that is *simple* ("is odd", "has a smaller neighbour"). Direct reasoning starts from the condition and must arrive at the conclusion, which is hard to reach if the conclusion is a negation. Taking the contrapositive swaps the roles: the old conclusion, negated, becomes your simple starting point, and the old condition, negated, becomes your target. It is the cheapest trick in logic and it changes the difficulty of a proof completely. Programmers use it daily without a name: a **guard clause** such as `if (n % 2 == 1) return;` at the top of a function makes the rest of the function run *only* when `n` is even, which is the contrapositive of "if the function runs on `n`, then `n` is even".

### What it costs

The contrapositive costs one sentence to state and a little care with negations. Its risk is a wrong negation: forgetting that "or" turns into "and", or that "for all" turns into "there is". A safe routine is to write the claim symbolically, negate it step by step, and test the negation on one concrete example (a number that makes P true and Q false) before you start.

It also changes nothing about the truth of the claim. If the original is false, the contrapositive is false too, and the counterexample is the same.

### Where the picture breaks

Lit windows are a good picture and have limits:

- **The light is a perfect signal in the story.** The rule must actually hold for the street. If a shop could be open with its light off, a dark window would tell you nothing. A contrapositive is only as good as the original claim.
- **A window has two states.** Many properties in logic have more shades, and "not Q" can cover several cases. "Not even" means odd only because integers have exactly two parities. For "not red" among five colours, the negation is a long list.
- **Equivalent is not the same as equally useful.** The two sentences are the same claim, and one may be far easier to prove. The picture does not show that difference.
- **Streets do not hold counterexamples to the converse on purpose.** In a theorem, the converse might be false, true, or true for deeper reasons. You must check it as a separate claim.

### Common mistakes

> [!watch]
> **Proving the converse instead.** Symptom: you assume `n` is even and show `n²` is even, believing that proves "if `n²` is even then `n` is even". Cause: the two sentences swap P and Q. Fix: write "assume not Q" as your first line, and check that your assumption is the *negated conclusion*.

> [!watch]
> **Negating only one side.** Symptom: "the contrapositive of 'if P then Q' is 'if P then not Q'". Cause: one negation forgotten and the arrow not reversed. Fix: both parts are negated and they trade places.

> [!watch]
> **Wrong De Morgan.** Symptom: the negation of "a ≥ 5 or b ≥ 5" written as "a < 5 or b < 5". Cause: leaving the "or". Fix: negating an "or" gives an "and", and negating an "and" gives an "or".

> [!watch]
> **Assuming that "not even" means something other than odd.** Symptom: a proof that handles "odd" and also a separate "neither" case. Cause: forgetting that for whole numbers the only alternative to even is odd. Fix: state which universe the variable lives in.

> [!watch]
> **Using the inverse by accident.** Symptom: "if `n` is not even then `n²` is not even" accepted as a proof of "if `n` is even then `n²` is even". Cause: negating both sides without swapping them. Fix: the swap is what makes the twin equivalent.

> [!watch]
> **Using a contrapositive on something that is not an implication.** Symptom: confusion on an "iff" claim. Cause: iff needs two implications. Fix: split it, prove each one (directly or by contrapositive), and say so.

> [!watch]
> **Taking "not divisible by 4" for "odd".** Symptom: the contrapositive starts with "let `n` be odd", and the number 6 is forgotten. Cause: the opposite of a condition is **everything** else: remainder 1, 2 or 3. Fix: list the values that are left over, before you go on.

### Check yourself

1. **Q1:** State the contrapositive of "if `x` is a multiple of 6, then `x` is even".

<details class="answer">
<summary>Show answer</summary>

"If `x` is not even (that is, odd), then `x` is not a multiple of 6." Both parts negated, and the sides swapped.

</details>

2. **Q2:** Is "if `x` is even then `x` is a multiple of 6" the contrapositive?

<details class="answer">
<summary>Show answer</summary>

No, it is the converse of the claim in Q1, and it is false: `x = 4` is even and not a multiple of 6.

</details>

3. **Q3:** Write the negation of "`a ≥ 5` or `b ≥ 5`".

<details class="answer">
<summary>Show answer</summary>

The negation is `a < 5` **and** `b < 5`. For the original OR to be false, both comparisons must fail. Equality matters here. At `a = 5, b = 4`, the original claim is already true, so the negation must exclude that case.

</details>

4. **Q4:** How would you prove "if `n²` is divisible by 3 then `n` is divisible by 3" by contrapositive?

<details class="answer">
<summary>Show answer</summary>

Assume `n` is not divisible by 3, so `n = 3k + 1` or `n = 3k + 2`. Square each form: `9k² + 6k + 1` and `9k² + 12k + 4`. Both leave remainder 1 when divided by 3, so `n²` is not divisible by 3.

</details>

5. **Q5:** An editorial says "if the greedy fails, some pair is in the wrong order". What is the form of the claim that tells you the greedy works?

<details class="answer">
<summary>Show answer</summary>

The contrapositive: "if no pair is in the wrong order, the greedy does not fail." It is the form you use when you check the pairs and then trust the greedy.

</details>

6. **Q6:** State the contrapositive of "if an array contains a repeated value, then after sorting some two neighbours are equal".

<details class="answer">
<summary>Answer</summary>

"If after sorting no two neighbours are equal, then the array contains no repeated value." This is the form that a program uses.

</details>

### Variants and extensions

- **Proof of "iff" in both directions.** Prove "P implies Q" and "Q implies P". One of the two is often easy by contrapositive. An alternative is a chain of equivalences.
- **Contrapositive in loop conditions.** A loop `while (!done)` and a loop `for (;;) { if (done) break; }` are contrapositive forms of the same exit rule.
- **Contraposition in complexity arguments.** "If the algorithm is correct, it must examine all elements" has the contrapositive "if it skips an element, it is not correct", which is the standard way to prove a lower bound.
- **Sufficient and necessary.** If "P implies Q" then "not Q" is sufficient for "not P", and P is sufficient for Q.
- **Testing a rule by its contrapositive.** If you want to find a bug in the rule "odd implies positive", search for a non-positive number that is odd. The contrapositive says the same thing from the other side.
- **Related technique.** [[MTH-02.04]] adds proof by contradiction, which assumes the whole claim is false. Contraposition assumes only the negated conclusion.

### What to practise next

- **Drill 1:** write the contrapositive, the converse and the inverse of five claims from editorials you read recently. Mark which of them are true.
- **Drill 2:** prove by contrapositive that if `a · b` is odd then both `a` and `b` are odd.
- **Drill 3:** find a claim where both the claim and its converse are true, and say how you checked each.

### Quick recap

- "P implies Q" and "not Q implies not P" are the same claim.
- The converse (Q implies P) and the inverse (not P implies not Q) are different claims.
- Start a contrapositive proof with "assume not Q", and aim at "not P".
- Negating "or" gives "and", negating "and" gives "or", and quantifiers flip.
- It is most useful when the conclusion is a negation or an "or", and the condition is simple.
- Guard clauses and early-exit checks in code are contrapositives in disguise.
