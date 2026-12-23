---
id: GR-11.01
title: "The implication graph"
level: L6
hard: true
prereqs: [DS-09]
cues: ["the implication graph"]
---

> [!story]
> A festival must choose one of two time slots for each activity. Some pairs of choices conflict. Choosing every activity's first slot, then adjusting conflicts greedily can cause new conflicts elsewhere. With 100,000 activities, trying every combination is impossible. When every rule forbids a pair of Boolean choices, a directed graph can capture all the consequences of making any particular choice.

### The picture

> [!picture]
> Imagine a collection of reversible yes-or-no switch cards. Each rule says at least one of two switch conditions must hold. If the first condition fails, the second becomes compulsory. If the second fails, the first becomes compulsory. Draw an arrow for each compulsory consequence.
>
> | In the situation | In the method |
> |---|---|
> | Switch | Boolean variable |
> | A switch condition or its opposite | Literal |
> | At least one of two conditions | Clause a OR b |
> | Compulsory consequence | Directed implication edge |

![A two-literal clause produces two implications, each from one false literal to the other literal.](img/01.svg)

### The idea in plain words

A Boolean variable can take one of two values, true or false. A literal is either the variable itself, which is true when the variable is true, or its negation, which is true when the variable is false.

A clause is a disjunction, meaning OR. In a 2-SAT formula every clause has at most two literals, and all clauses must hold together. The overall formula is a conjunction, meaning AND.

For a clause a OR b, the only forbidden situation is when both literals are false. This leads to two equivalent ways of expressing its requirement. If a is false, b must be true. If b is false, a must be true.

Create one directed graph vertex for each literal. For every clause a OR b, add the edge NOT a -> b and the edge NOT b -> a. The graph describes which conditions must hold if another condition is true.

A graph path represents a chain of compulsory implications. If a literal at the start is true, every literal reachable through directed edges must also be true in any satisfying assignment.

### A tiny example by hand

Use three variables x, y and z. We need all three clauses (NOT x OR y), (NOT y OR z), and (x OR x) to hold.

The first rule says that choosing x requires y. Its edges are x -> y and NOT y -> NOT x. The second says choosing y requires z. Its edges are y -> z and NOT z -> NOT y. The third clause requires x to be true and produces NOT x -> x twice.

| Clause | Edge one | Edge two |
|---|---|---|
| NOT x OR y | x -> y | NOT y -> NOT x |
| NOT y OR z | y -> z | NOT z -> NOT y |
| x OR x | NOT x -> x | NOT x -> x |

The directed route x -> y -> z shows that choosing x forces both y and z. The unit requirement forces x. Therefore x, y and z must all be true. This assignment satisfies each clause.

Now add (NOT z OR NOT z), forcing z to be false. This generates z -> NOT z. Combined with the previous path, we obtain x -> y -> z -> NOT z -> NOT y -> NOT x. Starting with x true forces NOT x to hold as well. Starting with x false is impossible due to the force-x rule. The formula has no satisfying assignment.

> [!pause] Why can't we model NOT x OR y using only x -> y and omit NOT y -> NOT x?

The omitted implication is logically equivalent to the first, but the graph algorithm needs both directed consequences to preserve its special structure. If we omit one, reachability and SCC-based reasoning can fail.

### The precise version

Let n be the number of Boolean variables numbered 0 through n-1. The graph has 2n literal vertices. Our convention uses ID 2*i for the literal "variable i is false", and 2*i+1 for "variable i is true".

For any literal ID a, its opposite literal has ID a XOR 1. This flips the lowest bit and leaves the variable index unchanged.

For a clause with literal IDs a and b, add directed edges neg(a) -> b and neg(b) -> a. Store the graph and also the reversed graph for Kosaraju's SCC algorithm.

A unit clause forcing a can be represented by a OR a. Both generated edges are the same. Keeping duplicates is valid and avoids special handling.

A rule saying a implies b is equivalent to NOT a OR b. Its graph includes a -> b and NOT b -> NOT a. A rule forbidding a and b simultaneously is NOT a OR NOT b. Its graph contains a -> NOT b and b -> NOT a.

For signed input literals, such as +3 meaning variable 3 is true and -3 meaning it is false, first convert the absolute value from one-based to zero-based. Then choose the correct polarity bit based on the sign. Input zero is not a permitted literal in that representation.

### Why each clause matches its edges

A directed implication a -> b means that if a holds, b must hold. It is false only when a is true and b is false. In every other case it holds.

For the clause a OR b, inspect four possibilities.

| a | b | a OR b | NOT a -> b | NOT b -> a |
|---|---|---|---|---|
| false | false | false | false | false |
| false | true | true | true | true |
| true | false | true | true | true |
| true | true | true | true | true |

The clause and both directed implications have exactly matching satisfaction conditions. Thus a truth assignment making all clauses true also respects every graph edge. Conversely, if it respects both edges generated by every clause, it makes every clause true.

Now consider a directed route p0 -> p1 -> ... -> pt. If p0 is true, the first edge requires p1 true. Repeating the implication along the route proves that pt must be true. This establishes the link between graph reachability and logical consequences.

Every implication edge u -> v has the complementary reversed implication neg(v) -> neg(u). The clause-generation rule creates this second edge automatically. Applying that observation along a directed path gives a complementary reversed path from neg(v) to neg(u).

> [!picture]
> Imagine following a chain of requirement arrows. Reading it forward propagates a true condition to every subsequent step. Reversing the arrows and flipping every condition propagates the complementary requirement.
>
> | Path property | Logical property |
> |---|---|
> | u reaches v | u implies v |
> | neg(v) reaches neg(u) | Contrapositive of the whole path |

This symmetry is central to the SCC satisfiability criterion and assignment recovery in the next lessons. A generic directed graph need not have it. Our clause-generated graph always does.

> [!pause] If x can reach NOT y, which complementary path is guaranteed?

There must be a path from y to NOT x. It is obtained by reversing the implication chain and complementing each literal.

### What it costs

For n variables and m clauses, the graph has 2n vertices and at most 2m stored directed edges. The reversed graph stores another copy of the edges in the opposite direction. Building both graphs takes O(n+m) time and memory with adjacency lists.

For n=200,000 and m=300,000, the literal graph has 400,000 vertices and 600,000 recorded edges. This is practical to explore linearly, while attempting all Boolean assignments would involve 2^200000 possibilities.

The literal IDs fit in int for these constraints. The bitwise XOR negation is constant time. Index conversion is a meaningful correctness step: signed values are input notation, while graph IDs are nonnegative array indices.

A graph containing duplicate edges or even edges from a vertex to itself still represents a valid formula. Tautological clauses such as x OR NOT x generate self-implications and impose no actual restriction. A unit clause may generate duplicate edges. Both are handled by standard graph traversal.

### C++20 code

{{code: GR-11/sat.hpp region=literal}}

The lit function encodes a variable index and the Boolean value that makes the literal true. neg flips the polarity. signed_literal interprets a nonzero signed one-based literal from input and returns its zero-based graph ID.

{{code: GR-11/sat.hpp region=clauses}}

The TwoSat object owns both adjacency lists. The private-style edge helper stores a directed edge and its reversal. In this teaching implementation edge is visible, but application code should use clause, implies, force or forbid so the implication pair symmetry is maintained.

The clause method adds exactly the two required edges. The implies helper converts a -> b into NOT a OR b and lets clause generate both consequences. The forbid helper converts "cannot choose both a and b" into NOT a OR NOT b.

The next section adds the SCC analysis. The graph construction itself is independent of which SCC algorithm is used.

### Example problem E1

A school schedules three activities, x, y and z, each in either the morning or afternoon. Use true to mean morning, false to mean afternoon.

The rules are that x in the morning requires y in the morning, y in the morning requires z in the morning, and x must be in the morning. Encode these rules as implies(x,y), implies(y,z) and force(x).

All three activities must be in the morning. Then suppose the school adds a restriction that z must be in the afternoon. Encode this as force(NOT z). The graph now contains an implication chain that propagates the forced x into z and then forces NOT z, creating a contradiction.

Contrast a weaker rule: x and z cannot both be in the morning. Use forbid(x,z), which adds x -> NOT z and z -> NOT x. With the original rules, the chain x -> y -> z would force both z and NOT z once x is chosen. It is impossible with x forced true.

If the force(x) rule is removed, choose x=false, y=false and z=false. All implication rules and the conflict rule hold. An implication from x does not force its destination when x is false. This is why tracing one hypothetical source truth does not by itself prove the entire formula is impossible.

### Recognising the graph representation

The directed vertices are conditions, not the original variables as indivisible entities. Variable x needs two vertices, x and NOT x, because either value can be a premise or consequence of an implication.

Rules involving two Boolean choices often translate directly. Equivalence a=b becomes (NOT a OR b) AND (NOT b OR a). Inequality becomes (a OR b) AND (NOT a OR NOT b). A rule requiring at least one of three independent literals is a different constraint and usually cannot be represented by the same two-edge clause construction.

The important question is whether the entire formula consists of clauses of at most two literals, or can be modelled with such clauses. Only then do the structural properties of this implication graph apply.



### Where the picture breaks

The switch-card metaphor depends on every clause containing at most two literals. If a clause has three choices, falsifying one literal leaves two possibilities rather than forcing either single remaining literal. A directed edge cannot directly represent that disjunction.

### Mistakes and misconceptions

> [!watch] Drawing the edges `a -> b` and `b -> a`
> "Tea or cake" with tea chosen says nothing about cake. With the edge `a -> b` you force the cake as well, and solvable tasks are rejected. The clause speaks only when one part **fails**: `NOT a -> b` and `NOT b -> a`.

> [!watch] One vertex per variable
> Then `x` and `NOT x` are the same vertex, and "x implies NOT x" is a loop that says nothing. The contradiction cannot be seen. Each variable needs two vertices, for example `2x` and `2x + 1`.

> [!watch] Leaving out the second edge of a clause
> `x OR y` means: not `x`, then `y`, and also: not `y`, then `x`. With only one edge, a formula without a solution can look solvable, because the way back is missing. Every clause gives two edges.

> [!watch] Using `!` on the number of a literal
> The literal has the number 6. `!6` is 0 in C++, and so is `!7`. Every negated literal lands at vertex 0, and the graph is nonsense. Partner numbers differ in the last bit: `6 ^ 1 = 7` and `7 ^ 1 = 6`.

> [!watch] Reading "or" as "either … or"
> For `(a OR b)` you forbid that both are true, and count a solution as wrong that is allowed. The ordinary "or" excludes only "both false". For "exactly one" add a second clause: `NOT a OR NOT b`.

> [!watch] Turning the edge of a forced value round
> "`a` must be true" becomes the edge `a -> NOT a`. This edge says: if `a` is true, it is false. So it forces `a` to be **false**. Write the clause as `a OR a`; then both edges read `NOT a -> a`.

> [!watch] Using the input number as an index
> The input says −3 for "not `x3`". `graph[-3]` lies in front of the array. The program may run on and change something else. Convert at once: `2 * (abs(v) − 1)`, plus 1 for the negative form.

### Check yourself

What are the edges of x OR y?

<details class="answer">
<summary>If one literal fails, the other must hold.</summary>

`NOT x -> y` and `NOT y -> x`: if one part fails, the other must hold.

</details>

If literal ID 8 is false polarity, what is its complement?

<details class="answer">
<summary>Flip its lowest bit.</summary>

9. With `id ^ 1` you switch between the two literals of a variable.

</details>

How do you represent a forced-false variable x?

<details class="answer">
<summary>Use a unit clause.</summary>

Write it as a clause with twice the same literal: `NOT x OR NOT x`. It gives the edge `x -> NOT x`: if `x` were true, it would be false. So only false is left.

</details>

What is the clause form of x implies y?

<details class="answer">
<summary>Only x true and y false is forbidden.</summary>

`NOT x OR y`: the rule is broken only when `x` is true and `y` false.

</details>

What follows from a directed path x -> y -> z?

<details class="answer">
<summary>Propagate truth along each edge.</summary>

If x is true, y and z must be true.

</details>

Does a path x -> NOT x alone make a formula unsatisfiable?

<details class="answer">
<summary>Could x be false?</summary>

No. It rules out x=true. Both directions would create a direct SCC contradiction.

</details>

Why can any satisfying assignment be read as true graph vertices?

<details class="answer">
<summary>Check each generated implication.</summary>

Every edge whose source literal is true must lead to another true literal.

</details>

### Change one thing

In the three-variable example remove the unit clause forcing x and keep the implication chain plus the rule forcing z false. The assignment x=false, y=false, z=false satisfies the formula. The implication route x -> NOT x remains, but x can be false.

### Variants and extensions

For clauses of one literal, repeat it to use the same graph construction. For at most one of several choices, all pairwise conflicts can be expressed as two-literal clauses, but the number of clauses may be quadratic. More compact encodings sometimes introduce auxiliary Boolean variables.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: GR-11/01.trace.md}}

### Quick recap

Represent each variable with a pair of opposite literal vertices. Convert a OR b into NOT a -> b and NOT b -> a. Directed reachability expresses logical consequences, and the complementary reversed path property is essential for the SCC solution.
