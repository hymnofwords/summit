---
id: CON-08.03
title: "Finding the failing test on old Wrong Answers"
level: L5
hard: false
prereqs: [CON-08.02]
cues: ["finding the failing test on old Wrong Answers"]
---

> [!story]
> An old submission failed a hidden test and you moved on. Weeks later you return to the problem. Your new and old programs both pass the public samples. The mistake is still invisible. A useful review session should end with an explanation of a specific failing input, a repaired implementation, and evidence that the repair handles nearby cases. Start by preserving the old program and reproducing the failure.

### The picture

> [!picture] Reducing a faulty circuit
> A circuit has many components and a fault somewhere. Remove components one at a time whenever the same fault still occurs in a valid smaller circuit. Eventually a short circuit description reveals the interaction responsible for the fault. In a program, removing irrelevant array elements or simplifying values can make the failing state easy to trace.
>
> | In the situation | In the method |
> |---|---|
> | old circuit | saved failing input |
> | remove component | delete an element or reduce a value |
> | fault still occurs | oracle-candidate disagreement persists |
> | short circuit description | small reproducible counterexample |

![A failure is saved, reduced while preserving validity and mismatch, then traced and fixed.](img/03.svg)

### The idea in plain words

Do not edit the old failed submission before investigating it. Copy it into a scratch directory with the current known-correct oracle. Run both on the same tests until you find a disagreement. Save the input, then reduce it to a smaller valid example while keeping the failure. Trace the candidate through that example. Identify the first violated invariant, repair the root cause and rerun both the original and reduced cases.

### A tiny example by hand

The old maximum-subarray solution is:

{{code: CON-08/wrong-empty.cpp}}

It computes a maximum that permits an empty segment. The actual task requires a nonempty segment.

Suppose the generated input is [-8,-3,-7]. The oracle returns -3. The candidate returns zero.

| Attempt | Oracle | Candidate | Action |
|---|---:|---:|---|
| [-8,-3,-7] | -3 | 0 | failing original |
| [-3,-7] | -3 | 0 | keep deletion |
| [-7] | -7 | 0 | keep deletion |
| [0] | 0 | 0 | cannot simplify to zero |
| [-1] | -1 | 0 | keep simplification |

> [!pause] What line of the candidate forces an invalid answer?
> For input [-1], walk its two variables after reading the value.

The candidate begins with best=0 and ending=0. It then computes ending=max(0,0+(-1))=0 and best remains zero. No nonempty segment of [-1] has sum zero. The base condition and recurrence allow an impossible empty segment.

The repair is to initialise both states from the first value and to choose max(x,ending+x) when processing later items. This is the invariant described in [[CON-08.02]]. It preserves the nonempty contract at every position.

### The precise version

Preserve the failing submission source, preferably with the verdict, problem contract and original compiler assumptions. If you have the exact failing test, rerun it directly. If the judge does not reveal hidden tests, build a valid generator and independent oracle. The comparison script can compile the old candidate instead of the new version and save the first mismatch.

For the supplied demonstration, run:

```text
python learn/code/CON-08/compare.py --candidate wrong-empty.cpp --count 100 --out learn/work/CON-08/my-failure
python learn/code/CON-08/reduce.py learn/work/CON-08/my-failure
```

The actual run of the first command with its default seed and a dedicated output directory found a mismatch at seed 20261222. The reducer produced the one-element input -1. The oracle printed -1 and the old candidate printed 0.

{{code: CON-08/reduce.py}}

The reduction function accepts a list and a predicate fails. The predicate returns true only if both programs run normally and their results disagree. It first tries deleting one array element at a time, accepting a deletion only if at least one element remains and disagreement persists. If no deletion works, it tries smaller-magnitude values at each position, including zero, a same-sign unit and half the current value. It accepts only strictly smaller absolute values that preserve failure.

For this task, deletion and value simplification preserve the allowed range and nonempty array condition. The serializer regenerates n from the current list length. For another input type, adapt the reducer to maintain its own syntax and semantic constraints. Deleting an edge from a tree, for example, may disconnect it. A valid reduced tree may instead require removing a leaf together with its incident edge and renumbering vertices.

### Why it works

The failure predicate establishes an invariant: the current input is valid and the two programs disagree in the selected way. The original input satisfies the predicate by construction. Each proposed edit is accepted only after reevaluating the predicate on the modified input. Therefore every accepted new state still satisfies the invariant. When reduction ends, the output remains a valid case showing the same category of mismatch.

The procedure terminates because every accepted edit decreases a nonnegative measure. Order arrays first by length and then by the sum of absolute values. A deletion strictly decreases length. A value simplification keeps length unchanged and strictly decreases the sum of absolute values. The lexicographic measure cannot decrease indefinitely over nonnegative integers.

The final result is locally irreducible under the attempted transformations. It may not be the globally smallest possible counterexample. A failure can disappear after deleting either of two elements separately but remain after deleting both. Trying single deletions might therefore stop before a smaller case that requires a more complex edit. Chunk deletion and additional transformations can help, but global minimality is not generally necessary to diagnose the bug.

Once the case is small, compare the candidate's states with the intended invariants. In the nonempty maximum-subarray example, the intended ending value at each position must equal the best sum of a segment ending exactly there. The old implementation allows ending zero even when all nonempty ending segments are negative. A negative singleton exposes that difference at the first item. The repair restores the base case and recurrence. The proof of the corrected algorithm needs to show that every possible extension or restart is considered.

{{code: CON-08/fast.cpp region=solve}}

This source is the repaired form. Running it on the reduced singleton returns -1. The previously recorded broad candidate stress suite passed 1,000 random and five explicit edge cases, including negative singletons and large positive values.

### What it costs

A na’ve single-item reducer may run the oracle and candidate O(n) times per successful deletion and may perform many deletions. The total number of test attempts can be quadratic or more when value simplification is included. On tiny cases found by differential testing, this is usually acceptable. For larger cases, attempt removing chunks first, then smaller chunks, then individual elements. Always verify the failure after each proposed edit.

Use a timeout for each test. If the failure being diagnosed is a wrong numeric result, a timeout caused by a reduction should not count as the same mismatch. If diagnosing a timeout, choose a predicate that specifically preserves that phenomenon, and be aware that timing can fluctuate. Repeated measurements may be necessary.

The first discrepancy is often enough to repair one bug, but several independent defects may coexist. After the repair, rerun the exact original failure, not only the minimised case. Then run all previously saved failures, fixed boundary tests and generated tests. A change that fixes one case may break another. Keep the regression set alongside your local template.

### Example problem E1: The missing restart

A different old maximum-subarray candidate tracks the best prefix sum from the beginning of the array. It never starts a segment later. For array [-4,7], the maximum contiguous nonempty segment is [7], with sum seven. The candidate checks prefix sums -4 and three, returning three.

Deleting the first element gives [7], where the two algorithms agree. Deleting the second gives [-4], also agreeing. Thus the two-item length is necessary for this mismatch under single deletion. Simplifying values can reveal [-1,1], where the candidate returns zero and the oracle returns one. At the second step the candidate's running prefix includes the negative first value, but the optimal segment should restart. This is a different bug from allowing empty segments.

The repository includes this faulty candidate, and it provides a useful test of whether your generator targets both mistakes. A suite containing only negative singleton arrays may catch the empty-segment bug but fail to catch the missing restart. Include sign-changing arrays and a positive best suffix.

### Example problem E2: Boundary mismatch versus algorithm error

An old binary search asks for the first index with value at least target in a sorted array. The candidate uses a loop designed for the last value below target, then outputs that index directly. It passes a test with some duplicate values only because the requested index happens to match.

Construct a test where all elements are below target, then a case where the first element meets target. Check the output convention for no answer. Reduce a failing sorted array by deleting elements, which preserves sortedness. Simplifying one element may break sortedness, so restore it only if the problem treats the array as ordered and the modified input remains legal.

Trace the invariant at the last iteration. If the variable represents a boundary between false and true positions, determine which side includes the desired answer. An off-by-one patch without checking the invariant may fix one endpoint and break another.

### Example problem E3: When failure is stateful

Suppose an old program passes a generated instance when run alone but fails when two instances appear in the same input. The issue may be a vector, visited array or counter that is not reset between test cases. A generator that always produces one test case cannot expose this. Change the generator to produce multiple legal cases in one input.

When minimising, preserve the condition that causes interaction between cases. Removing the first case might eliminate the stale state and therefore the failure. Try shortening both cases while keeping them separate. Compare the output when run as two independent processes with the output when run in one process. This can distinguish algorithmic logic within a case from incorrect state carried over between cases.

The reduction philosophy is the same across these examples. Keep the test contract valid. Preserve the failure while removing irrelevant detail. Identify the invariant at the first divergence instead of assuming the line producing the final answer is the source of the bug.

### Where the picture breaks

A circuit can sometimes be reduced by physically removing a part without changing its purpose. A test instance has an input grammar and problem constraints. A smaller-looking input may violate them. The failure predicate must include the relevant validity requirements and preserve the kind of failure you are investigating.

### Mistakes and misconceptions

> [!watch] Repairing the old file directly
> After two changes the test passes, and you no longer know which change mattered. The faulty version is gone, so you cannot test it against new inputs. Copy the file first and leave the original untouched.

> [!watch] Shrinking to an input that is not allowed
> From `[-1]` you remove the last element and get an empty array. The programs differ there as well, but the task excludes it. Check after each step that the input still fits the statement, and undo the step otherwise.

> [!watch] Accepting another kind of failure
> The original run printed a wrong number. While shrinking, a test makes the program crash. That may be a second bug. If you follow it, you repair something else, and the wrong answer stays. Demand the same kind of failure in each step.

> [!watch] Calling the result the smallest possible
> You remove one element at a time until nothing more can go. Perhaps a smaller test exists that needs two elements removed **together**. So say "cannot be shortened by one step". For finding the bug that is enough.

> [!watch] Correcting the output instead of the cause
> For `[-8, -3, -7]` the program prints 0. Adding "if the result is 0, print the largest element" repairs this test, but the arrays with a true 0 go wrong. Look for the first moment when a variable holds something it should not: the empty segment.

> [!watch] Testing only the small case again
> The repair may help the small test and break others. Run three things: the small test, the original one that failed, and the complete random comparison with several thousand seeds.

> [!watch] Using one case per file only
> If a global array is not cleared, the first case is always right, and the second one inherits old values. Tests with a single case never show it. Let the generator write several cases into one file, small ones after large ones.

### Check yourself

What must remain true after every accepted reduction?

<details class="answer">
<summary>Preserve evidence</summary>

The input must still be valid, and the two programs must still disagree. Otherwise you are reducing a different failure.

</details>

Why does the supplied reducer terminate?

<details class="answer">
<summary>Decreasing measure</summary>

Each edit reduces length or, at equal length, sum of absolute values.

</details>

What is the small counterexample for the empty-allowed bug?

<details class="answer">
<summary>One negative item</summary>

The input `[-1]`. Right is -1, but the program prints 0 for the empty segment.

</details>

What bug does [-1,1] expose in a prefix-only candidate?

<details class="answer">
<summary>Missing restart</summary>

The best segment is the last element alone, with the sum 1. A program that looks only at prefixes finds -1 and 0.

</details>

Does a reduced counterexample prove the repair fixes every case?

<details class="answer">
<summary>Retest beyond it</summary>

No. It shows that one failure is gone. Run all random tests again, and look at the proof once more.

</details>

How would you investigate a state-reset bug?

<details class="answer">
<summary>Compare combined and isolated runs</summary>

Put several cases into one input. When you reduce, keep at least two of them, because the error comes from what the first one leaves behind.

</details>

### Change one thing

In the running example, switch the old candidate to wrong-first.cpp. The negative singleton no longer exposes its prefix-only bug. Generate sign-changing cases and preserve a mismatch where the best segment starts after the first item. The reducer can then isolate a short restart counterexample.

### Variants and extensions

A more advanced reducer can use chunk deletion, problem-specific simplifications and canonical relabelling. When a failure depends on nondeterministic behaviour, run the same candidate repeatedly and define a reproduction condition suitable for that uncertainty.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: CON-08/03.trace.md}}

### Quick recap

Preserve the old program and failing case. Reduce only valid inputs that still exhibit the disagreement. Trace the first broken invariant, repair it, and rerun the reduced case, original case and broader checks.
