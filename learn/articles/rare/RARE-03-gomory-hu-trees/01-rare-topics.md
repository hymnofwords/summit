---
id: RARE-03.01
title: "One tree for all pairwise minimum cuts"
level: L8
hard: true
prereqs: [ALG-04, GR-10.03]
cues: ["minimum cut between every pair", "all pairs min cut", "max flow for many pairs", "Gomory-Hu tree", "Gusfield algorithm", "cut tree"]
---

> [!story]
> A campus has 200 buildings joined by cables. Removing a cable costs something, and each cable has its own price. For any two buildings, the security team asks one question: what is the cheapest set of cables whose removal leaves no route between them? They will ask it about thousands of pairs.

You know how to answer one pair. The least total price is a minimum cut, and [[GR-10.03|a maximum flow finds it]]. But 200 buildings make $200 \times 199 / 2 = 19{,}900$ pairs. Running one flow per pair is a lot of repeated work on the same network.

This lesson shows that 199 flows are enough. Better still, the 199 results fit together into a tree. The answer for any pair is the smallest number on the path between them.

The network is **undirected**: a cable separates or joins both ways. Prices are positive. Write $d(A)$ for the total price of the cables with exactly one end in the vertex set $A$. Write $\lambda(a,b)$, read "lambda of $a$ and $b$", for the smallest $d(A)$ over all sets $A$ that hold $a$ but not $b$. That is the number the security team wants. A set $A$ that achieves it is the $a$ side of a **minimum cut**.

### Why there cannot be many different answers

Take any three vertices $a$, $b$ and $c$.

> [!pause] Before reading on: predict
> Suppose $\lambda(a,b)=7$ and $\lambda(b,c)=9$. Can $\lambda(a,c)$ be 4?

It cannot. Take a cheapest cut between $a$ and $c$, and ask where $b$ landed. If $b$ is on $c$'s side, this cut also separates $a$ from $b$, so it costs at least $\lambda(a,b)$. If $b$ is on $a$'s side, it separates $b$ from $c$. Either way,

$$\lambda(a,c) \ge \min(\lambda(a,b),\ \lambda(b,c)).$$

So of the three values for a triangle of vertices, the smallest always appears at least twice. That is a strong restriction. Twenty thousand pairs cannot hold twenty thousand unrelated numbers. We will see that they hold at most 199 different ones.

### The picture

> [!picture]
> A water company keeps a one-page card beside its enormous pipe map. The card joins the towns by lines, with no loops, and writes a number on each line. To learn the cheapest way to cut one town's water off from another, you never open the map. You follow the card from one town to the other and read the smallest number.
>
> | On the card | In the network |
> |---|---|
> | A town | A vertex |
> | A pipe on the big map, with its closing price | An edge and its capacity |
> | A line on the card | A tree edge |
> | The number on a line | The minimum cut between its two ends |
> | Tearing the card at one line | Splitting the vertices into two sides |
> | The two torn pieces | The two sides of an actual minimum cut |

The last row is the remarkable one. Tearing the card gives more than a price. It tells you *which towns end up on each side* of a cheapest closure. A card with this property is a **Gomory–Hu tree**, also called a **cut tree**.

### The idea in plain words

Start with every vertex hanging from vertex 0. Take the vertices one at a time. For each, run one flow between it and the vertex it hangs from. That flow cuts the network in two. Everyone who was waiting with that neighbour, and who fell on the newcomer's side, moves across to the newcomer. After one pass the hanging pointers are the tree.

### A tiny example by hand

Here are six vertices and six cables.

![Left: the six cables. Right: the tree, a path 0, 4, 1, 3, 5, 2 with values 2, 5, 3, 4, 6](img/01.svg)

Look at the tree first. What does it cost to separate 4 from 5? The path runs 4, 1, 3, 5 with numbers 5, 3, 4. The smallest is 3. Remove that line and the vertices split into {0, 4, 1} and {3, 5, 2}. In the network, only cables 1–2 and 1–3 cross that split, for $1+2=3$.

Now watch the tree being built. Each row is one flow. The **source side** is the set of vertices still reachable from $s$ when the flow is full. An arrow such as `4→1` means vertex 4 has not had its turn and is waiting with vertex 1.

{{trace: RARE-03/01.trace.md}}

The first flow runs from 1 to 0. Its value is 2, because vertex 0 hangs on a single cable. Every other vertex is on the source side, so all of them now wait with 1.

The second flow runs from 2 to 1, and vertices 3 and 5 follow 2.

> [!pause] One step further
> In the third flow, $s=3$ and $t=2$. The source side is {0, 1, 3, 4}. It contains vertex 1, which is the parent of 2. What should happen to the line between 2 and 1?

The cut has 1 on the side of 3 and away from 2. So the old line can no longer touch 2. Vertex 3 takes 2's place under 1, keeps that line's number 3, and vertex 2 hangs under 3 with the new number 4.

![Before the third flow, 2 hangs under 1. Afterwards 3 hangs under 1 and 2 hangs under 3](img/03.svg)

The same move happens again in the fourth and fifth flows.

### Two kinds of tree

A shorter version of the program appears in many notebooks. It drops the swap, and only moves vertices that have not had their turn. Here are both on the same six vertices.

{{trace: RARE-03/compare.run.md}}

Both trees give the right price for all fifteen pairs. They differ in what tearing them means. In the first tree, removing the line 3–2 with number 4 leaves vertex 3 alone on one side. Its cables cost $2+3=5$, not 4. No cheapest closure looks like that.

A tree with the right path minima is called **flow-equivalent**. A cut tree also gets every split right. Use the short version only when a problem asks for prices and nothing else. The full version costs four extra lines, so this lesson uses it.

### The precise version

Vertices are $0$ to $n-1$. Edges are undirected with positive integer capacity, and several edges may join the same pair. A disconnected graph is allowed: separating two vertices with no route costs 0.

The tree is stored in two arrays. `parent[v]` is the vertex that $v$ hangs from, with `parent[0] = 0` for the root. `value[v]` is the number on the line from $v$ up to its parent.

```pseudo
parent[v] = 0 for every v
for s = 1 .. n-1:
    t = parent[s]
    f = maximum flow from s to t on the original graph
    X = vertices reachable from s in the leftover network
    value[s] = f
    for every v other than s:
        if parent[v] == t and v is in X: parent[v] = s
    if parent[t] is in X:
        parent[s] = parent[t];  parent[t] = s
        value[s] = value[t];    value[t] = f
```

The flow is Dinic's method from the flows article, with two details that matter here. An undirected cable is stored as a pair of arcs that each carry the full capacity and act as each other's reverse. And every run starts by restoring all capacities.

{{code: RARE-03/flow.hpp region=flow}}

The final, failing layering step leaves `level` marking exactly the vertices reachable from $s$. That is the set $X$, so no extra search is needed.

{{code: RARE-03/gomory_hu.hpp region=tree}}

`ON_STEP` does nothing in a normal build. The trace program uses it to print the rows above. The first loop inside handles two sorts of vertex with one test: those still waiting with $t$, and those already hanging under $t$. The `if` that follows handles the one neighbour of $t$ that is *above* it.

To answer many questions, fill a table once by walking the tree from every vertex.

{{code: RARE-03/gomory_hu.hpp region=query}}

### Why it works

> [!why] In one breath
> A cheapest cut can always be bent, at no extra cost, so that it does not slice through a part of the tree already separated. So one flow on the whole network refines the tree without damaging what it already says.

The proof has four claims. The first you have seen: the three-vertex inequality.

#### Claim one: two cuts that cross can be untangled

For any two vertex sets $X$ and $Z$,

$$d(X)+d(Z) \ge d(X\setminus Z)+d(Z\setminus X).$$

Here $X\setminus Z$ means the vertices in $X$ and not in $Z$. To check it, sort the vertices into four groups: only in $X$ (P), only in $Z$ (Q), in both (R), in neither (O). Now count how often one cable is paid for on each side.

| Cable joins | Paid on the left | Paid on the right |
|---|---:|---:|
| P and Q | 2 | 2 |
| P and R | 1 | 1 |
| P and O | 1 | 1 |
| Q and R | 1 | 1 |
| Q and O | 1 | 1 |
| R and O | 2 | 0 |

Cables inside one group cost nothing on either side. No row pays more on the right, so the inequality holds. It needs undirected cables with prices that are not negative.

#### Claim two: a separated part can stay whole

Suppose $Z$ is one side of a cheapest cut between a vertex $z$ inside it and a vertex $r$ outside it. Call $z$ its **anchor**. Let $X$ be the $s$ side of a cheapest $s$–$t$ cut, where neither $s$ nor $t$ is in $Z$. Then some cheapest $s$–$t$ cut keeps all of $Z$ on the side where $z$ was, and moves nothing else.

Take first the case $z \notin X$. The set $X\setminus Z$ still holds $s$ and not $t$, so $d(X\setminus Z)\ge d(X)$. The set $Z\setminus X$ holds $z$ and not $r$, so $d(Z\setminus X)\ge d(Z)$. Adding these gives the reverse of claim one. Both must be equalities, so $X\setminus Z$ is a cheapest $s$–$t$ cut.

If $z\in X$, apply the same argument to the other side of the cut, from $t$. The result is that $X\cup Z$ is a cheapest cut.

> [!picture]
> Two fences cross a field, each the shortest that does its own job. Where they cross, you can re-run one along the other. The field is divided as cheaply as before, and the two fences no longer cut through each other.
>
> | In the field | In the proof |
> |---|---|
> | The first fence, already standing | The boundary of $Z$ |
> | The new fence | The cut $X$ found by the flow |
> | Fence length | Total capacity crossed |
> | The gate post the first fence protects | The anchor $z$ |
> | Re-running the new fence | Replacing $X$ by $X\setminus Z$ or $X\cup Z$ |

![The flow's cut slices through Z. An equally cheap cut goes round it, leaving Z whole on the side of its anchor](img/02.svg)

This extends the fence from the minimum-cut lesson. Notice what the claim does not say. It does not say the flow program *found* the untangled cut. It says one exists that agrees with the found cut everywhere outside $Z$.

#### Claim three: what stays true after every flow

Call vertices 0 to $s-1$ **settled**. Each settled vertex owns a group: itself and the vertices waiting with it. The lines so far join the settled vertices into a tree. The invariant is this.

> For every line $i$–`parent[i]`, removing it splits all the vertices, groups included, into two sides. The cut between those sides costs `value[i]`, and that is exactly $\lambda(i, \text{parent}[i])$.

At the start there is one group and no line. Now take the flow from $s$ to $t$. Everything attached to $t$'s group through one line is a set $Z$, anchored at the neighbouring settled vertex $z$. By the invariant, $Z$ is the side of a cheapest cut between $z$ and $t$. Neither $s$ nor $t$ is inside it.

Apply claim two to each such part in turn. The parts do not overlap, so fixing one never disturbs another. We reach a cheapest $s$–$t$ cut $Y$ with the same members of $t$'s group as the flow found, and each part whole on its anchor's side. The program does just that. It reads the flow only for the group members and the anchors.

The new line $s$–$t$ splits the vertices into $Y$ and the rest, at cost $\lambda(s,t)$. Every old line splits the vertices exactly as before, so its cost is unchanged. One thing remains. A line that used to end at $t$ now ends at $s$ if its anchor $z$ lies in $Y$. Is its number still $\lambda(s,z)$?

It is at most that, because the line's split separates $s$ from $z$. For the other direction, let $w$ be the number and $T$ the complement of $Y$. The new cut separates $t$ from $z$, so $\lambda(s,t)\ge w$. Take a cheapest $s$–$z$ cut. $T$ is a cheapest-cut side with anchor $t$, so claim two lets us keep $T$ whole. If $T$ lands with $z$, the cut separates $s$ from $t$ and costs at least $\lambda(s,t)\ge w$. If $T$ lands with $s$, it separates $t$ from $z$ and costs at least $\lambda(t,z)=w$. So $\lambda(s,z)=w$.

The swap is this same case, with $z$ equal to the parent of $t$. The invariant survives.

#### Claim four: the finished tree answers every pair

After $n-1$ flows every group is a single vertex. Take any $u$ and $v$, and let $w$ be the smallest number on their tree path. Each line on the path carries the $\lambda$ of its two ends. Chaining the three-vertex inequality along the path gives $\lambda(u,v)\ge w$. Removing the line numbered $w$ separates $u$ from $v$ at cost $w$, so $\lambda(u,v)\le w$. They are equal, and that split is a cheapest cut.

The program stops because the outer loop runs $n-1$ times and each flow adds whole units. A tree has $n-1$ lines, so there are at most $n-1$ different values of $\lambda$ above all the pairs.

### What it costs

There are $n-1$ flows. Dinic's general bound is $O(n^2 m)$ per flow, so $O(n^3 m)$ in total. That bound is very loose in practice. On a random network with 200 vertices and 2,000 edges, the whole program took about a tenth of a second on the test machine.

Memory is $O(n+m)$ for the flow and tree, plus $O(n^2)$ if you fill the table of answers. Filling it takes $O(n^2)$, after which each question is $O(1)$.

A cut can add up many capacities. With 2,000 edges of price $10^9$ it can reach $2\times 10^{12}$, so use `long long`. A sum over all pairs is larger again, up to about $4\times 10^{16}$, which still fits.

### Example problem E1: the total over all pairs

> **Problem.** For the campus network, print the sum of $\lambda(a,b)$ over all unordered pairs of buildings.
>
> Limits: $n \le 200$, $m \le 2000$, prices up to $10^9$.

**Read the clue.** Every pair, undirected, minimum cut. That is the cut tree's exact job. Flow per pair would mean 19,900 flows instead of 199.

**Count by line, not by pair.** A pair's value is the weakest line on its path. So add the lines from strongest to weakest, joining their ends in a disjoint set union. When a line of value $w$ joins a group of size $A$ to one of size $B$, those $A \times B$ pairs are connected for the first time. The new line is the weakest on each of their paths.

{{code: RARE-03/sum.cpp region=sum}}

On the six-vertex example the lines arrive as 6, 5, 4, 3, 2. The group sizes joined are $1\times1$, $1\times1$, $1\times2$, $2\times3$ and $1\times5$, fifteen pairs in all. The sum is $6+5+4\times2+3\times6+2\times5=47$.

After the $n-1$ flows, this pass is only a sort and a few set operations.

### A second example: groups that are hard to split

Say two buildings are **4-bound** when separating them costs at least 4. Which groups does that make?

The three-vertex inequality says the relation passes along: if $a$ is bound to $b$ and $b$ to $c$, then $a$ is bound to $c$. So the groups are well defined. In the tree they are what remains after deleting every line below 4. For the example, delete the lines numbered 2 and 3. The pieces are {0}, {4, 1} and {3, 5, 2}.

Keeping $k$ lines in a forest of $n$ vertices leaves $n-k$ pieces, so counting groups needs no search.

{{code: RARE-03/snips.cpp region=classes}}

The smallest number in the whole tree is the **global minimum cut**: the cheapest way to break the network anywhere. Here it is 2. If that is all you need, the Stoer–Wagner method (RARE-15) finds it without building a tree.

### Where the picture breaks

The water company's card is a summary of prices and of one cheapest cut per line. It is not the pipe map.

- A line on the card need not be a pipe. It can join two towns with no direct connection.
- There may be several cheapest cuts for a pair. The card shows one of them.
- Change one price and the card can change anywhere. It does not update cheaply.
- With **one-way pipes** there is no card. Take three vertices with an arc 0→1 of capacity 1 and an arc 0→2 of capacity 2. The ordered pairs take three values, 0, 1 and 2, and a tree on three vertices has only two lines. The inequality still holds, but $\lambda(a,b)$ and $\lambda(b,a)$ differ and claim one fails.
- Counting routes that share **no vertex** gives no card either. Join two triangles at vertex 2, one on {0, 1, 2} and one on {2, 3, 4}. There are 2 separate routes from 0 to 2 and 2 from 2 to 3, but only 1 from 0 to 3. The three-vertex inequality is broken.

### Choosing a tool

| Question | Use |
|---|---|
| One pair | One maximum flow |
| Cheapest cut anywhere | Smallest of $n-1$ flows from one vertex, or Stoer–Wagner |
| Many or all pairs, undirected | Gomory–Hu tree |
| Unit capacities, only "1, 2 or more" matters | Bridges and 2-edge-connected components |
| The network is a tree already | Smallest edge on the path |
| Directed graph | Separate flows, or a property special to the problem |

Ladder problems that need this structure are rare. The clue is a small $n$, a few hundred at most, together with "for every pair" and "minimum cut" or "maximum flow".

### Seven small failures

Each one came from running a deliberately damaged copy of the program. Edges are written as (end, end, price).

> [!watch] Building one-way pipes
> One edge (0, 1, 1) should give 1 and printed 0. The flow runs from 1 to 0, against the only arc. Give both arcs the full capacity.

> [!watch] Forgetting to restore capacities
> Edges (1, 2, 1) and (0, 2, 1) give 1 for all three pairs. The damaged copy printed 0, 0 and 1: the second flow found the pipes still full.

> [!watch] Leaving out the swap
> Edges (0, 2, 1) and (1, 2, 2) still gave the right three prices. One tree split had the wrong cost. A test that compares prices alone will not catch this.

> [!watch] Moving only vertices that are still waiting
> Testing `v > s` instead of `v != s` leaves settled children behind. On edges (1, 2, 1) and (0, 2, 1) the prices were right and a split was wrong.

> [!watch] Swapping pointers but not numbers
> On edges (0, 2, 1) and (1, 2, 2) the pairs should be 1, 1, 2. It printed 1, 2, 1. Each number belongs to a line, and the lines have been re-hung.

> [!watch] Reading the last line instead of the smallest
> With the single edge (0, 2, 1) on three vertices, pair (1, 2) is 0. The damaged walk printed 1. Carry the minimum along the path.

> [!watch] Summing in a 32-bit integer
> A triangle of price 500,000,000 has three pairs worth $10^9$ each. The sum is 3,000,000,000, and the damaged copy printed −1,294,967,296.

### Check yourself

**1. Explain.** Why can $\lambda(a,b)$, $\lambda(b,c)$ and $\lambda(a,c)$ never be 5, 6 and 7?

<details class="answer">
<summary>Look at the smallest of the three</summary>

The smallest must be at least the smaller of the other two. Here 5 is below both 6 and 7, so the smallest appears only once.

</details>

**2. Predict.** A graph has 50 vertices. At most how many different values can $\lambda$ take?

<details class="answer">
<summary>Count lines in the tree</summary>

At most 49. Every pair's value is the number on some line.

</details>

**3. Read a tree.** The tree is the path A–B–C–D with numbers 8, 3, 9. What is $\lambda(A,D)$, and which side is A on?

<details class="answer">
<summary>Find the weakest line</summary>

It is 3. Removing B–C leaves A with B, against C with D.

</details>

**4. Debug.** A solution prints right prices but wrong sides. Name a likely cause.

<details class="answer">
<summary>Think about the short version</summary>

It builds a flow-equivalent tree. The swap, or the move of settled children, is missing.

</details>

**5. Reason.** Why may each flow run on the original graph rather than on a shrunken one?

<details class="answer">
<summary>Which claim bends a cut</summary>

Some cheapest cut keeps every separated part whole and agrees with the found cut elsewhere. The program reads only the group members and anchors.

</details>

**6. Apply.** All edges have price 1. What does it mean when a tree line has value 1?

<details class="answer">
<summary>One edge crosses that split</summary>

Exactly one edge crosses it, so that edge is a bridge. The line itself may join two vertices that are not its ends.

</details>

**7. Compute.** The tree is a star with centre 0 and numbers 1, 2, 3 and 4. What is the sum over all ten pairs?

<details class="answer">
<summary>A leaf pair uses its weaker line</summary>

The centre pairs give $1+2+3+4=10$. Among leaves, value 1 wins three pairs, 2 wins two and 3 wins one, giving $3+4+3=10$. The total is 20.

</details>

**8. Transfer.** Why is the weakest pair inside a team $S$ equal to the smallest $\lambda(x, y)$ with $x$ fixed to one member?

<details class="answer">
<summary>Route through the fixed member</summary>

For any other two members, $\lambda(y,z)\ge\min(\lambda(y,x),\lambda(x,z))$. So no pair avoiding $x$ can be weaker than the weakest pair through $x$.

</details>

### Change one thing

Raise the price of cable 0–4 from 2 to 20. Predict the tree before reading on.

The tree keeps the same five lines, and only the number on 0–4 changes, from 2 to 20. Vertex 0 has a single cable, so it sits as a leaf beside 4. The sum over all pairs rises from 47 to 71. The short version without the swap still gives right prices and wrong splits.

### What to remember

- $\lambda(a,c)\ge\min(\lambda(a,b),\lambda(b,c))$, so there are at most $n-1$ different values.
- A cut tree answers a pair with the smallest number on the path, and removing that line gives an actual cheapest cut.
- Build it with $n-1$ flows from each vertex to its current parent, moving neighbours that fall on the source side.
- The swap separates a cut tree from a tree that only gets prices right.
- Undirected graphs only.
