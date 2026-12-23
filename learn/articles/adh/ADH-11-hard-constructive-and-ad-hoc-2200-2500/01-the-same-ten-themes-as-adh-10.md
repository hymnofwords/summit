---
id: ADH-11.01
title: "The ten constructive themes at a harder level"
level: L7
hard: true
prereqs: [ADH-10.09]
cues: ["combine two ideas", "parity of each component", "spanning tree construction", "orient edges evenly", "Euler walk", "two rounds of swaps", "count all valid answers", "hard constructive"]
---

> [!story] The gallery at closing time
> A gallery has five lamps and five wall switches. Each switch is wired to **two** lamps and flips both. Lamps 3 and 4 are still lit. Which switches do you press to make the room dark, and what if you cannot?
>
> The natural attempt is to press a switch next to a lit lamp. That darkens one lamp and often lights another. You chase the light around the room with no end in sight.

At 2200 to 2500, a problem rarely uses one habit alone. You must see a parity that rules answers out, then a structure that builds one, then an argument that nothing better exists. This lesson shows those joints on three problems. It assumes the single habits from [[ADH-08]] and [[ADH-10]] and does not teach them again.

### The ten themes, and what changes at this level

| Theme | First taught | What the harder version adds | Question to ask |
|---|---|---|---|
| Invariants | [[ADH-10.01]] | One per part, component or colour | What is fixed inside each piece? |
| Induction | [[ADH-10.02]] | Peel a leaf, a vertex or a pair, not n to n+1 | What can I remove and still have the same problem? |
| Graphs | [[ADH-10.03]] | The graph is hidden in the story | What are the dots and lines? |
| Bits | [[ADH-10.04]] | Parity vectors: many invariants at once | Can a choice be a column of 0s and 1s? |
| Parity and colouring | [[ADH-10.05]] | The necessary condition is also sufficient | Can I build whenever parity allows? |
| Greedy order | [[ADH-10.06]] | The order comes from a proof, not from a key | Which swap never hurts? |
| Grids | [[ADH-10.07]] | Rows and columns become two vertex sides | Is each cell an edge? |
| Permutations | [[ADH-10.08]] | Rounds, parallel moves, products | What does one cycle cost? |
| Answer first | [[ADH-10.09]] | The bound is a count of defects | How many things must go wrong anyway? |
| Describing every answer | [[ADH-08.08]] | Count or choose among all of them | What is free, and what is then forced? |

The last column is the useful one. Read it aloud on a new problem, one row at a time.

### First picture: debts passed up a family

> [!picture] The family with one-person IOUs
> Each child in a family tree may or may not owe one coin. A debt can only be handed to your own parent, and two debts cancel. Start with the youngest. Whoever still owes, at the end, is the head of the family.
>
> | In the family | In the gallery |
> |---|---|
> | a person | a lamp |
> | owing a coin | being lit |
> | handing it to the parent | pressing the switch to the parent |
> | two coins cancel | a lamp flips twice and goes dark |
> | the head still owes | a lit root, so no solution |

**Where the picture breaks.** A family has one parent for everyone. A gallery may have loops of switches, so you choose which wires to treat as family and ignore the others.

### A second picture: a string you must cut even times

> [!picture] Stepping in puddles
> Every press wets exactly two shoes. However you walk, the number of wet shoes changes by two, zero or minus two.
>
> | With shoes | With lamps |
> |---|---|
> | a wet shoe | a lit lamp |
> | one step | one switch press |
> | rooms with no doors between them | separate components of wires |
> | an odd number in one room | impossible |

**Where the picture breaks.** Shoes cannot show which presses to make. This picture only proves impossibility.

### The idea in plain words

First find what no press can change. Then check whether that is the only obstacle. Pick a spanning tree of the wires. Decide the tree switches from the leaves upward. Each decision is forced, so there is nothing to search.

### Step 1: what never changes

Look at one connected group of lamps. A switch inside it flips two of its lamps. So the number of lit lamps in the group changes by -2, 0 or +2. Its **parity**, whether it is odd or even, never changes. The goal has zero lit lamps, which is even. So every group needs an even number of lit lamps.

This is necessary. Note "every group". Two groups with one lit lamp each have an even total, and still no solution.

> [!pause] Predict
> Lamps 1-2 are wired, and lamps 3-4 are wired. Lamps 1 and 3 are lit. Can you darken the room?
>
> <details class="answer">
> <summary>Count lit lamps in each group</summary>
>
> No. Each group has exactly one lit lamp. The total is even, but the parity test is per group.
>
> </details>

### Step 2: on a tree, everything is forced

Suppose the wires form a tree. Take a leaf. Only one switch touches it. If the leaf is lit, that switch must be pressed. If it is dark, that switch must not be pressed, because a second press would undo the first and a single press would light it. Now delete the leaf. The smaller tree is the same kind of problem, with the parent possibly flipped. This is induction by peeling.

So on a tree there is at most one set of switches. It exists exactly when the last lamp ends dark.

### Step 3: on any graph

A connected graph contains a **spanning tree**: a tree touching every vertex, using some of its edges. Never press the other switches. The tree case then applies, and it works whenever the group's parity is even. So the necessary condition from step 1 is also sufficient.

> [!pause] Two halves
> Necessary, then sufficient. That pair is the shape of most hard constructive proofs. Which half did the parity argument give?
>
> <details class="answer">
> <summary>What can parity rule out?</summary>
>
> Only the necessary half. The spanning tree gives the sufficient half.
>
> </details>

> [!why] The whole proof in one breath
> A press never changes a group's parity, and a tree inside each even group can always push the lit lamps into each other.

### Trace

The five lamps have switches 1-2, 2-3, 2-4, 4-5 and 5-1. The program's search picks 1-2, 2-3, 5-1 and 4-5 as the tree. Switch 2-4 is spare.

![The tree used by the program; lamps 3 and 4 are lit and switch 2-4 is left alone.](img/lamps.svg)

{{trace: ADH-11/01.trace.md}}

Read step 1. Lamp 3 is a leaf of the tree. Its only tree switch goes to lamp 2, so lamp 3 goes dark and lamp 2 lights. Each later step pushes the debt one level up.

{{code: ADH-11/lamps.hpp region=solve}}

`order` lists parents before children. The loop runs backwards, so every child is settled before its parent. A lit root has no switch to push to, so the function returns nothing. The cost is O(n + m) time and memory. There is no number that can overflow.

### Step 4: describe every answer

Now ask a harder question: **how many** switch sets darken the room?

Choose freely, for every spare switch, whether to press it. Those presses change lamps, but never a group's parity. So the tree switches can still repair everything, in exactly one way. Every answer arises once, from its choice on the spare switches. A group with n vertices has n-1 tree switches. With c groups there are m-(n-c) spare ones, so the count is 2^(m-n+c), or 0 if some group is odd.

On the gallery, m=5, n=5 and c=1, so there are two answers. This is the tenth theme: find what is free, and show the rest follows. A brute force over all switch sets agreed on 1,200 random graphs.

### Example problem E1: home and away

> A league lists m matches, each between two different clubs or, for a friendly, the same club. Each match is hosted by one of its two clubs. For each club, home games minus away games should be as close to zero as possible. Choose the hosts.

**The first attempt** is greedy: when you meet a match, let the club with the smaller balance host. On four clubs with matches 1-4, 2-3 and 3-4, that rule ends with a total imbalance of 4. The best possible is 2.

**Answer first.** A club with an odd number of matches cannot have balance 0. Its balance is at least 1 in size. So the total is at least the number of odd clubs. Can we reach that?

**The graph.** Clubs are vertices, matches are edges, and hosting gives an edge a direction. A closed walk, directed the way you walk it, gives every vertex one "out" for every "in".

**The trick with odd vertices.** The number of odd-degree vertices is even, since degrees add up to 2m. Pair them up with temporary matches. Now every degree is even.

**Walk until stuck.** Start at any vertex with an unused edge. Keep walking along unused edges, directing each one. You can only get stuck at your start. Why? Every time you pass through another vertex you use two of its edges. When you arrive there, its unused count is odd, so one more edge is free to leave by.

So every walk is closed. Direct all edges like this, then delete the temporary ones. Each odd vertex loses one edge, so its balance becomes +1 or -1. Each even vertex stays at 0. The bound is met.

{{trace: ADH-11/02.trace.md}}

{{code: ADH-11/orient.hpp region=solve}}

The pointer `next[v]` only moves forward, so the whole program is O(n + m). The code walks without keeping a list of the circuit. It only needs the directions.

This is the same shape as the lamps. A count forced by parity gives the bound, and a structure meets it.

### Example problem E2: two shifts of porters

> Boxes stand in places 1 to n. Each box has a place where it belongs. In one shift, porters may swap any pairs of places, as long as no place is in two swaps. Sort the boxes in as few shifts as possible.

**Think in cycles.** Follow the box in place i to its home, then the box there, and so on. You get rings, as in [[ADH-10.08]]. Swaps in one shift are disjoint, so one shift can only fix a ring of length 1 or 2. Lower bound: zero shifts if sorted, one if every ring has length at most 2, else at least two.

**Two shifts always suffice.** Take a ring c0, c1, ... of length L, where the box in c(j) belongs in c(j+1), indices modulo L.

- Shift 1 swaps c(j) with c(-j). The box from c(j) now sits in c(-j).
- Shift 2 swaps c(k) with c(1-k). With k = -j, that box moves to c(1+j). That is its home.

Each shift is a mirror. Two mirrors in a row make a turn by one step. Every swap in a mirror uses different places, so it is a legal shift.

![A ring of five places; the two shifts use two different mirror lines.](img/rounds.svg)

{{trace: ADH-11/03.trace.md}}

{{code: ADH-11/rounds.hpp region=solve}}

A ring of length 2 ends up swapped by shift 2 alone, so mixed rings work together. The cost is O(n). A breadth-first search over all shifts agreed with the answer on 1,200 random permutations of up to six boxes.

### Three more joints you will meet

- **Grids as graphs.** A rectangle of cells with row and column conditions becomes a graph with a vertex per row and per column, and an edge per chosen cell. Then E1 applies to it.
- **Induction on bits.** To list all n-bit words so that neighbours differ in one bit, list the (n-1)-bit words with a leading 0, then the same list backwards with a leading 1. The seam differs only in the new bit.
- **Greedy order.** If an order is needed to make a construction legal, look for an item that can safely go last. Peeling from the end is induction again.

### Where the pictures break

The family picture suggests that only trees matter. Loops give freedom, which is why counting works. The puddle picture proves nothing can work, never that something does. And the two mirrors work for places on a ring, not for moves limited to neighbouring places.

### Mistakes and misconceptions

> [!watch] Checking the total instead of each group
> Lamps 1-2 and 3-4 wired, lamps 1 and 3 lit. The total is 2, and the answer is still no.

> [!watch] Visiting parents before children
> Path 1-2-3 with lamps 1 and 3 lit, decided from the top. The lamps end as 1 1 0. The correct order ends at 0 0 0.

> [!watch] Forgetting to flip the parent
> On the same path, darkening a child without flipping its parent leaves 1 0 0. You reported success for a lit room.

> [!watch] Greedy host choice
> Four clubs, matches 1-4, 2-3, 3-4. Choosing the smaller balance gives total 4 where 2 is possible.

> [!watch] Walking without pairing the odd vertices
> Matches 1-2 and 1-3 only. Walking and restarting as if all degrees were even gives total 4. The best is 2.

> [!watch] Reporting two shifts when one or none will do
> For the sorted input 1 2 the answer is 0. A program that always prints both rings' mirrors must drop empty shifts.

> [!watch] Using the same mirror twice
> Ring 2 3 1: applying shift 1 twice returns the boxes to 2 3 1. A shift is its own undo, so the second mirror must differ.

> [!watch] Printing pairs that swap a place with itself
> A mirror has fixed points. Keep only pairs with j less than its partner. A checker rejects "swap 3 with 3".

### Check yourself

**1. Which theme?** Each switch now flips three lamps. Does the group parity still hold?

<details class="answer">
<summary>Look at how the count moves</summary>

No. Three flips change the lit count by an odd number. You would need linear algebra over 0 and 1 instead.

</details>

**2. Compute.** A connected graph has 6 lamps and 9 switches, with an even number lit. How many answers?

<details class="answer">
<summary>Spare switches</summary>

2^(9-6+1) = 16.

</details>

**3. True or false.** In E1, the total imbalance is always even.

<details class="answer">
<summary>Count the odd vertices</summary>

True. The smallest possible imbalance is 1 for each vertex of odd degree and 0 for the others. The number of vertices with odd degree is always even.

</details>

**4. Find the bug.** E2 treats a ring of length 3 as needing one shift.

<details class="answer">
<summary>Swaps in one shift are disjoint</summary>

A single shift is an involution: doing it twice restores the start. A 3-ring does not have that property.

</details>

**5. What changes if** matches may be hosted at a neutral ground for a fee of 1 each?

<details class="answer">
<summary>Which bound survives?</summary>

A neutral match removes an edge. Removing edges can fix odd degrees, so the problem becomes about choosing which edges to drop.

</details>

**6. Explain it back.** Why can a walk in an even graph only get stuck at its start?

<details class="answer">
<summary>Pairs of edges</summary>

Passing through a vertex uses two of its edges. On arrival elsewhere an odd number remain, so at least one leaves.

</details>

**7. Predict.** A tree has 8 lamps, all lit. Can it be darkened?

<details class="answer">
<summary>Parity first</summary>

Yes, since 8 is even. Which switches depends on the tree.

</details>

**Change one thing.** Require the fewest switch presses in the gallery. Predict first. On a tree the answer is forced, so nothing changes. With loops you must now choose the spare switches, and a small search or a harder matching method is needed.

### Quick recap

- Find the invariant in **each** piece.
- On a tree, peel leaves and the choices are forced.
- Bound first: count the unavoidable defects.
- Pair up defects with temporary objects, solve, delete them.
- A cycle splits into two mirrors.
