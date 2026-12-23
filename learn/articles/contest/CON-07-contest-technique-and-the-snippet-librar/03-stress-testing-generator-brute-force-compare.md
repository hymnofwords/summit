---
id: CON-07.03
title: "Stress testing (generator + brute force + compare script)"
level: L4
hard: false
prereqs: [CON-07.02]
cues: ["stress testing (generator + brute force + compare script)"]
---

> [!story]
> You wrote a fast solution, ran the three official samples, and received Wrong Answer. Hidden tests are unavailable. Instead of guessing which line failed, create your own tiny cases with known correct answers. A brute-force solution may be too slow for the maximum input but reliable for a small one. Use it as an independent judge for your fast program.

### The picture

> [!picture] Two routes to the same destination
> Imagine taking a fast route through a city and a slower route whose directions you have checked carefully. Both start and end at the same places. If they disagree about the destination, you have a concrete route to investigate. A generator chooses a journey, the oracle walks the slow route, and the candidate follows the fast route.
>
> | In the situation | In the method |
> |---|---|
> | chosen journey | generated input |
> | slow reliable route | independent reference solution |
> | fast route | candidate implementation |
> | different destination | reproducible disagreement |

![A generator sends the same input to two solutions; a comparator saves a case if their outputs disagree.](img/03.svg)

### The idea in plain words

Stress testing compares a candidate solution against an independently reasoned reference solution over many generated inputs. The reference may be slow, as long as it is correct and the generated inputs are small enough. When the answers disagree, save the exact input, outputs and seed. Investigate that specific example.

This method is especially useful when a fast algorithm is hard to test by hand. It does not prove a program correct for every input. It supplements a correctness proof by finding discrepancies between an implementation and its intended specification.

### A tiny example by hand

Suppose the task is to find the shortest distance from vertex zero to every vertex in a nonnegative weighted undirected graph. Use a tiny graph with three vertices:
0--1 with weight five, 0--2 with weight one, and 2--1 with weight two.

A candidate Dijkstra implementation should give distances 0,3,1. A small independent reference can use the Floyd-Warshall recurrence and read the first row. Both should agree.

| Case | Oracle result | Why this case matters |
|---|---|---|
| three vertices with detour | 0,3,1 | indirect path beats direct edge |
| one isolated vertex | 0 | source initialisation |
| two disconnected vertices | 0,-1 | unreachable sentinel |
| parallel edges of cost 4 and 0 | 0,0 | retain best edge, allow zero |

> [!pause] Which case could expose a solution that marks a vertex final as soon as it is first inserted?
> Think about the direct cost five and the later improvement to three.

The detour case. Discovering a vertex with cost five does not prove that distance final. Dijkstra finalises a minimum candidate when extracted under its nonnegative-edge guarantee.

### The precise version

Prepare three small programs. The generator takes a seed and prints one input in the exact format of the task. The oracle reads that input and prints a correct answer for small sizes. The candidate reads the same input and prints its answer. A separate driver compiles them, runs them on identical inputs and compares their outputs.

As an example, the bundled snippet stress suite tests DSU connectivity, Fenwick and segment suffix sums, Dijkstra, modular powers and combinations on one small generated dataset. The generator creates signed array entries, repeated graph edges, zero weights and disconnected graphs naturally.

{{code: CON-07/gen.cpp}}

The oracle uses independent straightforward methods. For shortest distances it uses Floyd-Warshall on a tiny graph. For combinatorial values it uses Pascal's recurrence. For sums it scans the vector directly. For powers it multiplies repeatedly. These methods are slow on huge inputs, but the generator deliberately limits n.

{{code: CON-07/brute.cpp}}

The fast program uses the snippets in the previous lesson, all operating on the same input.

{{code: CON-07/main.cpp}}

The project stress command runs this suite and compares outputs for each seed. In your own contest template, reproduce the essential process with a short script: compile the three executables once, then run the generator and both solutions for a sequence of seeds. Compare their exit status and printed results. A mismatch should produce a durable input file that can be rerun without the generator.

The follow-up [[CON-08]] (L5 idea) develops an ordinary Python comparison script with timeout and failure records, plus an example of reducing a failing input. Here the goal is to recognise when an independent oracle is practical and to design the test relationship.

### Why it works

A differential test uses the same valid input for both programs. If the reference follows the problem specification and computes its correct answer, then a difference proves that the candidate did not produce the expected answer for that input, assuming the comparator implements the correct output equivalence.

The reference condition matters. Two wrong programs can agree, especially when they implement the same flawed idea. Conversely, a wrong oracle can report a disagreement even when the candidate is correct. Therefore design the reference independently, preferably using an obvious exhaustive method whose proof does not rely on the candidate's optimisation. Verify its output on hand-worked small cases.

The generator condition matters too. A test outside the problem constraints cannot demonstrate a failure on the allowed input domain. For instance, adding negative edges to a Dijkstra test violates the routine's precondition. That might be an interesting experiment, but it does not show that the routine is wrong on its stated contract.

The comparator must understand the kind of answer. For a task with a unique integer result, token-by-token whitespace-normalised comparison is appropriate. If multiple arrangements are valid, comparing exact strings may falsely reject a correct alternative. Use a checker that verifies the output's validity and objective value. For floating-point tasks, reproduce the required absolute or relative tolerance instead of demanding byte-identical output.

A finite test suite cannot prove all valid inputs unless the domain is finite and fully covered. A thousand passing cases can increase confidence, and a single valid counterexample can disprove correctness. This asymmetry is why test design and proof serve different purposes.

### What it costs

For q generated cases, total work is roughly q times the cost of generation, the reference and the candidate, plus process startup and comparison. If the reference enumerates all subsets, choose n small enough for each run to complete quickly. Thousands of small tests may exercise the logic more effectively than a few huge tests that take minutes each.

Performance testing has a different objective. Generate inputs at or near maximum constraints with difficult shapes, then run the efficient solution separately. Use rough benchmarks to assess resource use. A quadratic oracle cannot necessarily validate a maximum test. For those cases, construct a known-answer pattern, derive a closed-form answer or compare against a second algorithm that can handle the same size.

The contest time budget matters. For a simple one-pass task, a handful of carefully designed boundary cases and proof may be enough. When the candidate contains complex state transitions, reconstruction or many interacting branches, a reusable generator and oracle can save time by consistently locating errors. Start with a minimal generator, add new distributions when you discover gaps, and preserve useful failed cases for future runs.

### Example problem E1: Testing the snippet collection

The bundled test suite combines several snippets in one harness. Each small input supplies a signed vector and an undirected graph with nonnegative weights. For each vertex it prints whether that vertex is connected to vertex zero, its suffix sum from two different structures, its shortest distance, a modular exponent and a binomial coefficient.

The reference obtains connectivity from the independently computed all-pairs shortest-path reachability on this small nonnegative graph. This avoids using the candidate's DSU implementation. It scans array suffixes rather than relying on the Fenwick tree or segment tree. A repeated multiplication verifies exponentiation, and Pascal's triangle verifies binomial coefficients.

A useful edge case is a graph of two vertices connected by a zero-weight edge. Dijkstra must treat that edge as a valid connection; DSU must merge the vertices. Another edge case is a single isolated vertex with value zero. The data structures must support one element, the distance to itself is zero, and choosing zero items from one is one.

The suite passed 1,000 random cases and four explicit edges. The comparison covers the current driver. It does not check every future operation sequence, such as arbitrary point replacements or every possible graph size. Extend the generator when a task exercises an API that this driver does not cover.

### Example problem E2: Finding the empty-segment bug

Suppose a task requests the maximum sum of a nonempty contiguous segment. A candidate accidentally permits choosing an empty segment and starts its best score at zero. For array [-4,-2,-9], the correct answer is -2. The candidate returns zero.

A brute oracle uses two loops over l and r and checks every nonempty segment, accumulating sums. For n<=20 this is inexpensive. A generator that creates only positive arrays will never distinguish the candidate from the correct implementation, because a positive segment always beats the empty one. Add a mode that produces all-negative values and a mode with singleton arrays.

A mismatch is then easy to interpret. Investigate initialisation of the candidate and the precise word nonempty. Change the state to start from the first input value, rerun the saved case, then rerun the broader suite. If the oracle and candidate still disagree, minimise the input while preserving failure.

### Example problem E3: Different valid outputs

A task asks for any pair of indices whose values sum to six. The array is 1,5,2,4. The reference might print indices 1,2 with one-based numbering. A different correct candidate might print 3,4. Exact text comparison would incorrectly report a bug.

Instead write a verifier. Parse the returned pair, check that both indices are within range and distinct, then calculate their values' sum. If either solver claims there is no solution, compare that claim against the existence oracle. For objective optimisation, also verify that the returned construction attains the optimal objective value computed by the oracle.

This is a general lesson about stress testing: the comparator should reflect the task specification. It is not always enough to run a text diff.

### Where the picture breaks

The slow route is not automatically trustworthy because it is slow. It must be independently correct. Both programs can reach the same incorrect answer, or give different but equally valid outputs. The comparison only reveals a useful discrepancy when the generator and checker respect the problem's contract.

### Mistakes and misconceptions

> [!watch] The same idea in both programs
> If the slow program also thinks that the empty part is allowed, both print 0 for `-5`, and a thousand tests agree. Write the slow one straight from the statement: try everything, no trick.

> [!watch] Testing with forbidden inputs
> The generator builds a graph with a loop, although the statement excludes loops. The program fails, and you repair something that was not broken. Let the generator follow the limits of the statement, or check each case first.

> [!watch] Only one kind of random numbers
> Values from 1 to 10^9 are almost never equal and never negative. An error with ties stays hidden through 10,000 tests. Use small ranges such as -3 to 3 as well, equal values, sorted and reversed ones.

> [!watch] Losing the failing input
> "There was a difference somewhere" helps nobody. If the seed is not printed, the case may not come back for a long time. Stop at the first difference, save the input, and print the seed.

> [!watch] Looking only at the output
> A crash often prints nothing, and an old output file from the last run may still be there. The comparison then says "equal". Test the exit code of each program, and set a time limit.

> [!watch] Comparing texts when many answers are valid
> For "print any shortest path", 1-2-4 and 1-3-4 are both right. A text comparison reports an error. Write a checker: is the path allowed, and has it the right length?

> [!watch] Believing that a thousand tests prove it
> The tests had `n` up to 6. An overflow at 200,000 numbers or a slow case does not appear there. Add one test with the largest limits, and keep the reasoning why the method is right.

### Check yourself

What are the three primary programs?

<details class="answer">
<summary>Generate, solve twice</summary>

A generator for small random inputs, a simple solution that is surely right, and the program under test. The simple one should use another idea, or both may share the same mistake.

</details>

Why compile before the test loop?

<details class="answer">
<summary>Avoid repeated overhead</summary>

Compiling takes seconds, one run milliseconds. If you compile once before the loop, you test thousands of cases in the same time.

</details>

What exposes the empty-segment bug?

<details class="answer">
<summary>A negative singleton</summary>

For [-5] the nonempty maximum must be -5.

</details>

Is a candidate crash a Wrong Answer?

<details class="answer">
<summary>Record process state</summary>

No, it is another kind of failure: an index outside the array or an endless recursion. The script should notice it by the exit code and keep the input as well.

</details>

What if two different witnesses are both correct?

<details class="answer">
<summary>Use a verifier</summary>

Write a checker: is the output allowed, and is its value as good as that of the simple solution? A comparison of texts would report errors that are none.

</details>

What can one legal counterexample establish?

<details class="answer">
<summary>Disprove correctness</summary>

That the program is wrong, for certain. In contrast, a thousand passed tests prove nothing for sure; they only make an error less likely.

</details>

### Change one thing

Change the maximum-subarray task so the empty segment is permitted. Now the all-negative array legitimately has answer zero. Adjust the oracle and candidate's stated contract before testing; a disagreement under the old specification would no longer describe the new task.

### Variants and extensions

When a slow reference is unavailable, use metamorphic checks that follow from the problem's properties, such as invariance under harmless relabelling. Those checks can reveal bugs but may be weaker than a full independent oracle.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: CON-07/03.trace.md}}

### Quick recap

Stress testing needs valid generated input, an independently correct reference, a candidate and an appropriate checker. Save the exact first failure and use it to repair the actual discrepancy.
