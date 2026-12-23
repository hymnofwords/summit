---
id: MTH-02.03
title: "Proof by cases"
level: L2
hard: false
prereqs: [MTH-02.02]
cues: ["proof by cases", "case analysis", "exhaustive cases", "cover every case", "parity cases", "residue classes", "without loss of generality", "WLOG", "n cubed minus n", "six people club or strangers", "Ramsey", "if else chain", "all branches covered", "split into cases"]
---

### One claim, several shapes

You want to show that `n³ − n` is divisible by 6 for every whole number `n`. Try a few: `n = 2` gives 6, `n = 3` gives 24, `n = 4` gives 60, `n = 5` gives 120. All divisible by 6. But "all of the ones I tried" is not "all of them" ([[MTH-02.01]]), and there is no single formula that makes the divisibility jump out.

What helps is a different thought: *a whole number can only look like one of six things* when you divide it by 6. Its remainder is 0, 1, 2, 3, 4 or 5, and nothing else. If the claim holds for each of the six shapes, it holds for every number. A big, unfriendly claim has been cut into six small ones, each of which you can check in one line. That is **proof by cases**.

> [!picture]
> **Everyday picture: every road leads to the same town.** Imagine a crossroads where every traveller must take one of several roads, and each road ends in the town you want to reach. To be sure that *everyone* arrives, you must check each road. Check three of four and you have a gap: some traveller may take the fourth. A proof by cases is the same walk. The crossroads is "any `n`", the roads are the cases, and the town is the claim. Two things must be true: **every road is walked**, and **every traveller is on some road**.
>
> | At the crossroads | In the proof |
> |---|---|
> | a traveller arriving | an arbitrary value, for example any `n` |
> | the roads | the cases: n even, n odd; or remainder 0 to 5 |
> | walking one road | proving the claim in that case |
> | the town | the claim to be shown |
> | a road nobody walked | a case the proof forgot: a gap |
> | a traveller who is on no road | a value that fits no case: the cases are not exhaustive |
> | two roads that overlap | fine: overlapping cases are allowed, only gaps are not |

![A crossroads with four roads to a town. Three are walked and drawn solid, the fourth is dashed and marked as a case nobody checked.](img/crossroads.svg)

### The idea in plain words

A proof by cases has three parts, and a reader should be able to find each of them:

1. **Announce the split.** "We consider two cases: `n` even and `n` odd."
2. **Show that the cases cover everything.** For even and odd, this is a fact about whole numbers: there is no third kind. For other splits you must say why. "Either `x ≥ 0` or `x < 0`" is covered by the way numbers are ordered.
3. **Prove the claim in each case.** Each case gets its own short argument. Inside a case you have an extra assumption, and you can use it.

The cases may overlap (a number can be both "at least 5" and "even"), and that does no harm. What matters is that no value escapes. Choosing the split is the art. A good split is one where the claim becomes easy inside each case.

### The precise version

The most common split for whole numbers is by **remainder**. When you divide by `m`, every `n` has exactly one remainder from `0` to `m − 1`, and `n` can be written `n = m·q + r`. If a claim concerns divisibility or parity, the remainder is often all that matters, so `m` cases replace infinitely many numbers.

Take the claim from the start: "6 divides `n³ − n`". Write `n = 6q + r`. When you expand `n³ − n`, every term with a factor `q` is a multiple of 6, and what remains is `r³ − r`. So the claim holds for `n` exactly when it holds for `r`, and `r` has six values. Here is the table:

{{code: MTH-02/cases.cpp region=residue-cases}}

{{trace: MTH-02/cases.trace.md}}

The first table is the whole proof, laid out. For each remainder `r`, the column `r³ − r mod 6` is 0. The second line checks the claim directly for the first million numbers, which is reassuring and is not part of the proof.

Written as a paragraph: *Let `n` be a whole number and let `r` be its remainder on division by 6, so `n = 6q + r`. Expanding, `n³ − n = (r³ − r) + 6·(something)`. The table shows that `r³ − r` is a multiple of 6 for each of `r = 0, 1, 2, 3, 4, 5`. So `n³ − n` is a multiple of 6 in all six cases, which are all the cases.* ∎

Notice that the six cases were *finite* and *listed*. That is the superpower of proof by cases: when the cases can be listed, a computer can check them, and you can trust the table.

### Example 1 · A product that is always even

*Claim.* For whole numbers `a` and `b`, the number `a · b · (a + b)` is even.

Try cases by the parity of `a` and `b`. There are four combinations, but by symmetry (swapping `a` and `b` does not change the product) three are enough:

- **Case 1:** `a` **is even.** Then `a · b · (a + b)` has the factor `a`, so it is even. The same holds when `b` is even, by symmetry.
- **Case 2:** `a` **and** `b` **are both odd.** Then `a + b` is even (odd plus odd), so the product has an even factor, and it is even.

Every pair of integers is in Case 1 (at least one is even) or Case 2 (neither is). The two cases cover everything, so the claim holds. ∎

The phrase "by symmetry" is the mathematician's **without loss of generality**, often written WLOG: when two cases are mirror images, you prove one and say so. Use it only when the mirror is exact, and say what is mirrored.

### Example 2 · Six people: a club or strangers

Here is a famous claim that is not about numbers. Among any group of six people, either three of them know each other (a *club*) or three of them are strangers to each other. Every pair of people has either met or not, and nothing else.

*Proof by cases.* Pick one person, `x`. The other five are each either someone `x` has met, or someone `x` has not met. Five people split in two groups, so one group holds at least three people. Two cases:

- **Case 1:** `x` **has met at least three of the others.** Look at three of them. If any two of those three have met, those two together with `x` form a club. If no two of them have met, the three are strangers. Either way the claim holds.
- **Case 2:** `x` **has not met at least three of the others.** The same argument with "met" and "not met" swapped: if any two of the three are strangers, they form a group of three strangers with `x`. If all pairs among the three have met, they are a club.

The cases cover everything (one of the two groups has at least three), and each case ends in a club or strangers. ∎

For six people this is a proof. For five people it is false, and a computer can both confirm the claim for six and find the failure for five, by trying **every possible set of acquaintances**. There are `2^15 = 32,768` of them for six people, and the program below looks at each:

{{code: MTH-02/cases.cpp region=six-people}}

The second table printed by the program (in the trace above) says what happens:

- With 3 people, 6 of the 8 groupings have neither a club nor strangers. For 4 people, 18 of 64.
- For 5 people, 12 groupings out of 1,024 escape. They are the 12 ways to seat the five people in a ring where each person knows exactly the two neighbours and no one else. (Swap "met" and "not met" in such a ring and you get another ring, so the 12 are closed under that swap.)
- For 6 people, **zero** of the 32,768 groupings escape. The theorem holds.

Here the machine and the proof agree, and each does something the other cannot. The machine finds the counterexample for five and checks all the six-people cases without a clever idea. The proof explains *why*, and it carries over to the setting where checking is impossible.

### Example 3 · Cases inside code

Every `if / else if / else` chain is a proof by cases in miniature. The author claims "this function handles every input", and the claim is true when the conditions cover everything. The usual way for a chain to fail is a gap:

```text
if (x > 0)       return 1;
else if (x < 0)  return -1;
// what about x == 0 ?
```

This is the `sign` function from [[CON-03.02]], and the compiler's warning about a missing `return` is the compiler noticing that the cases do not cover everything. When you write `else` as the last branch, you get the "none of the above" case for free, which is a reason to prefer it for the final branch. When you cannot use `else` (because you want to name the case), add `assert(false)` after the chain to turn a gap into a loud failure.

The same view helps when you read an editorial: "if the array has an even number of elements, do this; otherwise do that" is a two-case proof, and the interesting part is usually the boundary between the cases.

> [!why]
> **Why it works, and why it is trusted.** A claim "for all `n`, P(n)" says infinitely many things at once. A case split turns this into finitely many statements, each about a *family* of values that behave alike. The logical step "every `n` is in some case, and P holds in each case, so P holds for every `n`" is the rule of **case analysis**, and it is as solid as any in logic: in the truth-table language it says that if "A or B" is true, and "A implies P" and "B implies P" are true, then P is true. The only way to go wrong is a gap, which is why the second part of a proof by cases, "the cases cover everything", is the part reviewers look at hardest. It is also the reason the compiler warns about missing branches.

### What it costs

The number of cases is the cost. Two cases (even and odd) cost a paragraph. Six cases (a remainder) cost a table. Beyond a few dozen, a human should not do the cases by hand, and either a better split or a computer is needed. The approach also fails when the split is *artificial*: cutting a claim into cases that each need a different clever idea is usually worse than finding one idea that works for all.

In programs the cost shows up as **branches to test**. Every case in a proof is a case in your test list ([[CON-03.06]]). A function with five branches needs at least five tests, one in each branch.

### Where the picture breaks

The crossroads is a good picture and it simplifies:

- **Roads are visible, cases are not.** On a map you can count the roads. In a proof, it takes an argument to see that "even or odd" covers all whole numbers, and you must make it.
- **Travellers use one road.** A value can belong to several cases. That is allowed, and it can even save work, since an overlap needs no extra proof.
- **Roads can fork again.** A case may split into subcases (as in the six-people proof). Each subcase is a smaller crossroads.
- **A computer walking all roads is not a proof for infinitely many travellers.** The machine check for the first million `n` is not a proof. The check is a proof only when the cases are a finite list, as in the six-remainders table.

### Common mistakes

> [!watch]
> **Missing a case.** Symptom: a proof handles `x > 0` and `x < 0` and forgets `x = 0`. Cause: the cases were chosen by instinct. Fix: after listing cases, ask "is there a value that belongs to none?" and test the edge: zero, one, the maximum.

> [!watch]
> **Proving the cases but not saying why they cover everything.** Symptom: a reader asks "what about 0?" Cause: step 2 skipped. Fix: write one sentence: "every integer is even or odd".

> [!watch]
> **Using WLOG when the cases are not mirror images.** Symptom: "assume `a ≤ b`" in a claim that is not symmetric in `a` and `b`. Cause: saving effort. Fix: check that swapping the names gives the same statement, or prove both.

> [!watch]
> **A case proved with an assumption from another case.** Symptom: the proof of "n odd" uses `n = 2k`. Cause: copying text between cases. Fix: restate the assumption at the start of each case.

> [!watch]
> **Believing a long list of checked values is a case split.** Symptom: "I checked n up to 10⁶, so the claim holds". Cause: the checked values are not *all* the cases. Fix: a check is a proof only when the cases are finite and complete (six remainders), and otherwise it is evidence.

> [!watch]
> **Forgetting that a remainder split needs the claim to depend on the remainder only.** Symptom: cases by `n mod 6` used for a claim about the size of `n`. Cause: the claim is about more than divisibility. Fix: check that replacing `n` by its remainder preserves the claim.

> [!watch]
> **One example for each case.** Symptom: "n even: take 4, it works. n odd: take 7, it works." Cause: the cases are complete, but in each of them only one number was checked. Fix: argue with a letter that stands for all numbers of the case: `n = 2k`, and `n = 2k + 1`.

### Check yourself

1. **Q1:** What two things must a proof by cases establish?

<details class="answer">
<summary>Show answer</summary>

That the cases cover every possible value (no gaps), and that the claim holds in each case.

</details>

2. **Q2:** In how many cases do you prove a claim about divisibility by 7 using remainders?

<details class="answer">
<summary>Show answer</summary>

Seven cases cover all integers. Write `n = 7q + r` with `0 ≤ r < 7`. The possible remainders are 0 through 6, including 0 for multiples of 7.

</details>

3. **Q3:** Why is "`x > 0` or `x < 0`" not a complete case split for real numbers?

<details class="answer">
<summary>Show answer</summary>

It leaves out `x = 0`, so nothing is proved for this number. A complete split is `x > 0`, `x = 0` or `x < 0`.

</details>

4. **Q4:** Prove by cases that `n² + n` is even for every whole number `n`.

<details class="answer">
<summary>Show answer</summary>

If `n` is even, then `n² + n = n(n + 1)` has the factor `n`, so it is even. If `n` is odd, then `n + 1` is even, so `n(n + 1)` has an even factor. Either way it is even.

</details>

5. **Q5:** What does a computer check of all 32,768 groupings of six people tell you that a check of the first million `n` for `n³ − n` does not?

<details class="answer">
<summary>Show answer</summary>

The six-people check covers *every* possible case, since the set of groupings is finite, so it is a complete proof by exhaustion. The million values of `n` are only a tiny part of infinitely many, so they are evidence and not a proof.

</details>

6. **Q6:** You want to prove `max(a, b) + min(a, b) = a + b`. Which cases do you need?

<details class="answer">
<summary>Answer</summary>

Two: `a ≤ b` and `a > b`. In the first, max is `b` and min is `a`. In the second it is the other way round. Each time the sum is `a + b`. As the claim is symmetric, one case with "without loss of generality" is enough.

</details>

### Variants and extensions

- **Exhaustion.** A proof that lists all cases and checks each one by brute force. It is legitimate when the list is finite, and many small competition proofs are of this kind.
- **Case analysis on the structure of an object.** A tree is empty or has a root with subtrees. A string is empty or has a first character. Recursive definitions give natural cases, and induction ([[MTH-02.05]]) builds on them.
- **Casework in counting.** Splitting a count into disjoint cases and adding them up is the sum rule of combinatorics, and it needs the same property: every object in exactly one case.
- **Pigeonhole.** The step "five people, two groups, so one group has at least three" is the pigeonhole principle. It is a small tool you will meet often.
- **Ramsey theory.** The six-people result is the smallest instance of a deep family of theorems about patterns that cannot be avoided in large structures.
- **Modular case tables in contests.** When a claim depends on `n mod m` for a small `m`, a table of `m` rows, printed by a short program, is often the quickest way to find a formula.

### What to practise next

- **Drill 1:** prove by cases that `n² mod 4` is always 0 or 1. How many cases do you need?
- **Drill 2:** adapt the table program to show the possible values of `n² mod 8`, and find a claim about squares you can prove with it.
- **Drill 3:** write a function with an `if / else if` chain and add an `assert(false)` at the end. Then find an input that reaches it.

### Quick recap

- A proof by cases splits an infinite claim into finitely many cases and proves each.
- It needs two things: the cases cover everything, and the claim holds in each.
- Remainders give the standard split for divisibility claims: `m` cases for modulus `m`.
- WLOG saves work only when two cases are exact mirror images.
- Where the cases are a finite list, a machine can check them all, and that is a real proof.
- An `if / else if` chain is a case analysis, and a missing branch is a gap.
