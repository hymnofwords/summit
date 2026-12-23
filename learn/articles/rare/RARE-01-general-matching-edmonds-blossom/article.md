## The 60-second version

This topic finds the largest matching in a graph with no two sides: any vertex may be joined to any other. A matching is a set of edges that share no vertex. It grows by one whenever you find an augmenting path, which joins two free vertices and alternates unmatched and matched edges.

The bipartite search for such a path fails in general graphs. Inside an odd ring a vertex can be reached at odd and at even distance, and marking it once loses one of the two. Edmonds' answer is to treat the ring, called a blossom, as a single vertex and keep searching. When a path is found, it is unwound through each ring the right way round.

The program in the lesson runs in $O(V^3)$ time and fits on a page. It also yields a certificate: a set of vertices whose removal leaves so many odd pieces that no matching could be larger.

## Use this when

- The statement pairs up members of **one** group, such as teammates, roommates or swaps.
- The compatibility graph has odd cycles, so a two-colouring fails.
- There are too many vertices for a DP over subsets, roughly more than 22, and at most a few hundred.
- Pairs have no scores. You count them, not weigh them.

Do not use it first when the graph is bipartite or a tree. A grid is bipartite, so tiling a board with dominoes needs only two-sided matching. Weighted pairing in a general graph is a different and longer algorithm.

### One-minute example

Two triangles, 1–2–3 and 4–5–6, are joined by the edge 3–4. Someone has already paired 2 with 3 and 4 with 5. Members 1 and 6 are left over. Can it be improved?

Start at 1. The two-sided search may step to 3 first, and from there along the pair to 2. Both neighbours of 2 have now been seen, so it stops. It has marked 3 as "reached by an unpaired edge" and will never try the edge 3–4.

But 3 can also be reached the other way round the ring: 1, 2, 3. Then the edge 3–4 is allowed, and the path runs on: 1–2–3–4–5–6. Flip it. Now 1 is paired with 2, 3 with 4 and 5 with 6, and nobody is left over.

So the ring 1–2–3 was the trap. When the search meets it, all three members count as reachable "from the good side", and the way out at 3 opens.

### How to prove that nothing better exists

Remove a few members and count the groups of odd size that remain. In each odd group one member must stay alone or be paired with a removed one. A star with one centre and three outer members shows it: remove the centre, and three groups of size 1 remain. The centre can help only one of them. So two stay alone, and one pair is the most. The formula in the cheat card says the same: $2M \le 4 + 1 - 3 = 2$.

If you know a matching of size 1 and find such a set, you are finished. Nobody needs to check your search, since anyone can check the set by counting. That is what is meant by a certificate. When you debug, let your program print both. A pair of numbers that do not agree points to an error at once, even on a graph too large for a brute-force comparison.

### Recognition clues

| Statement says | Think of |
|---|---|
| "pair up the students of one class" | general matching |
| "each boy with a girl", "worker and job" | two-sided matching, simpler |
| "every member in at least one pair" | members minus largest matching |
| "tile the board with dominoes" | two-sided, chessboard colours |
| "pairs with scores", up to 20 members | DP over subsets |

## When you're stuck on a problem like this

Ask who can be paired with whom, and whether the two members of a pair come from different groups. If they do, colour the groups and use bipartite matching. If they do not, try to two-colour the graph anyway. Success means the easier tool still applies.

If the graph is general, look at the limits. At 20 vertices write the subset DP, which also handles scores. At a few hundred, type the blossom program. Then ask what the answer is in terms of the matching size $M$. The fewest edges covering every vertex is $V-M$ when no vertex is isolated. The number of vertices left over is $V-2M$.

If the question is about which vertices can be left out, do not remove them one at a time and recompute. One failing search from each free vertex finds them all.

If your program returns too few pairs on some graph, find the smallest such graph with a subset search. Then check, in order: whether rings are contracted, whether former inner vertices join the queue, and whether comparisons use bases rather than vertices.

## Cheat card

| Idea | Rule |
|---|---|
| Augmenting path | Free to free, alternating; flip to gain one pair |
| Outer, inner | Even or odd alternating distance from the root |
| Outer meets outer | Odd ring: contract it to the common base |
| After contraction | Former inner vertices become outer and are queued |
| Outer meets inner | Ignore |
| Failed search | That root can be dropped for good |
| Cost | $O(V^3)$ time, $O(V+E)$ memory |
| Upper bound | $2M \le V+\lvert U\rvert-\text{odd}(G-U)$ for every set $U$ |
| Count only | Rank of the random skew-symmetric matrix is $2M$ with high probability |

### Book shelf

[[book:CP4-2:313|CP4 Book 2, section 9.28 (p. 577 printed)]] walks through two nested shrinkings on a small drawing. [[book:ADM:571|The Algorithm Design Manual, section 18.6]] places general matching among the matching problems and lists library implementations. Neither gives the program or the full proof; the lesson supplies both.

### Practice assignment

The three tasks use the same input. Task 01 checks that you can write the search. Task 02 checks that you understand what the outer labels mean. Task 03 checks that you can turn a new question into a matching count.

#### Task 01: Roped pairs

Read $n$ and $m$, then $m$ lines `a b`, meaning members $a$ and $b$ are willing to climb together. Print the largest number of pairs, with each member in at most one.

**Constraints.** $1 \le n \le 500$, $0 \le m \le 20000$, members numbered from 0, $a \ne b$. A pair may be listed more than once.

**Sample input**

```input
6 6
1 2
3 4
0 1
2 3
2 4
3 5
```

**Sample output**

```output
3
```

The pairs 0 with 1, 2 with 4 and 3 with 5 use everyone.

<details class="spoiler">
<summary>A hint for task 01</summary>

Odd rings are allowed here, so a two-sided search is not enough.

</details>

<details class="spoiler">
<summary>More cases for task 01</summary>

```input
5 5
0 1
1 2
2 3
3 4
4 0
```

```output
2
```

```input
4 3
0 1
0 3
1 2
```

```output
2
```

```input
10 12
0 1
0 4
0 7
1 2
2 3
3 1
4 5
5 6
6 4
7 8
8 9
9 7
```

```output
4
```

```input
6 7
0 5
1 2
3 5
1 4
2 5
0 2
1 3
```

```output
3
```

```input
6 7
1 3
0 4
3 5
0 2
2 4
1 5
0 3
```

```output
3
```

</details>

<details class="spoiler">
<summary>Task 02: Who can stay behind</summary>

With the same input, a member **can stay behind** if at least one largest set of pairs leaves them out. Print how many members can stay behind, then their numbers in increasing order on a second line. The second line is empty when there are none.

**Constraints.** As in task 01.

**Sample input**

```input
5 5
0 1
1 2
2 3
3 4
4 0
```

**Sample output**

```output
5
0 1 2 3 4
```

In a ring of five, two pairs can be placed to leave out whichever member you like.

<details class="spoiler">
<summary>A hint for task 02</summary>

If a free vertex has an even alternating path to $v$, what happens when you flip it?

</details>

<details class="spoiler">
<summary>More cases for task 02</summary>

```input
6 6
1 2
3 4
0 1
2 3
2 4
3 5
```

```output
0
```

```input
4 3
0 1
0 2
0 3
```

```output
3
1 2 3
```

```input
10 12
0 1
0 4
0 7
1 2
2 3
3 1
4 5
5 6
6 4
7 8
8 9
9 7
```

```output
9
1 2 3 4 5 6 7 8 9
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Fewest ropes</summary>

With the same input, choose as few listed pairs as possible so that every member belongs to **at least** one chosen pair. A member may belong to several. Print that number, or -1 if it cannot be done.

**Constraints.** As in task 01.

**Sample input**

```input
4 3
0 1
0 2
0 3
```

**Sample output**

```output
3
```

The three outer members share only member 0, so each needs its own pair.

<details class="spoiler">
<summary>A hint for task 03</summary>

A chosen pair covers two new members only if it shares nobody with the others. How many such pairs can you have?

</details>

<details class="spoiler">
<summary>More cases for task 03</summary>

```input
1 0
```

```output
-1
```

```input
5 5
0 1
1 2
2 3
3 4
4 0
```

```output
3
```

```input
3 1
0 1
```

```output
-1
```

</details>

</details>

### Where to return if you get stuck

For task 01, return to [[RARE-01.01|the lesson]], at "A tiny example by hand". For task 02, reread the paragraph about vertices that some maximum matching leaves free. For task 03, reread example problem E1, where every unmatched person costs exactly one extra.
