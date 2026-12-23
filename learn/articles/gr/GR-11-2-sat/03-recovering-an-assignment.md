---
id: GR-11.03
title: "Recovering an assignment"
level: L6
hard: true
prereqs: [GR-11.02]
cues: ["recovering an assignment"]
---

> [!story]
> The SCC test tells us whether a valid schedule exists. But a judge often wants the actual schedule. We need assign every Boolean variable so every implication is respected, without repeatedly guessing and checking. The component graph is a DAG, and its topological order provides exactly the information required to choose one literal from each opposite pair.

### The picture

> [!picture]
> Imagine ordering groups of mutually dependent tasks so every prerequisite arrow points from an earlier group to a later group. For each pair of complementary switch conditions, keep the condition whose group lies later in this order. A chosen earlier requirement can then only point towards a group that is also chosen.
>
> | In the situation | In the method |
> |---|---|
> | Group order from sources to sinks | Topological SCC numbering |
> | Two opposite switch conditions | Paired literal components |
> | Select the later condition | Set variable true when its positive SCC is later |
> | No chosen-to-rejected implication | Assignment satisfies all clauses |

![Choose the literal in the later topological component of each opposite pair.](img/03.svg)

### The idea in plain words

After building the implication graph and finding its SCCs, reject the formula if any opposite pair shares one component. Otherwise collapse every SCC into a single component vertex. The resulting directed graph is acyclic.

A topological order places each component before the components reachable along its outgoing edges. A true literal is required to imply only true literals, so choosing truth values without regard to this direction can violate clauses.

The solution is to choose the literal whose SCC occurs later in the topological order for every variable. Equivalently, scan components in reverse topological order, from sinks toward sources, and set every previously unassigned variable so its first encountered literal becomes true. Its opposite will be false.

This rule works because every implication has a complementary reversed implication. Those two edges force a contradiction in the ordering if a chosen literal were to imply an unchosen literal.

### A tiny example by hand

Use variables x,y,z and clauses (NOT x OR y), (NOT y OR x), (NOT y OR z), and (x OR x).

The implication graph has four SCCs, arranged as the chain A={NOT z} -> B={NOT x,NOT y} -> C={x,y} -> D={z}.

Assign topological IDs 0,1,2,3 respectively. For each variable compare the components of its two literals.

| Variable | False literal component ID | True literal component ID | Choose |
|---|---:|---:|---|
| x | 1 | 2 | true |
| y | 1 | 2 | true |
| z | 0 | 3 | true |

Each true literal is in a later component than its opposite. The chosen assignment x=true,y=true,z=true satisfies the equality between x and y, the implication to z and the unit clause requiring x.

Now remove the force-x clause. The component graph no longer has the edge B -> C. There are multiple valid topological orders. One order is A,B,C,D, giving all true. Another order is C,D,A,B, giving all false. Both assignments are valid. The algorithm is allowed to output any satisfying assignment unless the problem requires a special one.

> [!pause] Why must you not assume a satisfying assignment is unique?

A formula can allow several choices. Different valid topological orders may select different later SCCs, producing distinct assignments that all satisfy the clauses.

### The precise version

Obtain a component ID array whose IDs increase in a topological order of the condensation graph. Thus for any implication edge u -> v, comp[u] <= comp[v], with strict inequality when the edge connects two different SCCs.

If comp[lit(i,false)] equals comp[lit(i,true)] for any i, reject the formula.

Otherwise for each variable i, assign value[i] = (comp[lit(i,true)] > comp[lit(i,false)]). The Boolean expression returns true exactly when the positive literal occurs later.

This is the convention used by our Kosaraju procedure, because the second pass collects SCCs from sources to sinks. Some Tarjan implementations number them in the opposite order. If the numbering is reversed, the comparison reverses as well. If component IDs are arbitrary, explicitly topologically sort the condensation graph and compare their positions.

### Why recovery works

Write C(l) for the topological rank of the SCC containing literal l. Define literal l to be true when C(l) > C(neg(l)). This assigns exactly one true literal for every variable because no opposite pair is in the same SCC.

For any implication edge u -> v, the ordering gives C(u) <= C(v). The graph also contains its contrapositive edge neg(v) -> neg(u), so C(neg(v)) <= C(neg(u)).

Suppose for contradiction that u is chosen true and v is chosen false. Since u is true, C(neg(u)) < C(u). Since v is false, C(v) < C(neg(v)). Put together all these inequalities:

C(neg(u)) < C(u) <= C(v) < C(neg(v)) <= C(neg(u)).

A value cannot be strictly smaller than itself. Therefore no edge can have a true source and false destination. Every graph implication is respected.

Every original clause a OR b produced the implications NOT a -> b and NOT b -> a. If the clause were false, both a and b would be false. Then NOT a would be true while b would be false, violating its edge. Since no implication is violated, every clause is true.

Thus, when there is no opposite-literal SCC contradiction, the proposed assignment satisfies the entire formula. Together with the necessity proof from the previous section, this establishes the full 2-SAT theorem.

> [!picture]
> Draw the topological components on a number line. A forward implication requires its destination's component to be no earlier. The complementary reversed implication imposes the matching order condition on the opposite literals.
>
> | Assumption | Required order |
> |---|---|
> | u chosen true | C(neg(u)) before C(u) |
> | u implies v | C(u) no later than C(v) |
> | v chosen false | C(v) before C(neg(v)) |
> | Contrapositive | C(neg(v)) no later than C(neg(u)) |

Following all four inequalities would return to the starting component after strictly advancing, which is impossible.

The same argument also ensures that all literals in one SCC receive the same truth value. If they were assigned differently, an implication path within that SCC from a true literal to a false literal would contain a violating edge.

> [!pause]
> If a solver returns SCC IDs in sink-first order, what happens if you keep the greater-than comparison unchanged?

It may choose the wrong literal for a unit clause. Use the opposite inequality or compute an explicit topological ordering to match the proof.

### Checking a unit clause against the convention

A quick way to test component ordering is a formula consisting only of x OR x. Its graph edge is NOT x -> x. In source-to-sink order, NOT x has the smaller ID. The comparison comp[x] > comp[NOT x] yields true, as required.

For the unit clause NOT x OR NOT x, the edge is x -> NOT x. The true component is earlier, so the result is false.

These two cases distinguish the two opposite numbering conventions. Another test is a pair of opposite unit clauses, which must return unsatisfiable before attempting assignment recovery.

A unit clause is particularly useful because there is only one acceptable assignment to that variable. It exposes the reversed-comparison error immediately, rather than relying on a larger formula where a buggy solver might happen to produce a different valid witness.

### What it costs

SCC computation takes O(n+m) time and memory. Once the component IDs are available in topological order, checking contradictions and recovering the assignment loops over n variables once. This adds O(n) time.

You need not explicitly construct the condensation graph for this implementation because the pass order supplies the ranks. If using arbitrary SCC labels, construct the DAG and topologically sort it in O(n+m). Parallel edges can be kept if indegrees are incremented and decremented consistently.

Storing the resulting vector of Boolean choices uses space proportional to n. In debug or independent testing, evaluating every original clause on the returned assignment takes O(m) time. This catches bad polarity mapping or a reversed comparison even if the satisfiability flag remains correct.

### C++20 code

{{code: GR-11/sat.hpp region=solve}}

The function computes comp using the established Kosaraju convention. It then loops through variables. If false and true literal IDs have the same component, return std::nullopt. Otherwise the topological comparison chooses the variable's Boolean value.

Returning an optional vector allows a valid zero-variable assignment to be distinguished from an impossible formula. An empty vector alone could mean either a satisfying empty assignment or an error marker, depending on the interface.

{{code: GR-11/sat.hpp region=verify}}

The separate check_formula helper evaluates signed literals against a Boolean assignment. For a positive literal the variable must be true; for a negative literal it must be false. Every clause must contain at least one true literal.

This check is useful when stress-testing solutions. Do not compare exact assignment strings against brute force when several answers are valid. Instead verify the existence flag and test whether the candidate assignment satisfies the original formula.

### Example problem E1

A radio service assigns each relay one of two frequencies. Constraints forbid certain pairs of frequency choices. The judge asks for NO if the assignments are impossible, otherwise YES and a list of frequencies.

Map each relay to one Boolean variable. For every forbidden pair of literals call forbid(a,b). Compute ts.solve(). If the optional is empty, print NO. Otherwise print YES and the assignment using the output format required by the statement.

Consider two relays x and y. They may not choose the same frequency. Encode (x OR y) and (NOT x OR NOT y). The first clause excludes both false. The second excludes both true. A valid solver may output x=true,y=false or x=false,y=true. An exact expected string of a single assignment would incorrectly reject the other answer.

If the task also forces x to true, add (x OR x). The remaining valid assignment is x=true,y=false. This is another good polarity and ordering test.

For a small random test, independently enumerate all assignments. Suppose existence is true. Check the solver's returned assignment against every original clause rather than requiring agreement with the brute-force assignment. If existence is false, the solver must return no assignment. The combined stress harness uses this approach for both the custom SCC solution and the official AtCoder implementation.

### Recovering a special assignment

Standard 2-SAT gives one arbitrary valid assignment in linear time. It does not automatically minimise the number of true variables or produce the lexicographically smallest valid answer.

For example, a monotone clause set (x OR y) for every edge of a graph asks for a vertex cover if chosen vertices are represented by true variables. Minimising the number of true variables in that 2-SAT family is minimum vertex cover on a general graph, an NP-hard optimisation problem. Satisfiability itself is trivial for that family because setting every variable true satisfies it.

A lexicographic requirement can sometimes be addressed by trying choices in order with feasibility checks and adding forced clauses, but repeatedly solving from scratch may take O(n(n+m)). This is a different algorithmic task, and the basic SCC comparison does not guarantee that objective.

When a judge accepts any valid assignment, use the simple recovery comparison and verify the reported choice against the model. When it asks for an optimised assignment, read that requirement carefully before applying a standard 2-SAT solver.


### Where the picture breaks

The room-order picture relies on both the implication edge and its complementary reversed edge. For a generic DAG, selecting the later condition from arbitrary paired vertices may fail. The proof needs the symmetry built into 2-SAT.

### Mistakes and misconceptions

> [!watch] Choosing the component that comes first
> The clause `x OR x` gives the edge `NOT x -> x`. `NOT x` comes earlier, `x` later. If you choose the earlier one, `x` becomes false and breaks the clause. Take the literal that stands **later** in the order.

> [!watch] Assuming an order of the labels
> Tarjan's method numbers the components from the sinks to the sources, the method with two passes the other way round. With the wrong assumption every variable is negated. Write down which end of the order has the small numbers, and check with one forced variable.

> [!watch] Comparing a variable's raw literal IDs
> The ID 2*i+1 is always larger than 2*i. Compare component IDs, not raw vertices.

> [!watch] Printing values although there is a contradiction
> `x` and `NOT x` are in the same component. The comparison of the two labels is then false, and the program sets `x = false` as if nothing were wrong. Test all variables first, and report "impossible" before you read off a value.

> [!watch] Comparing with one particular solution
> For `(a OR b)` the brute force finds `a = 0, b = 1`, your program `a = 1, b = 0`. Both are right. If your test compares the values, it reports an error that does not exist. Put the values into the clauses instead.

> [!watch] Expecting the solution with the fewest true values
> "Switch on as few lamps as possible" is another task. The method gives **some** valid setting, perhaps with all lamps on. Finding the smallest one is hard in general. Read whether the statement asks for "any" or "best".

> [!watch] Searching for a rule for free variables
> `x3` occurs in no clause, and your program sets it to true, the sample to false. Both are allowed, since no condition speaks about it. Look for a mistake only if a **clause** is broken.

### Check yourself

If comp[false]=2 and comp[true]=5 in source-first order, what value is chosen?

<details class="answer">
<summary>Choose later.</summary>

True, the literal whose component stands later in topological order: 5 > 2.

</details>

If both component IDs equal 3, what happens?

<details class="answer">
<summary>Opposite literals lie in one SCC.</summary>

The formula has no solution, since the variable and its negation force each other.

</details>

Why does C(u)<=C(v) hold for an implication?

<details class="answer">
<summary>The ranks follow a topological order.</summary>

Because an edge never leads backwards in the order of the components. It stays inside one component (equal) or goes to a later one (smaller than).

</details>

Which edge gives C(neg(v))<=C(neg(u))?

<details class="answer">
<summary>The complementary reversed implication.</summary>

`neg(v) -> neg(u)`, the second edge of the same clause.

</details>

What does a satisfying empty formula with n=0 return?

<details class="answer">
<summary>Distinguish status and size.</summary>

A present result with an empty assignment. "Solvable" and "no solution" must stay different.

</details>

How should you test a witness when many valid solutions exist?

<details class="answer">
<summary>Check the original clauses.</summary>

Put the assignment into every clause, and compare only "solvable or not" with the brute force.

</details>

Can SCC recovery guarantee a lexicographically minimal answer?

<details class="answer">
<summary>The ordering can differ.</summary>

No. It returns some valid setting, determined by the order of the components. For the smallest one, fix the variables one after another and test each time whether a solution is left.

</details>

### Change one thing

Use a formula with only the unit clause NOT x OR NOT x. The graph has x -> NOT x, so x's component appears earlier in our topological order. The solver chooses x=false. In a reversed SCC numbering, the required comparison would be reversed.

### Variants and extensions

Instead of comparing numeric IDs, explicitly process the condensation DAG in reverse topological order and choose the first encountered literal for each unassigned variable. This is equivalent when the ordering is valid. For output with special optimisation requirements, derive the additional method separately.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: GR-11/03.trace.md}}

### Quick recap

After rejecting opposite literals in one SCC, choose the later of each opposite component pair in source-to-sink order. The paired implication inequalities prove that no true literal can imply a false one. Verify the returned assignment directly against the original clauses.
