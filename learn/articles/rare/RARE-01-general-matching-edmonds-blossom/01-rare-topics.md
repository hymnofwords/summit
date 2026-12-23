---
id: RARE-01.01
title: "Shrinking odd cycles: the blossom algorithm"
level: L8
hard: true
prereqs: [ALG-04, GR-10.04]
cues: ["maximum matching in a general graph", "pair up as many as possible", "anyone may pair with anyone", "odd cycle breaks bipartite matching", "blossom algorithm", "Tutte-Berge"]
---

> [!story]
> A climbing club wants to send out as many roped pairs as it can. A list says which two members are willing to climb together. There are no two teams here: no setters and climbers, no left and right. Anyone on the list may be paired with anyone else on it. You already know how to reroute partners when there are two sides. Does that program still work?

It does not, and the failure needs only six people. This lesson finds the exact step where the two-sided reasoning breaks, repairs it with one idea, and then proves that the repaired program cannot miss a pair.

A **matching** is a set of edges with no shared endpoint. A vertex is **free** when no matching edge touches it. From [[GR-10.04|bipartite matching]] you have the key fact: a path that starts and ends at free vertices, and alternates unmatched and matched edges, can be flipped to gain one pair. Such a path is **augmenting**. A matching is maximum exactly when no augmenting path exists. That second fact, Berge's theorem, never needed two sides.

So the goal is unchanged. Only the search for an augmenting path becomes harder.

### The six-vertex trap

Take the edges 0–1, 1–2, 2–3, 2–4, 3–4 and 3–5. Suppose 1–2 and 3–4 are already matched. Vertices 0 and 5 are free.

![A tail 0-1-2 leads into the odd ring 2-3-4, with free vertex 5 hanging from vertex 3](img/01.svg)

A two-sided search grows outwards from vertex 0. It labels vertices by how it reached them. An **outer** vertex is an even number of steps from the start, so the next step is an unmatched edge. An **inner** vertex is an odd number of steps away, so the next step is its matched edge.

So 0 is outer, 1 is inner and 2 is outer. Vertex 2 can now step to 3 or to 4.

> [!pause] Before reading on: predict
> The search marks each vertex the first time it sees it. What happens if 2 tries 3 first? What happens if it tries 4 first?

This is the program from the bipartite lesson, written for one adjacency list.

{{code: RARE-01/naive.hpp region=naive}}

Run it both ways from the same matching, changing only the order in which vertex 2 lists its neighbours.

{{trace: RARE-01/trap.run.md}}

The path exists in both graphs: 0, 1, 2, 4, 3, 5. When 2 tries 3 first, vertex 3 is marked inner and its partner 4 outer. Vertex 4 has nowhere new to go. Later, 2 looks at 4 and skips it as visited. The route that enters 3 *from 4* is never tried, and that is the only route that can reach 5.

In a bipartite graph each vertex can only ever be at even distance or only at odd distance, along any alternating path. Marking it once loses nothing. The ring 2–3–4 breaks that. Go round one way and vertex 3 is inner. Go round the other way and it is outer.

Unmarking vertices and trying every simple path would be correct, but the number of simple paths can grow exponentially. We need to keep "look at each vertex once" and still allow both parities.

### The picture

> [!picture]
> Picture an odd circle of dancers, some already partnered inside the circle, with exactly one left over. The whole circle can reshuffle so that any chosen member is the one left over. Seen from outside, the circle behaves like one person with one free hand.
>
> | On the dance floor | In the graph |
> |---|---|
> | A dancer | A vertex |
> | Two people willing to dance | An edge |
> | A current couple | A matched edge |
> | The odd circle | A blossom |
> | The member partnered outside, or free | The base of the blossom |
> | Reshuffling inside the circle | Flipping the path round one side |
> | Treating the circle as one dancer | Contracting the blossom |

Suppose the circle has five dancers. Two couples form inside it and one person is left. If a stranger asks any one of the five to dance, the other four can regroup into two couples of neighbours. So the stranger never cares which member they approached. That is why the circle can be replaced by a single vertex.

### The idea in plain words

Grow the search as before. If two outer vertices turn out to be joined by an edge, you have closed an odd ring. Every vertex of that ring has an even route from the start, one way round or the other, so declare all of them outer and treat the ring as one outer vertex. Carry on searching. When you reach a free vertex, walk back and choose, inside each ring, the side that keeps matched and unmatched edges alternating.

A **blossom** is that odd ring: $2k+1$ vertices joined in a cycle, of which $k$ pairs of neighbours are matched. The one vertex left unmatched within the ring is its **base**. The alternating path from the search's start to the base is the **stem**. **Contracting** a blossom means replacing its vertices by one new vertex, which keeps every edge that left the ring.

![The ring 2-3-4 replaced by one outer vertex B between vertex 1 and free vertex 5](img/02.svg)

The new vertex may itself join a later ring. So a blossom can contain smaller blossoms. The program never builds a new graph. It only records, for each vertex, the base of the outermost blossom that holds it.

### A tiny example by hand

The next table is printed by the finished program on the trap graph, searching from 0.

{{trace: RARE-01/01.trace.md}}

Read the third row. Vertex 4 was outer, as the partner of 3, and it sits in the queue. When 2 is scanned it sees 4: an edge between two outer vertices. Both climb back towards the root and meet at 2, which becomes the base. After that, vertices 2, 3 and 4 all have base 2. Vertex 3 was inner, so it now joins the queue as outer. Scanning it finds 5, which is free.

The path is printed from the free end: 5, 3, 4, 2, 1, 0. It goes the long way round the ring. The short step from 3 to 2 would put two unmatched edges next to each other.

> [!pause] One step further
> Vertex 3 was appended to the queue after 4. If the program forgot to append it, which free vertex would become unreachable?

<details class="answer">
<summary>Look at who is next to vertex 5</summary>

Vertex 5. Its only neighbour is 3, and only an outer vertex that is scanned can discover it.

</details>

### The precise version

The graph is undirected, with vertices $0$ to $V-1$ and no edge from a vertex to itself. Repeated edges are harmless. The program stores four things.

| Array | Meaning |
|---|---|
| `mate[v]` | The partner of $v$, or $-1$ |
| `outer[v]` | Whether $v$ has an even alternating path from the root |
| `base[v]` | Base of the outermost blossom holding $v$, or $v$ itself |
| `parent[v]` | The other end of the unmatched edge that leads from $v$ back towards the root |

One search from a free root works through a queue of outer vertices. For each neighbour $w$ of the scanned vertex $u$ there are four cases.

1. **Same base.** The edge lies inside one blossom. Ignore it.
2. **$w$ is outer.** An odd ring has closed. Contract it.
3. **$w$ is unseen and free.** Set its parent to $u$. An augmenting path is complete.
4. **$w$ is unseen and matched.** It becomes inner, and its partner becomes outer and joins the queue.

Anything else is an inner vertex met again, which gives no new route.

To contract the ring closed by $u$–$w$, first find the **common base**: walk from $u$ to the root, noting every base passed, then walk from $w$ until a noted base appears. Then walk each side down to that base. Mark every blossom passed. Finally give all marked vertices the common base, make them outer, and queue those that were inner.

```pseudo
for each vertex r that is free:
    label r outer; queue = [r]
    while queue is not empty:
        u = pop queue
        for w next to u:
            if base[u] == base[w]: continue
            if w is outer: contract the ring through u and w
            else if w is unseen:
                parent[w] = u
                if w is free: flip the path ending at w; go to next r
                label mate[w] outer; push mate[w]
```

The state and the contraction look like this in C++. The `ON_GROW`, `ON_SHRINK` and `ON_PATH` lines do nothing here; the trace program uses them to print its table.

{{code: RARE-01/blossom.hpp region=state}}

{{code: RARE-01/blossom.hpp region=shrink}}

{{code: RARE-01/blossom.hpp region=search}}

{{code: RARE-01/blossom.hpp region=solve}}

One line deserves attention: `parent[v] = child` in `walk_side`. An outer vertex on the ring originally had no need of a parent, because its route home began with its matched edge. A path may now arrive at its partner from the other side of the ring. That partner must know which way to leave. The assignment records the step round the ring in the opposite direction.

Follow it on the trap. The free end 5 has parent 3. Flipping pairs 3 with 5 and moves on to 3's old partner, 4. Vertex 4 had no parent before the contraction; `walk_side` set it to 2. So 4 pairs with 2, then 2's old partner 1 pairs with its parent 0.

### Why it works

> [!why] In one breath
> Every outer vertex keeps a valid even path back to the root, so every path found really augments. A search that finds nothing has built an obstacle that no matching can get past.

Three claims complete the proof.

#### Claim one: every outer vertex has an even path home

The path is read from the arrays: $v$, `mate[v]`, `parent[mate[v]]`, and so on. We claim it is a simple alternating path to the root that begins with a matched edge. The root's path is empty.

A vertex made outer by case 4 adds one matched edge and one unmatched edge in front of the path of $u$. So the claim holds for it.

Now contract a ring. Its members are vertices or smaller blossoms, and there is an odd number of them. Every member except the base has its matched edge inside the ring. So from any member there is one direction round the ring that starts with its matched edge. Following it alternates and arrives at the base on an unmatched-then-matched pattern of even length. Inside a smaller blossom, the same statement holds by induction. From the base, the old stem continues to the root. The two `walk_side` calls record exactly these directions, so the claim survives.

Therefore case 3 yields a real augmenting path: a free vertex, one unmatched edge to the outer vertex $u$, then $u$'s even path home.

#### Claim two: a failed search proves that no path starts at the root

When the queue runs out, collect the inner vertices into a set $I$. Call each contracted blossom, or lone outer vertex, an outer group. We know four things.

- Every outer group has an odd number of vertices.
- No edge joins two different outer groups, or case 2 would have merged them.
- No edge joins an outer group to an unseen vertex, or case 4 would have claimed it.
- Each inner vertex is matched to the base of its own outer group. One group, the root's, is left over. So there are $|I|+1$ groups.

Delete $I$ from the graph. Each outer group is now a separate piece of odd size. A matching cannot pair up an odd piece internally, so each piece needs a partner in $I$, or leaves a vertex free. There are $|I|+1$ pieces and only $|I|$ possible helpers. **Every matching of the whole graph leaves some vertex of these groups free.**

Now suppose an augmenting path joined the root to another free vertex $s$. The search tree has only one free vertex, the root, so $s$ lies outside it. Flipping the path would cover the root and $s$ while keeping every covered vertex covered. Then no vertex of any group would be free. That contradicts the bold sentence, so no such path exists.

#### Claim three: a root never needs a second look

Suppose no augmenting path starts at the free vertex $r$. Some other augmenting path $P$ is then flipped. Could $r$ gain a path $Q$ afterwards?

If $Q$ avoids $P$, it was augmenting before. Otherwise let $x$ be the first vertex of $Q$ that lies on $P$. After the flip, $x$ is matched along $P$. So $Q$ arrives at $x$ by an unmatched edge. Before the flip, leave $x$ along $P$ in the direction that begins with a matched edge, and follow $P$ to its end. If $x$ was itself a free end of $P$, stop at once. Either way the result was an augmenting path from $r$ before the flip, which is impossible.

So one search per vertex is enough. When the loop ends, no free vertex starts an augmenting path. By Berge's theorem the matching is maximum.

### What it costs

Each vertex joins the queue at most once, so one search scans each adjacency list once: $O(V+E)$ for the scanning. A contraction also loops over all $V$ vertices, in `common_base` and in the relabelling. Each contraction merges at least three groups into one, so there are fewer than $V/2$ per search. That gives $O(V^2+E)$ for one search and $O(V(V^2+E))$ for all of them, which is $O(V^3)$ on a simple graph. Memory is $O(V+E)$.

For $V=500$, $V^3$ is $1.25\times 10^8$ elementary steps in the worst case, a comfortable size. Typical inputs do far less. A greedy first pass, matching any two free neighbours, often removes most of the searches. It does not change the worst case.

The library version of this method is short enough to type, which is why contest notebooks carry it. Faster algorithms exist, up to $O(\sqrt V E)$, but they are long and rarely wanted.

### Example problem E1: floating partners

> **Problem.** A workshop has $n$ people and a list of pairs who can work together. Everyone must be in a pair. The organiser may bring in extra "floaters", each of whom can work with any of the $n$ original people. Floaters do not work with each other. Find the fewest floaters needed.
>
> Limits: $n \le 500$, at most 20,000 listed pairs.

**Read the clue.** Anyone may pair with anyone on the list, so there are no two sides. Floaters are only useful for people left over.

**Argument.** Let $M$ be the maximum matching among the original people. With $M$ pairs kept, $n-2M$ people remain, and one floater for each is enough. Could fewer do? Suppose $f$ floaters allow everyone to be paired. Each floater takes at most one original person. So at least $n-f$ originals are paired among themselves, in at least $(n-f)/2$ pairs. That number cannot exceed $M$, so $f \ge n-2M$.

The answer is $n-2M$. On a ring of five people, $M=2$ and one floater is needed. The contest program is the whole of `blossom.hpp` followed by one subtraction.

#### A second example: nested blossoms

Here is a ten-vertex graph with edges 0–1, 1–2, 2–3, 3–4, 4–2, 3–5, 5–6, 6–7, 7–8, 8–4 and 5–9. The pairs 1–2, 3–4, 5–6 and 7–8 are matched. Vertices 0 and 9 are free.

{{trace: RARE-01/02.trace.md}}

The first contraction forms the group {2, 3, 4} with base 2. The search then runs out along 4–8 and 3–5. The edge 7–6 joins two outer vertices, so a second ring closes. That ring contains the first group as a single member. Now every vertex from 2 to 8 has base 2.

Vertex 9 hangs from vertex 5, which was inner until the second contraction. Only afterwards is 5 scanned. The resulting path, 9, 5, 6, 7, 8, 4, 3, 2, 1, 0, passes through both rings and alternates throughout. Check it against the matched pairs before moving on.

### A second picture: the barrier

The proof used a set whose removal shatters the graph into odd pieces. That set is a certificate you can check without trusting the search.

> [!picture]
> A hub joins three committees of three. Each committee can pair two of its members and has one person over. The hub can rescue only one of them.
>
> | In the building | In the graph |
> |---|---|
> | The hub | The removed set $U$ |
> | A committee cut off from the others | An odd component of $G-U$ |
> | The person over | A vertex that needs a partner in $U$ |
> | People nobody can rescue | Forced free vertices |

![Removing one hub vertex leaves three triangles, so two vertices must stay free](img/03.svg)

For any set $U$, let $\text{odd}(G-U)$ count the odd-sized components after removing it. At least $\text{odd}(G-U)-|U|$ vertices stay free, so

$$M \le \frac{V+|U|-\text{odd}(G-U)}{2}.$$

Here $V=10$, $|U|=1$ and there are three odd pieces, so $M \le 4$. Four pairs exist, so both sides are settled. The **Tutte–Berge formula** says that some $U$ always makes the bound tight. It generalises Hall's condition from two-sided graphs.

The program can find such a set. After `solve`, run the failing search again from every free vertex and collect the outer vertices. These are the vertices that **some maximum matching leaves free**: flip the even path from the root to $v$, and $v$ becomes the free one.

{{code: RARE-01/certificate.hpp region=missable}}

Their other neighbours form the barrier. This choice, from the Gallai–Edmonds decomposition, always makes the bound tight. We use that theorem without proving it here, and check the equality on every test.

{{code: RARE-01/certificate.hpp region=bound}}

On the hub graph, every vertex except 0 is reported as missable, and the barrier is {0}.

### Where the picture breaks

The dancing circle only explains what happens *inside* an odd ring. It does not say when a ring may be contracted. The program contracts a ring found by its own search, one with an alternating stem back to the root. Shrinking an arbitrary odd cycle of the graph can hide or invent augmenting paths.

The picture also says nothing about preferences or weights. This algorithm maximises the number of pairs. If pairs have scores and you want the largest total, you need weighted general matching, a much longer algorithm. For two sides with scores, use the Hungarian algorithm. For preferences, see the stable matching article (RARE-14).

### Choosing a simpler tool

| Situation | Use |
|---|---|
| The graph is bipartite | Kuhn or Hopcroft–Karp |
| $V \le 20$, with or without weights | DP over subsets |
| The graph is a tree | Greedy from the leaves |
| General graph, a few hundred vertices, count pairs | This algorithm |
| Only the count is needed, $V$ a few hundred | Either this or the rank method below |

Check for two sides first with a two-colouring. A grid is bipartite however it looks. Many statements with "pairs" never need blossoms.

### A variant for the count alone

Build a $V \times V$ matrix. For each edge $v<w$ put a random non-zero number $x$ in cell $(v,w)$ and $-x$ in cell $(w,v)$, with arithmetic modulo a large prime. A theorem of Tutte and Lovász says that, with high probability, its rank is $2M$. The chance of a low answer is at most about $V$ divided by the prime.

{{code: RARE-01/tutte.cpp region=rank}}

This is Gaussian elimination, $O(V^3)$ time and $O(V^2)$ memory. It gives no partners and no certificate. We tested it against the blossom program on 500 graphs of up to 120 vertices.

### Seven small failures

Each input below came from running a deliberately damaged copy of the program. Edge lists use vertex pairs.

> [!watch] Running the bipartite search unchanged
> The trap graph, with 2 listing 3 before 4, reports no path although 0, 1, 2, 4, 3, 5 exists. An odd ring gives a vertex both parities. Contract it.

> [!watch] Forgetting to queue former inner vertices
> Edges 1–3, 0–4, 3–5, 0–2, 2–4, 1–5, 0–3 on six vertices give 2 instead of 3. Contraction made vertices outer, but their edges were never scanned. Push them.

> [!watch] Leaving out the return pointers
> Edges 1–2, 0–2, 0–1, 2–3 should give 2. Without `parent[v] = child`, the flip follows a parent of $-1$ and the program crashed here with an access violation. Record the way round.

> [!watch] Climbing by vertex instead of by base
> Edges 1–2, 2–4, 1–4, 1–3, 0–3, 0–1 should give 2; the damaged copy crashed. A contracted blossom is one node, so jump to its base before marking or comparing.

> [!watch] Relabelling only the vertices you walked past
> Testing `inside[x]` instead of `inside[base[x]]` leaves part of an old blossom behind. On a twelve-vertex graph, recorded in the work folder, the program ran past its two-second limit instead of printing 5.

> [!watch] Keeping labels from the previous search
> With edges 0–2 and 0–1, the answer is 1. Without clearing `outer`, the second search treats an old label as real and crashed. Reset `parent`, `outer` and `base` per root.

> [!watch] Stopping at free neighbours only
> With edges 0–1, 0–3, 1–2, a greedy pass pairs 0 with 1 and reports 1. The maximum is 2. Matched neighbours must lead onwards through their partners.

### Check yourself

**1. Explain.** Why can a bipartite search mark each vertex once without losing paths?

<details class="answer">
<summary>Think about the two colours</summary>

Every path from the root to a given vertex has the same parity, set by the vertex's side. It is always reached as inner or always as outer.

</details>

**2. Predict.** The search finds an edge from an outer vertex to an inner vertex. What happens?

<details class="answer">
<summary>Count the length of that cycle</summary>

Nothing. It closes an even ring, which creates no new parity. The inner vertex already has its label.

</details>

**3. Count.** A blossom has 9 vertices. How many matched edges lie inside it?

<details class="answer">
<summary>One vertex is the base</summary>

Four. They cover eight vertices and leave the base, which is matched along the stem or is the free root.

</details>

**4. Reason.** Why must the path sometimes go the long way round a ring?

<details class="answer">
<summary>Look at the first edge taken</summary>

It must start with the vertex's matched edge to keep alternation. Only one of the two directions does that.

</details>

**5. Debug.** A program returns the right count on every bipartite test but too few on some other graphs. Name two likely causes.

<details class="answer">
<summary>Both involve odd rings</summary>

No contraction at all, or contracted vertices that were inner are never queued.

</details>

**6. Certify.** A graph has 9 vertices. Removing 2 of them leaves 5 odd components. What is the largest possible matching?

<details class="answer">
<summary>Put the numbers in the bound</summary>

At least $5-2=3$ vertices are free, so $M \le (9-3)/2 = 3$.

</details>

**7. Apply.** In a ring of five people, which can be the one left out of a maximum matching?

<details class="answer">
<summary>Turn the matching round the ring</summary>

Any of them. The other four form two neighbouring pairs, so all five are missable.

</details>

**8. Transfer.** Why is one search per vertex enough, even though later flips change the matching?

<details class="answer">
<summary>Which claim says this</summary>

A free vertex without an augmenting path cannot acquire one by flipping some other augmenting path. A crossing path would have given it one before the flip.

</details>

### Change one thing

Add the edge 0–5 to the trap graph and keep the pairs 1–2 and 3–4. The two free vertices are now neighbours. The first step of the search from 0 may finish immediately, with a path of one edge, and no ring is ever contracted. The maximum is still three pairs, but a different set of three. The count is determined by the graph; the chosen partners depend on the order of the lists.

### What to remember

- Two-sided search fails only because an odd ring gives vertices both parities.
- An outer-to-outer edge closes a blossom: contract to the common base and queue its former inner vertices.
- A failed search leaves odd groups that outnumber the inner vertices by one.
- One search per free vertex, $O(V^3)$ in total.
- Check for two sides and for tiny $V$ before reaching for this.
