---
id: GR-11.05
title: "AtCoder Library two_sat"
level: L6
hard: true
prereqs: [GR-11.04]
cues: ["AtCoder Library two_sat"]
---

> [!story]
> You have derived a correct 2-SAT model during a contest, but implementing two graph traversals from scratch takes time and creates opportunities for polarity and ordering mistakes. The AtCoder Library provides a two_sat object whose interface accepts the Boolean values that make each literal true. The library handles graph construction, SCC detection and assignment recovery internally.

### The picture

> [!picture]
> Imagine handing a list of two-choice rules to a trusted scheduling desk. Rather than drawing every implication arrow yourself, you tell the desk which two switch settings make each clause true. It processes the complete list and returns whether a valid schedule exists, along with one valid schedule when possible.
>
> | In the situation | In the method |
> |---|---|
> | Number of switches | Constructor two_sat(n) |
> | Two allowed settings in one clause | add_clause(i,f,j,g) |
> | Feasibility check | satisfiable() |
> | Returned switch settings | answer() |

![The ACL workflow constructs the solver, adds clauses, checks feasibility and retrieves a valid assignment.](img/05.svg)

### The idea in plain words

AtCoder Library's two_sat class stores a formula consisting of two-literal clauses. You create an object with the number of Boolean variables, add clauses and call satisfiable.

The API does not ask you to supply graph literal IDs. Instead, each literal is expressed by a variable index and a Boolean value. The call add_clause(i,f,j,g) represents the logical clause (xi equals f) OR (xj equals g).

If satisfiable returns true, answer returns a vector of Boolean values, one for each variable. Those values satisfy all clauses included in the last successful feasibility check.

The most important task remains modelling. The library cannot determine whether a pair of configuration options conflicts or whether a rule needs to be negated. You must express those requirements accurately before passing them to the API.

### A tiny example by hand

Use variables x0, x1 and x2. We require x0=true, x0 implies x1, and x1 implies NOT x2.

The unit clause requiring x0 is (x0=true) OR (x0=true). Call add_clause(0,true,0,true).

The implication x0 -> x1 becomes NOT x0 OR x1. Call add_clause(0,false,1,true).

The implication x1 -> NOT x2 becomes NOT x1 OR NOT x2. Call add_clause(1,false,2,false).

| Desired rule | ACL arguments |
|---|---|
| x0 forced true | (0,true,0,true) |
| x0 implies x1 | (0,false,1,true) |
| x1 implies NOT x2 | (1,false,2,false) |

These clauses force x0=true, then x1=true, then x2=false. The solver should return true and the assignment [true,true,false].

Suppose we add a fourth clause forcing x2=true. Its call is add_clause(2,true,2,true). The solver must now return false when it checks the expanded formula. The old successful answer belongs to the earlier formula, so do not use it as a schedule for the expanded one.

> [!pause] To forbid xi=false together with xj=true, which Boolean values should appear in add_clause?

The forbidden literals are (xi=false) and (xj=true). Negating them yields (xi=true) OR (xj=false), so call add_clause(i,true,j,false).

### The precise version

According to the official ACL documentation, include the header atcoder/twosat. Construct atcoder::two_sat ts(n), where variables are numbered from zero to n-1. The object initially has no clauses.

Call ts.add_clause(i,f,j,g) for each clause. The literals are equalities to Boolean values. For implication a -> b, first translate it to NOT a OR b. For a forbidden choice pair a and b, translate it to NOT a OR NOT b. Then express those literals as variable indices and Boolean values.

After all clauses have been added, call ts.satisfiable(). If it returns false, no satisfying assignment exists. If it returns true, retrieve ts.answer(), which returns a vector of Boolean values of length n.

The documentation permits repeated satisfiable calls. Adding more clauses and then checking again is valid. Each satisfiability call performs a new computation on all clauses currently stored. The answer method refers to the last successful call. Its vector elements are undefined if no prior satisfiability call has succeeded, or if the most recent call returned false.

The implementation in our practice source uses signed, one-based input literals. It converts sign to the Boolean value and converts the absolute magnitude to zero-based variable index. A literal -3 becomes variable index 2 with false; positive 3 becomes index 2 with true.

### Why the interface represents the same graph

The ACL clause (xi=f) OR (xj=g) has the same truth table as our two-literal clause model. It is false exactly when xi differs from f and xj differs from g.

The paired implication construction of the previous lessons applies directly to those literal values. Setting f=false means selecting the negative literal of variable i, while f=true means selecting its positive literal. The opposite literal is obtained by flipping the Boolean value.

The library implements this logical contract and the SCC satisfiability method. We independently compare its feasibility result and returned assignment against the original formula in the local stress harness, so the teaching code does not depend blindly on one implementation's output.

For example, an input line -2 3 represents (NOT x2 OR x3) in one-based variable notation. The ACL call is add_clause(1,false,2,true). This is equivalent to the implication from x2 to x3 and its contrapositive.

> [!picture]
> Picture a translator's table. Original literal notation must be converted into the exact pair expected by the library. The library accepts the condition that satisfies the literal, not the condition that violates it.
>
> | Input literal | Variable index | Required value |
> |---|---:|---|
> | +1 | 0 | true |
> | -1 | 0 | false |
> | +3 | 2 | true |
> | -3 | 2 | false |

If you instead enter a forbidden pair directly without negating its two literal values, you create a clause requiring at least one forbidden choice to hold. The solver will faithfully solve that incorrect formula.

> [!pause] A variable's first option is represented by false in your own model. Can you still use ACL?

Yes. The Boolean value is whatever your model defines. Translate each chosen condition consistently and convert the output back to the intended options.

### What it costs

The official documentation specifies O(n) construction, amortised O(1) per clause addition, O(n+m) for a satisfiability check with m accumulated clauses, and O(n) for returning the assignment.

The implication graph still has two vertices per variable and two directed implications per clause. Consequently the amount of stored graph information scales linearly with variables and clause count.

The documented maximum n is 10^8, but a practical contest limit also depends on memory and the number of clauses. For n=200,000 and m=300,000, the literal graph contains 400,000 vertices. Test resource use against the actual environment and use the stated input bounds.

Calling satisfiable after adding each clause independently would cost the sum of all repeated solve costs, potentially quadratic in the number of clauses. If the task only needs feasibility after all constraints are known, add them first and call once.

### C++20 code

{{code: GR-11/acl_example.cpp region=acl}}

The program assumes that the compiler can locate the official AtCoder headers, as on a contest environment that supplies ACL or a local environment with its include path configured. The header is not part of standard C++20.

The constructor allocates the variable set. Each input line contains two nonzero signed literals. Convert both to zero-based variables and their truth values before adding the clause. If no satisfying assignment exists, print NO and return before accessing answer. Otherwise print YES and the Boolean vector.

The local source verification uses actual ACL headers downloaded from the official open-source repository under their supplied CC0 licence, stored in the topic's verification workspace. The combined random stress program compares ACL and the custom solver against exhaustive enumeration, and checks every returned witness against the original formula.

{{code: GR-11/sat.hpp region=verify}}

This helper illustrates witness validation independent of the solver. Each clause is checked directly against the assignment. If your output is an original scheduling option rather than a Boolean value, first confirm the mapping to its Boolean representation.

### Example problem E1

A radio technician chooses either a low frequency or a high frequency for each station. Two specific choices may interfere, and some stations have forced choices. Suppose true represents high and false represents low.

For every pair of stations i,j, if both high frequencies conflict, add_clause(i,false,j,false). If i's low frequency conflicts with j's high frequency, add_clause(i,true,j,false). If their two low frequencies conflict, add_clause(i,true,j,true). If i's high frequency conflicts with j's low frequency, add_clause(i,false,j,true).

For a forced high frequency at station i, call add_clause(i,true,i,true). A forced low frequency uses false twice. After all conflicts and requirements have been added, call satisfiable.

If the result is true, convert the returned Boolean value at each index to the associated frequency. If no assignment exists, print the failure output required by the statement.

Try two stations whose high-high and low-low combinations conflict. This creates the clauses (NOT x OR NOT y) and (x OR y). They require different Boolean values. The library might choose high at x and low at y, or the reverse. Both are correct.

Force x high and the remaining valid solution forces y low. Then force y high too. The formula becomes impossible. These examples check the literal mapping and the solver-result handling, including the fact that a false satisfiability call must not supply a witness.

### Using the custom implementation and ACL together

The custom TwoSat class from this topic accepts encoded literal IDs. Its clause helper uses the two literal graph vertices directly. The ACL class accepts a variable index and a Boolean truth value instead. Mixing these two APIs can cause subtle index errors, especially if you pass a literal ID such as 2*i+1 as the variable index.

When translating a known literal ID a in our convention, its variable index is a/2 and its literal truth value is (a&1)!=0. To use ACL, pass those two fields. When translating a signed input literal, its one-based variable magnitude and sign supply the two fields directly.

The custom graph is useful for understanding, debugging and environments where ACL is unavailable. The library can reduce implementation work in supported contests, while the underlying proofs explain why the model and assignment are valid.



### Where the picture breaks

The scheduling desk metaphor assumes the desk receives correct clauses. The library cannot infer the meaning of an original constraint or repair a mistranslated forbidden combination. It also returns one feasible assignment, not necessarily the assignment optimising a separate objective.

### Mistakes and misconceptions

> [!watch] Passing graph literal IDs to ACL variable indices
> ACL wants i from zero to n-1, not 2*i or 2*i+1.

> [!watch] Handing over the forbidden combination
> `a` true and `b` true is forbidden, so you call `add_clause(a, true, b, true)`. The library reads it as "`a` or `b` must be true". Hand over what is **allowed**: `add_clause(a, false, b, false)`.

> [!watch] Forgetting that the input counts from 1
> The input `x1` belongs to index 0. If you pass 1, all clauses speak about the wrong variable, and `x_n` lies outside: the library stops with an assertion. Compute `abs(v) - 1`.

> [!watch] Reading the answer after "not satisfiable"
> If `satisfiable()` returns false, `answer()` holds no solution, but it still returns a vector. Printed, it looks like a normal result. Call it only in the branch where the test was true.

> [!watch] Expecting the values of the sample
> The library returns one valid answer, often another one than the sample shows. If the statement says "print any", that is right. To check yourself, put the values into every clause, and do not compare texts.

> [!watch] Asking after every new clause
> With 100,000 clauses, `satisfiable()` looks through everything each time: 10^10 steps. If the task asks "after which clause does it become impossible?", use binary search over the number of clauses: 17 calls.

> [!watch] Taking the header for part of C++
> `#include <atcoder/twosat>` works on AtCoder. On other judges it is a compile error. Paste the code of the class into your program there, or use your own version from the lessons before.

### Check yourself

What does add_clause(2,false,4,true) mean?

<details class="answer">
<summary>Interpret each condition as an equality.</summary>

`x2` is false **or** `x4` is true. Each pair is an index (counted from 0) and the value with which that half is satisfied.

</details>

How do you force x0=false?

<details class="answer">
<summary>Repeat its negative literal.</summary>

`add_clause(0, false, 0, false)`: both halves demand the same, so it must hold.

</details>

What is the ACL form of x0 implies x1?

<details class="answer">
<summary>Use NOT x0 OR x1.</summary>

`add_clause(0, false, 1, true)`. "If `x0`, then `x1`" is broken only by `x0` true and `x1` false. So `x0` must be false, or `x1` true.

</details>

When is answer() meaningful?

<details class="answer">
<summary>Check the latest solve status.</summary>

Directly after `satisfiable()` returned true for the current clauses.

</details>

Can you call satisfiable more than once?

<details class="answer">
<summary>Check the documented contract.</summary>

Yes, but each call solves the accumulated formula.

</details>

How do you convert signed literal -5?

<details class="answer">
<summary>Magnitude minus one and sign.</summary>

Index 4 (`5 - 1`), and `false` for the minus sign.

</details>

What is the documented complexity of satisfiable?

<details class="answer">
<summary>Linear in variables and added clauses.</summary>

`O(n + m)` for `n` variables and `m` clauses, as for any search of components.

</details>

### Change one thing

Take the example with x0 forced true and the implication chain ending in NOT x2. Add clause (x2=true OR x2=true) and call satisfiable again. The result is false. Do not call answer or reuse the preceding assignment as the new solution.

### Variants and extensions

The ACL API can express all two-literal models in the previous lesson, including forced choices and exactly-one Boolean pairs. For incremental feasibility after many additions, repeated calls may be too slow; the ordinary interface does not promise an incremental sublinear SCC algorithm.

### Verified program outputs

The table records outputs from the compiled official ACL example for three checked small inputs.

{{trace: GR-11/05.trace.md}}

### Quick recap

Use ACL with zero-based variable indices and Boolean truth-value fields for the two literals in every clause. Add the full constraint set, call satisfiable, then retrieve the witness only after success. Model correctness remains the main responsibility.
