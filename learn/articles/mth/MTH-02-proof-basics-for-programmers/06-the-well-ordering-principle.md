---
id: MTH-02.06
title: "The well-ordering principle"
level: L2
hard: false
prereqs: [MTH-02.05]
cues: ["well-ordering principle", "smallest counterexample", "minimal counterexample", "every set of non-negative integers has a least element", "termination of a loop", "decreasing measure", "infinite descent", "every integer has a prime factor", "Euler polynomial", "Collatz", "loop must stop", "natural number measure", "well ordered"]
---

### The smallest thing that goes wrong

Suppose a claim about whole numbers is false for *some* `n`. Maybe for a hundred of them, maybe for infinitely many. There is something you can say with certainty about those bad numbers: **one of them is the smallest.** You can pick it up, hold it, and study it. And since it is the smallest bad number, every number below it is good. That is a lot of information, and it is often enough to derive a contradiction.

This idea has a name: the **well-ordering principle**. It says every non-empty set of non-negative whole numbers has a smallest element. It sounds too plain to be useful, and it is the engine behind a whole style of proof: *take a smallest counterexample*. It is also the reason that every loop with a shrinking whole-number quantity must stop.

> [!picture]
> **Everyday picture: a bakery ticket machine.** Customers take numbered tickets, and the baker serves the lowest number first. However many people wait, as long as there is at least one, **someone holds the lowest ticket**. That person is the next to be served, and everyone behind them has a larger number. This works because tickets are whole numbers: you cannot count down for ever from 17 without reaching zero, since each step removes at least one. Now imagine tickets numbered with fractions `1/2, 1/3, 1/4, …`. There is no lowest: whoever you pick, the person with the next fraction has a smaller one. The baker would be stuck.
>
> | At the bakery | In the principle |
> |---|---|
> | the crowd holding tickets | a non-empty set of non-negative whole numbers |
> | the lowest ticket | the smallest element, always present |
> | "serve the lowest first" | pick the smallest counterexample |
> | "everyone behind has a larger number" | every smaller number satisfies the claim |
> | a crowd of fractions with no lowest | a set with no least element: the principle fails |
> | an empty queue | the one case where the principle says nothing |

![Eight tickets with the smallest marked, and below them a row of fractions one half, one third, one quarter and so on, which have no smallest.](img/tickets.svg)

### The idea in plain words

To prove that a claim P(`n`) holds for all whole numbers `n ≥ 0` by well-ordering:

1. **Say so.** "We argue by well-ordering." (Or: "Suppose, for contradiction, that P fails for some `n`.")
2. **Collect the counterexamples.** Let `C` be the set of all `n` for which P(`n`) is false. We suppose `C` is not empty.
3. **Take the smallest.** By well-ordering, `C` has a least element `m`.
4. **Use minimality.** Everything below `m` satisfies P. Now derive a contradiction from "P(`m`) is false and P(`k`) is true for every `k < m`".
5. **Conclude.** The set `C` is empty, so P holds for all `n`.

It is close cousin to strong induction ([[MTH-02.05]]): the statement "P holds for all `k < m`" is the strong induction hypothesis. The two methods prove the same things. Pick the one that reads better. Well-ordering is natural when you can say "take a smallest thing" and the argument starts from that thing.

### The precise version

The standard first example is **every whole number** `n ≥ 2` **has a prime factor.**

*Proof.* Suppose not. Let `C` be the set of whole numbers `n ≥ 2` with no prime factor. By assumption `C` is not empty, so it has a smallest member `m`. Now `m` is not prime (a prime is a factor of itself), so `m = a · b` with `2 ≤ a, b < m`. Since `a < m`, `a` is not in `C`, so `a` has a prime factor `q`. But a factor of `a` is a factor of `m`, so `q` divides `m`. That contradicts `m` having no prime factor. So `C` is empty. ∎

The code version of the same idea is a function you have written many times. The smallest divisor of `n` that is at least 2 is always prime, and the proof is again "take the smallest":

{{code: MTH-02/wop.cpp region=smallest-divisor}}

*Why the smallest divisor is prime.* If it were composite, it would have a divisor `e` with `2 ≤ e < d`, and `e` would also divide `n`. Then `e` would be a smaller divisor of `n` at least 2, which contradicts the choice of `d` as the smallest.

Another use is the search for a **smallest counterexample** in a claim that you doubt. Run it for the famous polynomial and for a loop that shrinks a measure:

{{trace: MTH-02/wop.trace.md}}

Read the lines in turn. The first says the smallest `n` for which `n² + n + 41` is not prime is 40, where the value is `41 · 41`. If a claim is false, its smallest counterexample exists, and a program that tries `n = 0, 1, 2, …` in order finds exactly that. The second line says that for every `n` from 2 to 100,000 the smallest divisor at least 2 is prime. The table is a trace of Euclid's algorithm, which is the subject of the next example.

### Example 1 · Why Euclid's algorithm must stop

Euclid's algorithm replaces the pair `(a, b)` by `(b, a mod b)` until the second number is 0. Why does the loop end? Look at the second number. At each step it is replaced by `a mod b`, and a remainder is **strictly smaller than the divisor**: `a mod b < b`. So the second number is a non-negative whole number that gets strictly smaller at every step. By well-ordering, it cannot do that for ever.

More carefully: suppose the loop never stopped. The values `b₀ > b₁ > b₂ > …` would form an infinite set of non-negative whole numbers with no smallest element, since for each value there is a smaller one. That contradicts well-ordering. So the loop stops after at most `b₀` steps (in fact after far fewer, but the argument only needs *finite*).

The function below records each step and asserts the drop:

{{code: MTH-02/wop.cpp region=euclid-measure}}

In the trace, `gcd(1071, 462)` takes three steps. The measure `b` goes 462, 147, 21 and then the next remainder is 0. The assert `next < b` is the proof of termination, written as a check. The quantity that shrinks is called a **measure**, or a **ranking function**, or a **variant**. When you can name a whole-number measure that decreases at every round, you have proved the loop stops.

### Example 2 · Why no such measure is known for Collatz

Compare with a loop that looks innocent:

```text
while (n != 1) {
    if (n % 2 == 0) n = n / 2;
    else            n = 3 * n + 1;
}
```

For `n = 6` this goes `6, 3, 10, 5, 16, 8, 4, 2, 1`. It stops. Nobody has found a starting value that makes it run for ever, and nobody has a proof that it always stops, even though people have tried since 1937. The obstacle is that **no measure is known**: the value goes up in odd steps, so `n` itself is not a decreasing quantity, and no one has found a replacement.

This matters in contests. A problem that says "simulate this process" is only safe to simulate if you know that it ends. If the statement does not promise it, you must supply the measure yourself, or the statement guarantees a step limit. The assert technique of [[CON-03.05]] helps: add a counter and an assert that the number of rounds stays below a bound you can justify.

### Example 3 · A smallest counterexample for a sum formula

Here is the induction example done by well-ordering, to compare the two styles. *Claim.* `1 + 2 + … + n = n(n + 1)/2` for all `n ≥ 1`.

*Proof.* Suppose the claim fails for some `n`, and let `m` be the smallest such `n`. If `m = 1`, the claim says `1 = 1`, which is true, so `m ≥ 2`. Then the claim holds for `m − 1`, which is a smaller value: `1 + … + (m − 1) = (m − 1)m/2`. Add `m` to both sides: `1 + … + m = (m − 1)m/2 + m = m(m + 1)/2`. That says the claim holds for `m`, contradicting the choice of `m`. So there is no counterexample. ∎

Compare it with the induction proof in [[MTH-02.05]]. The algebra is identical. What changed is the packaging: instead of "assume for `n`, prove for `n + 1`" you say "the smallest failure cannot exist, because the one before it was fine". Choose whichever is easier to explain. Many proofs of "every object has a certain form" read better with a smallest counterexample, since you can say "take a smallest object that does not have the form and break it into parts".

> [!why]
> **Why the principle needs whole numbers.** The ticket example shows the point. A set of non-negative whole numbers cannot contain an endless run of smaller and smaller members, because after at most `m` steps down from `m` you reach 0. The positive fractions `1/2, 1/3, 1/4, …` and the negative whole numbers `−1, −2, −3, …` have no smallest member, and the principle fails for them. That is why a loop that decreases a *real number* or a *negative-allowed integer* may never stop (a loop that halves `x` forever is the usual example), while a loop that decreases a non-negative integer must stop. When you check termination, ask two questions: *is the measure a non-negative whole number*, and *does it strictly decrease every round*?

### What it costs

The principle itself costs nothing: it is a fact about whole numbers. The work is in the details: choosing what to take the smallest *of*, and showing that the smallest counterexample leads to something smaller (or to a contradiction in another way). In termination proofs the work is in finding a measure.

For programmers the practical cost is a missing guarantee. If you cannot name a decreasing measure, you should not trust the loop to finish on adversarial input. A contest that gives you `n ≤ 10⁵` rounds in the statement saves you from a proof, and one that does not leaves it to you.

### Where the picture breaks

The ticket machine is a good model with these gaps:

- **Tickets in a real shop are finite.** The principle covers infinite sets too: the set of all even numbers has a smallest element, 0 (or 2).
- **The baker can see the numbers.** In a proof you may not be able to *compute* the smallest counterexample. The principle says it exists, and gives no way to find it.
- **Real queues have an order of arrival.** Well-ordering is about the *size* of numbers, and has nothing to do with time.
- **Other orders work too.** Pairs of numbers compared dictionary-style, or strings compared by length, also have no infinite descent. The ticket picture shows only plain whole numbers. Ordered sets where every non-empty subset has a least element are called *well-ordered*.

### Common mistakes

> [!watch]
> **Applying it to a set that is not bounded below.** Symptom: "take the smallest integer that works" over all integers, including negatives. Cause: forgetting the condition "non-negative". Fix: restrict to whole numbers `≥ 0` (or any fixed lower bound), or to a set you know is non-empty and bounded below.

> [!watch]
> **Forgetting to check that the set is non-empty.** Symptom: "let `m` be the smallest element of `C`" with no mention of why `C` has one. Cause: skipping the supposition. Fix: say "suppose `C` is non-empty" at the start; the proof shows it cannot be.

> [!watch]
> **A measure that does not strictly decrease.** Symptom: the loop `while (b > 0) b = b - 0` or a measure that stays equal for one round. Cause: "decreases or stays the same" is not enough. Fix: it must go down by at least 1 every round, so that the number of rounds is at most the starting value.

> [!watch]
> **A measure that can become negative.** Symptom: `while (x != 0) x -= 2` started from 5: it goes 5, 3, 1, −1, −3 … Cause: skipping a floor. Fix: show that the measure never drops below 0 before the loop condition fails.

> [!watch]
> **Not using minimality.** Symptom: a smallest-counterexample proof that never refers to "everything below is fine". Cause: the argument is really a direct one. Fix: if minimality is not used, remove the wrapper.

> [!watch]
> **Using it on real numbers.** Symptom: "let `x` be the smallest positive solution" for a real equation. Cause: no least element exists in general. Fix: restrict to whole numbers, or show the set has a minimum by other means.

> [!watch]
> **A measure that is not a whole number.** Symptom: "x falls in every round and stays positive, so the loop ends", for `x = x / 2` with a `double`. Cause: 1, 1/2, 1/4 … falls for ever without reaching 0. In a computer it ends only because very small numbers are rounded to 0, after 1,075 rounds. Fix: the measure must be a non-negative **whole** number.

### Check yourself

1. **Q1:** State the well-ordering principle.

<details class="answer">
<summary>Show answer</summary>

Every nonempty set of non-negative integers has a least element. The set may be infinite. For example, the positive multiples of 7 begin at 7. In a smallest-counterexample proof, assuming a failure exists is what makes the set of failures nonempty.

</details>

2. **Q2:** Why does `while (n > 0) n = n / 2;` terminate?

<details class="answer">
<summary>Show answer</summary>

For whole numbers, `n / 2` (rounded down) is strictly smaller than `n` while `n > 0`, and `n` never becomes negative. A non-negative whole number that strictly shrinks must reach 0 after finitely many steps.

</details>

3. **Q3:** Why does the principle fail for the positive fractions?

<details class="answer">
<summary>Show answer</summary>

For any positive fraction `p`, the number `p / 2` is also a positive fraction and smaller. So no fraction is the smallest, and the set has no least element.

</details>

4. **Q4:** What is the "measure" in a termination proof?

<details class="answer">
<summary>Show answer</summary>

A non-negative whole number computed from the state that strictly decreases in every round of the loop. Its existence shows that the loop stops.

</details>

5. **Q5:** Why can you not simulate any process safely only because every step is simple?

<details class="answer">
<summary>Show answer</summary>

Without a proof that the process ends (a decreasing measure or a bound in the statement), it may run for ever. The Collatz rule is simple to code and nobody knows whether it always stops.

</details>

6. **Q6:** Which measure shows that Euclid's algorithm, `(a, b)` becomes `(b, a mod b)`, ends?

<details class="answer">
<summary>Answer</summary>

The second number `b`. The remainder `a mod b` is a whole number from 0 to `b - 1`, so `b` gets smaller in every step. At 0 the loop stops.

</details>

### Variants and extensions

- **Lexicographic measures.** A pair `(a, b)` that decreases in dictionary order still terminates, even if `b` goes up while `a` goes down. Useful for nested loops and for recursion on two arguments.
- **Well-founded relations.** The general version: any relation with no infinite descending chain. Termination of recursive functions on trees uses the subtree order.
- **Equivalence with induction.** Well-ordering, ordinary induction and strong induction each imply the others. Pick the one that matches your argument.
- **Extremal arguments in contests.** "Consider the longest path", "consider the smallest cycle", "consider the pair at minimum distance": these are well-ordering moves applied to finite sets, where the extreme exists for a simpler reason.
- **Descent in number theory.** Show that a solution gives a smaller solution, and so none exists. Fermat used it for `x⁴ + y⁴ = z²`.
- **Counters as measures.** Adding a counter `rounds` and an `assert(rounds < LIMIT)` turns an unproved termination into a checked one ([[CON-03.05]]).

### What to practise next

- **Drill 1:** name a measure for the loop `while (a != b) { if (a > b) a -= b; else b -= a; }` with `a, b ≥ 1`, and say why it never reaches 0.
- **Drill 2:** prove by smallest counterexample that every whole number `n ≥ 1` can be written as `2ᵏ · m` with `m` odd.
- **Drill 3:** write a loop that does *not* terminate and say which part of the termination proof fails.

### Quick recap

- Every non-empty set of non-negative whole numbers has a smallest element.
- A smallest-counterexample proof takes the least bad `n` and uses that everything below it is good.
- To prove a loop stops, find a non-negative whole-number measure that strictly decreases each round.
- The principle fails for fractions, reals and negative integers: there is no least element.
- Collatz shows that a simple loop can resist a termination proof because no measure is known.
- It is equivalent to induction, and you pick the form that reads better.
