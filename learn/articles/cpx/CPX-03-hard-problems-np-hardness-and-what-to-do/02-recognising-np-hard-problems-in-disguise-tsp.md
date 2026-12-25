---
id: CPX-03.02
title: "Recognising NP-hard problems in disguise (TSP, clique, vertex cover, colouring, subset sum, set cover)"
level: L5
hard: false
prereqs: [CPX-03.01]
cues: ["clique", "vertex cover", "independent set", "graph colouring", "set cover", "subset sum", "travelling salesman", "pick the largest group with no conflicts"]
---

> [!story] The wedding planner
> A planner has a list of guests and a list of pairs who quarrel. "Seat as many as possible at the top table with no quarrel." A second client asks: "Choose the fewest inspectors so that every corridor has one at an end." A third: "Give exams to time slots so no student has two at once."
>
> Three jobs, three costumes, and each is a famous hard problem underneath.

The most useful skill here is translation: strip the story and see the bare structure. Once you can name it, you know what is possible.

### The picture: costumes and skeletons

> [!picture] The same skeleton, different clothes
> Under every story sits a skeleton: vertices and edges, or numbers and a target, or sets to be covered. Learn the skeletons and the costumes stop fooling you.
>
> | The story | The skeleton |
> |---|---|
> | visit every town once and return, cheaply | travelling salesman |
> | largest group of mutual friends | maximum clique |
> | largest group with no quarrels | maximum independent set |
> | fewest guards touching every corridor | minimum vertex cover |
> | fewest time slots with no clash | graph colouring |
> | split bills into two equal halves | subset sum, partition |
> | fewest shops that sell everything | set cover |

![Clique in a graph, independent set in the complement, and the rest as a vertex cover.](img/disguise.svg)

### The idea in plain words

Three of these are one problem seen from three sides.

A **clique** is a set of vertices all joined to each other. An **independent set** is a set with no edges inside. A **vertex cover** is a set touching every edge.

Flip every edge (the **complement** graph): cliques become independent sets. And in any graph, a set is independent exactly when its complement set is a vertex cover. So the largest clique of `G`, the largest independent set of the complement, and the smallest cover of the complement carry the same information.

### A tiny example by hand

Friendships: `1-2, 1-3, 2-3, 3-4, 4-5`.

> [!pause] Before the table: predict
> What is the largest group in which everyone knows everyone?

{{trace: CPX-03/clique.trace.md}}

The group `{1,2,3}` works and no group of four does. In the complement graph, whose edges join strangers (`1-4, 1-5, 2-4, 2-5, 3-5`), the same three people have no edge between them. The other two, `4` and `5`, form a vertex cover of it, since every stranger pair includes one of them.

### The precise version

**Finding the largest independent set** can be done by branching. Pick a vertex `v` with a live neighbour. Either `v` is not in the set, and we delete it; or it is, and we delete it together with all its neighbours. When no edges remain, take every remaining vertex. A clique is the same search in the complement.

{{code: CPX-03/clique.teach.cpp region=solve}}

Choosing the vertex of **highest degree** matters: the "take" branch then removes many vertices at once. With vertex sets stored as bits in a 64-bit word, this runs comfortably for `n` around 40 to 50.

**Colouring** asks for the fewest colours so that neighbours differ. One method: a subset is colourable with one colour when it is independent; then a DP over subsets finds the fewest independent sets covering everything, in `O(3^n)`.

**Set cover** asks for the fewest of the given sets whose union is everything. For a universe of `u` elements, `dp[mask]` over `2^u` covered states gives `O(2^u m)`.

### Why it works

**In one breath.** Every independent set either contains `v` or does not, and the two branches search exactly those two families.

**Proof.** Let `L` be the live vertex set. An independent set inside `L` without `v` is an independent set inside `L` minus `v`. One containing `v` cannot contain a neighbour of `v`, so the rest of it lies inside `L` minus `v` and its neighbours, and adding `v` keeps it independent. The families are disjoint and cover everything, so the larger of the two answers is the optimum. When no edge remains in `L`, all of `L` is independent. Each branch removes at least one vertex, so the recursion ends.

**The complement facts.** A set `S` has no edge inside it exactly when every edge has an end outside `S`, that is, when the rest of the vertices form a cover. Hence largest independent set plus smallest cover equals `n`.

**Check on the tiny example.** In the friendships graph, `{1,2,4}` is not a clique since `1` and `4` are strangers. `{1,2,3}` has all three pairs. ✓

### What it costs

The search is exponential. With degree at least 1 the recurrence is at worst `T(n) = T(n-1) + T(n-2)`, about `1.62^n`, and in practice far less.

| `n` | `2^n` | `1.62^n` |
|:---:|:---:|:---:|
| 20 | about 10^6 | about 15,000 |
| 40 | about 10^12 | about 2 * 10^8 |
| 60 | about 10^18 | about 4 * 10^12 |

So plain enumeration stops near 25, branching reaches roughly 45.

### Example problem E1: the top table

> **Problem.** `n` guests and `m` pairs of friends. Print the size of the largest group in which every two are friends.
>
> Limits: `n ≤ 40`.
>
> Example: the friendships above give `3`.

**Plan.** Build the complement and search for a largest independent set.

**Testing.** The program was compared with testing every subset on random graphs from empty to complete.

**Contest version.**

{{code: CPX-03/clique.contest.cpp region=snippet}}

### A table of disguises

| Words in the statement | Suspect |
|:---|:---|
| "no two of the chosen may..." | independent set |
| "every chosen pair must..." | clique |
| "each road needs at least one end guarded" | vertex cover |
| "assign groups so that enemies differ" | colouring |
| "exactly the target total", "two equal piles" | subset sum |
| "buy bundles to get every item" | set cover |
| "visit all the places once" | Hamiltonian path, salesman |
| "fit items into as few boxes" | bin packing |

A suspicion is not a proof. Check two things before believing it: that the input really is **general** (any graph, any numbers), and that the limits are consistent with hardness.

### Worked example: exams as colouring

Five students' exam lists give clashes `A-B, B-C, C-D, D-E, E-A`: a ring of five. Two slots would alternate around the ring and fail at the last step, since the ring has odd length. Three slots work: `A1, B2, C1, D2, E3`. So the answer is 3. Had the ring had six exams, two would do.

### When the costume hides an easy problem

Not every covering or pairing question is hard. "Cover every edge with the fewest vertices" is hard in general and easy on trees and two-sided graphs. "Choose the most non-overlapping intervals" is an independent set on an interval graph, and a greedy solves it. The structure of the input decides.

### Worked example: one word changes everything

"Find the **shortest** route from A to B" is breadth-first search. "Find the **longest** route from A to B without visiting a place twice" is hard. Why? If you could solve it, ask for the longest route in a graph with `n` places. If it has `n - 1` roads, it visits every place, and you have found a Hamiltonian path.

Now add one more word: the roads are **one-way and never form a circle**. Then it is easy again, as a DP in topological order. "Visiting no place twice" is then free, because no route can return.

So underline the small words. Pairs worth knowing: every **road** once (easy) against every **place** once (hard), and **two** colours (easy) against **three** (hard).

### Where the picture breaks

> [!picture] Where skeletons deceive
> A story can look like a skeleton and differ in one rule.
>
> | The picture says | What to remember |
> |---|---|
> | pairs that conflict means independent set | intervals or trees make it easy |
> | visit everything means salesman | visiting every **edge** once is Euler, which is easy |
> | reach a total means subset sum | with unlimited coins and small totals it is a quick DP |
> | fewest groups means colouring | with two groups it is a bipartite test |

### Mistakes and misconceptions

> [!watch] Confusing Euler and Hamilton
> "Use every road exactly once" is easy: count the roads at each town. "Visit every town exactly once" is NP-hard. If you count degrees for the second task, you report a tour that does not exist. Ask first: does "once" speak about edges or about vertices?

> [!watch] Taking a greedy colouring for the best one
> On the path 1-2-3-4 two colours are enough. If you colour in the order 1, 4, 2, 3, then 1 and 4 both get colour A, 2 gets B, and 3 needs C, since it has neighbours with A and B. The result depends on the order. Greedy gives an upper bound only.

> [!watch] Mixing up cover and independent set
> In the example 2 and 5 do not know each other, and no three people are all strangers. So the largest independent set has 2 vertices, and the smallest cover `5 - 2 = 3`, for instance {1, 3, 4}. If you print one size for the other, the answer is wrong. Check: both sizes together give `n`.

> [!watch] Searching in the wrong graph
> {1, 2, 3} is a clique in the friendship graph. If you look for an independent set in the **same** graph, you get people who do not know each other, for example 1 and 4. The clique becomes independent only after exchanging "friend" and "stranger" for every pair.

> [!watch] Judging by the story
> "Choose as many talks as possible without overlap" is an independent set in a graph of overlaps. For general graphs that is hard. But the talks are intervals on a line, and sorting by their end solves it. Look for the special form of the graph before you give up.

> [!watch] Taking the greedy set cover for exact
> To cover 1 to 6 there are the sets {1,2,3,4}, {1,3,5} and {2,4,6}. Greedy takes the largest first and then needs both others: 3 sets. The last two alone are enough. The greedy result is never extremely bad, but it is not the minimum.

> [!watch] Expecting that a hard problem stays hard on every input
> The largest independent set is hard on general graphs. On a tree one pass from the leaves is enough, on a two-sided graph a matching. If you write a slow search for a tree with 200,000 vertices, you overlook the sentence "there are `n - 1` roads". Check the number of edges first.

### Check yourself

**1. Predict.** The smallest vertex cover of a triangle.

<details class="answer">
<summary>Two ends</summary>

2. One vertex leaves the opposite edge uncovered; two always touch all three edges.

</details>

**2. True or false.** Independent set size plus smallest cover size equals `n`.

<details class="answer">
<summary>Complements</summary>

True for every graph: the vertices outside a cover have no edge between them, and the other way round.

</details>

**3. Find the bug.** "A clique in G is an independent set in G."

<details class="answer">
<summary>Complement</summary>

In `G` its members are all joined. Only in the complement graph, where friends and strangers are exchanged, do they form an independent set.

</details>

**4. What changes if...** the graph is a path?

<details class="answer">
<summary>Easy</summary>

Then it is easy: every second vertex gives a largest independent set, and the others form a smallest cover.

</details>

**5. Compute by hand.** Colours needed for a ring of seven.

<details class="answer">
<summary>Odd ring</summary>

3. With two colours they must alternate, and in a ring of odd length the last and the first would be equal.

</details>

**6. Explain it back.** Why is branching on a high degree vertex good?

<details class="answer">
<summary>Removes more</summary>

If you take the vertex, all its neighbours disappear from the remaining graph. With degree 5, six vertices are gone in one step, so this branch becomes much smaller.

</details>

### Set cover by hand

Four stores sell some of four items: store P sells `{1,2}`, Q sells `{2,3}`, R sells `{3,4}`, S sells `{1,3}`. Which is the fewest number of visits to buy everything?

Write `dp[set of items already owned]`. Start with `dp[{}] = 0`. Visiting P gives `dp[{1,2}] = 1`; Q gives `dp[{2,3}] = 1`; R gives `dp[{3,4}] = 1`; S gives `dp[{1,3}] = 1`. From `{1,2}`, visiting R reaches `{1,2,3,4}` with cost 2. So two visits suffice, and one cannot, since no store sells all four.

A greedy buyer takes the store with the most new items each time. Here greedy also finds 2. It can do worse: with universe `{1..6}`, stores `{1,2,3,4}`, `{1,2,5}` and `{3,4,6}`, greedy takes the big store first and then needs two more, three visits in all, where the last two stores alone cover everything.

### A cover small enough to search

If the question is "is there a vertex cover with at most `k` vertices?" and `k` is small, a short recursion works even on a huge graph. Pick any edge `u-v`: one of its ends must be in the cover. Try `u`, delete it and its edges, and recurse with `k - 1`; if that fails, try `v`. The tree has depth `k` and two branches per node, so the work is about `2^k` times the number of edges. For `k = 20` that is a million small passes.

This is the idea of a **parameterised** method: the exponential part depends on the size of the answer, not of the input. A statement with `n` up to `10^5` but "at most 10 guards" is asking for it.

### Partition versus subset sum

Partition asks for two equal halves. It is subset sum with target half the total, so it is a special case. It stays NP-hard, yet falls to a table when the values are small, which the lesson on pseudo-polynomial methods shows. Keep in mind both facts: the hardness, and the escape.

### Ask what the statement guarantees

Before naming a skeleton, list what the input promises. Is the graph planar? Are the intervals on a line? Are the numbers powers of two? Each promise can move a problem from the hard column into an easy one. Powers of two make subset sum a greedy, intervals make independent set a sort, and a tree makes nearly everything a two-state table.

### Change one thing

Every vertex now has a **weight** and you want the heaviest independent set. Predict the change. In the branch, add the weight instead of 1, and when no edges remain, add the weights of all live vertices. The structure of the search is unchanged.

### Variants and extensions

- **All largest groups of friends.** Bron–Kerbosch lists every clique that cannot grow. With a pivot it needs at most about `3^(n/3)` steps.
- **Parameterised search:** a cover of size at most `k` in `O(2^k m)`.
- **Colouring by inclusion and exclusion** in `O(2^n n)`.
- **Hitting set.** Choose few elements so that each set contains one of them. Swap the roles of sets and elements, and it is set cover ([[DP-04.08]]).

### What to practise next

- Translate three puzzle statements into skeletons.
- Code the branching search and time it at `n = 40`.
- Continue with small constraints.

### Quick recap

- Clique, independent set, vertex cover: one problem in three costumes.
- Branch: without `v`, or with `v` and without its neighbours.
- Check structure and limits before calling it hard.
