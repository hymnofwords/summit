---
id: GR-07.01
title: "Kosaraju"
level: L5
hard: false
prereqs: [GR-03]
cues: ["Kosaraju"]
---

> [!story]
> Imagine a network of one-way pedestrian tunnels connecting buildings. Some buildings allow round trips to every other building in their group, while a one-way passage leads from that group into another area. The overall map looks tangled. If you can identify the groups in which travelling in both directions is possible, the irreversible passages between groups form a simpler map.

### The picture

> [!picture]
> A group contains vertices that can all reach one another. The original DFS finishes a group upstream of another group later than the downstream group. Reversing the arrows makes that upstream group an isolated destination for the second traversal.
>
> | In the situation | In the method |
> |---|---|
> | Buildings with mutual round trips | Strongly connected component |
> | One-way passage between groups | Condensation arc |
> | Finish order of exploration | DFS postorder |
> | Reverse all passage directions | Transpose graph |
> | Second traversal from latest finish | Extract one SCC |

![Two connected clusters with one-way edges between them and a finishing order.](img/01.svg)

### The idea in plain words

For an undirected graph a single traversal finds the connected component of its starting vertex. The same idea is insufficient for a directed graph. Imagine vertices 0 and 1 with just the edge 0 → 1. Starting at 0 reaches both, but starting at 1 cannot reach 0. There is no round trip between them.

We say u and v are **mutually reachable** if there is a directed path from u to v and also a directed path from v to u. Allow a path of length zero, so each vertex reaches itself. This relation is reflexive, symmetric and transitive. Transitivity follows by concatenating paths: if u and v reach each other, and v and w reach each other, then u and w reach each other by using v in both directions.

Consequently the maximal groups of mutually reachable vertices partition the graph. Each such group is a strongly connected component, abbreviated SCC. Every vertex is in exactly one SCC, even if it is isolated or has no self-loop.

If we contract each SCC into one vertex and retain arcs between different SCCs, the resulting graph is acyclic. A directed cycle of different components would mean every component on that cycle could reach every other component, contradicting their maximality.

Kosaraju's algorithm finds the entire partition using two DFS passes. The first pass establishes an order in which we can safely extract components. The second pass extracts them in a graph where all edge directions are reversed.

### A tiny example by hand

Take six vertices with directed edges 0→1, 1→0, 1→2, 2→3, 3→2, 3→4, 4→5. The SCCs are A={0,1}, B={2,3}, C={4}, D={5}. At the group level the graph is a chain A→B→C→D.

Perform DFS from 0, checking the listed neighbours in their input order. It discovers 0, 1, 2, 3, 4, 5. A finish happens only after exploring all outgoing edges and returning from every recursive child. Thus 5 finishes first, then 4, 3, 2, 1, 0. The finishing list is [5,4,3,2,1,0].

Now reverse every edge. The group chain becomes D→C→B→A. Start the second traversal from the last finished vertex, 0. In the reversed graph it reaches 1, and their only connections to other groups point into A. This search therefore stops with {0,1}. Mark it as component 0.

The next vertex in reverse finish order, 1, is already marked. Skip it. At 2, the reversed search reaches 3 and can encounter component 0 along the reversed 1→2 edge. Component 0 is already labelled and is never revisited. The new group is exactly {2,3}. Continue with 4 and 5, obtaining four groups.

| First DFS finish list | Second DFS roots | Groups |
|---|---|---|
| 5,4,3,2,1,0 | 0,2,4,5 | {0,1}, {2,3}, {4}, {5} |

> [!pause] What happens if the second traversal starts at 5 instead of 0, even though the edges have been reversed?

It can reach 4, then 3, 2, 1 and 0. All six would be put in one incorrect component. The two ingredients, the reversal and the correct finish order, work together. Neither alone provides the partition.

### The precise version

Given directed adjacency lists g[u], build a second graph rev where each original edge u→v becomes v→u. Duplicate arcs and loops may remain because they do not alter reachability.

In the first pass, run DFS over all vertices, launching a search whenever the outer loop encounters an unvisited vertex. Append a vertex to a list order at its **exit**, after every outgoing edge has been considered and all recursive descendants have finished. This is postorder, also called finish order.

The implementation uses an explicit stack of frames. Each frame stores the current vertex and the index of the next outgoing edge to inspect. On entering a vertex, mark it visited and push its frame with index zero. Inspect one edge at a time; if its destination is unseen, mark that destination and push its frame. On returning to the parent frame, the saved index tells us where to resume. Once the frame has considered every edge, append its vertex to order and pop the frame.

An ordinary stack traversal that records on discovery does not reproduce this ordering. The saved neighbour index represents the suspended recursive work. It is what lets the implementation simulate actual DFS finishing times without relying on the process call stack.

For the second pass, create an array id with every element initially -1. Traverse order backwards. If root s has no assigned component, start DFS in rev from s, visiting only vertices with id -1. Assign all reached vertices the same new ID and then increment the ID counter.

This second pass needs only reachability, so a simple stack suffices. Assign the ID when pushing a vertex. Doing it when popping could put the same unassigned neighbour on the stack many times in a dense graph.

### Why it works

The essential lemma concerns an arc between different SCCs. Let F(C) denote the latest finishing time among vertices of SCC C during the first DFS. If the condensation has an arc from C to D, then F(C)>F(D).

There are two cases. If DFS first discovers a vertex of C before discovering any vertex of D, then that first vertex of C can reach every vertex of C and can follow the arc to every vertex of D. All vertices of these components are still undiscovered at that instant, so the search reaches D before completing the first vertex of C. Every vertex of D finishes before that vertex of C, giving the inequality.

If instead DFS first discovers a vertex of D, no vertex of C is reachable from it. Otherwise D could reach C and the given C→D arc would make C and D mutually reachable, implying that they are one SCC. Thus the DFS subtree entered at the first vertex of D cannot discover C. Because that first vertex can reach every vertex of D through D, all vertices of D finish before any vertex of C is discovered. Again F(C)>F(D).

The inequality proves that decreasing SCC finish maxima form a topological ordering of the original condensation. In particular, the component containing the latest finishing vertex has no arc entering it from another unprocessed component. If C had an unprocessed predecessor D, the lemma would give F(D)>F(C), and a vertex of D would appear earlier in our reverse order.

After reversing edges, a component with no incoming arc in the original remaining condensation has no outgoing arc toward any other remaining component. The second search beginning in it therefore cannot leave it except through already assigned vertices, which the search ignores. On the other hand, reversing the edges of an SCC preserves mutual reachability: the reverse of an original path from v to u is a reversed path from u to v. The search can reach every member of the chosen SCC.

Induct on the number of assigned SCCs. At every iteration the first unassigned vertex in reverse finish order belongs to a component with no unprocessed predecessors. The second search extracts exactly that component. Subsequent searches skip all vertices already assigned. The process ends when every vertex has an ID, so every SCC has been extracted exactly once.

The order of IDs has an additional useful property. Every original edge between different components goes from a smaller ID to a larger ID. Components are extracted in a topological ordering of the original graph. The order among incomparable components can vary with the original neighbour order, and the partition remains unchanged.

### What it costs

Constructing the reversed graph takes O(n+m) time and space, where n is the number of vertices and m the number of directed edges. Both DFS passes visit each vertex once and inspect each adjacency entry once. The first stack stores at most n frames. Both adjacency lists, the two sets of marks, the finish list and the traversal stacks fit in O(n+m) space.

Kosaraju's total running time is O(n+m). This linear bound matters on graphs with hundreds of thousands of vertices. The iterative implementation also avoids risking process stack exhaustion on a chain of n vertices. Tarjan's algorithm, introduced next, has the same time bound with no need to allocate a full reversed adjacency list.

### C++20 code

The reference returns the number of components and an array mapping every input vertex to its component ID. IDs begin at zero and increase in topological order. Its explicit frame stack models the recursive DFS entry and finish events.

{{code: GR-07/components.hpp region=kosaraju}}

Pay attention to the frame reference in the first pass. Pushing a new frame can reallocate the stack vector, which invalidates references to old elements. We obtain the neighbour and advance the current frame's index before pushing. After that push, the old frame reference is not used. At the next loop iteration we obtain a fresh reference to the current top.

The next helper will be used more extensively in lesson 3. It makes every edge between distinct SCCs an arc in the component graph, deliberately retaining parallel arcs.

{{code: GR-07/components.hpp region=condensation}}

This helper relies on the topological component IDs of the reference algorithm. The component graph is acyclic even when it has repeated arcs. For graph algorithms that count distinct component-to-component transitions, you may need to deduplicate them rather than using the multigraph directly.

### Example problem E1

**Mutual messages.** A network contains n accounts and m one-way channels. Two accounts are in the same communication group exactly when each can send a message to the other through some sequence of channels. Print the number of groups and a group ID for each account.

This is precisely the SCC partition. Use the graph as supplied in the input, without adding reversed edges to its original adjacency list, and construct the transpose separately. Run Kosaraju from every unvisited root. The first traversal order records finish events, and the second pass assigns the component IDs.

For the example with six vertices, the result is four groups with labels 0 0 1 1 2 3. Another implementation might output labels 3 3 2 2 1 0 if it uses sink-first numbering. Both partitions express the same mutual reachability relation, although the latter labels are not in topological order. A problem asking for a particular order may require transforming those labels.

For testing an SCC implementation on small graphs, compute Boolean reachability by Floyd–Warshall. Initialise reach[u][u] to true and each direct arc to true. Allow every possible intermediate vertex. After the closure completes, for each pair u,v compare whether their component IDs are equal to whether both reach[u][v] and reach[v][u] are true. This checks the partition even when multiple numbering schemes are valid.

Also verify the topological property if later code relies on it. Scan every edge and assert that its endpoints share an ID or the source's ID is less than the destination's. This checks an additional contract beyond correctness of the partition.

One important test is a long directed path. Every vertex is its own SCC. Another is a cycle containing every vertex, for which there is just one SCC. Isolated vertices, duplicate edges and self-loops should not break either pass. A graph with two separate regions ensures the first outer loop really launches DFS from all unseen vertices.

### Where the picture breaks

The tunnel picture suggests geographical groups, but SCC membership is defined by directed reachability. Two components can sit next to each other and remain different because their connection only permits travel one way. The DFS order is a computed property of the graph, not an order imposed by physical position. Also an SCC may contain just one vertex without a self-loop.

### Mistakes and misconceptions

> [!watch] Starting the first pass at vertex 0 only
> Take the arcs `1→0` and `0→0` on vertices 0 to 2. A search from 0 finishes only 0, so vertices 1 and 2 never enter the finishing list and stay without a component. The first pass must loop over **all** vertices and start a new search at each unseen one.

> [!watch] Appending a vertex when it is discovered
> Take the arcs `1→0` and `0→2` and start at 0. Discovery gives 0, 2, 1. Read backwards, the second pass opens {1}, then starts at 2 and follows the reversed arc `2→0`: it reports the group {0, 2}, although 2 has no way back to 0. Append **after** the loop over the neighbours. Then the list is 2, 0, 1, and all three stay separate.

> [!watch] Reading the list backwards but keeping the arcs
> On the single arc `0→1` the list is 1, 0. The second pass starts at 0 and, on the original arcs, reaches 1 too: one component instead of two. On the reversed graph, 0 has no way out, and the search stops where it should. Both reversals are needed.

> [!watch] Walking into a finished component in pass two
> For `0→1` the second pass labels 0 first. Then it starts at 1 and sees the reversed arc `1→0`. Without the test "already labelled?", vertex 0 is relabelled and joins the group of 1. Skip every vertex that has a label.

> [!watch] Comparing component numbers with another program
> Your output says `0 0 1`, the reference says `1 1 0`, and you hunt for a bug that does not exist. Both describe the groups {0, 1} and {2}. Compare "same group or not" for pairs. If a later DP needs an order, check which way your numbers run: here Kosaraju numbers the groups from sources to sinks.

> [!watch] Copying the DFS of an undirected graph
> With `add(u, v)` storing the arc in both lists, the arc `0→1` lets you walk back from 1 to 0. Every weakly connected piece then becomes one component. Store `v` in the list of `u`, and `u` only in the list of the **reversed** graph.

> [!watch] Expecting every component to contain a cycle
> In `0→1→2` there is no cycle, and a program that prints "no components" is wrong: there are three. Each vertex reaches itself by the path of length 0, so a lonely vertex is a component of size 1. For the question "is there a cycle?", look for a group of size 2 or more, or a self-loop.

### Check yourself

Do vertices joined by a one-way arc necessarily share an SCC?

<details class="answer">
<summary>Check return travel.</summary>

No. For the single arc `0→1` there is no way back from 1, so they form two groups. Both directions must be possible.

</details>

Why are SCCs disjoint?

<details class="answer">
<summary>Use transitivity.</summary>

Overlapping mutually reachable groups combine into one mutually reachable group, so maximal groups cannot overlap.

</details>

When is a vertex appended to the finish list?

<details class="answer">
<summary>Inspect its outgoing edges and child frames.</summary>

After every outgoing edge and recursive child has completed.

</details>

Does reversing all edges change the SCC partition?

<details class="answer">
<summary>Reverse both witness paths.</summary>

No. Mutual reachability holds in the reversed graph for the same pairs.

</details>

What is the key inequality for different SCCs C→D?

<details class="answer">
<summary>Look at the latest finishing vertex of each.</summary>

`F(C) > F(D)`: the last vertex to finish in C finishes after all of D. So the second pass, which reads the finish list backwards, opens the source group C first.

</details>

What does a graph with n isolated vertices produce?

<details class="answer">
<summary>Remember the zero-length path.</summary>

`n` groups with one vertex each. No vertex reaches another one, and each reaches itself by the path of length 0.

</details>

### Change one thing

If the application needs sink-first IDs, replace each source-first ID x by count-1-x after extracting all groups. The partition stays identical. Any component-DP loop that used increasing IDs for forward propagation must reverse its iteration direction accordingly.

### Variants and extensions

You can swap the roles of the original and transpose graphs if you also respect the resulting order. The symmetric two-pass algorithm returns the same SCC partition, while the order of IDs is reversed relative to the original condensation. Tarjan extracts SCCs within one DFS and is useful when storing the transpose is costly. For a decision about strong connectivity of the entire graph, two ordinary reachability traversals from the same root suffice.

{{trace: GR-07/01.trace.md}}

### Quick recap

Mutual reachability partitions directed vertices into SCCs. Run DFS over the entire original graph, append vertices at finish, reverse every edge, then search in decreasing finish order while skipping assigned vertices. The resulting IDs are topological on the condensation, and both passes together take O(n+m).
