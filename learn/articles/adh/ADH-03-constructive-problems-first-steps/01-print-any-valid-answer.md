---
id: ADH-03.01
title: "Print any valid answer: find one, not all"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["print any valid answer", "any valid answer", "if there are several answers print any", "constructive problem", "construct an example", "special checker", "output any", "print -1 if impossible", "YES then the construction", "build one object", "default candidate then repair", "write a checker", "validate your own output", "answer is not unique", "construct or prove impossible"]
---

### Find one, not all

Most problems you have met so far ask for a **number**: a count, a sum, a minimum. There is exactly one right answer, and your program either prints it or does not.

A **constructive** problem asks for an **object** instead: a list of numbers, a string, a grid, a permutation. The statement says "find a sequence such that …", and then, in the output section, a sentence like this: *"If there are several answers, print any of them."* That sentence changes the job completely. You are not looking for the one right output. You are looking for **one** output out of many that all count as right, and a special program on the judge's side, called a **checker**, decides whether yours qualifies.

This is good news in two ways. First, you are free to choose the answer that is **easiest to build**. Second, you can write a checker of your own, a few lines that test every rule of the statement, and use it to catch mistakes long before you submit.

The skill of this whole article is a way of thinking, not an algorithm:

1. Turn the statement into a **checklist** of rules (this is the checker).
2. Pick the **simplest object** you can imagine, ignoring most of the rules.
3. **Repair** it until every rule holds.
4. When the repair fails, decide whether the object does not exist, and **prove** it, or whether your first guess was too naive.
5. **Test** the builder against a checker on all small inputs.

This section works through all five steps on two small problems and shows the testing loop in full. The next sections add the tools: tables of small cases, spotting a rule, impossibility arguments, and permutation tricks.

> [!picture]
> **Everyday picture: a lock that opens for many different keys.** A lock is built to open when a key has the right cuts. A locksmith can cut a key in many ways, and the lock accepts every one of them. Nobody asks which key you carry, only whether it turns. A constructive problem is the same: the checker is the lock, your output is the key, and you win as soon as any key fits.
>
> | At the lock | In the problem |
> |---|---|
> | the lock | the checker, which tests the rules |
> | a key | your output |
> | the cuts of the key | the details of the object (numbers, letters, cells) |
> | many keys fit | many valid answers exist |
> | "this lock has no key" | the object does not exist: print the impossible marker (usually `-1` or `NO`) |
> | trying a key in the lock yourself | running your own checker before you submit |

![A list of four candidate answers for four different positive numbers adding to 11 is fed to a checker drawn as a lock. The answer 1 2 3 5 is accepted. The answers 1 2 4 4, 1 2 8 and 1 3 2 5 are rejected because a number repeats, only three numbers are given and the order is not increasing.](img/lock.svg)

### The idea in plain words

**Write the rules as a checker first.** Before you think about how to build anything, write a function that takes a candidate and says yes or no. For "four different positive numbers with sum 11" the rules are: exactly four numbers, each at least 1, all different, total 11. Writing it forces you to read the statement precisely, and the finished function is a test for everything that follows.

**Start from the laziest candidate.** Ask: if I ignored the hardest rule, what would the plain first answer be? For "k different positive numbers with sum S", ignore the total, and the laziest answer is `1, 2, 3, …, k`. It passes every rule except the sum. The sum is `k(k + 1)/2`, which is the **smallest total any valid answer can have**.

**Repair by changing as little as possible.** The sum is too small by `S − k(k + 1)/2`. Push the extra onto the **last** number: make it larger. A larger last number is still different from all the others and the order stays increasing, so no other rule breaks. The answer is `1, 2, …, k − 1, S − (k − 1)k/2`.

**Failure means one of two things.** If `S < k(k + 1)/2`, the repair would have to make some number smaller than the laziest candidate allows. That is not a flaw in your method: the smallest possible total is already too big, so **no answer exists**. In that case you print the impossible marker the statement describes. The habit to build is to ask each time the repair fails: *is the object impossible, or only my first guess?* There is a real choice here: either prove impossibility (usually with a one-line bound like the one above), or change the candidate.

**A second example: a string that never repeats locally.** Build a string of length `n` over the first `k` letters where no two neighbours are equal and no letter equals the one two places before it. Equivalently, the string has no palindrome of length 2 or 3 (and so none of any length, since every longer palindrome contains a short one in its middle). The laziest candidate is `abcabcabc…`. Each letter differs from the one before it and the one two before it, so with three letters allowed it passes every rule. With only two letters, the string can only be `a`, `ab` and nothing longer: after `ab`, the next letter must differ from `b` (neighbour) and from `a` (two back), which uses up both letters. That is the proof of impossibility, and it is also the complete characterisation.

**Impossible versus empty.** Many statements say "print `-1` if there is no answer". Print exactly the marker; do not print an empty line or a blank list. Some say "print `YES`, then the object" or `NO`. Check the format of the **first line** before the object.

**Output format counts.** The checker reads your answer with the same strictness as any program. Print numbers separated by spaces, one string per line, and exactly the number of items the statement says. A valid object printed in the wrong layout is a wrong answer.

**A note about this course's practice problems.** On a real judge, a checker accepts any valid answer. The local checker of this course compares text exactly, because it has no way to run a custom rule. So each practice problem asks for **the smallest valid answer in dictionary order**. That makes the answer unique, but you still solve it the same way: build a valid object and repair it, with one extra care, to repair as far to the right as you can.

### The precise version

Writing a number as a sum of different positive numbers, with the laziest candidate and a repair on the last entry:

{{code: ADH-03/any.cpp region=distinct-summands}}

A string with no short palindromes, with the characterisation of the impossible cases:

{{code: ADH-03/any.cpp region=no-palindrome-string}}

Two checkers, one for each problem. They know nothing about how the answer was built:

{{code: ADH-03/any.cpp region=checkers}}

And exhaustive searches that say whether **any** answer exists at all, for small inputs:

{{code: ADH-03/any.cpp region=exists-by-brute}}

{{trace: ADH-03/any.trace.md}}

The first table builds four different positive numbers for several sums: 9 is impossible (the least total is 10), and the others pass the checker. The second table shows the strings for `k = 2` and `k = 3`: with two letters only lengths 1 and 2 work. The next line shows the checker accepting `abca` and rejecting `abab`. The last line reports that, over 356 small inputs, each builder fails exactly when exhaustive search finds no answer, and every answer it builds passes its checker.

### Example 1 · Four different numbers with sum 14

The checklist: four numbers, each at least 1, all different, total 14.

- Laziest candidate: `1 2 3 4`, total 10.
- Missing: `14 − 10 = 4`. Put it all on the last number: `1 2 3 8`.
- Check: four numbers ✓, all at least 1 ✓, all different ✓, `1 + 2 + 3 + 8 = 14` ✓.

Other valid answers exist, such as `1 2 4 7` and `2 3 4 5`. The checker would accept all of them. You only needed one.

Now try `S = 9`. The laziest candidate already totals 10, and every other candidate is larger, since the four smallest possible different positive numbers are `1 2 3 4`. So no answer exists: print the impossible marker. Notice how fast this was. You did not try "all ways to pick four numbers". You argued from the smallest possible case.

### Example 2 · A string with no short palindromes

Build a string of length 7 over the letters `a`, `b`, `c`.

- Laziest candidate: `abcabca`.
- Check each position: `b ≠ a`, `c ≠ b`, `c ≠ a` (two back), `a ≠ c`, `a ≠ b`, and so on. Every letter differs from the previous letter and from the one two before. ✓

With only two letters, try the same for length 3: the string starts `ab` (or `ba`), and the third letter must differ from `b` and from `a`. No letter is left, so the answer does not exist for any length at 3 or above. And since `k = 1` allows only `a`, any `n ≥ 2` is impossible.

Now suppose the problem forces a prefix: the string must start with `ca`. The laziest candidate cannot be used as it stands, but the idea can: continue with the smallest letter that differs from the last two letters. After `ca` the letter must differ from `a` and `c`, so it is `b`; then `c`? It must differ from `b` and `a`, so `c`; so `cabcabc…`. Still a repair, still never stuck for three letters. The statement "with three letters you are never stuck" is the argument behind this one.

### Example 3 · Trust, but test

You wrote the builder for the first problem. How do you know it is right? Do not wait for a failure on the judge. Do this instead, which takes ten minutes and finds almost every bug.

1. Write the checker (done, from the checklist).
2. Write an exhaustive search that answers "does any valid answer exist?" for small inputs. It can be slow: it only has to work for `S ≤ 40` and `k ≤ 8`.
3. Loop over all small inputs. For each, run the builder. If it returns an answer, check it with the checker. If it reports impossible, ask the exhaustive search whether it agrees.

There are two kinds of bug, and the loop separates them. A builder that returns an invalid answer fails the checker. A builder that says "impossible" for an input where the search found an answer has an incorrect impossibility claim. The first bug is easy to see in the output. The second one is invisible in a real judge: your code prints `-1`, the judge says "wrong answer", and you do not know whether the claim or the construction is at fault.

The demo for this section runs exactly this loop over 40 sums and 8 values of `k`, and over strings of length up to 9 with up to 4 letters: 356 inputs in a fraction of a second, with every answer valid and every impossible claim confirmed by search.

> [!why]
> **Why a checker is more reliable than a model answer.** A model answer would only tell you whether you matched one particular output. If two different valid answers exist, a mismatch says nothing. A checker answers the question you actually care about: does your output satisfy every rule? It also generalises. The same checker works on every input size, with no pre-computed answers to maintain. And writing it forces you to list the rules exactly once, so you never build an object while quietly forgetting one of them. Programmers who write a checker early tend to find that half of their bugs were misreadings of the statement, caught at the moment of writing the rules down.

### What it costs

| Task | Time | Memory |
|---|---|---|
| build `k` different numbers with sum `S` | `O(k)` | `O(k)` |
| build a string of length `n` with no short palindromes | `O(n)` | `O(n)` |
| a checker for either | `O(size of the answer)` | `O(1)` extra |
| exhaustive existence search (tests only) | exponential, small inputs only | `O(depth)` |

The cost of a construction is usually the size of the output. The check costs the same again. If an answer has `2·10^5` numbers, printing and checking take a fraction of a second, so the time limit is rarely the issue. The hard part is the **idea**.

### Where the picture breaks

- **A lock has a fixed shape.** A real lock accepts only keys with certain cuts, and a checker accepts any object satisfying the **statement**. If you misread the rules, your key fits your idea of the lock, not the real one.
- **You can see the lock's inside.** On the judge you cannot. A real checker may be stricter than you expect, for example about trailing spaces, a missing count, or an unexpected order. Read the output section twice.
- **Keys do not tell you why they fail.** The judge only says wrong answer. Your own checker should say which rule failed, with the failing position. That one habit saves most of the debugging time.
- **A lock may have no key.** The picture does not show this case. Whenever the statement allows an impossible marker, expect tests where nothing fits, and prove it in a line before you print it.
- **Many keys is not the same as easy.** Some constructive problems have only a handful of valid answers, and then "find any" is as hard as "find the only one".

### Common mistakes

> [!watch]
> **Skipping the checker.** Symptom: wrong answer on test 2 with no idea which rule broke. Cause: the rules were never written down in one place. Fix: write the checker first, and run it on your own output for small inputs.

> [!watch]
> **Printing the object when the answer is impossible.** Symptom: wrong answer on tests where no object exists. Cause: the builder returns whatever it has, even when a rule fails. Fix: test the rules before printing, or return an explicit failure and print the marker.

> [!watch]
> **Claiming impossible without a reason.** Symptom: `-1` printed where an answer exists. Cause: the first idea failed, and the failure was read as impossibility. Fix: give a one-line bound or counting argument, and confirm it with a brute-force search on small inputs.

> [!watch]
> **Putting the extra on the wrong number.** Symptom: two equal numbers, or a list out of order. Cause: the surplus went to a middle number, which now collides with a neighbour. Fix: put it on the largest, where nothing can collide.

> [!watch]
> **Using** `int` **for the surplus.** Symptom: wrong results for large sums. Cause: `k(k + 1)/2` and `S` can pass `2^31`. Fix: use `long long` for every total and bound.

> [!watch]
> **Breaking the output format.** Symptom: wrong answer although your object is valid. Cause: a missing `YES`, a wrong count line, an extra blank line. Fix: print to the letter what the statement says, and run the samples.

> [!watch] **Building an answer for a different limit.** Symptom: your numbers have the right sum, but one is larger than allowed. Cause: the surplus went to the last number, and the statement also said "each at most `m`". Fix: write all conditions as a list, and let the checker test **each** of them, the small ones too.


### Check yourself

1. **Q1:** Build five different positive numbers with sum 20.

<details class="answer">
<summary>Show answer</summary>

The laziest candidate `1 2 3 4 5` totals 15. The missing 5 goes on the last number: `1 2 3 4 10`. Check: `1 + 2 + 3 + 4 + 10 = 20`, all different ✓.

</details>

2. **Q2:** For `k = 6`, what is the smallest sum that has an answer?

<details class="answer">
<summary>Show answer</summary>

The minimum is 21. Sort any six distinct positive integers. The smallest must be at least 1, the second at least 2, and so on through 6. Adding these bounds gives 21, and choosing exactly `1, 2, 3, 4, 5, 6` attains it.

</details>

3. **Q3:** Is `abcbc` a valid string for "no letter equals the one before it or the one two before it"?

<details class="answer">
<summary>Show answer</summary>

No. The third letter `c` and the fifth letter `c` are two places apart. (Also `b` at position 4 equals `b` at position 2.) The checker rejects it at position 4.

</details>

4. **Q4:** Why must a string of length 3 over two letters fail?

<details class="answer">
<summary>Show answer</summary>

The first two letters must differ, say `ab`. The third must differ from `b` (neighbour) and from `a` (two back). Both letters are used up, so no letter is left.

</details>

5. **Q5:** Your builder prints `-1` for `S = 9`, `k = 4`. How would you be sure?

<details class="answer">
<summary>Show answer</summary>

The four smallest different positive numbers are `1 2 3 4`, with total 10. Any other choice has a larger total, so 9 cannot be reached. A brute-force search over all quadruples up to 9 agrees.

</details>

6. **Q6:** Your answer differs from the sample output, but the statement says "print any". How do you decide whether you are right?

<details class="answer">
<summary>Answer</summary>

With a checker: it reads your output and tests every condition of the statement. A comparison with the sample text says nothing here. If all conditions hold, the answer is right.

</details>

### Variants and extensions

- **Bounded values.** Add an upper limit `M` on every number. Raise the numbers from the right, each as high as the limit allows, and the repair still works as long as the total is not too big ([[ADH-03.03]]).
- **Lexicographically smallest.** To get a unique answer, repair as far to the right as possible, so the left-hand part stays as small as it can ([[ADH-03.05]]).
- **Other lazy candidates.** For permutations the laziest candidate is the identity, for strings it is a repeating block, for grids a pattern of stripes.
- **Checkers in contests.** Stress testing with your own checker is part of the usual routine ([[CON-03.07]]).
- **Harder constructive sets.** The later constructive articles reuse the same five steps on harder objects ([[ADH-04]]).
- **Proofs of impossibility.** A bound or counting argument is the usual tool; the full toolbox is in [[ADH-03.04]].

### What to practise next

- **Drill 1:** by hand, write the checklist for "four numbers, all odd, all different, total 24" and decide whether an answer exists.
- **Drill 2:** write the checker and the builder for different positive numbers, and run the loop over every sum up to 60 and every `k` up to 9 ([[CON-03.07]]).
- **Drill 3:** do the same for the no-short-palindrome string, with a forced prefix of your choice.

### Quick recap

- A constructive problem asks for an object, and a checker accepts any valid one.
- Write the rules as a checker first. It is also your best test.
- Start from the laziest candidate, then repair it by changing as little as possible.
- When the repair fails, decide: impossible (prove it) or only your first guess (change it).
- Put the surplus on the end where it cannot collide, here the last and largest number.
- Test the builder against a checker and an exhaustive search on all small inputs.
- Print exactly the format and the impossible marker the statement asks for.
