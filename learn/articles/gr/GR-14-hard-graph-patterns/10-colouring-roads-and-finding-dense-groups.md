---
id: GR-14.10
title: "Colouring roads and finding the densest group"
level: L8
hard: false
prereqs: [GR-14.03, GR-14.02, SRC-05.07]
cues: ["edge colouring of a bipartite graph", "timetable with as few rounds as possible", "Kőnig's edge colouring theorem", "densest subgraph", "maximum edges per vertex", "split into matchings", "Euler split"]
---

> [!story] The school timetable
> A school has teachers and classes. Teacher Kaya must give class 7b two lessons, class 8a one, and so on. In one hour a teacher can be in only one class, and a class can have only one teacher. How many hours does the day need at least?
>
> Somebody with five lessons needs five hours. So the day has at least as many hours as the busiest person has lessons. The surprise is that this is always enough.

### The picture

> [!picture] Coloured threads on a board
> Pins on the left are teachers, pins on the right are classes. Each lesson is a thread. Each hour is a colour. At no pin may two threads have the same colour.
>
> | On the board | In the program |
> |---|---|
> | a thread | an edge |
> | a colour | an hour, `0 … D-1` |
> | the pin with the most threads | the largest degree `D` |
> | a colour that is missing at a pin | `freeAt(x)` |
> | swapping two colours along a chain | the path in `colourEdges` |

![A new thread fits after swapping two colours along one chain](img/colour.svg)

### The idea in plain words

Add the threads one at a time. A new thread joins `u` and `v`. Each of them has a colour that is still missing, because so far they have fewer than `D` threads. If one colour is missing at both, use it. Otherwise colour `p` is missing at `u` and colour `q` at `v`. Then follow the chain that starts at `v` with colour `p`, continues with `q`, then `p`, and so on. Swap the two colours along the entire chain. Now `p` is free at `v` as well.

This is the alternating path of matching ([[GR-10.04]]) in a new role. There it makes a matching larger. Here it makes room for a colour.

### A tiny example by hand

Teachers A, B, C and classes 1, 2, 3. Lessons: A1, B1, B2, C2, C3, A3. Each pin has two threads, so `D = 2` and there are the colours red and blue.

| lesson | free at teacher | free at class | action |
|---|:---:|:---:|---|
| A1 | red | red | red |
| B1 | red | blue | swap along the chain from 1: A1 becomes blue; B1 red |
| B2 | blue | red | swap along the chain from 2 for blue: empty; B2 blue |
| C2 | red | red | red |
| C3 | blue | red | chain from 3 for blue: empty; C3 blue |
| A3 | red | red | red |

At the end: red B1, C2, A3 and blue A1, B2, C3. Two hours with three lessons each ✓.

> [!pause] Why does the chain never return to `u`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The chain leaves the right side with colour `p` and the left side with colour `q`. So it always arrives on the left with colour `p`. But `p` is missing at `u`. Hence it cannot end up there.
>
> </details>

### The precise version

For each vertex and colour, `at[x][c]` stores the edge of this colour at `x`, or -1. For each new edge `(u, v)`:

1. `cu` = a colour free at `u`, `cv` = a colour free at `v`.
2. If they differ, collect the path from `v` that alternates `cu, cv, cu, …`. Clear its entries, swap the colours, and write them again.
3. Give the new edge the colour `cu`.

{{code: GR-14/colour.main.cpp region=colour}}

Clearing first and writing afterwards matters. Neighbouring edges of the path swap colours at the same vertex. If you write directly, one entry overwrites the other.

### Why it works

**A free colour exists.** Before the new edge, `u` has at most `D - 1` edges. So one of `D` colours is missing.

**The swap keeps the colouring valid.** At each inner vertex of the chain, the colours `cu` and `cv` change places. At its last vertex only one of the two is present, and the other one is free, otherwise the chain would go on.

**It reaches the goal.** At `v` the first edge changes from `cu` to `cv`, which was free there. Now `cu` is free at `v`, and at `u` it is still free by the pause above.

So `D` colours are always enough for a bipartite graph. This is **Kőnig's edge colouring theorem**. For general graphs it is false: a triangle has `D = 2` and needs 3 colours. There `D + 1` colours always suffice (Vizing's theorem), but deciding between `D` and `D + 1` is hard in general.

**In one breath.** Two missing colours can always be made equal by one swap.

### What it costs

Each edge costs `O(D)` to search for a free colour and at most `O(n)` for the chain. The total is `O(m · (n + D))`. For `m = 10^5` and `n = 2000` that is an upper bound of `2 · 10^8` simple steps, and real chains are much shorter.

For larger graphs, split by halves. If `D` is even, walk along Euler tours and put every second edge into the first half ([[GR-09.02]]). Both halves have the largest degree `D/2`. If `D` is odd, remove one matching that covers all vertices of degree `D` first. This brings the cost to about `O(m log D)` plus the matchings.

### Example problem E1: rounds and disguises

> **Problem.** An `n × n` board contains stones. Paint each stone so that no two stones of the same colour share a row or column. Use as few colours as possible.

**From first reading to a plan.** Rows are left vertices, columns right vertices, stones are edges. The answer is the largest number of stones in a row or column, and the algorithm paints them.

Further disguises of the same theorem:

- **Latin rectangles.** A `k × n` rectangle in which each row is a permutation and no column repeats a number can always be completed to a Latin square. The missing numbers form a bipartite graph in which all degrees are equal.
- **Permutation matrices.** A matrix whose rows and columns all have the sum `s` is a sum of `s` permutation matrices. Each colour is one of them.
- **Split the edges so that each vertex has nearly the same number in both halves.** For two colours an Euler tour is enough. This task ("Even split of roads") appears often around 2300 to 2600.

### The densest group

The second tool of this section also gives an exact answer to a question that sounds greedy. In a network of friends, find the group with the most friendships **per person**.

The full group is not always the best one. Take four people who all know each other and a fifth who knows only one of them. All five have `7 / 5 = 1.4`, the four have `6 / 4 = 1.5`.

**From a ratio to a yes/no question.** By the trick of [[SRC-05.07]], guess a density `p/q`. A group with more than that exists exactly when some group has

`q · (edges inside) - p · (vertices) > 0`.

**From the question to a cut.** Each friendship earns `q`, but only if both of its people are in the group. Each person costs `p`. This is the project selection problem from [[GR-14.02]]: friendships are projects, people are tools. The largest profit is `q · m` minus the minimum cut.

**From one guess to the next.** Start with the whole graph as the guess. If the profit is 0, the guess is the best density. If it is above 0, the source side of the cut is a better group, and its density is the next guess. The guesses grow strictly, and each one is the density of a real group. In practice there are fewer than ten rounds.

{{code: GR-14/colour.main.cpp region=densest}}

No fraction is ever rounded. The capacities are whole numbers, `p` at most `m` and `q` at most `n`.

> [!pause] Why does the flow network not contain an edge "friendship to sink"?
>
> <details class="answer">
> <summary>Answer</summary>
>
> A friendship costs nothing itself. It only forces its two people into the group. That is the job of the infinite edges.
>
> </details>

### A second example: weights and a fixed member

If friendships have weights `w`, replace `q` by `q · w`. If some person must be in the group, make their cost 0 and add it separately, or connect them to the source with infinite capacity.

If people have values and only the total "value of inside edges minus cost of people" counts, without a ratio, a single cut is enough. That version is the most common one in contests and a direct use of [[GR-14.02]]. So look at the statement: "per person" or "average" needs the loop, a plain total does not.

A quick estimate for large graphs: repeatedly remove the vertex with the smallest degree, and remember the best density along the way. This greedy method costs `O(n + m)` and reaches at least half of the best density. When a task asks for an approximation, this is what it wants.

### Two neighbouring facts

**Arboricity.** The smallest number of forests that cover all edges is the largest value of `edges / (vertices - 1)` over all groups, rounded up. It is a relative of the density question, with "vertices minus 1".

**Small groups with a high degree.** "The largest group in which everybody has at least `k` friends inside" is much easier: remove people with fewer than `k` friends until nobody has to go. This is the `k`-core, and it needs only a queue. Do not build a flow for it.

### Where the picture breaks

> [!picture] Where the threads mislead
>
> | The picture suggests | What is true |
> |---|---|
> | any board can be coloured with `D` colours | only if all threads run between two sides; an odd cycle needs one more |
> | a chain can be long, so the method is slow | each chain visits a vertex at most once, and most are short |
> | the busiest people form the densest group | a popular person may have friends who do not know each other |

### Mistakes and misconceptions

> [!watch] Swapping while walking
> If you recolour each edge as you pass it, the next step of the walk looks at an entry that has just been changed. Collect the path first.

> [!watch] Starting the chain at the wrong end
> The colour that is free at `u` is followed from `v`. Starting from `u` with this colour gives an empty chain.

> [!watch] Taking the largest degree of one side only
> Each teacher has at most 2 lessons, but class 1 has 3. With two colours, two of its lessons fall into the same hour. `D` is the largest degree of **all** vertices, here 3.

> [!watch] Losing double lessons
> Teacher A gives class 1 two lessons. In a set of pairs (A, 1) stands only once, and one lesson has no hour. The method can deal with parallel edges: store the lessons in a list with numbers.

> [!watch] Binary search over decimals
> For `n = 1000` two different densities can be only about 10^-6 apart. With 20 steps from 500 on, the search cannot separate them and returns the wrong group. Start with a real group, compute its density as a fraction, and look for a better one.

> [!watch] Reading off the wrong side
> After the flow you take the people who can**not** be reached from the source. That is everybody else: the result has a low density. The chosen ones are those reached over edges with remaining capacity. Check by computing the density of the printed group.

> [!watch] The empty graph
> Without edges the density is 0. The first guess `0 / n` would give a profit of 0 at once, but watch for the division by zero vertices.

### Check yourself

**1. Compute by hand.** Teachers have 3, 1 and 2 lessons, classes have 2, 2, 1 and 1. How many hours are needed?

<details class="answer">
<summary>Answer</summary>

3, the largest number of lessons of any teacher or class.

</details>

**2. Predict.** Which density has a complete graph with `k` vertices?

<details class="answer">
<summary>Answer</summary>

`(k − 1)/2`: there are `k(k − 1)/2` edges for `k` vertices. The larger the complete graph, the denser it is.

</details>

**3. True or false.** A cycle with 5 vertices can be edge-coloured with 2 colours.

<details class="answer">
<summary>Answer</summary>

False. The colours would have to alternate around an odd number of edges. It needs 3.

</details>

**4. Find the bug.** The densest group program returns the whole graph every time.

<details class="answer">
<summary>Answer</summary>

Probably the loop ends when the flow equals the total earnings, but the capacities use `p / q` rounded down as a whole number. Then the guess is too small or too large. Multiply by `q` in place of dividing.

</details>

**5. Explain it back.** Why is a colour class a matching?

<details class="answer">
<summary>Answer</summary>

At every vertex there is at most one edge of the colour. So no two edges of the class share a vertex.

</details>

**6. What changes if.** every teacher may give at most 4 lessons per **day** and you want as few days as possible?

<details class="answer">
<summary>Answer</summary>

Split each vertex into copies with at most 4 edges each and colour as before. The number of days is the largest degree divided by 4, rounded up.

</details>

**7. Estimate.** `n = 100` people and `m = 1000` friendships. How large is the flow network for one guess?

<details class="answer">
<summary>Answer</summary>

1,102 vertices and `1000 + 2000 + 100 = 3,100` edges. With fewer than ten rounds this is instant.

</details>

### Change one thing

In the timetable, there are only `r` rooms, so at most `r` lessons fit into one hour. Predict the new minimum number of hours.

The larger of `D` and `m / r` rounded up. Colour with that many colours. If one colour has at least two edges more than another, the two together form chains, and one of them can be swapped to move an edge over. So the classes can be balanced until nobody has more than `r`.

### Quick recap

- A bipartite graph can be edge-coloured with `D` colours, `D` being the largest degree.
- Method: find the two missing colours and swap along one chain.
- Rows and columns, timetables and Latin rectangles are the typical disguises.
- Densest group: guess a ratio, solve a project selection by minimum cut, and jump to the group found.
- For "everybody has at least `k` friends inside", a queue is enough.
