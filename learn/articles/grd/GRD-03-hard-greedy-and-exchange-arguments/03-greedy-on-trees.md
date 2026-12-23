---
id: GRD-03.03
title: "Greedy on trees"
level: L8
hard: false
prereqs: [GRD-03.02]
cues: ["greedy on trees", "leaf first", "tree matching", "dominating set", "bottom up"]
---

> [!story] The dance pairs
> At a family party, each dance pair consists of a parent and one of their children. Each person dances with at most one partner. How many pairs can dance at the same time?
>
> Anna, who has children and parents of her own, has many options. Her youngest grandson has exactly one: his own mother or father. So nobody needs to think about him for long. If his parent is free, let them dance together. The difficult decisions disappear when the easy ones are made first.

### The picture: the leaf has no choice

> [!picture] Decide from the bottom up
> A person without children has only one possible partner. Pair them, send both to the dance floor, and look at the family that is left.
>
> | At the party | In the tree |
> |---|---|
> | someone without children | a leaf |
> | the only possible partner | the parent |
> | a pair on the dance floor | an edge of the matching |
> | both are taken | both vertices are removed |
> | the next person without children | a leaf of the smaller tree |

![Children are treated before their parents](img/tree.svg)

### The idea in plain words

In a tree there is always a vertex with only one connection. For it the decision is forced or can be made without regret. After that, the tree is smaller and again has such a vertex. In a general graph with cycles this fails: there may be no vertex with only one option.

### A tiny example by hand

Take the path 0–1–2–3 with root 0.

{{trace: GRD-03/tree.trace.md}}

From the bottom: 3 pairs with its parent 2. The edge 2–1 is out, because 2 is taken. Then 1 pairs with 0. Two pairs, and everybody dances.

> [!pause] Predict first
> What happens if you start in the middle and pair 1 with 2 first?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Then 0 and 3 have no partner left. There is one pair instead of two. Starting where there is no choice avoids this.
>
> </details>

A second example: parents `0 0 1 1 2 2` for the vertices 1 to 6, a full binary tree with 7 vertices. Vertex 6 pairs with 2. Vertex 5 finds 2 taken. Vertex 4 pairs with 1. Vertex 3 finds 1 taken. The vertices 2 and 1 are done, and the root 0 has no free child. The result is 2. Of the four leaves only two can dance, since they share two parents.

### The precise version

1. Order the vertices so that every child comes before its parent.
2. For each vertex `v` except the root: if `v` and its parent are both free, pair them.

{{code: GRD-03/tree.teach.cpp region=solve}}

Here the input guarantees `parent[v] < v`, so counting down from `n − 1` is a valid order.

If the tree is given by edges in any order, produce the order yourself: run a search from the root with your own stack or queue, write down the vertices as you visit them, and go through that list **backwards**. Every child is visited after its parent, so in the reversed list it comes first. This also avoids deep recursion on a path with 10^6 vertices.

### Why it works

**In one breath.** At each parent at most one edge can be used, and the edge to a leaf blocks the least.

**In more detail.** Let `v` be a leaf and `u` its parent, both free. Take any largest matching `M`.

- If `M` contains `u–v`, nothing needs to be done.
- If `u` is paired with some other `w` in `M`, exchange `u–w` for `u–v`. The number of pairs stays the same. `v` had no partner, because `u` is its only neighbour. So the new set is a matching.
- If `u` has no partner in `M`, then `u–v` could be added, and `M` was not largest. This case cannot happen.

So a largest matching with `u–v` exists. Remove `u` and `v` with all their edges. The rest is a forest, and the same argument applies to it.

In the program, a vertex `v` whose turn comes is a leaf of what remains: all its children have been treated. A child that is still free found `v` taken, but then `v` is not free any more. ✓

**Check on the tiny example.** In the path, an optimal matching is `{0–1, 2–3}`, exactly what the program found. ✓

### What it costs

`O(n)` time once the order is known, and one bit per vertex. For a tree with 10^6 vertices the reading of the input takes longer than the matching.

### Example problem E1: the dance pairs

> **Problem.** A tree is given by the parent of each vertex. Print the size of a largest matching.
>
> Limits in the local tests: `n ≤ 12`. The method handles `n = 10^6`.
>
> Example: the parents `0 1 2` (a path with 4 vertices) give `2`.

**From first reading to a plan.** "Pairs of neighbours, nobody twice" is a matching. In a tree, greedy from the leaves is enough. A tree DP with the two states "free" and "taken" also works and needs more code.

**Testing.** The comparison goes through all sets of edges. The edge cases are a single vertex, answer 0; a star, answer 1; and a path of odd length.

{{code: GRD-03/tree.contest.cpp region=snippet}}

### The same order, other questions

For each of these problems, look at the deepest vertex that is still "unhappy" and ask who can help it with the largest extra benefit.

**Fewest guards so that every edge has a guard at one end.** Take the deepest edge without a guard. Its lower end is a leaf or has only edges that are covered already. The upper end covers this edge and possibly more. So put the guard on the **parent**. By Kőnig's theorem the number equals the largest matching, since a tree is bipartite ([[GR-13.05]]).

**Fewest guards so that each vertex has a guard on itself or next to it.** Take the deepest vertex `v` without protection. A guard on `v`, on a child of `v` or on the parent of `v` would do. The parent protects `v` and in addition its own parent and all siblings. So choose the parent. If `v` is the root, choose `v`.

**Guards who see up to distance `k`.** Take the deepest unprotected vertex and put a guard on its `k`-th ancestor. Everything below that ancestor is no deeper than `v`, so the guard sees at least as much there as any other choice would.

**Cutting a tree into parts of size at least `s`.** Go from the bottom up and add up the sizes. As soon as a subtree reaches `s`, cut it off. Cutting earlier is not allowed, and cutting later only makes the part larger than needed.

> [!pause] Quick check
> On a path with 7 vertices, how many guards does the second problem need, and where do they stand?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Three. With the vertices 0 to 6 and root 0: the deepest vertex is 6, so a guard goes on 5, which protects 4, 5 and 6. Next is 3: a guard on 2 protects 1, 2 and 3. Vertex 0 is left, and it is the root, so it gets a guard itself.
>
> </details>

### Fewest paths that cover a tree

Cut a tree into as few paths as possible, so that each vertex lies on exactly one path. Count from the bottom up. Each vertex has some children whose path may still be extended upwards.

- No such child: `v` starts a new path that can be extended.
- One such child: extend its path to `v`. It can still be extended.
- Two or more: join **two** of them through `v`. That saves one path compared with extending one. But the path is now closed at the top.

Joining two is right: it saves one path now, while an open end upwards can save at most one later.

### When the leaf argument fails

If the edges have **values**, the pair at the leaf may be worth 1 and the other edge at the parent 100. The exchange "swap one edge for another" would lose 99. Then you need the DP over the states of each vertex from [[TR-02]].

The same happens if vertices have different costs for the guards. The rule of thumb: greedy on trees needs all choices at a vertex to be **equally valuable now**, so that only their effect on the future differs.

### Where the picture breaks

> [!picture] Where the family differs
> The method depends on "one parent, no cycles".
>
> | The picture suggests | What is true |
> |---|---|
> | in every group someone has only one option | in a cycle all have two; start with a cut or use general matching |
> | who sits higher decides | the decision is made at the bottom and only felt higher up |
> | preferences can be added easily | with values you need a DP |
> | any order from bottom to top will do | true: every order with children before parents works |

### Mistakes and misconceptions

> [!watch] Going from the root downwards
> Let 0 have the children 1 and 2, and let 1 have the child 3. From the top, 0 takes 1, and then 2 and 3 have no partner: one pair. The best is 3–1 and 2–0: two pairs. The top has choices, so it must wait.

> [!watch] Assuming `parent[v] < v`
> If the input gives edges in any order, `n − 1` down to 1 is not an order from bottom to top. A parent may then be paired upwards before its leaf had a chance. Build the order with a search.

> [!watch] Marking only the child as used
> Then a parent with three leaves gets three partners. The star with 3 leaves prints 3 instead of 1.

> [!watch] Using greedy for weighted edges
> Take the path with the edge values 1, 5, 1, from the bottom. Greedy takes the first and the last edge: 2. The best is the middle edge: 5.

> [!watch] Putting guards on leaves
> A guard on a leaf covers one edge. A star with 100 leaves would get 100 guards instead of one. Always ask what the choice does for the rest.

> [!watch] Recursion on a long path
> A path with 10^6 vertices needs a recursion depth of 10^6. On many systems the stack ends well before that, and the program crashes only on this test.

> [!watch] Forgetting the root's special case
> In the second guard problem the root has no parent. If only the root is left unprotected, choose the root itself. Without that case the program reads `parent[0]`.

### Check yourself

**1. Predict.** What does a star with one centre and 5 leaves give?

<details class="answer">
<summary>Answer</summary>

1. All edges share the centre, so only one can be used.

</details>

**2. Compute by hand.** A path has 7 vertices. How large is a largest matching?

<details class="answer">
<summary>Answer</summary>

3. Six vertices are paired, one is left over.

</details>

**3. True or false.** The greedy matching is the only largest one.

<details class="answer">
<summary>Answer</summary>

False. In the star, any leaf can be the partner. Greedy finds one of them; the size is the same for all.

</details>

**4. Find the bug.** A program runs `for v = 1 … n−1` upwards with the same test.

<details class="answer">
<summary>Answer</summary>

It treats parents before their children. Many small tests still pass: the path 0–1–2–3 gives 2, which is right. For the parents `0 0 1` it takes 1–0, and then 2 and 3 have no partner. It prints 1, but 3–1 and 2–0 give 2.

</details>

**5. What changes if.** each person may dance with up to two partners?

<details class="answer">
<summary>Answer</summary>

Give each vertex a capacity of 2. The leaf argument still works: use the edge to the parent as long as both have capacity left.

</details>

**6. Explain it back.** Why does a leaf never lose from being paired with its parent?

<details class="answer">
<summary>Answer</summary>

It has no other option. And for the parent, this partner blocks no one else, while any other partner might have had alternatives.

</details>

### Change one thing

One extra edge is added to the tree, which creates one cycle. Predict how to solve the matching now.

Remove leaves as before until only the cycle is left, with the trees hanging on it already treated. Break the cycle at one of its edges: try once without this edge, and once with it used. The better result counts. Both tries are linear.

### Quick recap

- Leaves have one option, so decide them first.
- Children before parents: a search order read backwards.
- The proof swaps the parent's other partner for the leaf.
- Guards go on the parent, or the `k`-th ancestor, of the deepest unprotected vertex.
- With values or costs, use a tree DP.
