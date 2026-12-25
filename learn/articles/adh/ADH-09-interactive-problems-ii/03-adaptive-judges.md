---
id: ADH-09.03
title: "Adaptive judges"
level: L5
hard: false
prereqs: [ADH-09.02]
cues: ["adaptive judges", "adaptive interactor", "judge changes the answer", "the jury is adaptive", "secret not fixed in advance", "adversary argument", "consistent replies", "test with a hostile judge", "random strategy against adaptive judge", "celebrity problem", "find the person everyone knows", "elimination questions", "worst case only"]
---

> [!story] The magician who has not picked a card
> A magician says "I am thinking of a card. Ask yes-or-no questions and find it." The catch is that he has not picked a card at all. Each time you ask, he chooses the answer that leaves the most cards possible. He never contradicts himself, and at the end he can name a card that fits everything he said. You cannot accuse him of lying, because no answer was false for that card. If you guess "the queen of hearts" at once, he says no, and 51 cards remain. A judge of an interactive problem may do exactly this.

In many interactive problems the secret is fixed before your program starts. In others it is not. The statement then says the judge is **adaptive**: it may choose the hidden data during the conversation, provided every reply stays consistent with some data. Your program must win against the worst choice made *after* seeing your questions.

This changes how you design and how you test. Luck stops working. The only thing that counts is what each question guarantees.

### The picture: the undecided magician

> [!picture] A host who decides late
> | At the table | In the problem |
> |---|---|
> | the deck of cards | every possible hidden data |
> | cards that still fit all answers | the **candidates** |
> | the magician's answer | the judge's reply |
> | choosing the answer that keeps the most cards | the adversary rule |
> | never contradicting himself | the judge stays consistent |
> | naming a card at the end | the judge can name data that fits every reply |

![Twenty numbers. The guess 10 gets the reply higher and leaves 11 to 20. The guess 15 gets higher again and leaves 16 to 20. The guess 18 leaves 16 and 17. The guess 16 leaves only 17.](img/03.svg)

The picture shows a guessing game on the numbers 1 to 20. At every step the judge keeps the larger side of your guess. A guess near one end buys almost nothing.

### The idea in plain words

**A reply is good for the judge if it keeps many candidates.** An adaptive judge picks the reply with the most candidates left. So each question is worth only its *worst* reply.

**Design for the largest part.** A question splits the candidates into groups, one group per possible reply. The judge picks the biggest. Your aim is to make the biggest group as small as possible. That is the same balance rule as in [[ADH-09.01]], now enforced.

**Randomness does not beat a judge that reacts.** A random question helps only against a choice made before the dice are rolled. If the judge sees your question and then chooses, the roll is already known to it.

### A tiny example by hand

The same table of guesses, printed by a program that plays the judge. It also measures strategies that guess at a fixed place in the range, and the effect of random guessing.

{{trace: ADH-09/adversary.trace.md}}

Halving loses only a little: 5 questions on 20 numbers, and the judge cannot force more. Guessing the lowest number left forces 20, one at a time. The last table is the surprising one. Random guessing averages under 12 questions against a fixed number, but about 20 against the judge that has not decided.

> [!pause] Against the fixed number, random guessing averaged 11.75 questions. Why is halving still the better plan?
> <details class="answer">
> <summary>Answer</summary>
>
> Halving needs at most 10 questions on 1000 numbers, whatever the judge does. Random guessing averages more than that, and its worst game used 25.
>
> </details>

### The precise version

**Consistency.** Let `S` be the set of hidden data that agree with every reply so far. A judge is **honest but adaptive** if each reply keeps `S` non-empty. When your program finishes, the judge may treat any member of `S` as "the secret". So your answer is correct only if all members of `S` share that answer.

**The adversary's rule.** For a question with replies `r₁, ..., r_k`, let `S_r` be the members of `S` that would give reply `r`. The adversary returns the `r` with the largest `S_r`.

**Your guarantee.** A strategy succeeds in `q` questions when the largest `S_r` after each question is small enough for the questions left. If every question keeps at most half of the candidates, then after `t` questions at most `⌈|S|/2^t⌉` remain.

**A judge you can build.** The guessing judge keeps an interval. Its reply keeps the larger side:

{{code: ADH-09/adversary.trace.cpp region=adversary}}

This is a test tool. Put your solution against it before you submit. A strategy that passes a fixed-secret test but fails here has been winning by luck.

### Why it works

**In one breath.** The adversary never lies, because some candidate is always consistent with what it said.

**The argument.** At the start `S` holds every possible secret. A reply `r` is chosen from groups `S_r` that partition `S`. At least one group is non-empty, so the largest is non-empty, and the new `S` is `S_r`. Every earlier reply was consistent with every member of the old `S`, and the new reply is consistent with every member of the new one. By induction, some secret always fits the whole conversation.

**Why a strategy must be correct against it.** If your program stops while `S` holds two members with different answers, the judge can declare the one you did not choose. Nothing you printed contradicts that, so you fail.

**Why this gives lower bounds.** If the adversary can keep at least `⌈|S|/2⌉` candidates after every yes-or-no question, then `⌈log₂ |S|⌉` questions are needed to reach one. That is a proof that no strategy is faster, and [[ADH-09.04]] uses it.

### What it costs

The adversary in the test is not the real judge, and it may be weaker or stronger. For number guessing it is exact. For problems with many possible secrets, keeping all of `S` is too slow. Then write a smaller judge that keeps a summary, such as an interval, a set of counts or a graph.

### Example problem E1: the keyholder

> **Problem (interactive).** There are `n` people. A **keyholder** is known by every other person and knows nobody. At most one can exist. You may ask `? a b`, and the reply is `yes` if person `a` knows person `b`, else `no`. Report the keyholder, or `-1`, using at most `3(n - 1)` questions. `1 ≤ n ≤ 1000`. The judge is adaptive.

**The naive plan** asks every ordered pair: `n(n - 1)` questions, almost a million for `n = 1000`. The limit is 2997.

**The observation.** One question about `a` and `b` always removes one of the two, whatever the reply. If `a` knows `b`, then `a` is not the keyholder, because a keyholder knows nobody. If `a` does not know `b`, then `b` is not, because everyone knows a keyholder. So an adaptive judge has no way to waste a question. Keep one candidate, challenge it with each other person, and it survives only as the sole possible keyholder.

{{trace: ADH-09/keyholder.trace.md}}

{{code: ADH-09/keyholder.teach.cpp region=solve}}

**Why the second phase is needed.** Surviving the eliminations only proves that no one else can be the keyholder. It says nothing about whether the survivor is one. The second phase asks the candidate about everyone and everyone about the candidate, `2(n - 1)` questions. Together with `n - 1` that makes `3(n - 1)`.

**The contest version:**

{{code: ADH-09/keyholder.contest.cpp region=snippet}}

The stress test compared both against a program that reads the whole relation. The random inputs planted a keyholder in two thirds of the cases, and then spoiled one relation in half of those.

### Example problem E2: the largest must be beaten by everyone else

> **Problem.** `n` distinct values are hidden. You may ask which of two is larger. Prove that every strategy needs at least `n - 1` questions to name the largest, even if the judge is kind.

**The argument.** Each comparison declares one loser. An element that has never lost could still be the largest: the judge can set it above everything, without changing any reply. So the program may stop only when at most one element is unbeaten. Each question creates at most one new loser. There must be `n - 1` losers, so `n - 1` questions are needed. The knockout of [[ADH-09.01]] uses exactly that many, so it is optimal.

**What this adds.** The count of `n` possible answers gives only `log₂ n` questions. This argument about losers gives a far stronger bound. [[ADH-09.04]] states two more results of the same family.

### When the judge sees your randomness

> [!booknote]
> CP4 Book 2 (section 9.31) describes an interactive game in which a hidden prize sits behind one of three doors and the host opens doors. It advises randomising your first choice, so that a host who knows your habit cannot exploit it. That advice is about your *private* choice before the host commits. The host cannot react to a choice it has not seen.

The difference is timing. If you pick a door at random and tell nobody until after the prize is placed, the host cannot plan around you. If the judge is allowed to decide after your question, randomness on your side only spreads out the worst case. The table above showed it: 20 questions on average against the adaptive judge, against 10 for halving.

**How to read a statement.** Look for words like "the interactor is adaptive", "the jury may change the hidden permutation" or "the answer is not fixed in advance". If you see them, never rely on a guess being right by chance. If the statement says nothing, many judges are fixed, but your strategy is safer if it works anyway.

### Testing against a hostile judge

A hostile local judge is a few lines of code and it saves submissions. Start with the one above for number guessing. For other problems, ask two questions. What is the set of candidates? Which reply keeps the most of them? If the set is huge, keep a representation that can count quickly. A permutation problem may keep a constraint graph. A grid problem may keep an array of allowed cells.

Then test three things. Does the program always finish within the limit? Is the answer the only remaining candidate? Did it ever ask a question whose answer it could already deduce? The third check finds wasted questions.

### Where the picture breaks

> [!picture] Where the magician story stops
> | The story says | What is true |
> |---|---|
> | the magician wants you to fail | a real judge follows a fixed program that may not be optimal against you |
> | he can choose any card | only cards consistent with all earlier replies |
> | he reacts to you | some judges are fixed, and then halving is still correct |
> | you can watch his face | you only see the reply |

Where the picture breaks is in the limits of the real judge. A judge may follow a simple rule, and a weak strategy may pass by luck. Design against the strongest judge anyway, because you cannot know which one you face.

### Mistakes and misconceptions

> [!watch] Guessing the answer early
> The numbers 1 to 20 are left, and you ask "is it 17?". A hostile judge says no, and 19 candidates remain. The question "is it at most 10?" would have left 10. The judge has not chosen the secret yet, so luck does not exist. Halve the set, and guess only when one candidate remains.

> [!watch] Always asking the smallest candidate
> Against an adaptive judge on 20 numbers, asking the lowest number left takes 20 questions. Halving takes 5.

> [!watch] Stopping with two candidates of different answers
> The secret is 4 or 5, and you must say whether it is even. You say "even", and the judge declares that it was 5. Both were still possible, and it picks the one that hurts you. Stop only when **all** remaining candidates give the same answer. The secret itself may stay open.

> [!watch] Skipping the final check
> With two people and no one knowing anyone, the elimination keeps person 1. Person 1 is not a keyholder, because person 2 does not know person 1. The second phase catches this.

> [!watch] Testing only with fixed random secrets
> A strategy with a few bad inputs can pass thousands of random tests. An adversary finds the bad input at once, if one exists.

> [!watch] Expecting help from random questions
> A random first guess protects you if the secret number was fixed before: no test can be prepared against you. An adaptive judge decides **after** your question and always keeps the larger part. Then chance gains nothing, and an unlucky guess loses. Look for "the interactor is adaptive" in the statement.

> [!watch] Building a judge that contradicts itself
> A test judge that changes the secret without checking earlier replies reports failures that are not yours. Keep `S` and never let a reply empty it.

### Check yourself

**1. The secret is between 1 and 100 and the judge is adaptive. You ask 30. Which side does it keep?**

<details class="answer">
<summary>Answer</summary>

"Higher": it keeps 31 to 100, which is 70 numbers against 29.

</details>

**2. What is the fewest questions that always finds a number from 1 to 100 with replies lower, higher or correct?**

<details class="answer">
<summary>Answer</summary>

Seven: `floor(log₂ 100) + 1`. With six questions, only 63 numbers can be told apart.

</details>

**3. Why does each question remove one person in the keyholder search?**

<details class="answer">
<summary>Answer</summary>

`yes` to "does a know b" rules out `a`, and `no` rules out `b`.

</details>

**4. How many questions does the keyholder program use for 1000 people, at most?**

<details class="answer">
<summary>Answer</summary>

At most 2997: three questions for each of the other 999 people.

</details>

**5. A judge must stay consistent. Can it say** `yes` **to "is it 7?" after saying "higher than 10"?**

<details class="answer">
<summary>Answer</summary>

No. No number is 7 and also larger than 10, so no candidate would be left.

</details>

**6. Why is a comparison strategy for the maximum never below** `n - 1` **questions?**

<details class="answer">
<summary>Answer</summary>

Every element except the largest must lose at least once, and one question makes one loser.

</details>

**7. A statement says the interactor is not adaptive. May you use a random pivot?**

<details class="answer">
<summary>Answer</summary>

Yes, if the expected number of questions is well within the limit and a bad run is very unlikely. Compute that probability before you rely on it.

</details>

### Variants and extensions

- **Judges that may lie a few times.** Some problems allow one false reply. Then keep, for each candidate, how many replies it would make false.
- **Game-like interaction.** The judge is an opponent, and you must respond to its moves. Then you need a winning strategy, not a search.
- **Lower bound proofs.** Adversaries also prove lower bounds, as in [[ADH-09.04]].

### What to practise next

- Write the hostile judge for a secret permutation of 4 items where each question compares two items. How many permutations remain after three questions?
- Take a program of yours from [[ADH-05.04]] and run it against an adaptive judge.

### Quick recap

- Adaptive means the secret is chosen to fit your questions.
- Each question is worth only its worst reply.
- Keep the candidates and answer only when one answer remains.
- Test with a hostile judge.
- Randomness helps only against a choice made before it.
