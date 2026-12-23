---
id: CON-03.07
title: "Comparing with a brute force"
level: L1
hard: false
prereqs: [CON-03.06]
cues: ["brute force", "stress test", "compare two solutions", "random tests", "generator", "small random tests", "find the smallest failing case", "shrink a failing test", "slow but correct", "checker loop", "diff two outputs", "seed", "small values many collisions"]
---

### When you cannot think of the failing case

You have tried the sample, the tiny cases and the big cases. Your solution still gets "Wrong answer on test 14". You have no idea which input breaks it, and your hand-made tests all pass. Thinking harder has stopped working.

There is a method that does not need you to think of the case. You write a second solution that is **slow but so simple that it is hard to get wrong**. Then you let the computer make thousands of small random inputs, run both solutions on each, and stop at the first input where they disagree. That input is your failing case, handed to you for free. The method is old and plain, and it is the main tool of strong contestants (Guide to Competitive Programming, section 17.3.3).

> [!picture]
> **Everyday picture: two clerks counting the same drawer.** A shop has a fast clerk who counts the cash by a clever method, and a slow clerk who takes every coin out and counts it one by one. If both give the same total on a hundred drawers, you trust the fast one. The day they disagree, you know exactly which drawer to look at, and you can count it again slowly to see where the clever method slipped. You never needed to know the *right* total in advance. It was enough that two independent methods should agree.
>
> | In the shop | In the program |
> |---|---|
> | The fast clerk | your solution, the one you want to submit |
> | The slow clerk | the brute force: so plain that it is easy to trust, any speed |
> | A drawer | one random test input |
> | A machine that fills drawers | the generator |
> | "Same total?" | comparing the two outputs |
> | The drawer where they differ | the failing test |
> | Recounting with fewer coins | shrinking the failing test |

![A generator feeds the same input to a fast solution and a brute force. A comparison box stops on the first difference and prints the input.](img/clerks.svg)

### The idea in plain words

Three programs and one loop:

1. **The fast solution.** The one you submit.
2. **The brute force.** It does the same job in the plainest way: try every pair, every subset, every order. It may take exponential time, as long as it is fast enough for inputs of size 5 to 10.
3. **The generator.** It prints a small random input.
4. **The loop.** Make an input, run both programs, compare, stop at the first mismatch.

When the loop stops, you have a small input and two different answers. One of the two programs is wrong. Because the brute force is so simple, it is usually the fast one, and the input is small enough to follow by hand.

### The precise version

The choices that make a stress test find bugs quickly:

| Choice | Do this | Why |
|---|---|---|
| Size of `n` | tiny: 1 to 8 | a failing case is easy to read, and thousands of runs take a second |
| Size of values | tiny: 0 to 5, or 1 to 10 | small values collide: equal numbers, repeated sums, ties |
| Number of tests | thousands | rare bugs appear in one test of a few hundred |
| Seed | pass it in | the same seed gives the same input, so a failure can be repeated |
| Brute force | the plainest method | simplicity is its only job |
| Stop | at the first difference | then print the input and both outputs |

The second row matters most. Two independent uniform draws from 1 to `10⁹` match with probability `1/10⁹`. Draw from 0 to 5 and that probability becomes `1/6`. Include an explicit tie as well so the test runs even if the generator misses it.

### Example 1 · A bug found in three tests

*Problem.* Count the pairs `i < j` with `a[i] + a[j] = k`.

The brute force tries every pair. The fast solution walks once and keeps a map of what it has seen:

{{code: CON-03/shrink.trace.cpp region=pair-solutions}}

The fast one looks fine. Now make a random test and compare, and print the first failure:

{{code: CON-03/shrink.trace.cpp region=stress-loop}}

Notice the sizes: at most 8 numbers, each from 0 to 5. Here is what the loop found:

{{trace: CON-03/shrink.trace.md}}

The first failing test was number 3, not number 3,000. The input `k = 2`, `a = 3 1 4` has one number that pairs with itself to make `k`: `1 + 1 = 2`, but there is only one `1`. The fast solution counted the pair `(1, 1)` using the same element twice. The brute force, which only looks at pairs of *different* positions, says `0`. The bug is the order of two lines: the value must be looked up *before* it is inserted into the map. Moving the `++seen[x]` below the lookup fixes it.

> [!why]
> **Why a slow solution can judge a fast one.** The two programs share no code and no clever idea, so they rarely make the same mistake. The brute force has no tricks, so the chance of a bug is tiny. A disagreement is then almost certainly a mistake in the clever one. This is the same reason two independent clerks beat one: errors are not likely to coincide. It also means that the brute force must not be a copy of your solution with a small edit. If both are built on the same wrong idea, they will agree for ever and you learn nothing.

### Example 2 · Shrink the failing case

Test 3 gave `a = 3 1 4`, which is small, but you can go smaller. The shrinking step tries to remove numbers and to lower values, and keeps a change whenever the test still fails:

{{code: CON-03/shrink.trace.cpp region=shrink}}

On this case it took two steps: `3 1 4` became `1`, one number. A failing input with a single element shows the bug at once: the program pairs `1` with itself.

Why bother? A short failing input is easier to follow by hand, and easier to turn into a permanent test ([[CON-03.06]]). Every number you remove is a number you do not have to explain. When a generator gives you a failure with 8 numbers, it is worth a minute to see how small it can get.

### Example 3 · The same loop from the shell

You can run the loop with three small programs and a script. The names `gen`, `fast` and `brute` are programs you compiled. On Linux or in Git Bash:

```text
for i in $(seq 1 1000); do
  ./gen $i > in.txt
  ./fast  < in.txt > out1.txt
  ./brute < in.txt > out2.txt
  cmp -s out1.txt out2.txt || { echo "differ on seed $i"; break; }
done
```

In PowerShell:

```text
for ($i = 1; $i -le 300; $i++) {
    .\gen.exe $i | Set-Content in.txt
    Get-Content in.txt | .\fast.exe  | Set-Content out1.txt
    Get-Content in.txt | .\brute.exe | Set-Content out2.txt
    if (Compare-Object (Get-Content out1.txt) (Get-Content out2.txt)) { "differ on seed $i"; break }
}
```

The generator takes the seed as an argument, so the failing seed can be run again. In the generator use `mt19937 rng(seed)` and a plain range, and print in exactly the input format of the problem. With `n` and values small, a thousand rounds take a second or two. The loop prints `differ on seed 17` and you run `./gen 17 > in.txt` to look at the case.

The Summit practice packs use the same idea inside the checker. The full pipeline, with a validator, many generators and time limits, is the subject of [[CON-08]].

### Example 4 · When the brute force is the one that is wrong

A disagreement does not say who is right. Take the shrunk case from Example 2: `k = 2`, `a = 1`. The brute force says `0`, and the fast solution says `1`. Work it out from the statement: a pair needs two *different* positions, and there is one position. So the right answer is `0`, and the fast solution is wrong.

Now change the problem slightly: pairs `i ≤ j` are allowed, so an element may pair with itself. The right answer for the same input is `1`, and now the *brute force* is wrong, because its inner loop starts at `i + 1`. The input is the same, the two outputs are the same, and the verdict is reversed. Only the statement decides. This is why the shrinking step matters: a case with one number can be settled in ten seconds with a pencil, and a case with eight cannot.

### What it costs

Writing the brute force and the generator takes ten to twenty minutes the first time, and five once you have a template. That is the real price, and it is why the method is for the moments when thinking has failed, and for problems where you are not sure about a tricky idea. For a problem whose fast method is a new idea, the brute force often checks that the idea is right at all.

There are also limits. If you cannot write a brute force (the problem is already an optimisation with no easy exhaustive search), compare with a simpler *different* method, or check properties instead: the answer is between two bounds, the output is a valid arrangement, the sum is right ([[CON-03.05]]).

### Where the picture breaks

The two-clerks picture hides four points:

- **Both clerks can misread the instructions.** If you misunderstand the statement, both programs share the misreading and agree. The stress test finds *implementation* bugs, not misreadings. Hand-check the sample against the statement.
- **Random inputs cover only what the generator makes.** If it never makes a negative number, no bug with negatives appears. Think about what the generator can reach.
- **A drawer is the same each time.** Inputs may need a *shape* (a connected graph, a sorted array, a tree). The generator must make valid inputs, or the failure is a false alarm.
- **The slow clerk can be wrong too.** On a disagreement, do not assume the fast one is at fault. Work the small case by hand.

### Common mistakes

> [!watch]
> **A generator with big values.** Symptom: thousands of tests pass and the bug stays. Cause: random values rarely collide. Fix: small ranges: values from 0 to 5 or 1 to 10.

> [!watch]
> **A brute force copied from the fast solution.** Symptom: no disagreement, still wrong on the judge. Cause: both share the same idea and the same bug. Fix: write the brute force from the *statement*, with the plainest loop you can.

> [!watch]
> **A generator that breaks the input format or limits.** Symptom: both programs crash or differ on invalid input. Cause: the generator does not follow the statement (for example `n = 0`, or a disconnected graph where it must be connected). Fix: validate each generated test, or build it so that it cannot be invalid.

> [!watch]
> **No seed.** Symptom: test 4,711 failed, you change one line to print more, and the failure is gone. Cause: the random numbers came from the clock, so every run has other inputs. Fix: take the seed as an argument, `mt19937 rng(seed)`, and print it as soon as the two programs differ.

> [!watch]
> **Comparing output text with different whitespace.** Symptom: every test "differs". Cause: trailing spaces or line endings. Fix: compare token by token (`diff -w`, `Compare-Object` on lines) or print in the same format.

> [!watch]
> **Not shrinking.** Symptom: you stare at a failing case of 8 numbers and see nothing. Cause: too much to follow. Fix: remove numbers and lower values while it still fails, then trace the small case by hand.

> [!watch]
> **Stopping after a handful of rounds.** Symptom: 20 random tests agree, and the judge still finds an error. Cause: a bug that shows in one of 500 tests is most likely missed by 20. Fix: let it run for some thousand rounds. With inputs of size 5 to 8 that takes seconds or a few minutes.

### Check yourself

1. **Q1:** What are the three programs in a stress test?

<details class="answer">
<summary>Show answer</summary>

The fast solution, a slow brute force that is easy to trust, and a generator that makes random small inputs. A loop runs the first two on each generated input and compares.

</details>

2. **Q2:** Why should the numbers be small, such as `0` to `5`?

<details class="answer">
<summary>Show answer</summary>

Small values make equal numbers, ties and repeated sums likely, and these are where bugs live. Values up to `10⁹` almost never collide.

</details>

3. **Q3:** The stress test finds a disagreement. Which program is wrong?

<details class="answer">
<summary>Show answer</summary>

Usually the fast one, but not always. Shrink the input, then work out the right answer by hand from the statement.

</details>

4. **Q4:** Why must the generator take a seed?

<details class="answer">
<summary>Show answer</summary>

A fixed seed gives a fixed input, so a failing test can be recreated, studied and kept as a regression test.

</details>

5. **Q5:** Name one kind of bug that a stress test cannot find.

<details class="answer">
<summary>Show answer</summary>

A misreading of the statement. Both programs are written from the same reading, so they agree. Others are bugs that only show on big inputs (overflow, slowness) if the generator makes only small ones.

</details>

6. **Q6:** The programs differ on an array of 8 numbers. How do you make the case smaller without guessing?

<details class="answer">
<summary>Answer</summary>

Remove one number and run both programs again. If they still differ, keep the shorter array, otherwise put the number back. Repeat until nothing can go, and then make the values smaller in the same way.

</details>

### Variants and extensions

- **A checker instead of a brute force.** When many answers are valid, write a program that checks whether an output is *correct* (for example that a path is a real path of the right length) instead of comparing text.
- **Property checks.** The answer is at least the largest element; the answer for the sorted input equals the answer for the original. These are cheap assertions ([[CON-03.05]]).
- **Stress for time.** Generate the largest tests, time the fast solution, and look for the slowest.
- **Delta debugging.** The shrink step in Example 2 is a simple form of it. Real tools remove chunks of input in a smarter order.
- **Many generators.** One for random values, one for equal values, one for sorted input, one for extremes. Each aims at a different weak spot.
- **Interactive and special problems.** Write a small judge that plays the other side.

### What to practise next

- **Drill 1:** write the brute force for "maximum sum of a contiguous block" with three loops, and compare it with a linear solution on random arrays of length 1 to 8.
- **Drill 2:** build a generator for a problem you solved last week, with the seed as an argument.
- **Drill 3:** introduce a bug into a working solution (change `<` to `<=`) and see how many random tests it takes to find it.

### Quick recap

- A stress test compares a fast solution with a slow, simple one on thousands of small random inputs.
- Small `n` and small values make bugs show up and failures readable.
- Print the seed and the input at the first difference, then shrink the input.
- The brute force must come from the statement, not from your solution.
- It finds implementation bugs, not misreadings.
- A full pipeline with validators and checkers is covered in [[CON-08]].
