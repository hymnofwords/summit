---
id: MTH-02.08
title: "Writing a one-paragraph proof of an algorithm"
level: L2
hard: false
prereqs: [MTH-02.07]
cues: ["proof of an algorithm", "one paragraph proof", "correctness proof", "loop invariant proof", "termination", "gcd correctness", "binary search correctness", "lower bound search invariant", "initialisation maintenance termination", "claim invariant measure conclusion", "proof template", "is my greedy right", "convince yourself before coding"]
---

### Before you type the first line

You have an idea for a solution. It feels right. You start coding, and forty minutes later the judge says "Wrong answer on test 3". A short argument written *before* the code would have found the flaw in two minutes, because the flaw was in the idea.

This section gives you a fixed form for such an argument, small enough to fit in one paragraph and strong enough to catch most wrong ideas. It uses everything from this article: implication ([[MTH-02.01]]), cases ([[MTH-02.03]]), induction ([[MTH-02.05]]), a shrinking measure ([[MTH-02.06]]) and an invariant ([[MTH-02.07]]). The form has four lines, and you can fill it in for any loop-based algorithm.

> [!picture]
> **Everyday picture: the inspector's certificate.** A lift inspector does not write "looks fine". The certificate has fixed lines. What was inspected and what it must do. What was found to hold at every check. Why the checks come to an end. And the verdict that follows. A reader can go down the lines and find any missing piece. A proof of an algorithm is a certificate of the same kind: the claim, the property that stays true, the reason it stops, and the conclusion.
>
> | On the certificate | In the proof |
> |---|---|
> | what the lift must do | the **claim**: what the algorithm returns |
> | what held at every inspection | the **invariant**: true before the loop and after every round |
> | why the inspections end | the **measure**: a whole number that shrinks and has a floor |
> | the verdict | the **conclusion**: invariant plus "loop is over" gives the claim |
> | the inspector's stamp | the end of the proof, `∎`, and the asserts that back it in code |
> | an inspector who skips a line | a proof with a gap: reject it |

![A certificate with four lines: claimed, stays true, must end, and so at the end. An OK stamp sits at the bottom.](img/certificate.svg)

### The idea in plain words

A one-paragraph proof of a loop-based algorithm answers four questions, in this order:

1. **Claim.** What does the algorithm return, in one sentence, in terms of its input?
2. **Invariant.** What is true before the loop starts, and stays true after every round? (Show both: the start, and that one round keeps it.)
3. **Termination.** What whole number shrinks at every round and cannot go below its floor?
4. **Conclusion.** When the loop is over, the invariant together with the exit condition gives the claim.

Notice that the second question is the heart, and it has two parts that are often called **initialisation** and **maintenance**. The third and fourth answer "does it stop" and "so what". Without the third the algorithm might not finish. Without the fourth the invariant is a fact with no use.

For a recursive algorithm the four lines become: the claim for the function; the base case; the step, which assumes the claim for smaller inputs; and the measure of "smaller" ([[MTH-02.05]], [[LNG-16.01]]).

### The precise version

Two algorithms follow, each with its proof as a code comment and as a paragraph, and each backed by asserts.

**Algorithm 1: Euclid's gcd.** *Claim:* it returns the greatest common divisor of `a` and `b`.

{{code: MTH-02/proved.cpp region=gcd-proved}}

*Paragraph.* The loop replaces `(a, b)` by `(b, a mod b)`. **Invariant:** the pair keeps the same gcd. This holds before the loop, since the pair has not changed yet. It is kept in one round because any common divisor of `a` and `b` divides `a − q·b`, which is `a mod b`, and conversely any common divisor of `b` and `a mod b` divides `a = q·b + (a mod b)`. So the two pairs have exactly the same common divisors, and the same greatest one. **Termination:** `b` is a non-negative whole number and `a mod b < b`, so it strictly shrinks and reaches 0. **Conclusion:** when the loop is over, `b = 0`, and the gcd of `(a, 0)` is `a`, so the function returns the gcd of the original pair. ∎

**Algorithm 2: a lower-bound search.** *Claim:* on a sorted vector `a`, it returns the first index `i` with `a[i] ≥ x`, or `n` if there is none.

{{code: MTH-02/proved.cpp region=search-proved}}

*Paragraph.* The search keeps a window `[lo, hi)`. **Invariant:** every element left of `lo` is smaller than `x`, and `hi` is either `n` or points at an element that is at least `x`. At the start `lo = 0` (nothing is left of it) and `hi = n`, so both parts hold. A round looks at the middle element. If it is smaller than `x`, then it and everything left of it is smaller (the vector is sorted), so `lo` can move to `mid + 1` and the first part still holds. Otherwise `a[mid] ≥ x`, so setting `hi = mid` keeps the second part. **Termination:** the gap `hi − lo` is a non-negative whole number that shrinks every round, because `mid` lies in `[lo, hi)` and each branch removes at least one position. **Conclusion:** when `lo = hi`, everything left of `lo` is smaller than `x`, and the element at `hi = lo` is at least `x` (or `lo = n`), so `lo` is exactly the first such index. ∎

Run both on thousands of random inputs and let every assert watch:

{{trace: MTH-02/proved.trace.md}}

The program checked 20,000 pairs against the library `gcd` and 20,000 random sorted lists against a plain scan, and no assert fired. The asserts are the invariants and the measure written in C++. They are not the proof, and they are a very good alarm on small inputs.

### Example 1 · A paragraph with holes

Here is a plausible-looking proof attempt for the lower-bound search. Find the gaps.

*"The loop narrows the window around the answer. It looks at the middle and discards the half that cannot contain the answer. It ends when the window is small, and then the answer is found."*

This has the right *feel* and almost no content. Go down the four lines:

- **Claim:** not stated. Which index is "the answer"? The first element `≥ x`, or any element equal to `x`? These differ when `x` repeats.
- **Invariant:** "around the answer" is not a property you can check. It must say what is true of the elements left of `lo` and right of `hi`.
- **Termination:** "the window is small" does not say why the loop *ends*. The measure `hi − lo` and its strict decrease are missing.
- **Conclusion:** "the answer is found" does not use the invariant at all.

A good test of a proof paragraph: could someone turn each sentence into an `assert`? If not, the sentence is a feeling and not a claim. The version in the previous section is checkable line by line, and the asserts in the code are exactly its first two sentences.

### Example 2 · A greedy idea, with an exchange argument

Not every algorithm is a loop with a clean invariant. For greedy methods, the standard shape is **exchange**. Here is a small problem. You have several tasks, each with a length. You want to finish as many tasks as possible with a time budget `T`. Idea: do the shortest tasks first.

*Claim.* Sorting by length and taking tasks while the budget lasts finishes the maximum number of tasks.

*Proof by exchange.* Let `k` be the number of tasks the greedy takes: the `k` shortest. Suppose, for contradiction, that some other plan finishes more than `k` tasks, say `k + 1` of them. Take the `k + 1` shortest tasks of that plan, and compare them to the greedy's `k + 1` shortest tasks overall. Task by task in sorted order, each of the greedy's tasks is at most as long as the corresponding task of the plan (the greedy picks the globally shortest ones). So the total length of the `k + 1` shortest tasks overall is at most the total length of the plan's tasks, which is at most `T`. But then the greedy could have taken a `(k + 1)`-th task within the budget, contradicting that it stopped at `k`. ∎

Notice the pieces from this article: a contradiction ([[MTH-02.04]]) with a comparison by an exchange. The paragraph is five sentences. The idea is cheap to write, and it would have exposed a wrong greedy (for instance "shortest deadline first" in a different problem) before any code was typed.

### Example 3 · A checklist for reviewing your own paragraph

When you have a paragraph, read it once as a sceptic, with these questions:

- Is the **claim** about the *output*, in terms of the *input*? Can I test it on the sample by hand?
- Is the **invariant** a sentence about the *variables*, true at the *top* of the loop? Did I check the start and one round?
- Does the **measure** have a floor, and does every path through the loop body decrease it?
- Does the **conclusion** use both the invariant and the exit condition?
- Did I cover each **branch** inside the loop ([[MTH-02.03]])? An `if / else` is a case split.
- Did I check the **edges**: `n = 0`, `n = 1`, all equal values, the largest values? The proof should cover them without special pleading, and if it does not, the edge is a bug waiting.

After that, a pass with the tools of [[CON-03.07]]: write the brute force, run random small inputs, and see whether the asserts hold. A proof and a stress test catch different mistakes, and together they leave very little room.

> [!why]
> **Why four lines are enough.** A loop is a repetition, and all you know about a repetition is what each round does to the state. The invariant says what each round preserves. The measure says how many rounds are possible. The exit condition says what is true at the end. Those three facts are all the information in the loop, and the conclusion combines them. There is nothing else to say about a loop that is not a special case of these. For recursion the same holds with the base case, the step and the order on inputs. The skill is not in the form (it is fixed), and in finding the right invariant. That skill grows by reading proofs of known algorithms, writing the asserts, and testing them. It is what separates a solution that "seems to work" from one you are ready to submit with confidence.

### What it costs

A paragraph takes two to five minutes once you are fluent, and ten when you are new. In a contest you do not write it out for every problem. You do the **mental version**: before coding, say the claim and the invariant to yourself, and check one round on paper. The full written paragraph is for the problems that are hard, the ones with a clever idea, and for practice after the contest.

Two costs are worth naming. A proof can be *wrong* in a way that looks right, so you still test. And a long proof for a routine loop wastes time: a `for` loop that sums an array needs one sentence.

### Where the picture breaks

The certificate is a fair picture and it hides several points:

- **A certificate is signed by someone else.** You are the author and the inspector at once, so you tend to believe what you wrote. A stress test is the second inspector.
- **A lift has one moving part.** Algorithms may have several loops and data structures, each with its own invariant, and the proof of the whole is a stack of proofs of the parts.
- **Certificates cover what was written.** A proof says nothing about speed. An algorithm can be correct and far too slow ([[CPX-01.01]] handles the other axis).
- **The inspector knows the standard.** For an algorithm, the claim must be exactly what the problem asks. A proof of the wrong claim, such as "finds some equal element" when the task needs the first, is beautiful and worthless.

### Common mistakes

> [!watch]
> **A claim that does not match the task.** Symptom: a correct proof of "returns an index with `a[i] ≥ x`" for a problem that asks for the first one. Cause: the claim was weakened to make it provable. Fix: copy the requirement from the statement word for word.

> [!watch]
> **An invariant that is not about the variables.** Symptom: "the answer is always inside the window". Cause: using words that name no variable. Fix: write the invariant as a condition on `lo`, `hi`, `total` and so on, so that you could write the assert.

> [!watch]
> **Proving maintenance for one branch only.** Symptom: the `then` branch is checked, the `else` forgotten. Cause: tunnel vision. Fix: every branch of the loop body must keep the invariant, and each is a case.

> [!watch]
> **Missing termination.** Symptom: a correct invariant and a loop that can run for ever on some input. Cause: not asking what shrinks. Fix: find the measure, and check the branch that does the *least* progress.

> [!watch]
> **Skipping the conclusion.** Symptom: "the invariant holds, so the answer is right" with no link. Cause: not combining with the exit condition. Fix: write the sentence "when the loop is over, `lo = hi`, so the invariant says…".

> [!watch]
> **Trusting the proof and skipping tests.** Symptom: "I proved it, so no need to stress it". Cause: forgetting that a proof can hide a typo. Fix: the proof is for the idea, and the tests are for the code.

> [!watch]
> **Proving another program than the one you wrote.** Symptom: the text speaks of `lo ≤ hi`, and the code says `while (lo < hi)`. Cause: the proof was copied from a book with other ranges. Fix: read the loop condition, the start values and each update from your own code, and use exactly these in the text.

### Check yourself

1. **Q1:** What are the four parts of a one-paragraph proof of a loop?

<details class="answer">
<summary>Show answer</summary>

The claim, the invariant (true at the start and kept by each round), the termination argument (a shrinking whole-number measure), and the conclusion (invariant plus exit condition gives the claim).

</details>

2. **Q2:** Which loop invariant do you use to prove a loop that sums an array?

<details class="answer">
<summary>Show answer</summary>

Before iteration `i`, `total` equals the sum of the first `i` elements. It starts at zero, the empty sum. Adding `a[i]` extends the prefix by one, so the invariant holds at the next iteration. When `i = n`, the prefix is the whole array.

</details>

3. **Q3:** In the lower-bound search, what measure shows that the loop ends?

<details class="answer">
<summary>Show answer</summary>

The gap `hi − lo`. It is a non-negative whole number, and each round makes it smaller, because `mid` is inside the window and each branch removes at least one position.

</details>

4. **Q4:** Why does "the window narrows around the answer" fail as an invariant?

<details class="answer">
<summary>Show answer</summary>

It names no variables and cannot be checked. A usable invariant states what is true of the elements left of `lo` and at `hi`, so that you can write it as an assert.

</details>

5. **Q5:** A proof says the greedy is optimal, and the code fails a stress test against a brute force. What does it tell you?

<details class="answer">
<summary>Show answer</summary>

Either the proof has a gap, or the code does not implement the idea. Shrink the failing input and run the proof on it step by step. The first step that does not hold is the gap.

</details>

6. **Q6:** Write the termination sentence for `for (int i = 0; i < n; ++i)`.

<details class="answer">
<summary>Answer</summary>

"The number `n - i` is a whole number and falls by 1 in each round. The loop runs only while it is positive, so it ends after `n` rounds."

</details>

### Variants and extensions

- **Recursive algorithms.** Claim for the function, base case, step assuming the claim for smaller inputs, and a measure of "smaller" such as the length or the depth.
- **Greedy methods.** Exchange argument: take any optimal solution, show that swapping in the greedy choice does not make it worse.
- **Dynamic programming.** The claim is "`dp[i]` holds the best value for the first `i` items". The invariant is that statement for all indices already filled, and the step is the recurrence.
- **Graph searches.** The invariant is a statement about the set of visited vertices ("everything reachable from the source through visited vertices is visited or in the queue").
- **Randomised algorithms.** The claim becomes a probability, and the proof uses expected values. This is the territory of later articles.
- **Deeper proof skills.** For harder problems, [[MTH-04]] builds the habits of writing complete solutions and spotting missing cases.

### What to practise next

- **Drill 1:** write the four-line paragraph for a linear scan that finds the maximum of an array, and back it with two asserts.
- **Drill 2:** take your most recent accepted solution with a loop and write its invariant and its measure.
- **Drill 3:** pick a greedy idea you were once unsure of, and write the exchange argument. Does it hold?

### Quick recap

- A one-paragraph proof has four lines: claim, invariant, termination, conclusion.
- The invariant is a statement about the variables, true at the top of every round.
- The measure is a whole number that strictly shrinks and has a floor.
- The conclusion combines the invariant with the exit condition.
- Asserts write the invariant and the measure as code, as a safety net on small inputs.
- A proof checks the idea and a stress test checks the code. Use both.
