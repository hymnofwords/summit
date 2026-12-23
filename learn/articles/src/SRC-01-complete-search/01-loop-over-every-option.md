---
id: SRC-01.01
title: "Loop over every option"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["loop over every option", "complete search", "brute force", "generate and test", "try every candidate", "keep the best so far", "count the valid ones", "turn the problem around", "early exit", "what is a candidate", "simplest correct solution that is fast enough", "exhaustive search"]
---

### When you cannot see the clever idea

Some problems have a neat formula or a clever trick, and finding it can take an hour. Others have a much plainer route: list every possible answer, check each one, and keep the best. This is called **complete search**, or **brute force**, or *generate and test*. The idea is so simple that beginners sometimes feel it is cheating. It is not. It is the first tool to reach for, because it has one property that cleverer methods rarely have: **if the code is right, the answer is right**.

A handbook on competitive programming puts it this way: complete search is a general method that can solve almost any problem, because it generates all possible solutions and then picks the best one or counts them (*Competitive Programmer's Handbook*, chapter 5). It is usually easy to write and always gives the correct answer, as long as there is enough time to go through all the candidates. A textbook of contest techniques adds the advice to keep it short and simple, and to code a complete search first when the numbers are small enough, which leaves more contest time for the problems that really need a new idea (*Competitive Programming 4*, section 3.2).

This section is about the plain loop: what to put in it, how to keep the best answer, and how to choose what a "candidate" is. The next section ([[SRC-01.02]]) teaches the other half of the skill, which is knowing *before you code* whether the search will finish in time.

> [!picture]
> **Everyday picture: the tasting tray.** You are choosing a flavour for the party. The shop gives you a tray with a spoonful of every flavour. You taste them one by one in order, and after each one you ask: *is this better than the best so far?* If yes, you remember it. When the tray is empty, you know the best flavour, and you know it for certain, because you did not skip any. The only cost is the time it takes to taste them all.
>
> | At the tray | In the program |
> |---|---|
> | the tray of spoonfuls | the list of **candidates** |
> | tasting one | **testing** one candidate: is it valid, and what is its score |
> | the score you give it | the value to **maximise** or **minimise** |
> | "best so far" in your head | a variable `best`, updated with `max` or `min` |
> | skipping a spoonful | a missed candidate: the answer may be wrong |
> | the time to taste them all | the **running time**: candidates times the cost of one test |

![A tray of six tastes with scores 5, 8, 3, 9, 6 and 7. A running line shows the best so far growing from 5 to 8 to 9. The flavour with score 9 is highlighted.](img/tasting.svg)

### The idea in plain words

A complete search has four small parts. Name them before you write any code, and the code mostly writes itself.

1. **Candidates.** What can vary? A number in a range, a pair of positions, a subset of items, an order of visits. A candidate is one complete possible answer.
2. **Test.** Is this candidate allowed? (The problem's rules decide.)
3. **Score.** If the question is "what is the best", the value of the candidate. If the question is "how many", the score is *1 if valid*.
4. **Keep.** `best = max(best, score)`, or `count += 1`, or `return candidate` for "does any exist".

There are four common *questions* a search can answer. They differ only in the last step.

| Question | What you keep | Typical start value |
|---|---|---|
| **Does any candidate work?** | stop at the first valid one | `false` |
| **How many candidates work?** | a counter | `0` |
| **What is the best value?** | `max` or `min` of the scores | a very small or very large number |
| **List them all** | a vector of valid candidates | empty |

Think about two searches. In one, no candidate works. In the other, the best valid score is `0`. If both return `0`, how will the caller tell them apart? You can keep a `found` flag, or reserve a value that no valid answer can take.

### The precise version

The shape of every complete search fits in a short function. It takes a list of candidates, a test and a score, and returns the best score, or a marker for "none":

{{code: SRC-01/snippets.cpp region=search-template}}

The `continue` skips invalid candidates. Here `LLONG_MIN` means *nothing found*, so every valid score must be larger. If `LLONG_MIN` is itself allowed, keep a separate flag. Set `best` on the first valid candidate and compare scores after that.

**Cost.** If there are `C` candidates and one test costs `T` steps, the search costs `C × T`. Everything in this article is about making `C` small enough, and about writing the loop so that `T` is small.

### Example 1 · Turning a problem around

Some problems are easy in one direction and hard in the other. A digital clock shows `HH:MM` in the 24-hour format, using seven-segment digits. Each digit lights a known number of segments: the digit 0 lights 6, the digit 1 lights 2, and so on. **Given the total number of lit segments, print the earliest time of the day that shows exactly that many.**

Going from a time to its segment count is a four-term sum. Going back, from a count to a time, has no formula. But there are only `24 × 60 = 1440` times in a day. Try every one, in order, and print the first that matches:

{{code: SRC-01/clock.cpp region=segments}}

{{code: SRC-01/clock.cpp region=earliest}}

Because the loops go through the hours and minutes in increasing order, the *first* match is the earliest, and the function can return at once. The last column of the table below counts how many of the 1440 times show each total, and the program also shows that a total of 28 or more has no time at all, which is the `"none"` case:

{{trace: SRC-01/clock.trace.md}}

Look at what happened to the problem. A task that seemed to need a clever inversion became 1440 cheap calls to a function that is easy to write and easy to check by hand. This **turn-it-around** move is the most common use of complete search: if you can compute the answer from the *input to the problem* in one direction, try all inputs and look for the one that gives the required answer.

### Example 2 · Stop at the first valid candidate

When the question is "does any candidate work", there is no need to look further after the first one that does. In a function, `return` does it:

{{code: SRC-01/snippets.cpp region=early-exit}}

The function checks pairs of positions `i < j` and returns `true` the moment one pair adds to the target. If no pair does, it falls through to `false`. This saves time on average, but **not in the worst case**: the case that matters for the time limit is the one where no pair exists, and then every pair is tried. Always judge the speed by the worst case.

Inside nested loops, `return` is the cleanest way out. A `break` leaves only the innermost loop, and a flag variable is easy to forget to check. Putting the search in its own function, as above, makes an early exit a one-word change.

### Example 3 · Choosing what a candidate is

The same problem can be searched with different *kinds* of candidate, and the kind decides the cost. Here are five common kinds. Each gets its own section later in this article.

| The candidate is | Example question | How many | Section |
|---|---|---|---|
| a **value in a range** | the smallest `x` with a property | the size of the range | this section |
| a **pair** of positions | do two numbers add to `T` | about `n²/2` | [[SRC-01.03]] |
| a **triple** of positions | how many triples form a triangle | about `n³/6` | [[SRC-01.03]] |
| a **subset** of items | which items fit in the bag | `2ⁿ` | [[SRC-01.04]] |
| an **order** of items | the shortest visiting order | `n!` | [[SRC-01.05]] |
| a **parameter** that fixes the rest | the best price or position | the size of the parameter's range | [[SRC-01.06]] |

When you read a problem, ask: *what is the smallest object that, once chosen, settles the answer?* That object is the candidate. A pair of positions is smaller than a subset, and a parameter is often smaller still. The smaller the candidate object, the fewer candidates, and the faster the search.

> [!why]
> **Why complete search is always correct and why that matters.** A clever method rests on an argument: a formula, a greedy rule, an exchange proof. If the argument has a gap, the program fails on some input that you did not think of. A complete search rests on nothing except the two promises that it looks at every candidate and that the test is written correctly. Both can be checked by looking at the code. That is why a complete search is a fine *first* solution, and why it is later used as the judge of the clever solutions ([[SRC-01.07]]). A textbook footnote makes the practical point: a good problem setter writes a heavily optimised complete search, and then sets inputs large enough that it still fails the time limit. So a complete search is never wrong, only sometimes too slow.

### What it costs

The cost is `candidates × cost of one test`, and you should know both numbers before you write the loop. A loop over `1440` times with a test that takes 4 steps is under 6,000 steps. A loop over all subsets of 20 items with a test that takes 20 steps is about 20 million steps. Both are fast. A loop over all orders of 12 items is 479 million orders, and each test costs more than one step, which is too slow.

The rule of thumb from [[CPX-01.03]] is about 10⁸ simple steps per second. The next section turns that rule into a routine.

The memory cost is usually small, since a search looks at one candidate at a time and does not store the others. The exception is the "list them all" question, where the output itself can be huge.

### Where the picture breaks

The tasting tray is a good picture of the idea, and it hides four points:

- **A tray has a few dozen spoons.** A search can have millions or billions of candidates. The picture suggests that "try everything" is always possible.
- **You taste in your head.** A program must *generate* the candidates, and the order and the method (loops, recursion, bitmasks) are the hard part of later sections.
- **Taste is one number.** Real tests can have several conditions, and a candidate may be rejected before it is scored.
- **A tray has no duplicates.** In a search over pairs or orders, the same group can be generated twice if the loops are careless ([[SRC-01.03]]).

### Common mistakes

> [!watch]
> **A start value that is also a valid score.** Symptom: the answer is `0` when no candidate works, or the minimum comes out as the start value. Cause: `best = 0` for a minimisation with all-positive scores. Fix: start with an infinity-like value (`LLONG_MAX` for `min`, `LLONG_MIN` for `max`) or track a `found` flag.

> [!watch]
> **Missing candidates at the ends of the range.** Symptom: the answer is wrong only for the smallest or the largest case. Cause: `<` against `<=` in the loop bound. Fix: write the first and last candidate on paper and check the loop reaches both.

> [!watch]
> **Updating** `best` **outside the test.** Symptom: invalid candidates leak into the answer. Cause: `best = max(best, score)` placed before the `if (valid)`. Fix: the update belongs in the branch where the test passed.

> [!watch]
> **Counting a candidate twice.** Symptom: the count is exactly double, or six times, what you expected. Cause: loops that visit each group in every order. Fix: decide whether a candidate is ordered or unordered, and write the loop bounds to match ([[SRC-01.03]]).

> [!watch]
> **Trusting the speed of the average case.** Symptom: it passes the samples and fails the largest test with *Time limit exceeded*. Cause: an early exit that helps only when the answer exists. Fix: estimate the cost for the worst input, where the search runs to the end.

> [!watch]
> **Looking for a clever idea first.** Symptom: twenty minutes spent on a formula for a problem with `n = 12`. Cause: believing that brute force is not allowed. Fix: count the candidates. If the search fits the budget, write it. The book rule is to code the simplest correct solution that is fast enough, even if you see a faster one.

> [!watch]
> **Answering inside the loop.** Symptom: the output is `NO NO NO YES`. Cause: `else cout << "NO"` stands in the loop, so every failing candidate prints something. Fix: one failing candidate proves nothing. Print `NO` only after the loop, when **all** have failed.

### Check yourself

1. **Q1:** What are the four parts of a complete search?

<details class="answer">
<summary>Show answer</summary>

Candidates, a test, a score, and a way to keep the result: a maximum or minimum, a counter, an early return, or a list.

</details>

2. **Q2:** Why does the clock program return at the first matching time?

<details class="answer">
<summary>Show answer</summary>

The outer loop visits the hours in increasing order and the inner loop visits the minutes in increasing order. By the time a match appears, every earlier time has failed. That ordering justifies returning immediately. Enumerating minutes first would not give the same guarantee.

</details>

3. **Q3:** You want the minimum of scores that are all at least 1. Is `best = 0` a safe start?

<details class="answer">
<summary>Show answer</summary>

No. `0` is smaller than every real score, so `min` never replaces it, and the answer stays `0`. Start from a very large value such as `LLONG_MAX`, or use a flag.

</details>

4. **Q4:** A search has 3 million candidates and each test takes 50 steps. Roughly how many steps is that, and does it fit one second?

<details class="answer">
<summary>Show answer</summary>

`3·10⁶ × 50 = 1.5·10⁸` steps. That is a little over the 10⁸ rule of thumb, so it is borderline. Look for a cheaper test or fewer candidates.

</details>

5. **Q5:** Why can a search with an early `return` still be slow?

<details class="answer">
<summary>Show answer</summary>

The early exit only saves time when a valid candidate exists. When none exists, every candidate is tried, and that worst case sets the running time.

</details>

6. **Q6:** How many candidates does the search for the clock time have, and is a cleverer method needed?

<details class="answer">
<summary>Answer</summary>

`24 · 60 = 1440` times. Each test adds four small numbers. That is a few thousand steps, so nothing cleverer is needed.

</details>

### Variants and extensions

- **Search with a bound.** If the candidate can be any positive integer, find an upper limit from the statement or from a short argument first.
- **Two answers at once.** Keep the best score and the candidate that gave it, for example the best price and the earliest price that reaches it.
- **Ties.** Decide whether the first, the last or the smallest best candidate is wanted, and let the order of the loop and the strictness of the comparison (`>` against `>=`) match.
- **Searching a sorted order.** If the candidates come in increasing order and the test is monotone, a binary search replaces the loop (a later article).
- **Pruning.** Skipping candidates that cannot possibly be valid, as soon as you know it. This turns generate-and-test into backtracking ([[SRC-01.04]], [[SRC-01.06]]).
- **Random inputs for checking.** A complete search on small random inputs is the standard way to test a faster solution ([[SRC-01.07]]).

### What to practise next

- **Drill 1:** write the clock search with a different rule, for example *the latest time with exactly `S` segments*, and see what changes in the loop.
- **Drill 2:** take three old problems with small limits, name the candidate, the test and the score of each, and write the loop without any trick.
- **Drill 3:** for each solution you write this week, note the worst-case number of candidates before you submit.

### Quick recap

- Complete search tries every candidate, tests it, and keeps the best or counts the valid ones.
- Check that the loop visits every candidate and tests exactly the stated rules. Budget for the case where the last candidate is the first one that works.
- Name the four parts first: candidates, test, score, keep.
- Choose a safe start value for `best`, and update it only for valid candidates.
- Turn the problem around when the forward direction is easy: try all inputs and compare.
- Use the simplest correct solution that is fast enough, and judge speed by the worst case.
