---
id: MTH-02.04
title: "Contradiction"
level: L2
hard: false
prereqs: [MTH-02.03]
cues: ["proof by contradiction", "reductio ad absurdum", "suppose the claim is false", "irrational square root of two", "infinitely many primes", "Euclid", "product plus one", "pigeonhole principle", "impossibility proof", "lowest terms", "infinite descent", "assume the opposite", "exchange argument preview"]
---

### When the direct road has no start

How do you prove that something does **not** exist? That no fraction `p/q` squares to 2? That no largest prime exists? That no algorithm can do something? With a direct proof you would have to show that every candidate fails, and there are infinitely many candidates. You have no starting point.

There is a different move. Assume the thing *does* exist. Follow the consequences, step by step, using only valid reasoning. If the road ends in a statement that is plainly false, such as "1 = 0" or "this number is both even and odd", then the assumption must have been wrong. Valid reasoning cannot turn a true assumption into a false statement. This is **proof by contradiction**, also called *reductio ad absurdum*, and it is the standard tool for "there is no", "it is impossible" and "this is the smallest".

> [!picture]
> **Everyday picture: the detective and the alibi.** A detective says: "Suppose the butler did it. Then he was in the cellar at nine, because that is when the safe was opened. But the guest book shows him at the front door at nine, signed by three witnesses. He cannot be in two places at once. So the butler did not do it." The detective did not search every room for evidence of innocence. They assumed guilt and followed it until it collided with a fact. The collision is the proof.
>
> | In the story | In the proof |
> |---|---|
> | "suppose the butler did it" | assume the claim is false |
> | what follows from that: he was in the cellar | consequences derived with valid steps |
> | the guest book with three witnesses | a known fact or a basic rule |
> | "he cannot be in two places" | a contradiction: a statement and its opposite |
> | "so he did not do it" | so the assumption was false, and the claim is true |
> | a detective who gets the cellar time wrong | a proof with an invalid step: the "contradiction" proves nothing |

![A chain of four boxes: suppose the claim is false, then step one follows, then step two follows, but a known fact says no. A red mark shows the contradiction, and the conclusion is that the claim is true.](img/alibi.svg)

### The idea in plain words

To prove a statement S by contradiction:

1. **Say so.** "We argue by contradiction."
2. **Assume the opposite.** "Suppose S is false." Write out what that means precisely. If S is "there is no `x` such that…", the assumption is "there is an `x` such that…".
3. **Derive something impossible.** Use the assumption and known facts. End with a statement that is false on its face, or that clashes with something you already know.
4. **Conclude.** "This is a contradiction, so S is true."

The only possible fault in such a proof is the assumption, provided each step is valid. That is what makes the conclusion safe. And that is also why the steps must really be valid: a contradiction reached by a sloppy step proves nothing.

Contradiction is closely related to the contrapositive ([[MTH-02.02]]). A contrapositive proof assumes only the negated *conclusion* and aims at the negated *condition*. A contradiction proof assumes the negation of the whole claim and aims at *any* falsehood. When a direct or contrapositive proof is available, it is usually cleaner, and many textbooks say so. Use contradiction when the claim is a statement of non-existence or impossibility.

### The precise version

A contradiction proof is valid because of one rule of logic: a statement and its negation cannot both be true. So if "S is false" leads to a false statement, "S is false" cannot hold, and S is true.

Here is the same shape, applied twice, to two classic facts. Each has a short proof, and each has a way to go wrong.

**Fact 1.** There is no fraction `p/q` of whole numbers with `p² = 2q²`. (In other words, √2 is irrational.)

A program can test the situation for small numbers, as a sanity check and nothing more:

{{code: MTH-02/contradiction.cpp region=no-fraction}}

**Fact 2.** There is no largest prime. Equivalently, for every finite list of primes there is a prime that is not on the list.

The second program multiplies the first few primes and adds one:

{{code: MTH-02/contradiction.cpp region=euclid-product}}

Run both:

{{trace: MTH-02/contradiction.trace.md}}

The first line says no pair `p, q` with `q` up to 3000 satisfies `p² = 2q²`. That is evidence. It cannot be a proof, since a fraction with `q = 10⁹` is not excluded. The table lists the first six products of consecutive primes plus one. Look at the last row closely: `2·3·5·7·11·13 + 1 = 30031`, which is **not** prime (it equals 59 · 509). The proof does not claim that product-plus-one is prime. It claims that its smallest prime factor, here 59, is *not on the list*. Remember that distinction; it is the standard error in this proof.

### Example 1 · There is no fraction whose square is 2

*Claim.* There are no whole numbers `p` and `q ≠ 0` with `p² = 2q²`.

*Proof.* We argue by contradiction. Suppose there are such numbers. Among all such pairs, we may take `p/q` in **lowest terms**, so that `p` and `q` have no common factor greater than 1 (cancel any common factor first).

From `p² = 2q²`, the number `p²` is even. By the lemma of [[MTH-02.02]] (if `p²` is even then `p` is even), `p` is even. Write `p = 2m`. Then `4m² = 2q²`, so `q² = 2m²`. So `q²` is even, and the same lemma says `q` is even.

Now `p` and `q` are both even, so both have the factor 2. That contradicts "lowest terms". So no such pair exists. ∎

Look at the structure again. The contradiction was not with some outside fact, it was with the *choice we made at the start* (lowest terms). That is allowed: any statement that we know to be false in the situation will do. Also see how the earlier lemma supplied the step, which is how proofs are built: small facts in a stack.

### Example 2 · There is no largest prime

*Claim.* For any finite list of primes `p₁, p₂, …, pₖ`, there is a prime that is not on the list. In particular, there are infinitely many primes.

*Proof.* We argue by contradiction. Suppose the list `p₁, …, pₖ` contains **all** the primes. Form the number `N = p₁ · p₂ · … · pₖ + 1`. Since `N > 1`, it has a prime factor `q` (this is itself proved by the smallest-counterexample argument in [[MTH-02.06]]).

Since the list holds all primes, `q` is one of the `pᵢ`. Then `q` divides the product `p₁ · … · pₖ`. Also `q` divides `N`. So `q` divides the difference `N − p₁ · … · pₖ = 1`. But no prime divides 1. This is a contradiction, so the list could not have held all the primes. ∎

The program's table shows the argument at work. In each row, the smallest prime factor of `N` (3, 7, 31, 211, 2311, 59) is not among the multiplied primes. In five rows `N` is prime itself. In the sixth it is not, and the proof still works, because only a prime factor is needed, and 59 is new.

### Example 3 · Pigeonhole: two numbers with the same remainder

*Claim.* Among any `n + 1` whole numbers, two of them have the same remainder when divided by `n`.

*Proof.* We argue by contradiction. Suppose the `n + 1` numbers have all different remainders. There are only `n` possible remainders, `0, 1, …, n − 1`. We have `n + 1` different values, all taken from a set of size `n`. That is impossible. ∎

The key step is called the **pigeonhole principle**: you cannot put `n + 1` pigeons into `n` holes without sharing a hole. The claim is the basis of many contest arguments ("some prefix sum repeats mod `n`, so some block of numbers has a sum divisible by `n`"). Proofs by contradiction often hide a pigeonhole step like this, and it is useful to recognise it.

> [!why]
> **Why contradiction is so strong for impossibility.** To prove that something *cannot* happen, a direct argument would need to rule out every possible attempt. A contradiction argument rules out all of them at once, because it works on a single hypothetical object, "an `x` that has the property", about which it assumes nothing except the property. Anything that follows must hold for every such object, and when it follows that the object is impossible, none can exist. In competitive programming the same style appears as an **exchange argument**: assume some optimal solution differs from the greedy one, show that swapping a piece makes it no worse, and conclude the greedy is optimal. The flavour is the same, "suppose it were otherwise", and you will see it again in the greedy articles.

### What it costs

Contradiction is cheap to start (one line of assumption) and the risk is in the middle. The proof is trusted only if every step follows from the assumption and from facts you may use, and the final statement really is false. A common habit is to end with the sentence "this contradicts X", and to say *what X is* each time: the earlier assumption, a known fact, or a definition.

For a reader, contradiction proofs are harder to follow than direct ones, because for most of the proof you are reasoning about something that does not exist. Mathematicians prefer a direct proof when there is one, and so should you.

### Where the picture breaks

The detective story is a good model and it has weak points:

- **A detective can have a hunch.** A proof cannot. Each step needs a reason, and "it looks impossible" is not a step.
- **The contradiction is not always about an alibi.** It can be a clash with the assumption itself (as in lowest terms), with a definition, or with a basic fact like "no prime divides 1".
- **A real case may have two culprits.** Logic is two-valued. If you assume "S is false" and S had several parts, the negation of "A and B" is "not A, or not B", and you must handle both alternatives.
- **A detective stops at one story.** A proof by contradiction must really cover the *whole* negation of the claim, not only a convenient piece of it.

### Common mistakes

> [!watch]
> **Assuming the wrong opposite.** Symptom: the claim is "no `x` has property T", and the proof assumes "every `x` has property T". Cause: negating a "there is no" as another universal. Fix: the opposite of "there is no `x`" is "there is an `x`", and the opposite of "for all `x`" is "there is an `x` that fails".

> [!watch]
> **Claiming the product plus one is prime.** Symptom: a proof of Euclid's theorem that says "`N` is prime, and it is not on the list". Cause: it is false for some lists (`30031` is not prime). Fix: argue that a prime *factor* of `N` is not on the list.

> [!watch]
> **Hiding a use of the thing to be proved.** Symptom: circular reasoning inside the contradiction. Cause: using the claim itself as a step. Fix: list the facts that you use, and check that none of them is the claim.

> [!watch]
> **Forgetting to say what is contradicted.** Symptom: "and this is a contradiction" with no statement of what clashes. Cause: the reader is left to find it. Fix: write "this contradicts the assumption that `p/q` is in lowest terms".

> [!watch]
> **Using contradiction when a direct proof is short.** Symptom: a proof that assumes the opposite, derives the claim, and then calls it a contradiction. Cause: habit. Fix: if you end up proving the original statement along the way, delete the contradiction wrapper and keep the direct proof.

> [!watch]
> **Believing that a program's failure to find an example proves non-existence.** Symptom: "the search up to 3000 found no fraction, so none exists". Cause: confusing evidence with proof. Fix: a program may suggest a claim, but only an argument proves it.

> [!watch]
> **Negating only one part of a double claim.** Symptom: the claim is "`x` is positive and even", and the proof starts with "assume `x` is negative and odd". Cause: both parts were turned around, but the "and" stayed. Fix: the opposite is "not positive **or** not even". Both possibilities must lead to a contradiction.

### Check yourself

1. **Q1:** What do you assume at the start of a proof by contradiction?

<details class="answer">
<summary>Show answer</summary>

The negation of the whole claim. For "there is no largest prime", you assume "there is a largest prime".

</details>

2. **Q2:** What is the opposite of "every element is positive"?

<details class="answer">
<summary>Show answer</summary>

“There exists an element at most zero.” A single zero is enough. For example, `[2, 0, 5]` disproves the original statement even though two of its entries are positive. The negation changes the quantifier as well as the comparison.

</details>

3. **Q3:** In Euclid's argument, why is it wrong to say that `p₁ · … · pₖ + 1` is prime?

<details class="answer">
<summary>Show answer</summary>

It is sometimes composite: `2·3·5·7·11·13 + 1 = 30031 = 59 · 509`. What the argument needs is that `N` has a prime factor, and that no prime on the list divides `N`.

</details>

4. **Q4:** Why can the pigeonhole claim "among `n + 1` numbers two share a remainder mod `n`" not be violated by a clever choice of numbers?

<details class="answer">
<summary>Show answer</summary>

There are only `n` possible remainders, and `n + 1` numbers. If all remainders were different, you would have `n + 1` distinct values in a set of `n`, which is impossible whatever the numbers are.

</details>

5. **Q5:** A program searched all fractions with denominators up to a million and found none with square 2. Does that prove √2 is irrational?

<details class="answer">
<summary>Show answer</summary>

No. It shows that no *small* fraction works. The contradiction proof covers every denominator, however large.

</details>

6. **Q6:** Prove by contradiction that there is no smallest positive fraction.

<details class="answer">
<summary>Answer</summary>

Suppose that `x` is the smallest one. Then `x / 2` is also a positive fraction, and it is smaller than `x`. This contradicts the assumption that `x` is the smallest.

</details>

### Variants and extensions

- **Infinite descent.** A form of contradiction: from a solution, build a smaller one, and repeat for ever. Since whole numbers cannot decrease for ever ([[MTH-02.06]]), no solution exists. The lowest-terms proof above is a mild version.
- **Contradiction and induction.** Many induction proofs can be rewritten as "take the smallest counterexample and derive a smaller one", which is a contradiction argument.
- **Adversary arguments.** To prove that any algorithm needs at least `n` steps, assume it uses fewer and construct two inputs it cannot tell apart that need different answers.
- **Non-existence in constructive problems.** A contest problem that says "or print `-1` if impossible" is often solved by proving impossibility through an invariant ([[MTH-02.07]]) or by counting.
- **Pigeonhole in contests.** "Among any `n + 1` prefix sums two are congruent mod `n`" is a standard tool for divisibility problems.
- **Constructive versus non-constructive.** Euclid's proof actually tells you how to find a new prime. Some contradiction proofs show that something exists without showing how to find it.

### What to practise next

- **Drill 1:** prove by contradiction that there is no smallest positive real number.
- **Drill 2:** use the program to find a longer product of primes plus one whose smallest prime factor is large but not equal to the product itself. What does it tell you?
- **Drill 3:** prove that among any 6 whole numbers two have a difference divisible by 5.

### Quick recap

- Contradiction assumes the opposite of the claim and derives a falsehood.
- It is the natural tool for "there is no" and "it is impossible".
- Write the opposite precisely: "no" becomes "there is", "for all" becomes "some fails".
- State what is contradicted: the assumption, a definition, or a known fact.
- Euclid's argument needs a prime *factor* of the product plus one, which need not itself be prime.
- A program can look for a counterexample or give evidence, and it cannot prove non-existence over an infinite range.
