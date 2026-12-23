---
id: CON-03.06
title: "Hand-made edge cases"
level: L1
hard: false
prereqs: [CON-03.01]
cues: ["edge cases", "hand-made tests", "own test cases", "corner cases", "minimum and maximum input", "all equal", "n equals 1", "extreme values", "test twice in one run", "reset between tests", "expected output by hand", "large test of simple structure", "test the sample is not enough"]
---

### Four solutions, one sample, no failures

Take a plain problem: print the **second largest distinct value** of a list, or `none` if there are fewer than two distinct values. The sample is `3 1 4 1 5` and the answer is `4`.

Four programmers write four solutions. All four print `4` on the sample. All four are wrong. Each has a different bug, and the sample cannot tell the programs apart from a correct one. The only way to find the bugs is to try inputs the sample does not contain. That is what a hand-made edge case does: it asks the program a question that the author of the sample did not.

[[LNG-06.07]] showed how to think of special inputs while *writing* code. This section is about turning them into **tests you keep**: written down, with answers worked out by hand, ready to run again after every change.

> [!picture]
> **Everyday picture: a shoe shop stocked only for the middle sizes.** The shop owner measures a few customers, all of average height, and orders shoes for their feet. Everyone in the first week is happy. Then a child and a basketball player walk in, and nothing fits. The stock was made for the *typical* customer, and the typical customer is exactly the one case the owner already tried. The sample in a problem is the same: one ordinary customer. The edge cases are the child, the giant, and the customer with one shoe size larger than the other.
>
> | In the shop | In the program |
> |---|---|
> | The first customers | the sample test |
> | Shoes for the middle sizes | code that works for typical input |
> | The child | the smallest input: empty, one item, `n = 1` |
> | The basketball player | the largest input: maximum `n`, maximum values |
> | A customer with odd feet | an unusual shape: all equal, sorted, reversed, negative |
> | Trying the shoes on before buying | running your own tests before submitting |
> | A record of who did not fit | a file of kept tests, run after every change |

![A row of seven figures from the smallest to the largest: empty, one, two, typical, all equal, maximum and extreme. Only the typical one is green.](img/fitting.svg)

### The idea in plain words

Before you submit, make a short list of inputs on which your solution might go wrong, work out the correct answer for each *without running your program*, and then run the program on them. The list comes from a handful of families:

- **Tiny.** The smallest size allowed: `n = 1`, an empty line, `0` as a value, a one-letter string.
- **Equal.** All values equal, or two equal values at the start, middle or end.
- **Extreme values.** The largest and smallest numbers the limits allow, including negatives and zero.
- **Order.** Already sorted, sorted backwards, one value out of place.
- **Big.** The maximum `n`, for speed and overflow.
- **Repeats.** Several tests in one run, to catch a variable you forgot to reset.

You do not need all of them every time. You need the ones that can break *this* solution.

### The precise version: a table of tests and bugs

For the second-largest problem, here are the four wrong solutions and eight hand-made cases. In each cell, `ok` means the solution gave the right answer. A bold entry is a wrong answer or a crash:

{{trace: CON-03/edge-cases.trace.md}}

The correct solution, and the four buggy ones, are short:

{{code: CON-03/edge-cases.trace.cpp region=second-largest-good}}

{{code: CON-03/edge-cases.trace.cpp region=second-largest-bugs}}

Read the table by columns, to see which bug each case catches:

- **zero start** starts both values at `0`, which breaks all-negative lists, the list `0 0 0 1`, and a smallest value of `INT_MIN`.
- **duplicates** lets a repeated maximum count as the second value: `9 9 8` gives `9`.
- **sort index** sorts and reads the second element from the end, which fails with one number or two equal ones.
- **sentinel** uses `INT_MIN` to mean "not found". It is wrong only for a list that really contains the smallest `int`.

Now read it by rows. The sample, the first row, catches **none** of them. The row "two numbers" catches none either: it is a boundary case, but none of these bugs depend on it. The row "smallest int" catches three of the four. No single case is enough, and some cases are worth less than others. The skill is to choose cases that attack *different* weak points.

### Example 1 · Work out the answer by hand first

A hand-made test is only useful if the expected answer is right. If you run your program to *get* the expected output, you will copy its bug into the test. So:

1. Write the input.
2. Work out the answer on paper, by the definition in the statement.
3. Only then run the program and compare.

For the list `-3 -1 -2` the distinct values in order are `-3, -2, -1`. The largest is `-1`, the second largest is `-2`. A solution that starts both values at `0` never sees a number above `0`, so it reports `none`. You would not know this by running the program alone.

Keep tests small enough to solve by hand: three to eight numbers. For larger structures use a *simple pattern* whose answer is known: `n` copies of `1` has second largest `none`, and the numbers `1..n` have second largest `n - 1`.

### Example 2 · Run the sample twice

Many contest problems begin with a number of tests `t` and then `t` test cases. A program that forgets to reset a variable between tests works on one case and fails on the second. The sample usually has one test, or two different ones where the effect may not show.

The cheap defence (Competitive Programming 4, section 1.3.5) is to **put the same sample into the input twice** and check that both answers are the same.

{{code: CON-03/reset-bug.cpp}}

With the sample once, the output is right:

{{code: CON-03/reset-bug.one.run.md}}

With the same case twice, the second answer is not:

{{code: CON-03/reset-bug.two.run.md}}

The second answer is `12`, because `total` kept the value from the first test. The sample twice finds a bug that the sample once never shows. The fix is to declare `total` inside the loop, or to set it to `0` at its start.

### Example 3 · Big tests with a known answer

Test the **largest** input too. You do not need to check the answer by hand, but you need a test whose answer you know:

- `n` equal numbers: the answer of most counting and extreme-value problems is known.
- `n` numbers `1, 2, …, n`: sums, maxima and orders have formulas.
- `n` random numbers: no known answer, but you can compare with a slower correct solution ([[CON-03.07]]), and you can *time* the program.

Big tests catch three things the small ones do not: overflow (`10⁵` values up to `10⁹` sum to `10¹⁴`), slowness (a quadratic loop with `n = 2 · 10⁵`), and memory (an array sized by the limit).

### Keeping the tests

Put every test in a file, not in your head:

```text
tests/
  1.in  1.out     the sample
  2.in  2.out     n = 1
  3.in  3.out     all equal
  ...
```

The files can be run by hand or by a small runner ([[CON-03.09]]). The habit is to **add a test whenever you find a bug**. A failing submission or a failing run becomes a new file, so the same mistake cannot return unnoticed.

> [!why]
> **Why the cases at the edge are where bugs live.** Most code has a general rule and a few special rules where the general rule stops working. At the edge of the input, the loop runs zero or one time, an initial value is still the initial value, a comparison between two equal things happens, or a number is as big as the type allows. Programmers write the general rule first and often forget what happens at the border. The same is true of the people who write the *tests* for the judge: they know the border is where solutions break, and they put cases there. If you do not test the border, the judge will.

### What it costs

A set of ten hand-made cases takes about ten minutes to write and work out, once you have the habit. It prevents, on average, more than ten minutes of lost time per failed submission. The cost is in discipline: it is tempting to submit as soon as the sample passes.

A fair budget in a contest is two minutes per problem for the first five cases (tiny, equal, extreme, big, sample twice), and more for a tricky problem. In practice, with no clock, write more.

### Where the picture breaks

The shoe-shop picture is a good prompt, and it simplifies:

- **Customers are independent, inputs are not.** A bug may need *two* conditions at once (a negative number *and* a repeated maximum). Single-feature tests miss it, and random tests ([[CON-03.07]]) find such combinations.
- **A shop knows all the sizes.** The set of bad inputs for a program is far larger. Your list is a guess, and the more you know about *how* the solution could fail, the better the guess.
- **A shoe is right or wrong at a glance.** The correct output of a problem can be hard to work out, and an error in your hand-made answer looks like a bug in the program.
- **You are also the shop owner.** The mistakes in your tests are the same blind spots as in your code. A second person, or a brute force, is a second view.

### Common mistakes

> [!watch]
> **Using the program to produce the expected answer.** Symptom: every test passes, the answer is wrong. Cause: the bug is copied into the test. Fix: work the answer out by hand from the statement, before you run.

> [!watch]
> **Testing only the typical case.** Symptom: the sample and your own tests all pass, and the judge says no. Cause: all tests look like the sample. Fix: include one test from each family: tiny, equal, extreme, big.

> [!watch]
> **Forgetting that** `n = 1` **changes the loop.** Symptom: a crash or `none` on the smallest input. Cause: code that reads `a[1]` or `n - 2` as if two items exist. Fix: always test `n = 1` and `n = 2`.

> [!watch]
> **Testing one test per run.** Symptom: a multi-test bug is not seen. Cause: variables that survive between tests. Fix: put the sample twice in one input and compare the two answers.

> [!watch]
> **Inventing inputs the limits forbid.** Symptom: you debug a "bug" that cannot happen. Cause: a test with `n = 0` when `n ≥ 1`, or a value out of range. Fix: check each test against the limits before you trust a failure.

> [!watch]
> **Never testing the largest size.** Symptom: correct on small cases, time limit exceeded or wrong answer from overflow on big ones. Cause: no big input was tried. Fix: build one with `n` at the maximum, and run it with `-O2`.

> [!watch]
> **Running the big test and not looking at the answer.** Symptom: "it needs only 0.3 seconds", and the judge says "Wrong answer". Cause: the output was `-1474836480`, and you only looked at the clock. Fix: choose a big input whose answer you can calculate, for example all values equal, and compare.

### Check yourself

**Can your tests tell two bugs apart?** A program should count scores of at least 10. You suspect it skips the last score or rejects equality. What goes wrong with testing only [10]?

<details class="answer">
<summary>Show the reasoning</summary>

Both bugs print zero. Try [10, 0] and [0, 11] instead. The correct answers are 1 and 1. Rejecting equality gives 0 and 1. Skipping the last score gives 1 and 0. The pair of outputs now points to the faulty rule.

</details>

1. **Q1:** Why is the sample not enough to test a solution?

<details class="answer">
<summary>Show answer</summary>

It is small, chosen to explain the statement, and typical. Bugs live at the border: tiny, equal, extreme and big inputs, which the sample usually does not include.

</details>

2. **Q2:** For the second-largest problem, give an input that breaks the "duplicates" bug and its right answer.

<details class="answer">
<summary>Show answer</summary>

`9 9 8`: the right answer is `8`, and the buggy solution says `9`. A smaller one is `5 5`: the right answer is `none`.

</details>

3. **Q3:** Why work out the expected answer by hand instead of running your program?

<details class="answer">
<summary>Show answer</summary>

A program run gives what the program *does*, and a bug would be copied into the test. A hand answer comes from the statement, so it is an independent check.

</details>

4. **Q4:** What does putting the same sample twice into the input test?

<details class="answer">
<summary>Show answer</summary>

Whether the program resets its variables between tests. If the second answer differs from the first, some state survived from the first test.

</details>

5. **Q5:** You find a bug on the judge's test 12 and fix it. What should you add to your tests?

<details class="answer">
<summary>Show answer</summary>

A small input that shows the same bug, with the right answer. The judge's test is hidden, so you make your own version, and from then on run it after every change.

</details>

### Variants and extensions

- **Equivalence classes.** Group inputs that the program treats the same way, and take one from each group. This is the idea behind "tiny, equal, extreme".
- **Boundary value analysis.** For a limit `L`, test `L - 1`, `L` and `L + 1`, when `L + 1` is allowed by your code. Off-by-one bugs live there.
- **Format tests.** Extra spaces, a blank line at the end, Windows line endings. Judges differ in what they accept ([[CON-01.03]]).
- **Strings.** The empty string, one letter, all one letter, the same letter at both ends, the longest string.
- **Graphs.** One vertex, no edges, a chain, a star, a cycle, a disconnected graph, a complete graph.
- **Generators.** When hand-made cases run out, a random generator finds combinations you did not think of ([[CON-08]]).

### What to practise next

- **Drill 1:** take a solution you submitted this week. List five cases that could break it, work out the answers, and run them.
- **Drill 2:** pick a problem with several tests in one input. Run the sample twice.
- **Drill 3:** write a solution with a bug that only appears for `n = 1`. See what the sample says.

### Quick recap

- The sample is one typical case. Bugs live at the edge: tiny, equal, extreme, big.
- Work out the expected answer by hand, from the statement.
- Run the sample twice in one input to catch variables that are not reset.
- Keep tests in files and add one whenever you find a bug.
- Test the largest size for overflow and speed.
- A table of tests against bugs shows that different cases catch different mistakes.
