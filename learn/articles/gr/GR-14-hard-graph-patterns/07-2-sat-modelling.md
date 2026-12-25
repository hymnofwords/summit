---
id: GR-14.07
title: "2-SAT modelling"
level: L8
hard: false
prereqs: [GR-14.06]
cues: ["2-SAT", "implication graph", "either or constraints", "Boolean satisfiability", "SCC ordering"]
---

> [!story] The picky committee
> Five members vote on many motions. Each has two wishes, such as "motion 3 passed" or "motion 7 rejected". A member is content if **at least one** of the two wishes comes true. Can the results be chosen so that everyone is content?
>
> With 100 motions there are 2^100 possible results. For wishes with **three** parts, no fast method is known. With two parts there is a linear one. The reason lies in one small sentence: if the first wish fails, the second one **must** come true.

### The picture: rows of falling dominoes

> [!picture] One choice forces the next
> Every wish that fails pushes over a domino. Follow the row. If a decision forces its own opposite, it was wrong.
>
> | In the committee | In the program |
> |---|---|
> | "motion x passed" | the literal `2x` |
> | "motion x rejected" | the literal `2x + 1` |
> | the opposite wish | `literal ^ 1` |
> | "if not a, then b" | an edge `a^1 → b` |
> | passed forces rejected **and** the other way round | both literals in one component: no solution |

![One clause with two literals gives two arrows, one for each literal that is false](img/twosat.svg)

### The idea in plain words

Write each condition as two implications. Draw all implications as a directed graph on the literals. In a strongly connected component, all literals are equal in value: one true, all true. If `x` and "not `x`" are in the same component, that is a contradiction. If this happens nowhere, a solution exists, and it can be read off.

### A tiny example by hand

The conditions (x or x) and (not x or not x):

{{trace: GR-14/twosat.trace.md}}

The first one says "x", the second one "not x". The edges are `¬x → x` and `x → ¬x`, a cycle.

> [!pause] Predict first
> Which edges does the condition (x or not y) create?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `¬x → ¬y` and `y → x`. If `x` is false, `y` must be false. If `y` is true, `x` must be true.
>
> </details>

### The precise version

A **2-SAT problem** has variables with the values true and false, and clauses `(a or b)`, where `a` and `b` are literals. All clauses must hold.

1. For each clause `(a or b)`: edges `¬a → b` and `¬b → a`.
2. Compute the strongly connected components.
3. If `x` and `¬x` lie in the same component for some `x`: unsatisfiable.
4. Otherwise: set each literal to true whose component comes **later** in the topological order than that of its opposite.

{{code: GR-14/twosat.teach.cpp region=solve}}

With Tarjan, the components are numbered in reverse topological order. So `x` is true exactly when `comp[2x] < comp[2x + 1]`.

### Why it works

**A contradiction is really one.** If `x` leads to `¬x` and `¬x` to `x`, then neither value is possible.

**Otherwise the assignment works.** Two properties have to be checked.

*Each variable gets exactly one value.* Clear, since the two components are different.

*No true literal leads to a false one.* Let there be an edge `a → b` with `a` true and `b` false. Then the component of `a` comes after that of `¬a`, and that of `b` before that of `¬b`. The edge says: `a` comes before `b` or is in the same component. By the symmetric edge `¬b → ¬a`, `¬b` comes before `¬a` or is in the same one. In a chain: `¬a` before `a`, `a` not after `b`, `b` before `¬b`, `¬b` not after `¬a`. So `¬a` would come strictly before itself. Impossible.

**In one breath.** The graph looks the same when all arrows and all signs are reversed, and that keeps the choice "the later one" free of contradictions.

**Check on the tiny example.** Both literals are in one component: `NO`. ✓

### What it costs

`O(variables + clauses)`. A million clauses are no problem. The work lies in the model, and the number of clauses there may become too large, as shown below.

### Example problem E1: the committee

> **Problem.** Given clauses with two literals each, print whether there is an assignment that satisfies all.
>
> Limits in the local tests: up to 5 variables.
>
> Example: `(x or x), (¬x or ¬x)` gives `NO`.

**From first reading to a plan.** Each object has exactly **two** possibilities, and each condition speaks about **two** objects. Both are necessary.

**Testing.** All assignments are tried. For the version that returns an assignment, each clause is checked.

{{code: GR-14/twosat.contest.cpp region=snippet}}

### A dictionary for conditions

| Condition | Clauses |
|---|---|
| `a` must be true | `(a or a)` |
| not both | `(¬a or ¬b)` |
| at least one | `(a or b)` |
| exactly one | both of the above |
| equal | `(¬a or b)`, `(a or ¬b)` |
| if `a` then `b` | `(¬a or b)` |

**Any condition on two variables can be expressed.** Go through the four combinations, and for each forbidden one write the clause that excludes just this one. "a = true, b = false is forbidden" becomes `(¬a or b)`.

### Three models worth knowing

**At most one of many.** Among `k` literals `a_1, …, a_k`, at most one may be true. All pairs would give `k(k − 1)/2` clauses, for `k = 10^5` far too many. Introduce **prefix variables**: `p_i` means "one of `a_1 … a_i` is true". Clauses: `a_i → p_i`, `p_i → p_(i+1)`, `p_i → ¬a_(i+1)`. That is about `3k` clauses.

**Numbers instead of true and false.** A variable `v` has a value from 1 to `m`. Introduce literals `y_t` = "`v ≤ t`" for each `t`, with `y_t → y_(t+1)`. Now conditions with two parts on such statements can be written, such as "`v ≤ 3` or `w ≥ 5`". Even `v + w ≤ s` works: for each `t`, `v ≥ t` implies `w ≤ s − t`. That gives `O(m)` clauses per condition.

**The smallest largest value.** "Each person chooses one of two places. The smallest distance between chosen places should be as large as possible." Search for the distance `D` with binary search. For fixed `D`: for each pair of places that are too close, forbid "both". With sorted places, the forbidden ones form an interval, and prefix variables or a segment tree of helper variables keep the number of clauses small.

> [!pause] Quick check
> Each of `n` lamps hangs on exactly two switches. A switch turns over all its lamps. All lamps should be on at the end. Is that 2-SAT?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Yes. A variable per switch: pressed or not. A lamp that is off needs "exactly one of the two", a lamp that is on needs "equal".
>
> </details>

**A worked model.** Three lamps may each be red or green. Lamps 1 and 2 must differ, and if lamp 2 is red, lamp 3 must be green. Let `r_i` mean "lamp `i` is red". "Differ" gives `(r_1 or r_2)` and `(¬r_1 or ¬r_2)`. The second rule gives `(¬r_2 or ¬r_3)`. Try `r_2` true: then `r_1` and `r_3` are false, and all clauses hold. The colours are green, red, green.

### Easier than 2-SAT, and harder

**Only equal and different.** If all conditions have the form "equal" or "different", a two-colouring is enough, or a DSU with parity. There the number of solutions is also known: `2^(components)`.

**Counting the solutions** of a general 2-SAT problem is hard. So is finding the solution with the fewest true variables.

**The smallest solution in the alphabet** is possible for `n·m ≤ 10^8`: go through the variables, try "false", follow all consequences with a search, and if there is a contradiction, take "true". Each trial costs at most `O(m)`.

**Three objects in one condition.** First look whether the condition can be split. "At least two of a, b, c" is `(a or b)`, `(a or c)`, `(b or c)`. But "at least one of a, b, c" cannot be split. Then think of small limits, a flow, or a special structure.

### Where the picture breaks

> [!picture] Where the committee differs
> Only hard conditions with two parts fit.
>
> | The picture suggests | What is true |
> |---|---|
> | as many members as possible should be content | that is Max-2-SAT, a hard problem |
> | the row of dominoes shows the way | the direction matters: from the **failed** wish to the needed one |
> | the solution is unique | usually there are many; only the literals in forced rows are fixed |
> | two possibilities are obvious | often you must find them: "left or right place", "row or column first" |

### Mistakes and misconceptions

> [!watch] Only one edge per clause
> With only `¬a → b`, the graph loses its symmetry. Example: (x or y), (¬x or y), (x or ¬y), (¬x or ¬y) is unsatisfiable. With only the first edges, no literal is found in one component with its opposite.

> [!watch] Drawing `a → b` for "a or b"
> "Tea or cake": if you have tea, the cake is still free. The rule speaks only when one is missing: without tea there must be cake. So the edges are `¬a → b` and `¬b → a`. With `a → b` you forbid valid choices.

> [!watch] Taking the wrong side when reading off the solution
> With Kosaraju the numbers follow the topological order, with Tarjan the reverse. The wrong comparison satisfies the opposite. For the clause (x or x) the result would be `x = false`. This smallest test finds the mistake.

> [!watch] Mixing the numbers of literals
> With `x` and `x + n` for the opposite, `^ 1` is wrong. Choose one numbering, and write a function `neg`.

> [!watch] Adding all pairs for "at most one"
> For groups with 1,000 members that is 500,000 clauses each. Use prefix variables.

> [!watch] Leaving out a part of the helper conditions
> For "at most one of `a1 … an`" the helpers `p_i` mean "one of the first `i` is true". With `a_i → p_i` alone nothing is forbidden. You also need `p_i → p_(i+1)` and `p_i → ¬a_(i+1)`. Test with two true values.

> [!watch] Overlooking the third possibility
> A person chooses place A, place B or stays away. That is three values. If staying away never helps, drop it. Otherwise 2-SAT is not the model, or two variables with the clause "not both" are needed: "takes A", "takes B".

### Check yourself

**1. Compute by hand.** The clauses (x or y), (¬x or y), (¬y or z). Find all solutions.

<details class="answer">
<summary>Answer</summary>

`y` must be true, since `x` and `¬x` each demand it. Then `z` is true. `x` is free. Two solutions.

</details>

**2. Predict.** How many edges does the graph for `m` clauses have?

<details class="answer">
<summary>Answer</summary>

`2m`. For a clause (a or a), both edges are the same.

</details>

**3. True or false.** A 2-SAT problem in which every clause contains at least one literal without negation is always satisfiable.

<details class="answer">
<summary>Answer</summary>

True. Set all variables to true.

</details>

**4. Find the bug.** "Exactly one of a, b, c" is written as (a or b), (b or c), (a or c) and the three "not both" clauses.

<details class="answer">
<summary>Answer</summary>

The first three demand at least **two**. Together with "not both", no solution remains. "At least one of three" cannot be expressed like this.

</details>

**5. What changes if.** you want to know whether variable `x` has the same value in all solutions?

<details class="answer">
<summary>Answer</summary>

If `x` leads to `¬x` in the graph, `x` is always false. If `¬x` leads to `x`, always true. Otherwise both values occur.

</details>

**6. Compute by hand.** A number `v` from 1 to 4 and a number `w` from 1 to 4 with `v + w ≤ 4`. Write the implication for `v ≥ 2`.

<details class="answer">
<summary>Answer</summary>

`w ≤ 2`. In literals `y_t` = "`v ≤ t`", `z_t` = "`w ≤ t`": `¬y_1 → z_2`.

</details>

**7. Explain it back.** Why does the method fail for clauses with three literals?

<details class="answer">
<summary>Answer</summary>

If one literal is false, one of two others must be true. This is no single consequence but again a choice. No edge describes it.

</details>

### Change one thing

The members have weights, and all conditions may be broken except those of the chair. Predict what remains possible.

The hard conditions of the chair alone are 2-SAT. The largest weight of satisfied conditions is Max-2-SAT and hard. For up to about 40 motions, a search over half of them combined with clever pruning is the usual way. If all broken conditions have the form "a yes, b no", a minimum cut solves it: [[GR-14.02]].

### Quick recap

- Two possibilities per object, two objects per condition: 2-SAT.
- `(a or b)` means `¬a → b` and `¬b → a`.
- A contradiction is `x` and `¬x` in one component.
- True is the literal whose component comes later in the topological order.
- "At most one of many" and numbers need helper variables with a chain.
