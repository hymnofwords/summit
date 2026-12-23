## The 60-second version

A 2-SAT formula is a conjunction of clauses of at most two Boolean literals. The clause a OR b produces two directed implications, NOT a -> b and NOT b -> a. Use two vertices per variable, one false literal and one true literal. Negating an encoded literal flips its lowest bit.

Find the strongly connected components of the implication graph. A formula is impossible exactly when some variable's two opposite literals share an SCC. Otherwise choose the literal whose component lies later in a source-to-sink topological order. Every edge has a complementary reversed edge, which proves this assignment cannot violate an implication.

When modelling two-option problems, turn a forbidden pair of choices into NOT a OR NOT b. For the AtCoder Library, pass each clause as two variable indices and the corresponding Boolean truth values, then call satisfiable before retrieving answer.

General 3-SAT is NP-complete. Its clauses are not equivalent to the same pair-of-implications model. For small instances, unit propagation and exhaustive branching can give an exact solution.

## Use this when

- Each decision has two alternatives represented by one Boolean variable.
- Constraints forbid pairs of specific choices or imply one choice from another.
- The original goal is feasibility or any satisfying assignment.
- Clauses contain no more than two literals, or a proven equivalent 2-CNF model is available.

If you need the minimum number of selected variables, a lexicographically optimal witness or a count of all assignments, additional analysis is required. The ordinary SCC solution answers existential feasibility and gives one witness. Its runtime is linear in the graph you build, so check whether generating all pairwise conflicts is itself feasible.

## When you're stuck on a problem like this

Write the variable meanings first. For a forbidden pair, identify the two literals describing the invalid combination, then negate both. Draw the two implications for a clause and verify their contrapositive symmetry. Check the literal ID convention with a unit clause requiring true and a unit clause requiring false. Then test contradictory units, disconnected variables and a formula with several satisfying assignments.

When recovering witnesses, compare SCC positions rather than raw literal IDs. If your SCC routine supplies sink-first order, reverse the comparison or explicitly sort the condensation graph. If a judge accepts any valid assignment, validate the returned witness against the original clauses rather than demanding equality with one particular brute-force solution.

For a general SAT question, check whether a remaining clause really forces one literal. If two unknown alternatives remain, unit propagation cannot choose either individually. Branch or use a method appropriate to the formula family.

## Cheat card

| Rule | Clause form |
|---|---|
| a OR b | Edges NOT a -> b and NOT b -> a |
| a implies b | NOT a OR b |
| Cannot choose a and b together | NOT a OR NOT b |
| Force a | a OR a |
| Exactly one of a,b | (a OR b) AND (NOT a OR NOT b) |
| a equivalent to b | Both implication clauses |
| Unsatisfiable | comp[lit(i,false)] equals comp[lit(i,true)] for a variable |
| Assignment (source-first SCCs) | comp[true] > comp[false] |

Building the formula and computing SCCs cost O(n+m), where m counts generated clauses. The custom SCC passes use explicit stacks. ACL add_clause accepts two zero-based variable indices and two required Boolean values, not encoded literal IDs. Retrieve answer only after satisfiable succeeds.

### Book shelf

[[book:CPH:170|CPH pp. 170–171, 2SAT problem]] and its continuation on p.172 derive implication edges, the SCC criterion and reverse topological assignments. [[book:GCP:214|GCP pp. 214–215, 12.1.2]] covers the same construction, the complementary implication property and the distinction from 3-SAT. [[book:CP4-2:191|CP4-2 pp. 191–192, 8.6.9]] discusses literal encoding, SCC decisions and general SAT backtracking. [[book:MCS:70|MCS p.70, The SAT Problem]] introduces satisfiability and the exponential truth-table approach. The official ACL 2-SAT documentation is attached as an external resource for the library contract.

A useful maximum-size test is a long implication chain with a forced first literal. It exercises iterative traversal and propagation without requiring a quadratic number of clauses.

### Before practice

Rebuild the implication graph for a unit clause and for a forbidden pair. Explain why mutual reachability of opposite literals is impossible. Derive the order contradiction in the assignment proof. Then convert a two-option scheduling rule into clauses and check all four local combinations. Finally identify why a three-literal disjunction does not produce two individual compulsory implications. Test the small general SAT solver on formulas with a forced assignment and a contradiction.

### Practice assignment

#### Task 01: Two-literal feasibility

Read n m, then m pairs of nonzero signed literals a b. Positive i means variable i is true and negative -i means variable i is false, with one-based variable numbers. Decide whether every clause (a OR b) can hold simultaneously.

**Constraints.** 1<=n<=200,000, 0<=m<=200,000. Every literal magnitude is between 1 and n.

**Output.** Print YES if a satisfying assignment exists and NO otherwise.

**Sample input**

```input
3 3
1 1
-1 2
-2 3

```

**Sample output**

```output
YES
```

The sample forces x1 true, requires x1 to imply x2, and x2 to imply x3. Setting all three true works.

<details class="spoiler">
<summary>A hint for task 01</summary>

Build both implications per clause. Check whether any opposite literal pair lies in the same SCC.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0

```

```output
YES
```

```input
1 2
1 1
-1 -1

```

```output
NO
```

```input
2 2
1 -1
2 -2

```

```output
YES
```

```input
3 4
1 2
1 -2
-1 3
-1 -3

```

```output
NO
```

</details>

<details class="spoiler">
<summary>Task 02: Recover the unique schedule</summary>

Read n m followed by m pairs of signed nonzero literals as in Task 01. The input is guaranteed to have either no satisfying assignment or exactly one satisfying assignment. Determine feasibility and output the assignment when it exists.

**Constraints.** 1<=n<=200,000, 0<=m<=200,000. Literal magnitudes are between 1 and n.

**Output.** Print NO on its own line if impossible. Otherwise print YES, then n zero-or-one values in variable order. The unique-witness guarantee permits an exact output checker.

**Sample input**

```input
3 3
1 1
-1 2
-2 -3

```

**Sample output**

```output
YES
1 1 0
```

Forcing the first variable true and adding implications first -> second and second -> NOT third uniquely determines 1 1 0.

<details class="spoiler">
<summary>A hint for task 02</summary>

Use the later SCC in source-to-sink order, or ACL's documented assignment interface.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 1
1 1

```

```output
YES
1
```

```input
1 1
-1 -1

```

```output
YES
0
```

```input
1 2
1 1
-1 -1

```

```output
NO
```

```input
4 4
1 1
-1 2
-2 3
-3 4

```

```output
YES
1 1 1 1
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Conflicting pickup choices</summary>

Read n m. Every item has exactly one of options 0 and 1. Each of m lines gives u a v b, forbidding the simultaneous choice of option a at item u and option b at item v. Determine whether there is any valid selection.

**Constraints.** 1<=n<=200,000, 0<=m<=200,000. Item indices are zero-based. Options are 0 or 1. Both items in a constraint may be the same.

**Output.** Print YES if a valid selection exists and NO otherwise.

**Sample input**

```input
3 4
0 1 1 1
0 0 2 1
1 0 2 0
0 0 0 0

```

**Sample output**

```output
YES
```

The constraints forbid A first and B first, A second and C first, and B second and C second, while forcing A first by forbidding A second twice. The selection A=1,B=0,C=1 works.

<details class="spoiler">
<summary>A hint for task 03</summary>

Negate both literals in each forbidden combination to obtain a clause.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0

```

```output
YES
```

```input
1 2
0 0 0 0
0 1 0 1

```

```output
NO
```

```input
2 3
0 0 1 1
0 1 1 0
0 0 0 0

```

```output
YES
```

```input
1 1
0 0 0 1

```

```output
YES
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Small general SAT</summary>

Read n m then m triples of signed nonzero literals. Each clause is an OR of its three literals; every clause must be true. Decide whether a satisfying assignment exists. Repeated literals are allowed.

**Constraints.** 1<=n<=18, 0<=m<=200. Literal magnitudes are between 1 and n.

**Output.** Print YES if satisfiable and NO otherwise.

**Sample input**

```input
3 3
1 2 3
-1 -1 -1
-2 -2 -2

```

**Sample output**

```output
YES
```

The sample includes a OR b OR c and repeated negative literals forcing a and b false. Setting c true satisfies the formula.

<details class="spoiler">
<summary>A hint for task 04</summary>

Propagate a unit clause when its only remaining literal must be true; branch on an unknown variable when propagation stops.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0

```

```output
YES
```

```input
1 2
1 1 1
-1 -1 -1

```

```output
NO
```

```input
2 2
1 -1 2
2 -2 1

```

```output
YES
```

```input
3 4
1 2 3
-1 -1 -1
-2 -2 -2
-3 -3 -3

```

```output
NO
```

</details>

</details>

### Where to return if you get stuck

Task 01: [[GR-11.01]] and [[GR-11.02]] for graph construction and SCC criterion.

Task 02: [[GR-11.03]] and [[GR-11.05]] for assignment recovery.

Task 03: [[GR-11.04]] for modelling forbidden pairs.

Task 04: [[GR-11.06]] for small general SAT and unit propagation.
