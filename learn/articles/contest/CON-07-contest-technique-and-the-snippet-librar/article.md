## The 60-second version

**A contest routine reduces avoidable errors under time pressure.** Read likely tasks and constraints before committing. Choose a useful next milestone, prove the algorithm, implement it with a clear contract, test the boundary cases and reassess your use of time.

Keep a small snippet library you can reconstruct from memory. The six tools reviewed here are DSU, Fenwick tree, segment sum, modular exponentiation, modular binomial coefficients and Dijkstra. Know their input assumptions and output guarantees. Match the problem to the tool before copying code.

When a fast algorithm is difficult to test, compare against a small independent brute force. Generate legal cases, check results according to the output specification, and save a failing case for investigation.

## Use this when

You recognise a familiar technique but are unsure how it fits the problem. Write the contract first. A DSU supports merging equivalence classes, but it cannot undo arbitrary merges. A Fenwick tree supports prefix sums and additive changes, while a sum segment tree also offers a convenient point-replacement interface. Dijkstra requires nonnegative edge weights. These limitations are part of knowing the technique.

You need to decide which problem receives the next block of contest time. Estimate difficulty using the actual constraints and your current understanding. A task that appears hard may become simple after one observation; another may have an unnoticed large bound. Use a checkpoint rather than a rigid promise about solve time.

You received a rejection and need evidence. A small independent oracle can separate a logical failure from a guess about the implementation. Keep the generator and outputs so the exact disagreement can be replayed. For performance tests, use maximum-size patterns with known answers when a slow oracle cannot handle them.

## When you're stuck on a problem like this

1. Restate the question in your own words. What does a valid output contain? Is an empty object allowed? Are index identities important? How are ties resolved?
2. Estimate the number of operations and the largest data structure. Read the maximum n, total input over test cases, numeric value ranges and memory limit. Check nested loops and expensive copies.
3. Decide what your proof must establish. For greedy algorithms, identify the exchange or invariant. For dynamic programming, state the meaning of each state. For a graph problem, justify the mapping and edge conditions.
4. Match the snippet's interface. Confirm index base, inclusive or exclusive endpoints, add versus set, modulus and numeric preconditions. Adapt only what the task needs, and test changed assumptions.
5. Verify arithmetic before coding. If the expression can overflow a signed type, choose a suitable representation before computing it. Converting the result after overflow is too late.
6. Make a boundary-test list. Include smallest legal inputs, extreme values, duplicate keys, previously empty or unreachable states, multiple cases and maximum-size conditions.
7. If the candidate differs from an oracle, inspect the exact input before editing. Find the first state where their reasoning diverges. Fix the violated invariant and repeat the original failure.
8. Set a point to reassess when the core idea remains uncertain. Preserve useful observations and counterexamples, then consider another task. The best decision depends on the contest's scoring format.

A snippet library is a learning aid. The goal is to be able to write each routine from its invariant. Start with an empty source file and reconstruct DSU, then prove why joining roots preserves component membership. Do the same for Fenwick blocks, segment tree nodes, repeated squaring, factorial inverses and shortest-path finalisation. Check the result against tiny cases before comparing with the library.

When you first learn a routine, avoid packaging many unrelated features together. A sum segment tree should state what it stores. A generalised version can later use a combine operation and identity. That change adds contracts which you must also understand. A small, explicit tool is easier to debug during a contest.

For testing, choose a simple reference whose reasoning differs from the candidate. If both routines share a complicated optimisation, they may share its mistake. Validate the data generator too. A graph generator with invalid vertices or negative weights is not testing the stated Dijkstra contract. Save the generator seed, full input and both outputs when an unexpected result occurs.

## Cheat card

| Need | Tool and contract |
|---|---|
| components under joins | DSU; valid vertices, no arbitrary deletion |
| additive range sums | Fenwick; add delta, prefix(r) covers [0,r) |
| point set and sum range | iterative segment tree; set replacement, [l,r) |
| a^e modulo p | repeated squaring; nonnegative exponent, safe products |
| nCr modulo prime | factorial inverse table; N<p and n<=N |
| shortest nonnegative paths | Dijkstra; stale entries skipped, finite answers below INF |
| test uncertain candidate | valid generator + independent oracle + appropriate comparison |

Before submission: read the output format, check bounds, check index conversion, run samples and targeted boundary cases. After rejection: classify the verdict, preserve evidence and change only what addresses the discovered problem.

### Book shelf

[[book:GCP:339|Guide to Competitive Programming, PDF pages 339-341]] discusses preparation and using contest time. [[book:PAPS:325|Principles of Algorithmic Problem Solving, PDF pages 325-331]] covers competitive programming strategy. [[book:CP4-1:48|Competitive Programming 4 Book 1, PDF pages 48-52]] discusses testing, verdicts and the practical workflow. [[book:GCP:323|Guide to Competitive Programming, PDF pages 323-324]] explains stress testing with candidate and reference implementations. [[book:PEARLS:58|Programming Pearls, PDF pages 58-71]] develops systematic testing and assertions.

### Before practice

The four original tasks give a short simulated contest. Read all four first, then choose your solving order. The aim is to practise matching the statement to a contract, selecting appropriate arithmetic and testing your own code. Reconstruct the needed routine before using the library if you have time. After each solution, name one independent oracle and one boundary that could expose a bug. The sample outputs are only a starting point. Repeat a missed implementation from memory on another day until the invariants become familiar.


### Practice assignment

#### Task 01: Connected stations

Read n,m followed by m pairs of zero-based endpoints of undirected links. Print the number of stations connected to station zero, including station zero.

**Constraints.** 1 <= n <= 200000; 0 <= m <= 200000; endpoints in [0,n).

**Output.** Print one integer.

**Sample input**

```input
4 2
0 1
2 3

```

**Sample output**

```output
2
```

For four stations and links 0-1 and 2-3, station zero is in a component of size two.

<details class="spoiler">
<summary>A hint for task 01</summary>

Read all constraints and use the DSU merge contract.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0

```

```output
1
```

```input
4 0

```

```output
1
```

```input
3 2
0 1
1 2

```

```output
3
```

```input
2 2
0 0
1 1

```

```output
1
```

</details>

<details class="spoiler">
<summary>Task 02: Changing balances</summary>

Read n,q and n signed balances. Each of q operations is either 1 i d (add delta d to index i) or 2 l r (print sum over half-open range [l,r)). Print an answer for each query.

**Constraints.** 1 <= n,q <= 200000; valid zero-based indices and half-open ranges; initial balances and deltas have absolute value <= 10^9.

**Output.** Print each range sum on its own line.

**Sample input**

```input
3 3
3 1 4
2 1 3
1 1 8
2 1 3

```

**Sample output**

```output
5
13
```

For 3,1,4, query [1,3) prints five. Adding eight to index one then querying prints thirteen.

<details class="spoiler">
<summary>A hint for task 02</summary>

Fenwick add is a delta; use its range interface.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 1
0
2 0 1

```

```output
0
```

```input
1 1
5
2 0 0

```

```output
0
```

```input
2 1
-1 -2
2 0 2

```

```output
-3
```

```input
2 2
1 2
1 0 -2
2 0 2

```

```output
1
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Team query</summary>

Read N and q, then q pairs n,k. For each, print C(n,k) modulo 1000000007, with zero for k>n.

**Constraints.** 0 <= n <= N <= 200000; 1 <= q <= 200000; 0 <= k <= 200000.

**Output.** Print q integers on separate lines.

**Sample input**

```input
5 2
5 2
5 0

```

**Sample output**

```output
10
1
```

C(5,2)=10, C(5,0)=1.

<details class="spoiler">
<summary>A hint for task 03</summary>

Prepare factorial and inverse factorial arrays once.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0 1
0 0

```

```output
1
```

```input
3 1
2 3

```

```output
0
```

```input
5 1
5 5

```

```output
1
```

```input
7 2
7 1
7 6

```

```output
7
7
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Delivery detour</summary>

Read n,m followed by m directed edges u v w. Print the shortest distance from vertex zero to vertex n-1, or -1 if unreachable.

**Constraints.** 1 <= n <= 200000; 0 <= m <= 200000; zero-based endpoints; 0 <= w <= 10^9.

**Output.** Print one integer.

**Sample input**

```input
4 4
0 1 5
0 2 1
2 1 2
1 3 1

```

**Sample output**

```output
4
```

Edges 0->1 cost five, 0->2 cost one, 2->1 cost two, 1->3 cost one give shortest distance four.

<details class="spoiler">
<summary>A hint for task 04</summary>

Ignore stale queue entries.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0

```

```output
0
```

```input
2 0

```

```output
-1
```

```input
2 1
0 1 0

```

```output
0
```

```input
2 2
0 1 8
0 1 2

```

```output
2
```

</details>

</details>

### Where to return if you get stuck

Task 01: see the DSU contract in [[CON-07.02]].

Task 02: see the Fenwick and segment contracts in [[CON-07.02]].

Task 03: see modular exponentiation and nCr in [[CON-07.02]].

Task 04: see Dijkstra and the stress example in [[CON-07.02]] and [[CON-07.03]].
