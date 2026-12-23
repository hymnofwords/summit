## The 60-second version

A Gomory–Hu tree answers every "cheapest way to separate these two vertices" question for an undirected network. It is a tree on the same vertices with a number on each line. The minimum cut between $u$ and $v$ equals the smallest number on the path between them. Removing that line also shows the two sides of one such cut.

It takes $n-1$ maximum flows to build, in place of one flow per pair. Each vertex in turn runs a flow to the vertex it currently hangs from. Vertices that fall on its side move across to hang from it. When the parent of its parent also falls on its side, the two swap places.

The idea rests on one inequality, $\lambda(a,c)\ge\min(\lambda(a,b),\lambda(b,c))$, and one repair. A cheapest cut can be bent so that it does not slice through a part already separated.

## Use this when

- The network is **undirected** and its capacities are not negative.
- You need minimum cuts, or maximum flows, between **many pairs**.
- There are few enough vertices to run $n-1$ flows, often a few hundred.
- The network does not change between questions.

It does not apply to one-way arcs, or to routes that must share no vertex. For a single pair, run one flow. For the cheapest cut anywhere, a global cut method is enough on its own.

### One-minute example

Four towns lie on a ring. The cables cost 3 (0–1), 2 (1–2), 4 (2–3) and 1 (3–0). To separate two towns on a ring you must cut both ways between them, each at its cheapest cable.

| pair | 0–1 | 0–2 | 0–3 | 1–2 | 1–3 | 2–3 |
|---|---|---|---|---|---|---|
| cost | $3+1=4$ | $2+1=3$ | $1+2=3$ | $2+1=3$ | $2+1=3$ | $4+1=5$ |

Six answers, but only three different numbers. A tree holds them all: 0 —4— 1 —3— 2 —5— 3. Check the pair 0 and 3: the path has the numbers 4, 3 and 5, and the smallest is 3. ✓ For 2 and 3 it is the single line 5. ✓

Now remove the line with the 3. The tree falls into $\{0,1\}$ and $\{2,3\}$. In the network, exactly the cables 1–2 and 3–0 run between these two groups, and $2+1=3$. So the tree shows not only the price but also a cheapest cut.

Three flows would have been enough to find it, in place of six. With 200 vertices it is 199 flows in place of 19,900.

### Why there are so few different answers

Take any three vertices $a$, $b$, $c$. A cut that separates $a$ from $c$ must put $b$ on one of the two sides. It also separates $a$ from $b$, or $b$ from $c$. So the cost for $a,c$ is never below the smaller of the other two. It follows that among the three costs the two smallest are always equal. In the table: for 0, 1, 2 they are 4, 3, 3. ✓ This tight structure is why $n-1$ numbers are enough for all pairs.

One warning about reading the tree. Its lines are **not** cables of the network. The line between 2 and 3 with the number 5 does not say that a cable of cost 5 runs there. It says: if you separate the two sides of this line in the network, it costs 5. In some networks the tree joins two towns that have no cable between them at all.

Also, the tree need not be the only one. When several cuts have the same price, another order of the vertices can give another tree. All of them answer every pair with the same number. So compare answers in your tests, never the shape of the tree.

Ties are common in small test cases, so expect this often.

### Recognition clues

| Statement says | Think of |
|---|---|
| "for each of the $q$ pairs, the cheapest way to cut them off" | this tree |
| "groups in which nobody can be separated for less than $k$" | delete lines below $k$ |
| "sum of the maximum flows over all pairs" | sort the lines, join with DSU |
| "split the network anywhere, as cheaply as possible" | global minimum cut |
| "one-way streets" | not this method |

## When you're stuck on a problem like this

Write what the statement asks about one pair. If it is a flow, a minimum removal cost or a count of routes sharing no edge, it is $\lambda(a,b)$. Then ask how many pairs matter. One pair needs one flow. All pairs, or thousands of queries, point to the tree.

Next, turn the question into one about tree lines. "Pairs that need at least $k$" means deleting lines below $k$. "Sum over all pairs" means adding lines from strongest to weakest with a disjoint set union. "Weakest pair in a set" means fixing one member of the set.

If your answers are wrong, build a five-vertex case and compare against trying every split. Check in order: capacities in both directions, restored capacities, the source side taken from the leftover network, then the swap.

## Cheat card

| Idea | Rule |
|---|---|
| Value of a pair | Smallest number on the tree path |
| Sides of one cheapest cut | Remove that line |
| Build | For $s=1..n-1$: flow from $s$ to `parent[s]` |
| After each flow | Vertices with the same parent on the source side now hang from $s$ |
| Swap | If `parent[parent[s]]` is on the source side, $s$ takes its parent's place |
| Cables | Two arcs, both with full capacity; restore before every flow |
| Cost | $n-1$ flows; $O(n^2)$ table for $O(1)$ answers |
| Types | 64-bit for cuts and for sums |
| Never | Directed graphs, vertex-disjoint routes |

### Book shelf

No book in the library teaches this topic. The method is due to Gomory and Hu, and the version without shrinking the graph to Gusfield. The lesson proves it from the beginning. For the flow it relies on, return to [[GR-10.03|maximum flow and finding the cut]].

### Practice assignment

The three tasks share one network format. Task 01 checks that you can build the tree. Task 02 checks that you can read its splits. Task 03 checks that you can use the three-vertex inequality on a new question.

#### Task 01: Cheapest separation

A network has $n$ sites and $m$ cables `u v w`. Removing a cable costs $w$. After the cables come $q$ and then $q$ lines `a b`. For each, print the least total cost that leaves no route between $a$ and $b$.

**Constraints.** $2 \le n \le 200$, $0 \le m \le 2000$, $1 \le w \le 10^9$, $1 \le q \le 2000$, sites numbered from 0, $u \ne v$, $a \ne b$. Several cables may join the same two sites.

**Sample input**

```input
6 6
0 4 2
1 2 1
1 3 2
1 4 5
2 5 5
3 5 3
4
3 2
1 4
0 5
1 2
```

**Sample output**

```output
4
5
2
3
```

The first question separates sites 3 and 2. Cutting the cables 1–2 and 3–5 costs $1+3=4$.

<details class="spoiler">
<summary>A hint for task 01</summary>

The same pairs of sites are asked about often. Do the flows before reading any question.

</details>

<details class="spoiler">
<summary>More cases for task 01</summary>

```input
2 3
0 1 7
1 0 7
0 1 1
2
0 1
1 0
```

```output
15
15
```

```input
4 2
0 1 5
2 3 9
3
0 1
0 2
3 2
```

```output
5
0
9
```

```input
3 2
0 2 1
1 2 2
3
0 1
1 2
0 2
```

```output
1
2
1
```

</details>

<details class="spoiler">
<summary>Task 02: Bound groups</summary>

The network is as in task 01. After it come $q$ and then $q$ numbers $k$. Call two sites **bound** when separating them costs at least $k$. For each $k$, print the number of groups, where bound sites share a group.

**Constraints.** As in task 01, with $1 \le k \le 10^{13}$.

**Sample input**

```input
6 6
0 4 2
1 2 1
1 3 2
1 4 5
2 5 5
3 5 3
5
1
3
4
6
7
```

**Sample output**

```output
1
2
3
5
6
```

With $k=4$ the groups are {0}, {1, 4} and {2, 3, 5}.

<details class="spoiler">
<summary>A hint for task 02</summary>

In the tree, which lines can a bound pair's path use? Count what is left after deleting the others.

</details>

<details class="spoiler">
<summary>More cases for task 02</summary>

```input
4 2
0 1 5
2 3 9
5
1
5
6
9
10
```

```output
2
2
3
3
4
```

```input
5 4
0 1 1
0 2 2
0 3 3
0 4 4
5
1
2
3
4
5
```

```output
1
2
3
4
5
```

```input
6 8
0 1 3
1 2 3
2 0 3
3 4 3
4 5 3
5 3 3
2 3 1
0 5 1
4
2
3
6
7
```

```output
1
2
2
4
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: The weakest link in a team</summary>

The network is as in task 01. After it come $q$ and then $q$ lines `c x1 ... xc`, each naming a team of $c$ different sites. For each team, print the least cost of separating any two of its members.

**Constraints.** As in task 01, with $2 \le c \le n$ and the sum of $c$ over all teams at most 10,000.

**Sample input**

```input
6 6
0 4 2
1 2 1
1 3 2
1 4 5
2 5 5
3 5 3
4
2 0 2
2 1 4
3 2 5 3
6 0 1 2 3 4 5
```

**Sample output**

```output
2
5
4
2
```

In the first team, separating 0 from 2 costs 2: cut the single cable at site 0.

<details class="spoiler">
<summary>A hint for task 03</summary>

Checking every pair of members is more work than you need. What does check-yourself question 8 say?

</details>

<details class="spoiler">
<summary>More cases for task 03</summary>

```input
4 2
0 1 5
2 3 9
3
2 0 1
2 2 3
2 1 2
```

```output
5
9
0
```

```input
5 4
0 1 1
0 2 2
0 3 3
0 4 4
2
2 4 3
4 4 3 2 1
```

```output
3
1
```

```input
6 8
0 1 3
1 2 3
2 0 3
3 4 3
4 5 3
5 3 3
2 3 1
0 5 1
3
3 0 1 2
3 3 4 5
2 0 3
```

```output
6
6
2
```

</details>

</details>

### Where to return if you get stuck

For task 01, return to [[RARE-03.01|the lesson]], at "The precise version". For task 02, reread "A second example: groups that are hard to split". For task 03, reread claim four and check-yourself question 8.
