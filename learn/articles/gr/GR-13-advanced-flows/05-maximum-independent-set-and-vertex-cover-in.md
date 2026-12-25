---
id: GR-13.05
title: "Maximum independent set and vertex cover in bipartite graphs"
level: L7
hard: false
prereqs: [GR-13.04]
cues: ["maximum independent set bipartite", "minimum vertex cover", "Konig theorem", "alternating paths", "conflict pairs"]
---

> [!story] The party list
> A host invites people from two clubs. Inside each club everyone gets along. Between the clubs, some pairs have quarrelled. The host wants the longest possible guest list without a quarrelling pair.
>
> Leaving out the person with the most quarrels, again and again, is a natural idea. It is sometimes right and sometimes not, and with 1,000 guests nobody can check all lists. Because there are only **two** groups, there is an exact and fast method. In a graph with three or more groups, no fast method is known.

### The picture: guards and guests

> [!picture] Who must stay home?
> Every quarrel needs at least one of its two people to stay home. Choose as few people as possible so that each quarrel is covered.
>
> | At the party | In the graph |
> |---|---|
> | a person | a vertex, left or right |
> | a quarrel | an edge between left and right |
> | the people who stay home | a **vertex cover**: it touches every edge |
> | the guests | an **independent set**: no edge inside |
> | quarrels with no person in common | a **matching** |

![A matching of quarrels, and one covering person for each](img/mis.svg)

### The idea in plain words

Three facts fit together:

1. Guests and stay-at-homes are complements. The guest list is conflict-free exactly when the people at home cover every quarrel. So the largest list belongs to the smallest cover.
2. If you find 5 quarrels that share nobody, at least 5 people must stay home, one per quarrel.
3. With two groups, that limit is always reachable. The smallest cover has **exactly** the size of the largest matching. This is **Kőnig's theorem**.

So: number of guests = number of people − size of a largest matching.

### A tiny example by hand

Left people L0, L1, L2. Right people R0, R1, R2. Quarrels: L0–R0, L0–R1, L1–R1, L2–R1.

> [!pause] Predict first
> How large is a largest matching, and how many guests can come?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Two: for example L0–R0 and L1–R1. Three is impossible, because only R0 and R1 have quarrels on the right. So 2 people stay home, and `6 − 2 = 4` guests come.
>
> </details>

A cover of size 2 is `{L0, R1}`: every quarrel involves L0 or R1. The guests are L1, L2, R0 and R2. Check the four quarrels: none is among them. ✓

The trace shows the case of one right person who quarrels with all three on the left:

{{trace: GR-13/mis.trace.md}}

One cover vertex is enough, and three guests can come.

### The precise version

Finding the number needs only a matching from [[GR-10]]. To find the actual **set**, use the matching like this:

1. Compute a largest matching.
2. Start at every left vertex that is not matched.
3. From a left vertex, go along any edge to the right. From a right vertex, go back along its **matching** edge to the left. Mark everything you reach.
4. The cover is: left vertices that were **not** reached, and right vertices that **were** reached.
5. The independent set is the rest: left vertices reached, and right vertices not reached.

{{code: GR-13/mis.teach.cpp region=solve}}

In the code, `aug` is the augmenting search of the matching. `walk` does step 3, and `zl` and `zr` are the marks. The last two loops collect the guests.

**On the example.** The matching is L0–R0, L1–R1. L2 is free, so start there. Its edge leads to R1, and the matching edge of R1 leads to L1. From L1 the only edge goes to R1 again. Reached: L2, L1, R1. The guests are L1, L2 and the right people not reached: R0 and R2. ✓

### Why it works

**In one breath.** The marked vertices give a cover with exactly one vertex on each matching edge, and no cover can be smaller.

**No cover is smaller than a matching.** Matching edges share no vertex, so each needs its own cover vertex.

**The set from step 4 is a cover.** Suppose an edge from left `u` to right `v` has neither end in it. Then `u` was reached and `v` was not. But from a reached left vertex we go along every edge, so `v` would be reached. Contradiction.

**It has the size of the matching.** We show that each cover vertex is matched, and that no matching edge has two of them.

- A left vertex that was not reached is matched, because all unmatched left vertices are starting points.
- A right vertex that was reached is matched. Otherwise we would have walked from a free left vertex to a free right vertex, alternating between edges outside and inside the matching. Swapping them would give a larger matching.
- Take a matching edge `u–v` with `v` reached. Then step 3 goes back to `u`, so `u` is reached and is not in the cover. So the edge has at most one cover vertex.

So the cover has at most as many vertices as the matching has edges. Together with the first fact, the sizes are equal, and the cover is the smallest one. Its complement is the largest independent set.

**Check on the tiny example.** The cover is L0 (not reached) and R1 (reached), size 2, like the matching. ✓

### What it costs

The matching dominates. The simple method costs `O(V·E)`, and Hopcroft–Karp or Dinic costs `O(E·√V)`. The marking is one search, `O(V + E)`.

The simple method handles 1,000 people and 10,000 quarrels easily. For 10^5 vertices, use Hopcroft–Karp and a search without recursion.

### Example problem E1: the invitation

> **Problem.** Two clubs have `a` and `b` members, and a list of quarrelling pairs is given. Print the largest number of guests without a quarrel.
>
> Limits in the local tests: `a, b ≤ 5`.
>
> Example: the example above gives `4`.

**From first reading to a plan.** "Largest set without a conflicting pair" is an independent set. In a general graph that is a warning sign. The words "two clubs" and "quarrels only between clubs" make the graph bipartite, so matching applies.

**Testing.** The brute force tries all subsets. The program also checks that its set contains no quarrel. Edge cases: no quarrels at all, so everyone comes; and one empty club.

{{code: GR-13/mis.contest.cpp region=snippet}}

### Finding the two groups yourself

Statements rarely say "bipartite". Look for these patterns:

- **Chessboard colouring.** Conflicts lie between neighbouring cells of a grid. Black cells touch only white ones. "Place as many towers as possible on free cells so that no two are neighbours" is this problem.
- **Knights.** A knight always moves from one colour to the other. The largest number of knights that do not attack each other on a board with holes is the number of free cells minus a largest matching.
- **Odd and even.** Conflicts only between numbers whose sum is odd, or prime and greater than 2.
- **Rows and columns.** Each marked cell is an **edge** between its row and its column. The fewest lines that cover all marked cells is a smallest vertex cover, and equals the most marked cells with no two in one line.

> [!pause] Quick check
> On a 3 × 3 board with all cells free, how many non-attacking knights fit, given that the centre attacks nothing?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The 8 outer cells form a ring under knight moves, with a matching of 4. So `9 − 4 = 5` knights: every second cell of the ring plus the centre.
>
> </details>

### With weights

If each person has a value and the total value of the guests counts, sizes are not enough. Use a minimum cut: `s → left` with capacity equal to the value, `right → t` with the value, and infinite arcs for the quarrels. The minimum cut is the cheapest cover. The answer is the sum of all values minus the cut. This is a close relative of [[GR-13.04]].

### Where the picture breaks

> [!picture] Where the party differs
> The theorem depends on the two groups in a strict sense.
>
> | The picture suggests | What is true |
> |---|---|
> | quarrels inside a club are a small change | one odd cycle, such as a triangle, breaks the equality |
> | the stay-at-homes are the unpopular ones | R0 has a quarrel and can still come |
> | there is one best guest list | often there are several of the same size |
> | a matching tells who is a guest | it only gives the number; the marking gives the list |

### Mistakes and misconceptions

> [!watch] Using the formula on a graph that is not bipartite
> A triangle has a largest matching of 1, and `3 − 1 = 2`. But only one guest can come. Check the two-colouring first.

> [!watch] Removing the person with the most quarrels first
> The rule can fail. Let left people A, B, C each quarrel with a different one of X, Y, Z, and let a fourth right person W quarrel with A, B and C. The greedy rule removes W first and then still needs three more people. Removing A, B and C is enough.

> [!watch] Confusing a maximal with a maximum matching
> If you add edges until none fits, you may stop too early. For the edges L0–R1, L0–R0 and L1–R1, choosing L0–R1 first blocks both others. The size is 1 instead of 2, and the guest list seems too long: 3 instead of 2. Use augmenting paths.

> [!watch] Starting the marking at matched vertices
> One person on the left quarrels with two on the right. The smallest cover is this one person, size 1. If the marking starts at every left vertex, the left one is marked, both right ones too, and the cover becomes the two right ones, size 2. Start only at **unmatched** left vertices.

> [!watch] Walking back along any edge
> From a right vertex, only the matching edge may be used. With all edges, too many left vertices are reached, and the cover becomes too large.

> [!watch] Swapping reached and not reached
> The cover takes the **unreached** left and the **reached** right. For the example the swapped version calls L1, L2, R0 and R2 the cover, which leaves out the edge L0–R1.

> [!watch] Counting only people with quarrels
> In the small example R2 has no quarrel. If you collect the vertices from the edges, you find 5 people and print `5 − 2 = 3`. But R2 can always come, so it is 4. The formula uses **all** vertices, `a + b`, and these numbers come from the first line of the input.

### Check yourself

**1. Compute by hand.** Left 2, right 2, all four pairs quarrel. How many guests?

<details class="answer">
<summary>Answer</summary>

2. The largest matching is 2 and `4 − 2 = 2`. The guests are one complete club.

</details>

**2. Predict.** The graph is a path with 7 vertices. How large is the largest independent set?

<details class="answer">
<summary>Answer</summary>

4. A path is bipartite, its largest matching has 3 edges, and `7 − 3 = 4`: every second vertex, starting at an end.

</details>

**3. True or false.** In every graph, the smallest vertex cover is at least as large as the largest matching.

<details class="answer">
<summary>Answer</summary>

True. Each matching edge needs its own cover vertex. Only the **equality** needs two groups.

</details>

**4. Find the bug.** A program prints `matching` as the answer to "most guests".

<details class="answer">
<summary>Answer</summary>

That is the number of people who stay home. The answer is `a + b − matching`.

</details>

**5. What changes if.** two particular guests **must** come?

<details class="answer">
<summary>Answer</summary>

Remove both and everyone they quarrel with, and solve the rest. If the two quarrel with each other, there is no solution.

</details>

**6. Explain it back.** Why is a reached right vertex always matched?

<details class="answer">
<summary>Answer</summary>

Otherwise the walk from a free left vertex to it would be an augmenting path, and the matching would not have been the largest.

</details>

### Change one thing

You want the largest group in which **every** left person quarrels with **every** right person of the group. Predict the connection.

Turn it round: connect the left and right pairs that have **not** quarrelled. In that graph, a group without an edge is a group in which all pairs quarrel. So it is a largest independent set in the complement graph, which is bipartite as well.

### Quick recap

- In every graph, an independent set is the complement of a vertex cover.
- In a bipartite graph, smallest cover = largest matching.
- Largest independent set = all vertices − largest matching.
- Mark from free left vertices; cover = unreached left and reached right.
- Check for two groups before you use the formula.
