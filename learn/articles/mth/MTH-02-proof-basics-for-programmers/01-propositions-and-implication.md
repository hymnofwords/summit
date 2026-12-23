---
id: MTH-02.01
title: "Propositions and implication"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["proposition", "implication", "if P then Q", "P implies Q", "truth table", "vacuous truth", "converse", "inverse", "contrapositive", "if and only if", "for all", "there exists", "negate a statement", "counterexample", "predicate", "quantifier", "De Morgan", "editorial says if"]
---

### Why a programmer needs this

Open any editorial and you will meet sentences like these: "If the array is sorted, binary search finds the answer." "If a solution exists, the greedy method finds one." "For every pair of neighbours, the difference is at most one." Each of them is a **claim**. It is true or false, and the whole solution rests on the claim being true.

Three things go wrong when you do not read such sentences carefully. You apply a method where its condition does not hold, because you read "if" as "always". You test a claim on a few examples and think that proves it. Or you try to refute a claim and do not know what a refutation looks like. This section gives you the small vocabulary of logic that removes those mistakes: **propositions**, **implication**, the four related sentences built from it, and **"for all" and "there is"**. The next sections use this vocabulary to build proofs.

> [!picture]
> **Everyday picture: a money-back guarantee.** A shop prints on the box: "If it breaks within a year, we refund." Think about the four things that can happen. It breaks and they refund: the shop kept its promise. It breaks and they refuse: the shop broke its promise. It never breaks and they refund anyway, or it never breaks and nobody asks: the promise was never put to the test, so nobody can say it was broken. A promise of the form "if P then Q" is broken in exactly **one** situation: P happened and Q did not.
>
> | On the box | In logic |
> |---|---|
> | "it breaks within a year" | the condition P |
> | "we refund" | the conclusion Q |
> | the printed promise | the implication "P implies Q" |
> | it breaks, and they refund | P true, Q true: promise kept |
> | it breaks, and they refuse | P true, Q false: the only broken case |
> | it never breaks | P false: nothing was promised about this case |
> | a customer who shows a product that broke and was not refunded | a counterexample |

![A guarantee card and four rows. Only the row where the product broke and there was no refund is marked broken.](img/guarantee.svg)

### The idea in plain words

A **proposition** is a sentence that is either true or false, and never both. "17 is prime" is a proposition (true). "2 + 2 = 5" is a proposition (false). "Is 17 prime?" is not, and neither is "x is even" until you say which `x` you mean. A sentence with a free variable is a **predicate**: it becomes a proposition when you put in a value. "x is even" turns into a proposition for each `x`.

Propositions combine with a few words:

- **not P** is true when P is false.
- **P and Q** is true when both are true. In C++ this is `P && Q`.
- **P or Q** is true when at least one is true. In C++ this is `P || Q`. It is *inclusive*: both true counts. (The everyday "tea or coffee" is often exclusive, so be careful when you translate English.)
- **P implies Q**, written "if P then Q", is false only when P is true and Q is false.
- **P if and only if Q**, written "P iff Q", is true when P and Q have the same value.

The implication is the one that confuses people, and it is also the one that matters most, because theorems are implications. You can say it in four ways, and all four mean the same: "if P then Q", "P implies Q", "P is sufficient for Q", "Q is necessary for P".

### The precise version

An implication is a function of two truth values. Its whole definition fits in a table, and the table can be turned into one line of code:

{{code: MTH-02/truth-table.cpp region=implies}}

The line says: "P implies Q" is the same as "not P, or Q". Run the program on all four settings of P and Q, and add the three sentences you can build from the same pieces:

{{trace: MTH-02/truth-table.trace.md}}

Read the third column first. It is false in one row only, the row where P is true and Q is false. In the last two rows P is false and the implication is true whatever Q is. This is called **vacuous truth**: if the condition never happens, the promise cannot be broken. "If a number is both even and odd, then it equals 7" is true, because no number is both.

Now the other columns. They name three sentences that look similar and are not the same:

| Sentence | Built from "P implies Q" by | Same truth as the original? |
|---|---|---|
| **converse** | swapping: Q implies P | no (rows 2 and 3 differ) |
| **inverse** | negating both: not P implies not Q | no |
| **contrapositive** | swapping and negating: not Q implies not P | **yes**, in every row |

The contrapositive is the same claim in other clothes. That is why [[MTH-02.02]] gives it a whole section. The converse is a different claim, and mixing it up with the original is the most common logical error you will meet. "If it is a square then it has four sides" is true. Its converse, "if it has four sides then it is a square", is false: think of a rectangle.

### Example 1 · Which rows break the rule?

Take the rule "if a number is odd, then it is positive" and the list `3, -1, 4, 1, -5, 9`. The rule is a promise about each element. Check each element against the four rows:

- `3` is odd and positive: P true, Q true. Kept.
- `-1` is odd and not positive: P true, Q false. **Broken.**
- `4` is not odd: P false. Nothing is promised, so it is kept, although `4` is positive and would have been fine either way.
- `-5` is odd and not positive: broken again.

So the rule is false for this list, and `-1` is the first counterexample. Notice that `4` and any other even number could never break the rule, so you can skip them. In code the check is one line, and it follows the table exactly:

{{code: MTH-02/snippets.cpp region=rule-check}}

`firstBreak` returns the index of the first element where the condition holds and the conclusion fails, or `-1` when none exists. The test `cond(a[i]) && !concl(a[i])` is the negation of "not cond, or concl". Say it aloud once: **an implication fails exactly when its condition holds and its conclusion does not**. Every time you need to find the bug in a rule, look for this pair.

### Example 2 · Quantifiers: "for all" and "there is"

Most claims in a contest editorial talk about *many* objects: every element, every pair, some index. Two phrases carry this:

- **For all** `x` in the list, `P(x)`. This is true when no element fails.
- **There is** an `x` in the list with `P(x)`. This is true when at least one element works.

In C++ these are `all_of` and `any_of`:

{{code: MTH-02/snippets.cpp region=forall-exists}}

The most useful fact about quantifiers is how they behave under **negation**. The negation of "for all x, P(x)" is "there is an x for which P(x) fails". The negation of "there is an x with P(x)" is "for all x, P(x) fails". The quantifier flips and the property is negated. In code, `!all_of(...)` equals `any_of` of the negated test, and `!any_of(...)` equals `all_of` of the negated test. These two rules are known as De Morgan's laws for quantifiers, and the same pair holds for `&&` and `||`: `!(A && B)` equals `!A || !B`.

Why does this matter? Because to **disprove** a "for all" claim you do not need a theory. You need one example that fails, which is a **counterexample**. To **prove** it you must handle every element. This asymmetry is the whole reason a test run can refute a claim and never prove it.

### Example 3 · Hunting counterexamples by machine

Here is a classic. The claim "for every `n`, the number `n² + n + 41` is prime" looks excellent: it is true for `n = 1, 2, 3, …` for a very long stretch. A program can look for the first failure, and the loop is a direct translation of "for all":

{{code: MTH-02/claim-hunt.cpp region=hunt}}

Run it on several claims, each with the range that was tried:

{{trace: MTH-02/claim-hunt.trace.md}}

Look at the rows one by one.

- The first claim survives every `n` from 1 to 39 and dies at `n = 40`, where the value is `41 · 41`. Thirty-nine good examples were not a proof.
- "`n² + n` is even" survived 100,000 tries. It is also true for every `n`, but the table cannot tell you that. A proof is needed ([[MTH-02.03]] gives one by cases).
- "`n² > n`" fails at `n = 1`, "if `n` is prime then `n` is odd" fails at `n = 2`. Edge cases are where counterexamples live, which is also the lesson of [[CON-03.06]].
- "`2ⁿ > n²`" fails at `n = 2`, `3` and `4`, and then holds for all larger `n` that the program tried. A claim can fail for small cases and hold afterwards, so always read the **range** in the statement.

> [!why]
> **Why logic gets its own rules.** Everyday speech is full of shortcuts: "if you work hard, you will pass" is heard as "if you do not work hard, you will fail". The second sentence is the *inverse*, and it is a different claim. A program does not forgive such slips. `if (a && b)` and `if (a || b)` are different programs, and a rule that you read the wrong way round produces a wrong solution that still passes the sample. Writing claims in a fixed form, with the condition on the left and the conclusion on the right, and testing them against the four rows of the table, takes a minute and removes a whole class of errors. The same discipline will let you read editorials with confidence: "the greedy works if the values are sorted" tells you what to check *before* you use it.

### What it costs

Logic costs nothing at run time. Its cost is attention: you must state a claim in the form "if P then Q" before you trust it, and you must know which of P and Q is which. A good habit is to rewrite a claim in two lines, `Given:` and `Show:`, before you try to prove or refute it. Five seconds of rewriting often decides whether the task is a proof, a search for a counterexample, or a misreading.

The other cost is time spent on examples. A few examples help you *guess* a claim, and a counterexample search is cheap, so use it first. Do not use examples to *conclude* a claim for all cases unless the cases can be listed completely, as in [[MTH-02.03]].

### Where the picture breaks

The guarantee card is a good picture for the four rows and breaks in four places:

- **A shop can refund anyway.** In logic, when P is false the implication is true *whatever* Q does. The card does not say "we never refund otherwise", and neither does the implication.
- **A promise has a reason behind it.** Logic has none. "If 2 + 2 = 4, then 7 is prime" is true, although the two facts have nothing to do with each other. The rule looks only at truth values, and never at causes.
- **Real guarantees are about one product.** Theorems are about *all* products at once, so they have quantifiers in front: "for every product, if it breaks within a year, it is refunded."
- **A broken promise has a customer.** A false "for all" claim has a counterexample you can point at. A false "there is" claim has none: you must show that *every* element fails.

### Common mistakes

> [!watch]
> **Reading the converse as the claim.** Symptom: "the editorial says a sorted array works, so an array that works must be sorted". Cause: swapping P and Q. Fix: write the claim as "if P then Q" and check which side your reasoning starts from.

> [!watch]
> **Thinking a true implication needs P to be possible.** Symptom: you reject "if n is both even and odd then n = 7" as silly. Cause: ignoring vacuous truth. Fix: an implication with a false condition is true. Proofs and loops over empty lists rely on this.

> [!watch]
> **Negating "for all" with another "for all".** Symptom: the negation of "every number is positive" written as "every number is not positive". Cause: forgetting that the quantifier flips. Fix: the negation is "some number is not positive", which needs one witness.

> [!watch]
> **Treating examples as proof.** Symptom: "I tried 30 values and it held". Cause: a counterexample may sit at `n = 40`. Fix: examples can refute a claim and suggest one, and a proof must cover every case.

> [!watch]
> **Mixing up inclusive and exclusive or.** Symptom: a condition written `a || b` that you meant as "exactly one". Cause: everyday English. Fix: for logic and for C++, "or" allows both; write `a != b` for exclusive.

> [!watch]
> **Forgetting the range.** Symptom: a claim that is true "for `n ≥ 5`" used at `n = 3`. Cause: dropping the "for all n ≥ ..." part. Fix: always copy the range when you copy the claim.

> [!watch]
> **Tests in which the condition is never true.** Symptom: "I tried 1,000 random numbers, and the claim always held". Cause: the claim is about multiples of 1,000, and hardly any random number is one. A false condition makes the sentence true for free. Fix: choose test values for which P **is** true.

### Check yourself

1. **Q1:** In which single situation is "if P then Q" false?

<details class="answer">
<summary>Show answer</summary>

Only `P = true` and `Q = false` breaks the implication. For example, “if a number is divisible by 4, it is divisible by 8” fails at 4. A number such as 3 cannot disprove the claim because it fails the premise.

</details>

2. **Q2:** The claim "if a list has 5 elements then it is not empty". Is its converse true?

<details class="answer">
<summary>Show answer</summary>

No. The converse is "if a list is not empty then it has 5 elements", and a list with 3 elements is a counterexample.

</details>

3. **Q3:** Write the negation of "every element of `a` is at most 10".

<details class="answer">
<summary>Show answer</summary>

"Some element of `a` is greater than 10." One element above 10 is enough to refute the original claim.

</details>

4. **Q4:** Is "if 1 = 2 then every integer is prime" true or false?

<details class="answer">
<summary>Show answer</summary>

True. The condition `1 = 2` is false, so the implication is vacuously true, whatever the conclusion says.

</details>

5. **Q5:** Why can a program that tests ten million values not prove "for all `n`, P(n)"?

<details class="answer">
<summary>Show answer</summary>

There are infinitely many `n`, and the claim may fail beyond the tested range, as `n² + n + 41` fails at `n = 40`. A program can refute a "for all" claim by finding one failure. Proving it needs an argument that covers all cases.

</details>

6. **Q6:** Write the negation of "there is an index `i` with `a[i] = 0`".

<details class="answer">
<summary>Answer</summary>

"For every index `i`, `a[i] ≠ 0`." The "there is" becomes a "for every", and the statement behind it is turned around.

</details>

### Variants and extensions

- **Other connectives.** "Exclusive or" is `a != b`. "Not both" is `!(a && b)`. "Neither" is `!a && !b`. Learn to move between English and these forms.
- **Truth tables for three variables.** Eight rows, built the same way. Programs with three flags have eight cases, and tests should visit all of them.
- **Necessary and sufficient.** "P is sufficient for Q" means P implies Q. "P is necessary for Q" means Q implies P. "Necessary and sufficient" means iff.
- **Short-circuit evaluation.** `a && b` in C++ does not evaluate `b` when `a` is false. That matches the logic: when `a` is false the whole sentence is false already.
- **Nested quantifiers.** "For every `i` there is a `j`" is different from "there is a `j` for every `i`". The order matters. The first allows a different `j` for each `i`.
- **Formal logic.** Proof assistants and SAT solvers treat these rules as an engine. This article stops at the level that helps with reading editorials.

### What to practise next

- **Drill 1:** take five claims from your last editorials. Write each as "if P then Q" and name its converse and contrapositive.
- **Drill 2:** use `firstBreak` on a list with the rule "if x is a multiple of 3, then x is even". Predict the answer by hand first.
- **Drill 3:** negate "there is a pair `i < j` with `a[i] = a[j]`" in words, then write the loop that checks it.

### Quick recap

- A proposition is true or false. A predicate becomes one when its variable is fixed.
- "P implies Q" is the same as "not P, or Q". It fails only when P is true and Q is false.
- The converse and the inverse are different claims. The contrapositive is the same claim.
- "For all" is `all_of` and "there is" is `any_of`. Negation swaps them and negates the property.
- One counterexample disproves a "for all" claim. Examples never prove one.
- Write a claim as `Given` and `Show`, with its range, before you work on it.
