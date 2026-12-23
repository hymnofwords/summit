---
id: GR-11.06
title: "SAT in general (why 3-SAT is hard)"
level: L6
hard: true
prereqs: [GR-11.05]
cues: ["SAT in general (why 3-SAT is hard)"]
---

> [!story]
> A contest problem adds a third possible literal to each clause. It looks like a small change from 2-SAT, but it removes the simple implication-graph technique. Knowing that at least one of a,b,c must hold gives a choice between two alternatives when a is false. A directed implication to one specific literal cannot express that remaining disjunction. We need to recognise when a problem has become general SAT and what kinds of exact algorithms remain practical.

### The picture

> [!picture]
> Imagine a switchboard with clauses printed on cards. A two-literal card with one false side has its other side forced. A three-literal card with one false side can still have two possible switches that might satisfy it. Only when two false conditions are established does the last literal become forced.
>
> | In the situation | In the method |
> |---|---|
> | Card with two conditions | 2-CNF clause |
> | Card with three conditions | 3-CNF clause |
> | One remaining unset condition | Unit propagation |
> | Trying two possible settings | Backtracking branch |

![A three-literal clause may require a disjunction of two remaining choices instead of one directed implication.](img/06.svg)

### The idea in plain words

SAT asks whether a Boolean formula has a satisfying assignment. In conjunctive normal form, the formula is an AND of clauses, and each clause is an OR of literals.

2-SAT restricts every clause to at most two literals. That restriction enables the implication graph and SCC criterion. 3-SAT allows clauses with three literals. A clause a OR b OR c is false only when all three are false. Knowing that a is false does not tell you which of b or c must be true.

Trying to replace such a clause with two implications NOT a -> b and NOT a -> c would require both b and c whenever a is false. That is stronger than the original three-literal clause. An exact SCC solution to the altered formula does not solve the original problem.

3-SAT is NP-complete. A proposed assignment can be checked in polynomial time, and the problem is NP-hard by standard complexity theory. No polynomial-time algorithm for all 3-SAT instances is known. If one existed, it would establish P=NP. This is an unresolved question. The result does not say that every individual instance is difficult or that useful exact solvers cannot exist.

The contest implication is practical: use the 2-SAT method only when the structure really fits. For genuinely general SAT with small variable counts, exhaustive assignment search or backtracking with propagation may be appropriate.

### A tiny example by hand

Consider the formula (a OR b OR c) AND (NOT a OR NOT a OR NOT a), where the second clause forces a false.

When a=false, the first clause becomes b OR c. We can choose b=true,c=false, or b=false,c=true, or both true. Requiring both b and c would discard valid assignments.

Add two clauses that force b=false and c=false. Now all three literals of the first clause are false and the formula is impossible. A backtracking solver can detect this without enumerating every completed assignment.

| Current partial assignment | Remaining first clause | Consequence |
|---|---|---|
| a=false | b OR c | At least one remains true |
| a=false, b=false | c | c must be true |
| a=false, b=false, c=false | false | Contradiction |
| a=false, b=false, c=true | true | Clause satisfied |

Unit propagation uses a clause with exactly one unknown literal and all other literals false. That remaining literal must be true. It allows the solver to make compulsory assignments without branching on them.

> [!pause] If a=true, what can a OR b OR c tell you about b and c?

Nothing further is required by this clause. It is already satisfied, regardless of those values.

### The precise version

The small-instance solver uses three-literal clauses stored as signed integer triples. A variable state is -1 for unassigned, 0 for false and 1 for true. Positive signed literals require the associated variable to equal one; negative signed literals require zero.

At a partial assignment, classify each clause. If any literal is already true, the clause is satisfied. If no literal is true and no literal remains unassigned, the clause is violated and the branch is impossible. If no literal is true and exactly one literal remains unassigned, assign that literal's required value.

Repeat these forced assignments until no further change occurs or a contradiction is found.

If no variables remain unassigned, return the completed assignment. Otherwise choose one unassigned variable and recursively try false and then true. Return the first satisfying result, or report failure if both branches fail.

This is a compact DPLL-style backtracking solver with unit propagation. Full practical SAT solvers use additional techniques such as more efficient propagation, variable-ordering heuristics and learned clauses. The reference here is intentionally limited to small instances, such as n<=20.

A clause may contain repeated literals. Counting unknown occurrences rather than distinct variables may miss some possible early propagation, but it does not remove valid branches. The solver still branches on those variables when necessary and verifies satisfaction at completion.

### Why propagation and branching are correct

Take any partial assignment. If a clause has one unassigned literal and all others are false, any satisfying extension must make that remaining literal true. Making that forced choice therefore preserves every possible satisfying extension.

If all literals of a clause are false, no future assignment to other variables can change them. The current branch has no satisfying extension and can be discarded.

Repeating propagation applies these sound rules until no more forced choices are found. Each successful propagation step assigns at least one previously unassigned variable. It therefore terminates after finitely many steps.

If all variables are assigned and propagation found no violated clause, every clause must be satisfied. The solver returns a correct witness.

Otherwise select an unassigned variable x. Every satisfying extension has either x=false or x=true. These two classes are exhaustive and disjoint. Trying both recursively is therefore complete. Returning a witness from the first successful branch is sound. If both fail, no satisfying extension exists.

Induction on the number of remaining unassigned variables proves that the recursive solver succeeds exactly when a satisfying extension exists. Propagation can shorten branches without altering that correctness property.

> [!picture]
> Imagine the search process as a branching decision tree. A node is a partial assignment. A forced clause can skip a branch by selecting its only possible value. An already false clause can remove an entire subtree of decisions.
>
> | Search event | Logical justification |
> |---|---|
> | Forced literal | Every satisfying extension must include it |
> | Violated clause | No satisfying extension exists |
> | Branch on a variable | All extensions use either false or true |

> [!pause] If propagation makes no further assignments, does that prove the partial assignment is satisfiable?

No. The remaining clauses may still conflict in ways that are not exposed by unit propagation. Branching or another valid method is needed.

### Why an exact 2-SAT replacement is impossible in general

There is a useful structural difference between two-literal and three-literal constraints. Take any three satisfying assignments of a 2-CNF formula. Define their coordinatewise majority assignment: at each variable, choose the value occurring in at least two of the three assignments.

This majority assignment also satisfies every 2-CNF clause. To prove it, suppose some clause a OR b is false in the majority assignment. Then a is false in at least two of the original assignments and b is false in at least two. Two subsets of a three-element set, each containing at least two indices, must overlap. Hence one of the original satisfying assignments has both a and b false, contradicting its satisfaction of the clause.

The same argument applies to a single-literal clause. Therefore every 2-CNF formula's set of satisfying assignments is closed under coordinatewise majority.

The three-literal clause a OR b OR c has satisfying assignments (true,false,false), (false,true,false) and (false,false,true). Their coordinatewise majority is (false,false,false), which fails the clause.

Thus no 2-CNF formula on just these three variables has exactly the same satisfying assignments as arbitrary a OR b OR c.

Even adding auxiliary Boolean variables cannot create an equivalent 2-CNF encoding that preserves every satisfying assignment on the original variables under existential projection. Suppose such an encoding existed. For each of the three satisfying original assignments, choose one satisfying extension to the auxiliary variables. The majority of these extended assignments would satisfy the 2-CNF encoding. Its original variables are all false, contradicting the required projection.

This does not mean that no particular three-literal formula can simplify to 2-SAT. For instance, if a third literal is known false, its clause reduces to two literals. It means there is no universal exact local replacement of an arbitrary three-literal OR with 2-CNF constraints under that assignment-preserving interpretation.

### What it costs

Trying every complete assignment of n variables takes up to 2^n trials. Checking m three-literal clauses costs O(m) per trial, so the straightforward exhaustive method has O(2^n m) worst-case runtime.

The reference DPLL-style solver visits a binary decision tree of depth at most n. Unit propagation may drastically reduce that tree, but does not remove the exponential worst-case bound. Its propagation routine repeatedly scans every clause until no further forced assignment occurs. At most n assignments can be forced in a single call, so O(nm) is a conservative per-node bound. The full search therefore has a conservative O(2^n n m) upper bound.

For n=20 there are roughly one million complete assignments. Whether the solver is fast enough depends on formula structure and clause count. For n=200,000 even a binary-search-like branching depth is impossible to handle by exhaustive choices.

The recursive function copies an n-element partial assignment per call. Along a recursion path the depth is at most n, giving O(n^2+m) auxiliary storage including all simultaneous copies and the shared formula. More sophisticated solvers undo assignments using a trail and maintain watchers to avoid repeatedly scanning clauses.

### C++20 code

{{code: GR-11/sat.hpp region=dpll}}

The propagate method tracks unknown literal occurrences and whether any literal already holds. When exactly one unknown occurrence remains and no true literal exists, assign the only remaining required value. If no unknowns remain and the clause is unsatisfied, return false.

The dpll function receives a copy of the partial assignment. It begins with propagation. When all variables are assigned, return the completed vector as a witness. Otherwise choose the first unknown variable. Try zero in a recursive call, then one if needed. Because each recursive call receives a separate copy, new propagated choices in one branch do not leak into its sibling.

{{code: GR-11/sat.hpp region=verify}}

The same direct evaluation helper works for arrays of three literals, as well as arrays of two. The reference stress harness enumerates all complete assignments on small instances and compares existence and witness validity.

### Example problem E1

A puzzle has at most eighteen Boolean switches. Each condition requires at least one of three specified literals. The judge asks whether any assignment satisfies all conditions. Because the variable bound is small, use the propagation-and-branching method rather than attempting to force an incorrect 2-SAT reduction.

Consider (a OR b OR c), (NOT a OR NOT a OR NOT a), and (NOT b OR NOT b OR NOT b). The repeated-literal clauses force a=false and b=false. Our elementary propagation routine may not immediately treat a repeated unassigned literal as one distinct unknown variable, so it can branch first. Contradictory branches are rejected, and once a=false and b=false the first clause forces c=true. The resulting assignment exists and can be directly verified.

Add (NOT c OR NOT c OR NOT c). Now all three variables are forced false. The first clause cannot hold, so no branch succeeds.

Test also a clause such as (a OR NOT a OR b). It is a tautology and is always satisfied once a is assigned. The solver never rejects a branch solely because of this clause.

For a larger problem, first look for constraints that simplify to two-literal clauses or a different tractable structure. If the formula remains general 3-SAT with thousands of variables, the compact educational solver is insufficient in the worst case. Practical SAT engines may handle many structured instances, but they do not provide a general polynomial-time guarantee.



### Where the picture breaks

The switch-card search analogy makes easy forced choices visible, but many formulas have no initial unit clauses and still require substantial search. Unit propagation detects certain contradictions; it is not a complete polynomial-time test for arbitrary 3-SAT.

### Mistakes and misconceptions

> [!watch] Replacing a OR b OR c by NOT a -> b and NOT a -> c
> This forces both b and c when a is false. The original clause needs only one.

> [!watch] Believing that no input of a hard problem is easy
> A formula of 1,000 clauses in which each variable occurs only without NOT is solved at once: set all to true. "NP-complete" speaks about the worst inputs. Look at what is special in your task before you give up.

> [!watch] Taking "nothing is forced" for "solved"
> After setting `a` no clause has only one open literal. That does not mean that a solution exists: eight clauses over three other variables can still exclude every choice. Go on with the next branch until every clause is true.

> [!watch] Being content with one true clause
> `(a OR b OR c) AND (NOT a)` with `a` true: the first clause holds, the second does not. A program that returns "yes" at the first true clause accepts this. **Every** clause must hold; one false clause is enough for "no".

> [!watch] Taking forced values into the other branch
> With `a = true`, `b` had to be true. You go back and try `a = false`, but `b` is still set. The solution with `b = false` is then never found. Undo everything that was set after the branching.

> [!watch] Expecting linear time for three literals
> For 2-SAT, components decide in milliseconds. If you build the same graph for clauses with three parts, `NOT a` forces nothing: `b` **or** `c` remains open. What is left is trying out, in the worst case `2^n` branches.

> [!watch] Treating unknown as false
> Half of the variables have no value yet. If "unknown" counts as false, the clause `(a OR b OR c)` looks broken, and you leave a branch that contains a solution. A clause is false only if all three parts **are** false. Unknown means: wait.

### Check yourself

What makes a three-literal clause false?

<details class="answer">
<summary>OR needs at least one true literal.</summary>

Only if all three literals are false. One true literal is enough to save it.

</details>

When does a partially assigned clause become unit?

<details class="answer">
<summary>Look for its last possible satisfying literal.</summary>

When no literal is true and exactly one has no value yet. That one must become true.

</details>

Why is it safe to reject a branch with an entirely false clause?

<details class="answer">
<summary>Other variables cannot change assigned literals.</summary>

Values are only added on the way down, so a clause that is entirely false stays false.

</details>

What is NP-completeness telling us for 3-SAT?

<details class="answer">
<summary>General complexity rather than individual instances.</summary>

A general polynomial-time solver would imply P=NP; none is known.

</details>

Why does branching on an unknown Boolean cover every possible extension?

<details class="answer">
<summary>It has exactly two values.</summary>

In every full assignment the variable is either true or false, so one of the two branches contains it.

</details>

What is the majority of (1,0,0),(0,1,0),(0,0,1)?

<details class="answer">
<summary>Choose the value occurring twice in each coordinate.</summary>

`(0,0,0)`. It fails `a OR b OR c`, so the majority trick that works for 2-SAT does not work here.

</details>

When is the linear 2-SAT algorithm still applicable to a formula that originally had larger clauses?

<details class="answer">
<summary>Simplify with justified constraints.</summary>

When the reduced formula consists of valid clauses of at most two literals, or has a proven equivalent 2-CNF model.

</details>

### Change one thing

In the four-clause impossible example, remove the unit condition forcing c false. The assignment a=false,b=false,c=true becomes valid. Unit propagation or backtracking finds it, and checking the original clauses confirms the witness.

### Variants and extensions

General SAT solvers use watched literals, clause learning, branching heuristics and restart strategies to make practical search more efficient. These enhancements do not provide a polynomial-time worst-case guarantee for arbitrary 3-SAT. Other restricted formula classes, such as Horn-SAT, have their own tractable algorithms and should be recognised separately.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: GR-11/06.trace.md}}

### Quick recap

2-SAT has a linear SCC solution because two-literal clauses yield paired implications. General 3-SAT is NP-complete and cannot be reduced to those same local implication constraints while preserving all assignments. For small general instances, sound unit propagation and complete branching provide an exact solver.
