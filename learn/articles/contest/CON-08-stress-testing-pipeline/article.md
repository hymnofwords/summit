## The 60-second version

**A useful stress-testing pipeline produces reproducible discrepancies.** Generate valid small inputs from explicit seeds, run an independent slow reference and the fast candidate on the same input, compare according to the specification, and save the first failure. Then reduce the failing case while preserving its validity and the relevant mismatch.

The running task is maximum nonempty subarray sum. The candidate maintains the best nonempty segment ending at the current element. The oracle enumerates every endpoint pair directly. Their independent correctness arguments make a disagreement useful. The generator includes negative arrays, singleton lengths, zeros and extreme magnitudes.

## Use this when

You are preparing tests for a fast solution with substantial state or a tricky invariant. Official samples are useful but rarely exercise all branches. A deliberately varied generator can expose common failure modes. Choose small instances so a straightforward oracle remains practical.

You have an old Wrong Answer and want to learn from it. Preserve the faulty implementation, reproduce a valid disagreement and reduce it. Try to explain the smallest counterexample without guessing at unrelated code. Keep the original failure, the reduced input and the repaired program for later regression.

Your task allows multiple correct outputs or numerical tolerance. In these cases an ordinary text comparison is not enough. The checker must reflect the statement's notion of a correct answer. For witnesses, verify their legality and objective. For approximate numbers, use the specified tolerance and guard against nonfinite values.

## When you're stuck on a problem like this

1. Record the exact input contract. Include size bounds, numeric ranges, structural requirements and whether empty objects are allowed. The generator and both solutions must share this contract.
2. Start with a small independent reference. Enumerate choices or segments directly, using a form you can prove correct. Test it with hand-worked examples before trusting it.
3. Design distributions around likely mistakes. Include smallest lengths, repeated values, zero, large magnitudes, all-negative cases and ordered or adversarial arrangements as applicable. Use explicit valid constructions for trees and permutations.
4. Compile once, then run the fixed executables over a sequence of seeds. Make timeouts and exit status part of the experiment.
5. Capture one generated input and pass it unchanged to both programs. Compare outputs with an appropriate checker. If the reference itself fails, correct the oracle before judging the candidate.
6. On a mismatch, save the actual input, seed, outputs and statuses. Keep the faulty source or version as well. An edited generator may not reproduce the same data from the original seed.
7. Reduce the input while preserving legality and the failure you are investigating. For arrays, deleting elements and decreasing values are natural transforms. For graphs or other structured inputs, use transformations that respect their invariants.
8. Trace the first divergent state. Fix the violated invariant, then run the reduced and original cases, fixed regression tests, random tests and separate maximum-size experiments.

A correct slow oracle can be surprisingly small. For maximum subarray, fix a left endpoint, extend a right endpoint and maintain the running sum. The two loops cover every nonempty segment, so the maximum is correct. The fast recurrence derives from a different partition of the choices: a segment ending here either starts here or extends the previous best ending segment. Their distinct reasoning gives a meaningful cross-check.

A reproducible error is a concrete learning opportunity. If a negative singleton yields zero, inspect whether the implementation accidentally permits an empty object. If a best segment must start after an earlier negative value, inspect the restart transition. If a failure only occurs when test cases are combined, inspect state reset. Distinguish the observation from your explanation, then gather evidence that supports the explanation.

Do not infer that a thousand passes prove all inputs correct. They verify a finite collection of cases. A single valid discrepancy disproves one program's contract, provided the reference and checker are correct. Retain the mathematical correctness proof and numeric bounds. Treat the tests as an implementation check and a tool for finding counterexamples.

For a performance experiment, construct a large case with a known result. An array of n equal positive values has maximum subarray sum n times that value. An all-negative array has maximum equal to its largest entry. Such patterns help assess arithmetic and complexity without requiring a quadratic oracle to enumerate twenty billion intervals.

## Cheat card

| Stage | Required evidence |
|---|---|
| generator | seed, valid grammar, meaningful modes |
| oracle | independent proof, small hand examples |
| candidate | correct task contract and numeric bounds |
| comparison | same input, exit status, proper output equivalence |
| failure | exact input, seed, both outputs and versions |
| reduction | valid smaller case, same failure category |
| repair | first broken invariant and regression rerun |

Use a fresh output directory for each investigation. Compile before the seed loop. Preserve the actual generated input. Keep a fixed list of useful past failures and run it whenever a related snippet changes.

### Book shelf

[[book:GCP:323|Guide to Competitive Programming, PDF pages 323-324]] discusses generated tests and comparing fast and brute-force programs. [[book:PEARLS:59|Programming Pearls, PDF pages 59-64]] describes using a test harness and exercising small functions with independent checking and assertions. The running generator, oracle and comparison script here are original runnable examples.

### Local workflow

The source files live in learn/code/CON-08. From the project root, run the comparison script with an explicit candidate, test count and fresh output directory. Then run the reducer on a failure directory that contains the oracle and candidate executables and the saved input. A correct candidate run writes no failure input. A mismatch run records the differing outputs; it returns a failure process status so that a surrounding script can detect the result.

The exercises below practise the components of this pipeline independently. The first validates a simple generator contract. The second writes a small exhaustive oracle. The third compares unique integer output sequences while respecting missing tokens. The fourth accepts a deletion only if the original disagreement remains on a legal nonempty array. After each task, reproduce its sample and explain the invariant that makes your implementation safe. Use the local checker as a feedback tool and invent at least one new boundary case after passing it.


### Practice assignment

#### Task 01: Check the generator

Read claimed length n and actual token count m, followed by m signed values. Print VALID if 1<=n<=25, m=n and all values have absolute value <=1000000000; otherwise print INVALID.

**Constraints.** -10 <= n <= 100; 0 <= m <= 100; tokens fit signed 64 bits and have absolute value <= 10^12.

**Output.** Print VALID or INVALID.

**Sample input**

```input
3 3
-5 0 8

```

**Sample output**

```output
VALID
```

Claimed length three and actual count three with values -5,0,8 is valid.

<details class="spoiler">
<summary>A hint for task 01</summary>

Check size, actual count and value bounds independently.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0 0


```

```output
INVALID
```

```input
2 1
1

```

```output
INVALID
```

```input
26 26
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0

```

```output
INVALID
```

```input
1 1
1000000000000

```

```output
INVALID
```

</details>

<details class="spoiler">
<summary>Task 02: Independent oracle</summary>

Read n followed by n signed integers. Print the maximum sum of a nonempty contiguous subarray using enumeration of all endpoints.

**Constraints.** 1 <= n <= 5000; absolute values <= 1000000000.

**Output.** Print one integer.

**Sample input**

```input
5
-6 4 -1 4 -9

```

**Sample output**

```output
7
```

For -6,4,-1,4,-9 the segment 4,-1,4 gives seven.

<details class="spoiler">
<summary>A hint for task 02</summary>

Fix a left endpoint and extend right with a running sum.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1
-5

```

```output
-5
```

```input
1
0

```

```output
0
```

```input
2
-4 7

```

```output
7
```

```input
3
-8 -3 -7

```

```output
-3
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: First differing token</summary>

Read lengths n and m, then two lists of integer output tokens of those lengths. Print the first one-based token position at which they differ, counting a missing token as a difference. If the token lists are identical, print zero.

**Constraints.** 0 <= n,m <= 200000; each token fits signed 64 bits.

**Output.** Print one integer.

**Sample input**

```input
3 3
1 2 3
1 2 4

```

**Sample output**

```output
3
```

Lists [1,2,3] and [1,2,4] first differ at position three.

<details class="spoiler">
<summary>A hint for task 03</summary>

Compare aligned tokens then check the lengths.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0 0



```

```output
0
```

```input
0 1

1

```

```output
1
```

```input
2 1
1 2
1

```

```output
2
```

```input
1 1
1
1

```

```output
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: One safe deletion</summary>

Read n and n integers. Define OLD as the maximum prefix sum over nonempty prefixes, and RIGHT as the maximum sum of a nonempty contiguous segment. If OLD and RIGHT differ on the original array, find the smallest one-based index whose removal leaves a nonempty array where they still differ. Print that index, or zero if there is no such deletion or the original answers agree.

**Constraints.** 1 <= n <= 100; absolute values <= 1000000000.

**Output.** Print one integer.

**Sample input**

```input
3
-4 7 -2

```

**Sample output**

```output
2
```

For -4,7,-2, the old value is three and the correct value is seven. Removing index one gives 7,-2, where both answers are seven. Removing index two gives -4,-2, where the old answer is -4 and the correct answer is -2. The smallest deletion index is two.

<details class="spoiler">
<summary>A hint for task 04</summary>

Evaluate the failure predicate on the original, then on each allowed deletion in order.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1
-1

```

```output
0
```

```input
2
1 2

```

```output
0
```

```input
3
1 -4 5

```

```output
1
```

```input
3
-7 2 3

```

```output
2
```

</details>

</details>

### Where to return if you get stuck

Task 01: revisit input legality in [[CON-08.01]].

Task 02: revisit the brute proof in [[CON-08.02]].

Task 03: revisit output equivalence in [[CON-08.02]].

Task 04: revisit the preserved-failure invariant in [[CON-08.03]].
