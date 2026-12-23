---
id: CON-08.01
title: "Generator"
level: L5
hard: false
prereqs: [GR-03]
cues: ["generator"]
---

> [!story]
> A candidate program has passed many samples but fails a hidden test. You decide to generate thousands of small cases. Your first generator produces independent positive integers. The candidate keeps passing, even though it actually mishandles all-negative arrays. The generator explores a narrow part of the input domain. A useful test generator must be legal, reproducible and deliberately varied.

### The picture

> [!picture] A test track with several weather conditions
> A vehicle that completes a thousand laps on a dry road has not been tested on ice. Choose a few weather modes before each lap: dry, wet, icy and steep. The laps are generated automatically, but their distributions are designed to expose different mistakes.
>
> | In the situation | In the method |
> |---|---|
> | weather mode | input distribution |
> | lap | one valid generated input |
> | recorded weather seed | reproducible random state |
> | safety boundaries | problem's stated constraints |

![A seed selects a mode, then a small legal instance, followed by an independent validity check.](img/01.svg)

### The idea in plain words

A generator makes test inputs, usually with a deliberately small size for differential testing. Use a seed to recreate its random choices. Choose several modes that represent both ordinary and troublesome cases. Guarantee that generated values, sizes, indices and relationships meet the specification.

The generator is a program too. It needs its own checks. If it produces invalid input, an ensuing failure may say nothing about the candidate's correctness on the stated domain.

### A tiny example by hand

Our running example asks for the largest sum of a nonempty contiguous subarray. An input consists of a positive length n, followed by n signed values within the permitted range. A useful small generator chooses among several modes.

| Mode | Example array | Possible defect exposed |
|---|---|---|
| singleton | [-5] | incorrect initialisation |
| all negative | [-8,-3,-7] | accidentally allowing empty subarray |
| all zero | [0,0,0] | ties and zero state |
| alternating extremes | [10^9,-10^9,10^9] | overflow or cancellation |
| sorted increasing | [-4,-1,2,4] | boundary and restart behaviour |
| sorted decreasing | [4,2,-1,-4] | ending before the final position |

> [!pause] Why should the oracle generator use a small length even if n can be 200,000?
> Think about how the reference will calculate its answer.

The reference may enumerate every nonempty subarray. At n=25 this creates only 325 intervals. At n=200,000 there are 20,000,100,000 intervals. The small generator lets us compare against an independent brute force rapidly.

The six modes do not cover every possible defect. They make several meaningful regions accessible, including cases a purely uniform positive generator could miss. Add a new distribution when you discover an important bug class.

### The precise version

A reproducible generator can use a local mt19937_64 engine with a seed given on the command line. The driver selects a seed, invokes the program, and captures its standard output as the test input.

{{code: CON-08/gen.cpp}}

Here the mode and length come from the engine. Each generated number is mapped into a small range by taking a remainder and then shifting the value. Some modes override the values. Others sort them. The script prints n followed by exactly n numbers, using the specified input format.

The modulo operation on a uniform engine result can introduce a tiny distribution bias when the bound does not divide the engine's range. For stress testing here, the requirement is to hit varied legal inputs rather than sample an exact probability model. If uniformity itself matters, use uniform_int_distribution. Document the intended distribution and numeric transformation.

The comparison driver expects exactly this input format and a deterministic candidate. It uses the same seed to invoke the generator afresh, and keeps the resulting data when a mismatch appears.

{{code: CON-08/compare.py}}

For a candidate with its own random choices, record its seed too if possible. Repeating the generator seed alone may reproduce the input but not the candidate's internal behaviour. A good failure record includes both the actual input and the program versions or source hashes.

### Why it works

The generator's role in the correctness argument is to choose valid test inputs. For the maximum-subarray problem, it always chooses n>=1. Its loops generate exactly n values. Each ordinary mode gives values between -10 and 10; the all-negative mode stays between -10 and -1; the extreme mode uses plus or minus one billion. Sorting preserves the exact multiset of values and length. Thus each produced instance meets the intended small-test constraints.

A comparison can only refute the candidate on a valid generated input, provided the oracle and output comparator are correct. The generator does not establish the candidate's correctness because finite samples leave other inputs untested. Its value lies in exposing relevant classes of behaviour repeatedly and finding reproducible failures.

To understand why distribution matters, suppose a bug appears only when all values are negative. If each random value has equal probability of being positive or negative, the probability of an all-negative array of length twenty is 1/2^20. Even one thousand such independent cases are unlikely to expose it. A dedicated all-negative mode creates that region frequently. Similarly, a generator that chooses every length between one and one hundred thousand uniformly will rarely produce a singleton. Choosing a mode that forces length one ensures those boundary paths are exercised.

The seed provides deterministic reproduction for a fixed generator and engine implementation. If you edit the generator's number or order of random draws, the same seed may produce a different input. Therefore save the actual test input as well as the seed. This gives a durable reproduction independent of future generator changes.

### What it costs

A small generator creates a length-n instance in O(n) time, or O(n log n) in modes that sort. Running the reference often dominates. If a comparison driver launches thousands of individual processes, process startup may also be expensive. Compiling executables inside every test iteration would waste substantial work; compile once before the loop.

Choose the small-size distribution based on oracle complexity. A cubic graph oracle may be comfortable on twenty vertices. A subset oracle with 2^n choices may need n around ten or twelve to support a thousand rounds. A quadratic array oracle can usually handle dozens or hundreds of items. Calibrate the test budget with a few runs rather than assuming a universal maximum.

Keep maximum-size tests separate. A giant legal input tests time, memory and possible arithmetic overflow. It may not be feasible to run the slow oracle on it. Construct a known-answer pattern, such as an array of 200,000 equal positive values, whose nonempty maximum is n times that value. Then test the candidate's execution and exact result. An all-negative maximum array provides another known-answer pattern: the greatest individual value is the answer.

### Example problem E1: Generating a valid tree

A task uses a connected undirected tree with n vertices. Generating n-1 arbitrary random edges does not guarantee a tree. It may create a cycle and disconnect another vertex.

One simple valid generator labels vertices 0 through n-1. For each vertex i=1 through n-1, choose a parent uniformly from earlier vertices 0 through i-1 and connect them. Every new vertex attaches to the existing connected graph, so the graph remains connected. Each insertion adds one new vertex with one edge, which cannot introduce a cycle. Finally shuffle labels if the algorithm should not rely on increasing vertex order.

This distribution creates a variety of rooted shapes but does not sample all labelled trees uniformly. It also rarely gives a long chain at large n. Add modes for a chain, a star and perhaps a tree with uneven subtrees. Each mode has a simple validity proof. For a recursive traversal, the chain mode can expose stack-depth problems that random branching often misses.

The same principle applies to graphs, permutations and geometry. Generate objects by a construction that guarantees the stated properties. For a permutation, shuffle the list of distinct labels instead of picking each label independently. For sorted intervals, create two endpoints and order them. If the statement promises distinct points, avoid duplicate coordinates deliberately.

### Example problem E2: Counterexample-focused distributions

A candidate computes the sum of the k smallest numbers. The likely errors include confusing k=0 with k=1, sorting in descending order, using a narrow sum type, or mishandling duplicates near the cutoff.

Build a test distribution that includes a mode with k=0, a mode with k=n, repeated values, ascending and descending arrays, and large positive values. For small sizes, the oracle can sort the array and sum its first k values. Include n=1. When constructing the generator, ensure k is always between zero and n, not independently drawn from a fixed large bound.

After a mismatch, add the failing input to a fixed regression list. Then add a mode that covers the general pattern, for example all equal values with varied k. Re-running a suite containing only the failure can verify the specific fix; the wider mode helps expose nearby bugs that the same patch could leave.

### Example problem E3: Exhaustively sample a small domain

If a problem's relevant small domain is tiny, exhaustive generation can be better than random generation. To check a binary-array routine for lengths up to six, enumerate every binary mask of each length. There are 2+4+8+16+32+64=126 nonempty-length arrays. If length zero is permitted it adds one more.

This exhausts every small binary case, including rare patterns. It still does not prove the algorithm for larger lengths or other input values. Combine exhaustive small tests with random mixed values and maximum-size patterns. Make the coverage claim precise: what was exhausted, and what was only sampled?

For the maximum-subarray demonstration, an exhaustive set of values {-1,0,1} over lengths up to five gives 3+9+27+81+243=363 arrays. Each is cheap to check using a quadratic oracle. Such a domain covers sign changes and ties, but large magnitudes are needed for numeric-overflow tests.

### Where the picture breaks

Real test tracks can reproduce the same weather imperfectly. A seeded generator can reproduce its choices for a fixed implementation, but it still samples only selected distributions. The seed alone is not a permanent record if the source changes. Save the input itself.

### Mistakes and misconceptions

> [!watch] Generating inputs that the statement forbids
> The task speaks of a non-empty array, and your generator sometimes gives `n = 0`. The two programs differ there, and you search for a bug that does not exist. Read each limit from the statement, and write it into the generator.

> [!watch] Using one kind of numbers only
> With positive numbers alone, the best sum is always the whole array. A program that starts its maximum at 0 passes all these tests and fails on `[-5]`. Mix the kinds: all negative, all equal, zeros, alternating signs, very small sizes.

> [!watch] Taking a new seed from the clock each time
> Test 417 fails, you start again, and the failure is gone. Calls within the same second may even give the same "random" test. Pass the seed as an argument and print it with each failure. The same seed must give the same test.

> [!watch] Mixing remarks into the input
> A line such as "mode 3" on standard output becomes part of the test. The program reads it as a number and fails, or reads nothing. Send remarks to `cerr`. Look at one generated file by eye before you start a thousand tests.

> [!watch] Building a tree from random edges
> Seven random edges on eight vertices are rarely a tree: there are loops, repeated edges or separate parts. The programs then behave in unpredictable ways. Build it so that it must be valid: join each vertex `i > 1` to a random smaller one.

> [!watch] Giving the slow program large inputs
> A brute force with `2^n` steps never finishes for `n = 100`. You wait and learn nothing. Use two kinds of tests: many tiny ones, where answers are compared, and a few of maximum size, where only the time of the fast program counts.

> [!watch] Recording only the seed
> You note "seed 17 fails" and improve the generator the next day. Now it draws one more number at the beginning, and seed 17 gives a quite different input. The failing case is lost. Save the input itself in a file. The seed is only a handy extra.

### Check yourself

Why force singleton cases?

<details class="answer">
<summary>Hit the edge reliably</summary>

If the length is drawn evenly from a large range, the length 1 almost never appears.

</details>

How do you create a valid random permutation?

<details class="answer">
<summary>Keep all labels</summary>

Write down each label once, and shuffle the list. Then nothing repeats and nothing is missing.

</details>

What makes a growing-parent tree connected?

<details class="answer">
<summary>Attach each new vertex</summary>

Every vertex except the first is attached to an earlier connected vertex.

</details>

Does a fixed seed mean the input stays identical after generator edits?

<details class="answer">
<summary>Draw order matters</summary>

No. A single extra random draw shifts all later ones, so the same seed can give a different input.

</details>

Why separate performance tests?

<details class="answer">
<summary>Oracle cost</summary>

The slow program would not finish on maximum input. There you test the time and not the answer.

</details>

When is exhaustive small-domain testing practical?

<details class="answer">
<summary>Count cases</summary>

When there are few enough objects to test them all, for example all `2^10` strings of length 10. Then no case is left to chance.

</details>

### Change one thing

Change the array generator's task from nonempty maximum subarray to a problem allowing an empty input. Introduce n=0 only if the candidate and oracle both implement the new output rule. Existing stress results under the earlier contract still describe that earlier task.

### Variants and extensions

Property-based testing frameworks can generate and shrink structured inputs automatically. A small explicit generator remains useful in contest work because you can audit its validity and control which distributions it targets.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: CON-08/01.trace.md}}

### Quick recap

Generate legal small inputs with explicit seeds and purposeful distributions. Preserve the exact failing input, test the generator's own contract, and keep maximum-size experiments separate.
