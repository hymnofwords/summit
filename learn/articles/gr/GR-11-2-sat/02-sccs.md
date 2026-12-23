---
id: GR-11.02
title: "SCCs"
level: L6
hard: true
prereqs: [GR-11.01]
cues: ["SCCs"]
---

> [!story]
> Logical implications may travel around cycles. If x forces y and y forces x, these conditions must agree in any valid assignment. More dangerously, a chain of implications could connect x to NOT x and another chain could return. Strongly connected components detect these mutually compulsory groups in one graph traversal algorithm.

### The picture

> [!picture]
> Imagine rooms linked by one-way corridors. A collection of rooms belongs to one strongly connected region if any room can reach any other and return. If one condition in such a region holds, every condition in the region must hold. A region containing a condition and its opposite has no possible truth value.
>
> | In the situation | In the method |
> |---|---|
> | One-way corridor | Implication edge |
> | Mutually reachable rooms | Strongly connected component (SCC) |
> | Region containing opposite literals | Unsatisfiable contradiction |
> | Edges between regions | Acyclic condensation graph |

![Opposite literal vertices in one SCC demonstrate a contradiction; separate SCCs form a DAG.](img/02.svg)

### The idea in plain words

A strongly connected component is a maximal group of directed graph vertices that are mutually reachable. Any two vertices in the group have a directed path from the first to the second and a path back.

In an implication graph, if one literal in an SCC is true, all other literals in that component must be true. Conversely, if any literal is false, no other literal of that same SCC can be true, because it would imply the false one. Thus all literals in a component receive the same truth value in any satisfying assignment.

Each variable has an opposite pair of literal vertices. Exactly one must be true. If the two vertices belong to the same SCC, they would need equal truth values, which is impossible.

The main theorem of 2-SAT says that this condition is also sufficient. If no variable has both opposite literals in one SCC, a satisfying assignment exists. We will use the component DAG's ordering to prove sufficiency and recover an assignment in the next lesson.

### A tiny example by hand

Use variables x,y,z. Add implications x -> y, y -> x and y -> z. The corresponding clauses are (NOT x OR y), (NOT y OR x) and (NOT y OR z). Include each contrapositive edge.

The first two implications yield x -> y and y -> x, so x and y are mutually reachable. Their negations also have both directions, making another SCC containing NOT x and NOT y.

The third implication gives y -> z and NOT z -> NOT y. Vertex z is in its own SCC, and NOT z is also in its own SCC.

| Component | Literal vertices | Outgoing component edge |
|---|---|---|
| A | NOT z | B |
| B | NOT x, NOT y | none |
| C | x, y | D |
| D | z | none |

No component contains a literal and its complement. A satisfying assignment exists, for example x=false,y=false,z=false. The formula does not require x or y to be true.

Now force x using (x OR x). This adds NOT x -> x, connecting B to C. The component DAG now has a chain A -> B -> C -> D. Opposite components are still distinct. Assigning x,y,z all true satisfies the formula.

Now force NOT z. This adds z -> NOT z, closing the chain into a cycle around all four components. They merge into one SCC containing every literal. Opposite literals are now mutually reachable, so the formula is impossible.

> [!pause] After forcing x but before forcing NOT z, does the path NOT z -> z itself prove unsatisfiability?

No. It forbids NOT z from being true, so z must be true. This agrees with the satisfying assignment. Unsatisfiability requires some pair of opposite literals to be mutually reachable.

### The precise version

Construct the implication graph with 2n literal vertices and both clause edges. Find its strongly connected components, assigning each graph vertex a component ID comp[v].

For every variable i, compare comp[lit(i,false)] and comp[lit(i,true)]. If any are equal, return unsatisfiable. If every pair differs, the formula is satisfiable. Assignment recovery additionally needs a topological order of the component graph.

The reference uses Kosaraju's algorithm. Make a first traversal of the original graph, appending each vertex to a list when it exits DFS after all outgoing neighbours have been processed. Then traverse the reversed graph in decreasing order of these finish times. Each DFS in the second pass discovers one SCC.

Our implementation uses explicit stacks. The first pass needs a frame storing the vertex and the index of its next outgoing neighbour, because we must record finish order after exploring descendants. The second pass can use a simple vertex stack because it only collects reachability within each SCC.

### Why the SCC contradiction is necessary

Suppose a variable's positive literal x and its negative literal NOT x share a component. There is a directed path from x to NOT x and another directed path from NOT x to x.

Any assignment must choose one of them true. If x is true, the first implication path forces NOT x true as well. If NOT x is true, the reverse path forces x true as well. Both possibilities violate the Boolean complement relationship. Hence no satisfying assignment exists.

Notice how this argument uses both reachability directions. A single path from x to NOT x can be respected by choosing x false. The return path removes that possibility.

More generally, the complementary reversed path property implies that the negations of all literals in an SCC form another SCC. If u and v reach each other, then neg(u) and neg(v) reach each other. Maximality ensures that negating the whole component gives exactly one other component. In a satisfiable instance those paired components are distinct.

### Why Kosaraju identifies the components

Contract every SCC to one vertex. The resulting condensation graph is acyclic. A directed cycle among different components would make all components on that cycle mutually reachable, contradicting that they were distinct SCCs.

In the first DFS pass, consider a condensation edge C -> D between distinct components. The greatest finish time of vertices in C is larger than the greatest finish time in D.

If DFS first reaches C before D, it can explore D through that edge, so D finishes before the call exploring C finishes. If DFS reaches D first, it cannot reach C from D; that would create a condensation cycle. D finishes earlier, and C is explored later. In either case C has the larger maximum finish time.

> [!picture]
> Imagine collapsing every mutually reachable region into a room with a single entrance label. The remaining one-way corridors form a DAG. Reversing the corridors turns a source region into a sink region, making it possible to explore that region without entering another remaining one.
>
> | Region in original DAG | After reversing edges |
> |---|---|
> | Source SCC | Sink SCC |
> | Greatest remaining finish time | Next region to collect |

During the second pass, pick the greatest-finish-time vertex not yet assigned. Its component must be a source among the remaining original condensation components; otherwise some unassigned predecessor would have a greater finish time. In the reversed graph, it is a sink among the remaining components. Starting a DFS there cannot reach a different unassigned component.

The reversed edges preserve mutual reachability inside the SCC, so the traversal reaches every vertex in that component. Assign one ID to all of them. Skip previously assigned components. Repeating this procedure identifies all SCCs.

Because the second pass starts with a source SCC and proceeds in this order, the assigned component IDs are topological from sources to sinks. If an original implication connects different components, the source literal's component ID is smaller than the destination literal's component ID for this implementation.

> [!pause] Would recording a vertex at entry instead of finish guarantee the same property?

No. The ordering proof relies on descendants completing before the source of a DFS route completes. An entry list does not have the required finish-time ordering.

### What it costs

The forward and reverse adjacency lists each hold O(n+m) data. Every literal vertex enters each traversal exactly once, and every edge is inspected once per relevant traversal. Thus the SCC phase costs O(n+m) time and memory measured in variables and clauses.

The final check compares two component IDs per variable, costing O(n). No transitive-closure table is needed. Such a table would require quadratic storage in the number of literal vertices.

The explicit stack can grow to O(n) literal vertices along a long implication chain. It allocates that storage on the heap, avoiding deep recursive DFS calls. Component IDs fit in int because at most 2n SCCs can exist.

### C++20 code

{{code: GR-11/sat.hpp region=scc}}

The first pass loops through every literal vertex as a possible new DFS root. This matters when the graph is disconnected or some variables have no clauses. A frame records the next outgoing neighbour. When all neighbours are exhausted, push the vertex into order and pop the frame.

Mark vertices when pushing them so no vertex receives multiple active frames. In the second pass, iterate the finish-order list from the end. If a vertex already has a component ID, skip it. Otherwise start a reverse-graph traversal, setting its component ID immediately when adding it to the stack.

The id counter increases after completing an SCC. The topological-order property follows from the specific pass order. Another SCC routine may use reverse IDs or arbitrary component numbering.

{{code: GR-11/sat.hpp region=solve}}

The solve method first computes SCC labels, then checks every opposite literal pair. Returning std::nullopt indicates a contradiction. The rest of the method recovers an assignment using the topological component order, which the next section derives.

### Example problem E1

A workshop chooses one of two configurations for every machine. For each incompatible pair of configurations, add a clause forbidding the two choices simultaneously. Determine whether any configuration satisfies all conflicts.

Suppose two machines x and y must use the same configuration, represented by x implies y and y implies x. Then require x true and y false. The force-x edge connects NOT x to x. The force-y-false edge connects y to NOT y. Together with the equality implications, all four literal vertices become mutually reachable. The satisfiability check detects both opposite pairs within one component.

Remove the force-y-false rule. The positive pair and negative pair are distinct components with a directed edge from negative to positive. The assignment x=true,y=true satisfies the remaining constraints.

On an instance with no clauses, every literal is an isolated SCC. The contradiction test finds none. Any Boolean assignment is valid. On a single variable with both its true and false literals forced, the implication graph has the two opposite directions between that literal pair and returns unsatisfiable.

A small independent tester can enumerate all 2^n assignments for n up to ten, evaluate every original clause and compare whether a satisfying assignment exists. Our reference stress suite uses exactly this kind of direct comparison. It tests formula semantics rather than relying on another SCC implementation.

Once we know the formula is satisfiable, most contest problems ask us to output one assignment. The next lesson uses the ordered SCC IDs to recover it without repeated search or trial-and-error.



### Where the picture breaks

The mutually reachable rooms analogy applies to the directed implication graph. A strongly connected group in an unrelated graph does not have the Boolean complement structure. The sufficiency of the opposite-literal criterion relies on both implications generated for each clause.

### Mistakes and misconceptions

> [!watch] Looking only for direct edges
> `x -> a -> b -> NOT x` and a similar way back form a contradiction, though no edge joins `x` and `NOT x`. Testing single edges says "solvable". You must ask whether they reach each other over **any** number of steps: that is what the components tell.

> [!watch] Rejecting a formula because of a one-way chain
> From `x` you reach `NOT x`, and you print "impossible". But that only means: `x` cannot be true. With `x = false` everything may be fine. It is impossible only if there is also a way **back**.

> [!watch] Ignoring the direction of the edges
> With `x -> y` alone, `y` can be true while `x` is false. If you treat the edge as undirected, both land in one group and seem to be equal. Then solvable formulas are rejected. Use strongly connected components.

> [!watch] Noting the entry instead of the exit
> Take the edge `0 -> 1`, and start the first walk at 1. In entry order 1 comes first. The second walk, on the reversed graph, starts at 1, reaches 0, and merges both. By exit time 0 comes first, and they stay apart. Note a vertex when you **leave** it.

> [!watch] Not reversing the graph for the second pass
> From 0 the second walk follows `0 -> 1` again and puts both into one component, although there is no way back. In the reversed graph nothing leads out of 0. The second pass needs its own adjacency list.

> [!watch] Starting from one literal only
> The variables 1 and 2 may contradict each other, while variable 0 has no connection to them. A walk from 0 never sees it, and you answer "solvable". Loop over all `2n` vertices.

> [!watch] Trusting the numbering of another library
> In one algorithm, the first component found is a source, in another one it is a sink. If you copy the comparison `comp[x] > comp[NOT x]` without checking, all values come out reversed. Test with the single clause `x OR x`: `x` must be true.

### Check yourself

What makes two literals belong to one SCC?

<details class="answer">
<summary>Reachability both ways.</summary>

Each reaches the other via directed paths.

</details>

Why can opposite literals in one SCC not both be assigned consistently?

<details class="answer">
<summary>Exactly one literal of a variable must be true.</summary>

If one were true, it would force the other to be true too, and both cannot be.

</details>

What is the condensation graph?

<details class="answer">
<summary>Collapse SCCs.</summary>

The graph in which every component is shrunk to one vertex. It has no directed cycle, because two components on a cycle would reach each other and be one.

</details>

Why is a condensation cycle impossible?

<details class="answer">
<summary>Consider mutual reachability.</summary>

All components on the cycle would belong to a single SCC.

</details>

What order does this Kosaraju implementation assign component IDs?

<details class="answer">
<summary>It collects source SCCs first.</summary>

Increasing from sources to sinks: along every edge between components the number rises.

</details>

Does a variable with no clauses cause an unsatisfiable instance?

<details class="answer">
<summary>Its literals are isolated.</summary>

No. Its two vertices have no edges, so each one is a component of its own. A contradiction needs both in the **same** component.

</details>

What is the SCC runtime in n variables and m clauses?

<details class="answer">
<summary>Graph sizes are linear.</summary>

`O(n + m)`: `2n` vertices and `2m` edges, each looked at twice.

</details>

### Change one thing

Start with x OR x and NOT x OR NOT x. The implication graph has edges NOT x -> x and x -> NOT x, so it has one SCC and is unsatisfiable. Remove the second clause. The two vertices are now separate SCCs, and x=true satisfies the formula.

### Variants and extensions

Tarjan's SCC algorithm can also find the components in one traversal. If its IDs are emitted in sink-first order, assignment recovery uses the consequent reverse comparison, or an explicit topological order. Use the same contradiction check independent of numbering.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: GR-11/02.trace.md}}

### Quick recap

Find directed strongly connected components of the full implication graph. A variable and its opposite in one SCC make the formula impossible. Kosaraju's two passes identify SCCs in linear time and supply the topological labels used for assignment recovery.
