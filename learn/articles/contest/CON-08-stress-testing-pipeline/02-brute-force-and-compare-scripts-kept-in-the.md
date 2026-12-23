---
id: CON-08.02
title: "Brute force and compare scripts kept in the template folder"
level: L5
hard: false
prereqs: [CON-08.01]
cues: ["brute force and compare scripts kept in the template folder"]
---

> [!story]
> You have found a way to solve a difficult array problem in linear time. It is short enough that a wrong initial value looks exactly like a correct one. Instead of building a second clever solution, write the most direct version you can justify for small input. Then build a reusable comparison script around both programs, so future tests need only a new seed and a task-specific oracle.

### The picture

> [!picture] Two calculators and a receipt
> One calculator evaluates the problem by a slow, carefully checked method. The second uses the proposed shortcut. Feed both the same receipt. A comparison script records the receipt and both results when they disagree. The receipt is the important artefact: it gives you a specific discrepancy to explain.
>
> | In the situation | In the method |
> |---|---|
> | slow calculator | brute-force oracle |
> | shortcut calculator | fast solution |
> | receipt | exact generated input |
> | comparison rule | output equivalence and process status |

![Generator output is captured once and supplied unchanged to the oracle and candidate; comparison records the first mismatch.](img/02.svg)

### The idea in plain words

A brute-force oracle is a small program derived directly from the definition of the answer. Its strength is independence from the candidate's optimisation. A comparison driver runs the oracle and candidate on identical valid data, checks their process status and outputs, and stores all the information needed to reproduce a discrepancy.

### A tiny example by hand

The task asks for the maximum sum of a nonempty contiguous segment. Use a five-element array [-6,4,-1,4,-9].

| Starting index | Possible segment sums while extending right | Best |
|---:|---|---:|
| 0 | -6,-2,-3,1,-8 | 1 |
| 1 | 4,3,7,-2 | 7 |
| 2 | -1,3,-6 | 3 |
| 3 | 4,-5 | 4 |
| 4 | -9 | -9 |

The brute oracle returns seven. It visits every start and every end at or after that start.

The linear candidate tracks the best nonempty segment ending at each index.

| Value | Best ending here | Global best |
|---:|---:|---:|
| -6 | -6 | -6 |
| 4 | 4 | 4 |
| -1 | 3 | 4 |
| 4 | 7 | 7 |
| -9 | -2 | 7 |

> [!pause] What is the candidate's first state?
> If it begins with zero instead of the first value, test the same reasoning on a negative singleton.

The answer must start at -6 because the segment must be nonempty. The two different algorithms arrive at seven for the example and provide independent reasoning paths.

### The precise version

For the oracle, use two nested loops. Fix the left endpoint and extend the right endpoint, carrying the running sum. Every nonempty segment is visited once. Initialise the best answer to a value no larger than any possible valid sum, or to the first element when n>=1.

{{code: CON-08/brute.cpp}}

For the candidate, define ending as the largest sum of a nonempty segment that ends at the current position. Such a segment either begins at the current item or extends a segment ending at the preceding position. Choose max(a[i],ending+a[i]), and keep the largest ending state seen across all positions.

{{code: CON-08/fast.cpp}}

Both programs read n>=1 and n signed values, and print a single integer. The stated demonstration constraints keep all possible sums within signed 64-bit range. This shared data contract is important. If one program solves the empty-segment problem and the other solves the nonempty problem, their outputs can disagree even when each is correct for its own specification.

The reusable comparison driver is a Python script. It resolves source paths relative to its own code folder, creates a new output directory so old evidence is preserved, compiles the generator, oracle and candidate, then runs a bounded sequence of seeds. It checks that the generator and oracle exited successfully. It saves the full case and process records if the candidate fails or prints a different token sequence.

{{code: CON-08/compare.py}}

From the project root, a concrete command is:

```text
python learn/code/CON-08/compare.py --candidate fast.cpp --count 100 --out learn/work/CON-08/my-run
```

Choose a fresh output directory for each run. The loop compiles once and then launches the executables repeatedly. A time limit prevents one hanging test from blocking the entire run. The candidate can be replaced with a different file using the argument. To adapt this script for a new problem, change or replace the task-specific generator and oracle, and verify the appropriate comparator.

### Why it works

Prove the oracle before trusting it. Every nonempty contiguous segment is defined by a unique pair of endpoints l and r with l<=r. The outer and inner loops visit every such pair once. Their running sum is the sum of the values from l through r, by induction on r. Tracking the maximum of those sums yields the global maximum. No empty segment enters either loop.

For the candidate, suppose ending is correct at position i-1. Every nonempty segment ending at i either consists only of a[i], or has at least one earlier element and can be formed by extending a nonempty segment ending at i-1. Among extensions, the best one extends the maximum ending state because adding a[i] preserves order of sums. Hence max(a[i],ending+a[i]) is exactly the correct state at i. The base case i=0 has one nonempty segment. Taking the maximum of the ending states covers every segment's unique right endpoint. The candidate is therefore correct in exact arithmetic.

Now compare the two executables. For any valid input on which the oracle runs correctly, its printed integer is the mathematically correct answer. If the candidate exits normally but prints a different integer, it failed its output contract for that input. If it crashes or times out, that is a separate kind of failure. The driver records the status rather than silently ignoring missing output.

The check compares token sequences, so extra spaces and newlines do not change the result. For a task with one unique integer this is appropriate. For a matrix output whose row boundaries carry meaning, token-only comparison could be too weak. For a task that permits different valid witnesses, text comparison could be too strong. A semantic checker should verify exactly what the specification requires.

An independent reference reduces the chance of shared implementation errors. The brute uses direct enumeration, while the fast version uses dynamic programming. Their correctness arguments are different, which is valuable. It is still possible to make the same wrong assumption in both, such as permitting empty segments. Always verify the oracle on hand-worked boundaries.

### What it costs

For n elements, the oracle checks n(n+1)/2 segments and takes O(n^2) time, with O(1) auxiliary state beyond the input. The candidate takes O(n) time and O(1) working state beyond its vector. With generated n<=25, each oracle call checks at most 325 segments, so hundreds or thousands of tests are feasible.

The driver cost includes compilation, process startup, file capture and comparison. Compiling once is essential. Keep the random count bounded and record the failure seed. If process overhead dominates, you can build an in-process test harness that calls the functions directly, but then ensure it still exercises the same candidate logic and relevant entry-point parsing. A process-level harness catches format and exit-status problems too.

Avoid using huge output captures in an unrestricted comparison script. For this scalar task the output is tiny. A broken program that prints endlessly can consume memory before a timeout. For a general reusable production testing tool, bound captured data or direct it to controlled files. In a contest scratch harness, run known local programs with deliberately small inputs and a fixed timeout.

The command demonstrated here used one hundred generated tests. The project stress suite also independently exercised the candidate against the oracle on one thousand random tests and five explicit edge cases. These are records of actual runs, not a claim that every possible array has been checked.

### Example problem E1: A semantic checker for multiple outputs

Imagine a task asking for any two distinct indices whose values sum to target. For array [1,5,2,4] and target six, indices 1 and 2 or indices 3 and 4 may both be valid under one-based numbering. The oracle may choose the first pair while the candidate chooses the second.

A reusable comparator should parse the candidate result. If it reports a pair, verify the number of tokens, valid index bounds, distinctness and target sum. If it reports that no pair exists, use the small oracle to determine existence. Do not reject a valid pair because the oracle chose another.

For an optimisation problem that prints both an objective value and a witness, verify the witness satisfies all constraints and compute its actual objective. Then compare that value with the oracle's optimal value. This catches a candidate that prints a correct objective but an inconsistent construction.

### Example problem E2: A numeric checker

For a real-valued task, the statement may accept an answer within absolute or relative tolerance. Suppose the expected value is 1000 and the allowed relative error is 10^-6. A difference of 0.0005 might be acceptable under that rule, while exact decimal-text comparison would reject it.

Implement the stated criterion, not a universal guessed tolerance. Handle nonfinite values explicitly if the problem does not allow them. A parser that accepts NaN and then evaluates comparisons carelessly may accidentally treat an invalid value as valid. If there are multiple numbers, verify the number and arrangement of outputs too.

A tolerance-based comparator must not accidentally hide integral errors. Keep exact comparison for integer results. Only use numerical tolerance where the task permits it.

### Example problem E3: Diagnosing a failure in the oracle

Suppose a candidate returns -3 for [-8,-3,-7], while your oracle returns zero. Inspect the contract. The candidate's answer is correct for the nonempty task. If your brute initialised its maximum to zero, it implicitly allowed the empty segment. Fix the oracle's initial state before concluding that the candidate is wrong.

This is why the driver distinguishes an oracle crash from a candidate mismatch. A broken oracle invalidates the comparison. Check the oracle against tiny cases, and keep its proof short enough to inspect when unexpected results appear. If the two programs disagree and you cannot decide which is wrong, work the generated input by hand or use a third independent method.

### Where the picture breaks

The slow calculator can still compute the wrong answer. Its reliability must come from its specification and proof, not from being slow. The comparison rule is also part of the experiment; two equivalent valid outputs may look different.

### Mistakes and misconceptions

> [!watch] Compiling in every round
> Compiling takes about two seconds, a tiny test a few milliseconds. In a loop of 1,000 tests you wait half an hour instead of a few seconds. Compile each program once before the loop, and stop if that fails.

> [!watch] Overwriting the last finding
> Yesterday's failing test lies in `input.txt`. Today's run overwrites it, and the evidence is gone. Give each run its own folder, for example with date and seed, and copy a failure there at once.

> [!watch] Ignoring a crash of the slow program
> If the brute force stops with an error, its output is empty. The comparison says "different", and you blame the fast program, or both are empty and it says "equal". Check the exit code of **every** program first.

> [!watch] Comparing two valid answers as text
> "Print any shortest path": one program gives 1 2 4, the other 1 3 4. Both are right, and the script reports an error. Write a checker that tests whether the path exists and has the best length.

> [!watch] Ignoring the form of the output
> A comparison of all tokens in a row treats "1 2 / 3" and "1 / 2 3" as equal. If the rows have a meaning, one of them is wrong. Compare line by line where the statement prescribes lines, and ignore only spaces at the end.

> [!watch] Waiting for ever for a program that hangs
> The fast program has an endless loop for one input. The script stands still, and in the morning you know nothing. Set a time limit for each run, for example two seconds, and save a run that exceeds it as a failure of its own.

> [!watch] Generating the input twice
> If each program calls the generator itself, a seed from the clock may give them different data. Then all differences are meaningless. Generate **one** file, and give the same file to both.

### Check yourself

Why does brute enumeration of endpoints find the maximum subarray?

<details class="answer">
<summary>Cover every segment</summary>

Each nonempty segment has one left and right endpoint pair, and every such pair is visited.

</details>

What is the fast ending recurrence?

<details class="answer">
<summary>Start or extend</summary>

`max(a[i], ending + a[i])`: start anew here, or extend the best segment that ended one place earlier.

</details>

Why initialise from the first value?

<details class="answer">
<summary>Nonempty contract</summary>

For `[-1]` the right answer is -1. If you start at 0, the empty sum wins, although a non-empty segment is required.

</details>

What must the driver record at a mismatch?

<details class="answer">
<summary>Reproduce the experiment</summary>

The exact input, the seed, the exit codes and both outputs. With less, you may not be able to repeat the failure.

</details>

Why can exact output comparison fail for witness tasks?

<details class="answer">
<summary>Many correct answers</summary>

There can be several valid answers, and the two programs may find different ones.

</details>

Does a hundred passing tests establish correctness?

<details class="answer">
<summary>Scope of evidence</summary>

They show agreement on those cases only. The proof and broader checks remain relevant.

</details>

### Change one thing

Change the candidate to solve an empty-allowed maximum-subarray task but leave the oracle nonempty. On a negative singleton the two now disagree because their contracts differ. Bring both programs to the same problem definition before using the comparison.

### Variants and extensions

A local checker can also enforce invariants inside the candidate with debug assertions, such as valid indices and state consistency. Assertions help catch the first violated internal condition, while differential testing compares the externally visible result.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: CON-08/02.trace.md}}

### Quick recap

Write a slow correct oracle with an independent proof. Compile once, feed the same case to each executable, compare according to the task contract and preserve the first discrepancy.
