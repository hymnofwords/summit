---
id: ADH-01.05
title: "Phase 3: check the idea, then code it"
level: L2
hard: false
prereqs: [LNG-10]
cues: ["is my greedy correct", "find a counterexample", "my idea passes the samples but fails", "Wrong Answer on test 2", "how to test an idea before coding", "prove or disprove", "brute force to check", "say the idea in one sentence", "will it be fast enough", "idea bug or code bug"]
---
> [!story] The rule that sounded right
> A post office sells stamps worth 1, 7 and 10. You must stick the fewest stamps that add up to a given amount. A rule comes to mind at once: always take the biggest stamp that still fits. For 18 it gives 10 + 7 + 1, three stamps, which is right. For 20 it gives 10 + 10, right again. You code it and submit.
>
> It fails. For 14 the rule gives 10 + 1 + 1 + 1 + 1, five stamps, while 7 + 7 needs only two. A five-minute check before coding would have found that. This section is about that check: saying why an idea works, attacking it on purpose, and only then writing code, carefully.

### The picture: a hired lock-picker

> [!picture] Paying someone to break your lock
> A company designs a new lock. Before selling it, they hire a skilled lock-picker and say: "Try to open it without the key." The picker does not try randomly. They go for the weak spots: the cheapest part, the strange angle, the lock left half-turned. If they open it **once**, the design is broken, however many other attempts failed. If they fail for a long time, the company is more confident, but never completely sure: a better picker might succeed.
>
> | The lock and the picker | Your idea and the check |
> |---|---|
> | The lock design | Your idea for the solution |
> | The designer's explanation of why it is safe | Your one-sentence reason why the idea is correct |
> | The hired lock-picker | You, switching sides to attack your own idea |
> | Going for weak spots | Trying tiny inputs, ties and extreme values |
> | One successful opening | One **counterexample**: enough to sink the idea |
> | A long time without opening it | Many passed tests: more confidence, not proof |
> | Showing the designer how it was opened | A small counterexample you can check by hand |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

Before you code an idea, do two things. First, say it in one sentence, and say **why** it is right in one more. Second, switch sides and try to break it. Look for one input where the idea gives the wrong answer. If you find one, you saved a wrong submission and you learned what the idea misses. If you cannot find one, code it, checking each part as you write.

Skiena puts the difference sharply. An **algorithm** always gives the right answer. A **heuristic** is a rule that often gives a good answer but carries no promise. "Take the biggest stamp" is a heuristic for the stamps 1, 7 and 10. Your job in this phase is to find out which one you have.

### A tiny example by hand

Idea: "The largest product of two numbers in an array is the product of the two largest numbers." Why it seems right: bigger numbers give bigger products.

Now attack it. Where could it break? Products of two negative numbers are positive, so negatives are a weak spot. Try the smallest array with negatives: −1, −1, 0. The two largest are 0 and −1, with product 0. But (−1) · (−1) = 1 is bigger. Three numbers, checkable by hand, and the idea is dead. The fix is now plain too: also try the two smallest numbers.

![Minus one twice and zero on a number line](img/counterexample.svg)

### The precise version: checking an idea

1. **Write the idea in one sentence.** If it takes a paragraph, it is not clear yet.
2. **Write the reason in one sentence.** If you cannot, mark the idea as a guess. Guesses can be right, but they need more testing.
3. **Estimate the cost.** How many steps for the largest input? Compare with roughly 10^8 simple steps per second.
4. **Hunt for a counterexample.** Use these moves:
   - **think small**: the smallest inputs where the idea has a real choice to make;
   - **think exhaustively**: list every possible input of a tiny size, not a few;
   - **hunt the weakness**: if the rule is "take the biggest", ask when the biggest is a bad choice;
   - **go for a tie**: make everything equal, so the rule has nothing to decide by;
   - **seek extremes**: negatives, zeros, the largest values, huge and tiny together.
5. **Let a brute force try every small input** and compare with the idea. A computer can check thousands of tiny cases in a second.
6. **If you find a counterexample, shrink it** until every part matters. A good counterexample is **checkable** (you can compute both answers by hand) and **simple** (nothing extra).
7. **If you find none, believe the idea more, not completely.** Then code it.
8. **Code from the plan, one piece at a time.** Compile with warnings on. Test the samples, your small cases and the extremes.
9. **On a wrong answer, ask: is the idea wrong, or the code?** Run your program against the brute force on small inputs. A difference on a tiny input usually shows which.

> [!booknote] Checking ideas in the books
> Skiena opens his book with two reasonable-looking rules for a robot's tour, both broken by small inputs, then two rules for choosing films to star in, also broken, and lists the counterexample-hunting moves used here: think small, think exhaustively, hunt for the weakness, go for a tie, seek extremes [[book:ADM:22|(pp. 5–15)]]. Pólya's entry "Examine your guess" warns against both trusting and ignoring a guess, with the story of a Mr Jones whose unchecked suspicion hardened into belief; his entry on signs of progress explains why passing a test makes a guess more believable without proving it [[book:POLYA:part3.html|(Part III)]]. Bentley estimates two doomed approaches before choosing a third: all orderings of a 22-letter word would take decades, and all pairs of 230,000 words about 15 hours [[book:PEARLS:28|(pp. 15–16)]]. Sannemo notes that in a contest an unproved idea may be worth testing, but then a wrong idea and a buggy program become hard to tell apart [[book:PAPS:20|(p. 8)]].

### Why one counterexample is enough, and passing tests is not

> [!why] Why can one input sink an idea that passed a thousand?
> An idea claims to be right for **every** input. One input where it fails shows the claim is false. Nothing can repair that except changing the idea.
>
> Passing tests is weaker. If the idea is right, it passes every test. So passing tests is what you expect from a right idea, and it makes the idea more believable. But a wrong idea can also pass all your tests, if your tests never visit the inputs where it fails. Pólya called this kind of reasoning **heuristic**: useful for deciding what to try, never a proof. This is why the hunt goes to weak spots on purpose instead of testing random inputs.

A real proof is the only full guarantee, and MTH-02 (Proof basics) teaches how to write one. In a contest you often settle for a strong reason plus a brute-force check on all small inputs. Know which one you have.

### Example: stamps of 1, 7 and 10

A program compared the "biggest stamp first" rule with the true fewest number of stamps, found by trying every combination, for every amount from 1 to 20:

{{trace: ADH-01/check-stamps.trace.md}}

The first failure is at 14, and the next two amounts fail too. Look at what made the hunt easy: it was **exhaustive** (every amount in order) and **small** (amounts up to 20). It also shows the weakness: taking a 10 can leave a remainder that the 7 cannot use. The counterexample 14 = 7 + 7 is checkable by hand and has nothing extra in it.

The rule is not always wrong. For ordinary coins like 1, 2, 5 and 10 it works. That is the danger: a rule can be right for some inputs and wrong for others, and only a check tells you which case you are in.

### Example: the two biggest numbers

**The problem.** Given n (2 ≤ n ≤ 2·10^5) and numbers with |aᵢ| ≤ 10^9, print the largest product aᵢ · aⱼ for two different positions.

The tiny example above already broke the first idea by hand. Here is how a program would hunt for it, by thinking exhaustively: it tried **every** array of length 2 to 4 with values from −3 to 3 and compared the rule with all pairs:

{{trace: ADH-01/check-product.trace.md}}

The rule fails on 1,218 of the 2,793 arrays. The first failure found was −3, −3, −2. The one with the smallest numbers is −1, −1, 0, the same counterexample found by hand.

The counterexample also tells you the fix. The largest product comes either from the two largest numbers or from the two smallest (two negatives multiply to a positive). The corrected idea in one sentence: "Sort, and take the larger of the two largest numbers' product and the two smallest numbers' product." The reason: any other pair is beaten by one of these two, because a positive product is largest when both numbers are far from zero on the same side.

{{code: ADH-01/product.teach.cpp region=product}}

A stress run against the all-pairs brute force passed 1,000 random tests and seven hand-made ones, including extremes such as four numbers of size 10^9 with mixed signs, whose products reach 10^18.

### Example: estimating before coding

The third check is the cost. A program computed how long common brute forces take at about 10^8 simple steps per second:

{{trace: ADH-01/check-estimate.trace.md}}

Trying all orders is fine for 10 items, borderline for 12, and hopeless from about 15 on. All pairs is fine for 5,000 items and hopeless for 200,000. Doing this estimate takes a minute, and it tells you whether an idea can work **before** you spend twenty minutes coding it. It is the same table as the limits table in [[ADH-01.02]], seen from the other side.

### Carrying out the plan carefully

Once the idea survives, the work becomes careful construction. Pólya says carrying out a plan needs mostly patience, and checking each step.

- **Code from the written plan.** Each line of the plan becomes a few lines of code. If a piece of code does not match a line of the plan, stop and ask which is wrong.
- **Check each step as you go.** Does this loop visit every element once? Does this index start at 0 or 1? Can you **see** that the step is right, or would you need to **prove** it? If you need a proof, that is a "touchy" step: test it specially.
- **Build in small tested parts.** Read the input and print it back. Then compute one piece and print it. Bentley built a program as three tiny pieces, testing each on a small file before joining them.
- **Keep it simple.** A designer is finished, said the writer Saint-Exupéry, when there is nothing left to take away. Simple code has fewer places for bugs.
- **Compile with warnings on.** `-Wall -Wextra` catches unused variables, sign mix-ups and missing returns before the judge does.

When a wrong answer comes anyway, separate the two kinds of bug. Skiena advises finding out whether your weak spot is the **algorithm** or the **boundary cases**. Run your code and the brute force on many small inputs. If they differ, look at the smallest differing input: an idea bug shows up as a wrong answer even on a clean, tiny case; a code bug often shows up only at an edge such as n = 1 or the last element.

### Where the picture breaks

- **A picker cannot try every way in; you often can.** Lock-picking relies on skill and luck. For tiny inputs you can try **all** of them with a program, which no picker can do with a lock. Use that power.
- **Your idea can break in ways no small input shows.** A lock that holds against a picker at the bench is tested in real use too. Similarly, an idea can be right on every small input and still fail at large sizes: through overflow, or through being too slow. Small-input checks test the logic; the size check and the type check are separate.
- **You switch sides; the company does not.** The designer and the picker are different people with different wishes. You must attack your own idea, which is hard, because you want it to work. A trick: imagine a rival wrote the idea, and you are paid for each counterexample.

### Mistakes and misconceptions

> [!watch] "It passes the samples, so it is correct"
> Samples are chosen to explain the statement, not to break wrong ideas. Many wrong ideas pass them. The samples are a minimum check, not a proof.

> [!watch] Hunting with big messy inputs
> A random array of 50 numbers that breaks your idea teaches you little: you cannot see why it failed, and you cannot check the right answer by hand. Start with the smallest inputs, and shrink every counterexample until each number in it matters.

> [!watch] Random tests that never hit the weak spots
> Drawing from 1 to `10^9` excludes zero and negative numbers entirely. In a short array, equal values are unlikely too. If the input rules allow them, test `[0, 0]`, `[-1, 0, -1]` and an all-equal array. Then generate from a small range such as `[-3, 3]` to make ties common.

> [!watch] A brute force too clever to trust
> The brute force is your judge, so it must be too simple to get wrong: try every pair, every subset, every order. If you make it "smarter", it can share the same mistake as your idea, and then they agree while both are wrong.

> [!watch] Testing only at the end
> Writing the whole program and then testing gives you one big unknown bug. Printing and checking each piece as you build gives you small, local bugs that are easy to find.

> [!watch] Blaming the code when the idea is wrong
> After a wrong answer, it is tempting to stare at the code for typos. Compare with the brute force first. If a tiny clean input already differs, the idea is wrong, and no amount of code polishing will fix it.

> [!watch] Not keeping the failing cases
> You find an input that breaks the program, repair it, and throw the input away. Two changes later the same error is back, and nobody notices. Keep each failing input in a file, and run all of them after every change.

### Check yourself

**1. Find a counterexample.**
Idea: "To make the sum of an array as large as possible by changing exactly one element to 0, change the smallest element." Find an input that breaks it, or explain why it is right.

<details class="answer">
<summary>Answer</summary>

It is right. Changing x to 0 changes the sum by −x, which is largest when x is smallest. If the smallest element is negative, the sum goes up; if every element is positive, it goes down least. A one-sentence reason exists, so this is an algorithm, not a heuristic. Testing −5, 2, 3 (answer 5) and 4, 4 (answer 4) supports it.

</details>

**2. Predict the output.**
What does the fixed product program print for −10, −9, 1, 2?

<details class="answer">
<summary>Answer</summary>

The two largest give 1 · 2 = 2. The two smallest give (−10) · (−9) = 90. The answer is 90. This is one of the hand-made edge cases in the stress test.

</details>

**3. Pick a hunting move.**
A rule says "always pair the tallest remaining person with the shortest remaining person". Which hunting move would you try first, and with what input?

<details class="answer">
<summary>Answer</summary>

Go for a tie: make all heights equal, so "tallest" and "shortest" mean nothing, and see whether the rule still gives a valid answer. Then think small and exhaustively: all orderings of four people with heights like 1, 2, 3, 4, compared with a brute force that tries every pairing.

</details>

**4. Estimate.**
An idea tries all subsets of n items and checks each in n steps. Is it fast enough for n = 20? For n = 30?

<details class="answer">
<summary>Answer</summary>

n = 20: 2^20 · 20 ≈ 2·10^7 steps, a fraction of a second. n = 30: 2^30 · 30 ≈ 3.2·10^10 steps, over five minutes at 10^8 per second. Fine for 20, too slow for 30.

</details>

**5. Explain to a friend.**
Your friend's greedy idea passed 500 random tests against a brute force. Why might it still be wrong?

<details class="answer">
<summary>Answer</summary>

The random tests may never have produced the inputs where it fails, such as ties, zeros or negatives, or a size the generator never reached. Passing tests makes the idea more believable but cannot prove it. A short reason, plus tests aimed at the idea's weak spots, is much stronger.

</details>

**6. What changes if …**
… stamps come in 1, 5 and 10 instead of 1, 7 and 10? Would you expect the greedy rule to fail?

<details class="answer">
<summary>Answer</summary>

With 1, 5 and 10, each stamp value divides the next, and greedy is right for such systems: replacing a group of smaller stamps by a bigger one never costs more stamps. But do not trust that alone: run the same exhaustive table for amounts 1 to 50 and confirm.

</details>

### Variants and next steps

- **After the code is accepted**: look back, check another way, record the lesson: [[ADH-01.06]].
- **Proving an idea correct** (exchange arguments, induction, contradiction): MTH-02 (Proof basics), and greedy proofs in GRD-01.
- **A full brute-force checking set-up** with a generator and a compare script: CON-03 (Debugging and testing) and CON-08 (Stress testing pipeline).
- **Coins in general**, where greedy fails: dynamic programming (DP-01) solves any set of coin values.
