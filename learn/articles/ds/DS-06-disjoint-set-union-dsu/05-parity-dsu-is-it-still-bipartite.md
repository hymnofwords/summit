---
id: DS-06.05
title: "Parity DSU (is it still bipartite?)"
level: L4
hard: false
prereqs: [DS-06.04]
cues: ["parity DSU", "is it still bipartite", "bipartite check with union find", "two colouring online", "odd cycle detection", "incremental bipartiteness", "same or different statements", "knights and liars", "truth tellers and liars", "enemy of my enemy", "flip to parent", "parity to the root", "xor along the path", "relate two items", "doubled nodes trick", "count valid assignments", "two to the power of components", "first contradicting statement", "side of a node"]
---

> [!story] The playground with rivals
> On a playground two teams are chosen for a game. Some pairs of children are rivals, and rivals must play on opposite teams. The teacher hears the rivalries one at a time. For each new rivalry she asks: "Can I still split the children into two teams?" She keeps a card per child. The card does not say which team the child is on (that is not decided yet). It says only one thing: "I am on the **same** team as my boss" or "I am on the **opposite** team to my boss". When a new rivalry arrives, she follows the cards from both children up to their bosses, works out whether they are already forced onto the same team, and either merges two groups or shouts "impossible".

[[DS-06.04]] solved connectivity questions about edges that disappear. This section handles a different question about edges that arrive: **does the graph stay bipartite?** A graph is bipartite when its nodes can be split into two sides so that every edge joins different sides. The union-find gets one more field per item, a single bit, and answers the question after every new edge.

### The picture: same side or opposite side

> [!picture] A bit on every link to the boss
> Each item knows how its side relates to its parent's side. The side relative to the root is the combination of the bits on the way up.
>
> | In the playground | In the program |
> |---|---|
> | the card "same team as my boss" | `flip[x] = 0` |
> | the card "opposite team to my boss" | `flip[x] = 1` |
> | the boss at the top of the group | the root; its own side is the reference, so its flip is 0 |
> | following the cards up to the boss | `find(x)`, which also adds up the bits |
> | "same team as the boss" after two steps up | `flip` values combined with XOR: `0 ^ 0 = 0`, `1 ^ 1 = 0`, `0 ^ 1 = 1` |
> | a rivalry between two children | the requirement that their sides differ |
> | "impossible" | the two children are in one group and already on the **same** side |

![A tree with root one. Each link is labelled zero if the two cities are on the same side and one if on opposite sides. Cities one and three are on side A, cities two and four on side B.](img/parity.svg)

The trace adds six rivalries to six players. The first five fit two teams. The sixth asks players 1 and 3 to be on opposite teams, but the first three rivalries already put them on the same team.

{{trace: DS-06/parity.trace.md}}

### The idea in plain words

**The extra bit.** Besides `parent[x]`, keep `flip[x]`: 0 if `x` is on the same side as `parent[x]`, and 1 if on the opposite side. The root has `flip = 0`. The side of `x` relative to its root is the XOR of the flip bits on the path from `x` up to the root.

**find returns two things.** The root, and the side of `x` relative to the root. While climbing, compress the path as usual, and update each item's `flip` so that it is relative to the root and not to the old parent. Since the side of a node relative to the root is the XOR of the bits above it, the new value of `flip[x]` is its old value XOR the side of its old parent relative to the root.

**Adding a rivalry** `a b` (the two must be on different sides):
- Find `(ra, sa)` and `(rb, sb)`.
- If `ra == rb`: both are in one group. The rivalry fits exactly when `sa != sb`. If `sa == sb`, the rivalry is impossible: an odd cycle exists.
- If `ra != rb`: join the groups. Hang `rb` under `ra` (or the other way, by size). The side of `rb` must be set so that `a` and `b` end up on different sides: `flip[rb] = sa ^ sb ^ 1`.

**Why that formula.** After the link, the side of `a` relative to `ra` is `sa`, and the side of `b` relative to `ra` is `flip[rb] ^ sb`. We want these to differ: `sa != flip[rb] ^ sb`, which means `flip[rb] = sa ^ sb ^ 1`.

**General statements.** The same structure handles "same" and "different" statements at once. For a relation `t` (0 = same, 1 = different), set `flip[rb] = sa ^ sb ^ t` when joining, and check `sa ^ sb == t` when the two are already together.

**Counting valid assignments.** When all statements are consistent, every group has exactly two valid labellings (swap the two sides in the whole group), and different groups are independent. So the number of valid assignments of two kinds to all `n` items is `2^g`, where `g` is the number of groups, including groups of a single item.

**An alternative: doubled nodes.** Make `2n` nodes: `x` and `x'` mean "x is on side A" and "x is on side B". "a differs from b" means `unite(a, b')` and `unite(a', b)`. A contradiction is `find(a) == find(a')`. It uses plain union-find without any parity bit, at the price of double the memory.

**Odd cycles.** A graph is bipartite exactly when it has no odd cycle. The parity union-find finds the first edge that closes an odd cycle while edges are added in order. This is the incremental version of the two-colouring that a BFS does on a fixed graph ([[GR-02]]).

### A tiny example by hand

Players 1 to 6. Rivalries in order: (1,2), (3,4), (2,3), (5,6), (1,4), (1,3).

1. **(1,2).** Both roots are themselves: `ra = 1`, `rb = 2`, sides 0 and 0. Join: root 2 under root 1 with `flip[2] = 0 ^ 0 ^ 1 = 1`. Players 1 and 2 are on opposite sides.
2. **(3,4).** Same way: root 4 under root 3, `flip[4] = 1`.
3. **(2,3).** `find(2)` gives root 1 with side 1. `find(3)` gives root 3 with side 0. Different roots. The groups have equal size, so root 3 goes under root 1 with `flip[3] = sa ^ sb ^ 1 = 1 ^ 0 ^ 1 = 0`. Player 3 is on the same side as player 1, and player 2 is on the opposite side, as required.
4. **(5,6).** Root 6 under root 5, `flip[6] = 1`.
5. **(1,4).** `find(1)` gives root 1, side 0. `find(4)`: player 4 is under 3, under 1. The side is `flip[4] ^ flip[3] = 1 ^ 0 = 1`. Same root, sides 0 and 1 differ: fine.
6. **(1,3).** `find(1)` side 0. `find(3)` side `flip[3] = 0`. Same root and equal sides: the rivalry is impossible. This is the first bad rivalry, number 6.

**Check by hand.** Rivalries 1, 3 and 6 are the path 1-2-3 together with the edge 1-3. It is a triangle, which is an odd cycle, so no split exists.

### The precise version

The structure with the flip bit. `find` returns the root and the side of the item relative to it. `separate` joins two items on opposite sides, or reports a contradiction:

{{code: DS-06/snippets.cpp region=parity}}

Rules to remember:

1. **The root has** `flip = 0`. Its side is the reference.
2. `find` **must update** `flip` **along the compressed path.** The new value is relative to the root.
3. **When joining, set** `flip[rb] = sa ^ sb ^ t`, where `t` is 1 for "different" and 0 for "same".
4. **When already together, test** `sa ^ sb == t`. A failure is a contradiction.
5. **The number of valid assignments is** `2^g` **for** `g` **groups,** if there is no contradiction. Remember the modulus.
6. **A statement of a node with itself** is allowed: `(a, a, 0)` is always true and `(a, a, 1)` always a contradiction. The same code handles it.

### Why it works

**In one breath.** The side of every item relative to its root is forced by the statements, and the flip bits store exactly that; a contradiction appears only when two items in one group are forced onto the same side but must differ, or the reverse.

**The invariant.** For every item `x` in a group with root `r`, the XOR of the flip bits on the path from `x` to `r` equals the side of `x` relative to `r` in every labelling that fits all the statements so far (the side of `r` is 0 by convention). When a group is created from one item this is true: the path is empty. A link `parent[rb] = ra` with `flip[rb] = sa ^ sb ^ t` keeps the invariant for items of the old group of `rb`: their sides relative to `ra` are their old sides relative to `rb`, XOR the side of `rb` relative to `ra`. The side of `rb` relative to `ra` is forced by the new statement: it is `sa ^ sb ^ t`, since `a` is on the side `sa` and `b` is on the side `sb ^ side(rb)`, and they must satisfy `side(a) ^ side(b) = t`.

**Compression keeps the invariant.** For an item `x` whose parent `p` is not the root, the side of `x` relative to the root is `flip[x] ^ side(p)`, where `side(p)` is the side of `p` relative to the root, which the recursive call has already put into `flip[p]`. Setting `flip[x] = flip[x] ^ side(p)` and `parent[x] = root` preserves the total XOR.

**Contradictions.** If `a` and `b` are already in one group, their relative side `sa ^ sb` is forced by earlier statements to a single value. The new statement says it must be `t`. If these differ, no labelling fits all the statements, which is the contradiction. If they agree, the statement adds no new information.

**The number of labellings.** A consistent group has exactly two labellings, which differ by swapping all sides, since the sides relative to the root are fixed and the root's side is free. Groups do not constrain each other. The total is `2^g`.

**Check on the tiny example.** The six statements give a consistent state after five steps, with groups {1,2,3,4} and {5,6}, and the sixth statement is a contradiction, as the trace shows. For the counting problem below, three statements on three players give one group and `2^1 = 2` labellings. The stress tests compare both programs with plain ones that try every labelling (up to `2^8` of them), on a thousand random inputs each.

### What it costs

The same as an ordinary union-find, `O(log n)` per operation in the worst case and nearly constant with compression and union by size. Memory: one extra array of bits (an `int` is simplest).

### Example problem E1: the first odd rivalry

> **Problem.** There are `n` players. `m` rivalries `a b` are announced in order (`a ≠ b`). Rivals must be on opposite teams. Print the number of the first rivalry after which the players can no longer be split into two teams, or 0 if the split stays possible to the end.
>
> Limits: `2 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 2 * 10^5`.
>
> Example: `n = 6` and the rivalries (1,2), (3,4), (2,3), (5,6), (1,4), (1,3) give 6. The first five rivalries can be satisfied with players 1 and 3 on one team and players 2 and 4 on the other. The sixth makes the triangle 1-2-3.

**Plan.**
1. **Parity union-find** with `parent`, `size` and `flip`.
2. **For each rivalry** `i`: call `separate(a, b)`. If it returns `false`, record `i` if it is the first failure.
3. **Print** the recorded number, or 0.

{{code: DS-06/rivals.teach.cpp region=solve}}

The graph may become impossible and later rivalries may repeat the contradiction, but only the first failure matters. The `separate` call can still be made on later rivalries without harm. After a failure the structure is not changed.

The program was compared with a plain one that tries every split of the players into two teams for each prefix of the rivalries. The random inputs have 2 to 7 players and up to 8 rivalries. The hand-made inputs include two players and no rivalry (answer 0), one rivalry, the same rivalry twice (answer 0, because repeating it adds nothing), a triangle (answer 3), a square (answer 0, because an even cycle is fine), a pentagon (answer 5), two separate pairs joined by the rivalries 1-3 and 2-4 (answer 0) and by 1-3 and 2-3 (answer 4, because a triangle appears), and three separate pairs joined across by two more rivalries (answer 0).

**Cost.** `O(m log n)`.

**Contest version.**

{{code: DS-06/rivals.contest.cpp region=snippet}}

### Example problem E2: knights and liars

> **Problem.** There are `n` islanders, each a knight or a liar. You hear `m` statements `a b t`. With `t = 0` the statement says that `a` and `b` are the same kind. With `t = 1` it says that they are different kinds. (A statement may name the same islander twice.) Print the number of ways to choose a kind for every islander that fits all the statements, modulo 998244353.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`.
>
> Example: `n = 3` and the statements (1,2,1), (2,3,1), (1,3,0) give 2. Islanders 1 and 3 are of one kind and islander 2 is of the other, and either kind can be the first. For `n = 5` and the statements (1,2,0), (4,5,1) the groups are {1,2}, {3}, {4,5}, so the answer is `2^3 = 8`.

**Plan.**
1. **Parity union-find**, with a counter of groups starting at `n`.
2. **For each statement:** call `relate(a, b, t)`. If it returns `false`, print 0 and stop (no valid assignment).
3. **Otherwise** print `2^groups mod 998244353`.

{{code: DS-06/knights.teach.cpp region=solve}}

Each successful join lowers the number of groups by one. A statement that names two islanders already in one group either agrees with what is known (and changes nothing) or contradicts it.

The program was compared with a plain one that tries every one of the `2^n` assignments for up to 7 islanders. The random inputs have 1 to 7 islanders and up to 7 statements, with `t` random. The hand-made inputs include one islander with no statement (answer 2), one islander with the statement `(1, 1, 0)` (2) and `(1, 1, 1)` (0), two islanders who differ (2), two islanders with both a "differ" and a "same" statement (0), the consistent triple from the example (2), the contradictory triple where all three differ (0), the five-islander example (8), and a consistent cycle of three islanders plus one free islander (4).

**Cost.** `O(m log n)`.

**Contest version.**

{{code: DS-06/knights.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the playground stops helping
> The playground explains the bits. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the cards tell the team | they tell only the *relation* to the boss. Which team the boss belongs to is not decided; both choices are valid |
> | two teams | exactly two sides. A relation with three or more classes (for example, "all different" among three kinds) needs the weighted structure of [[DS-06.06]], with values modulo `k` |
> | the teacher can undo a rivalry | no. The structure only adds relations, and removing one needs the reverse-time method of [[DS-06.04]] |
> | the structure fixes the teams | it only decides *whether* a split exists. To print a split, take the side from `find` for every player (the root's side is arbitrary) |
> | children in different groups are unrelated | right, and for counting that means each group can be swapped on its own: the factor `2` per group |
> | the first failure ends the story | for the decision problem yes. For counting, any failure makes the answer 0 |

### Mistakes and misconceptions

> [!watch] Forgetting to update `flip` while compressing
> If `parent[x]` is set to the root without adding the old parent's side into `flip[x]`, the bit now means something else. The recursion must XOR the parent's side into `flip[x]` before redirecting the parent.

> [!watch] Adding the new flip to the wrong root
> The bit belongs to the root that becomes a child, `flip[rb]`, not to the items `a` or `b`. The formula uses the sides `sa` and `sb` of the items as seen from their roots.

> [!watch] Forgetting the `^ 1` for rivalries
> For a "different" relation the formula is `sa ^ sb ^ 1`. For "same" it is `sa ^ sb ^ 0`. Mixing them up gives the opposite relation.

> [!watch] Treating "already together" as always fine
> Two items in one group can be forced onto the same side. The check `sa != sb` for a rivalry (or `sa ^ sb == t` for a general relation) must run every time the roots are equal.

> [!watch] Counting groups wrongly
> The answer `2^g` counts single-item groups too. Start the counter at `n` and subtract one per join, and do not forget the items with no statements.

> [!watch] Forgetting the modulus
> `2^g` is huge. Multiply by 2 and reduce modulo 998244353 in each step, in `long long`.

> [!watch] Asking for "same" before asking for "together"
> Two people from different groups have the bits 0 and 0. If you compare only the bits, you answer "same side", although nothing is known about them. First test `find(a) == find(b)`. If the roots differ, the answer is "unknown".

### Check yourself

**1. A flip bit.** In a group with root 1, `flip[2] = 1` and `flip[3] = 1` with `parent[3] = 2`. Are players 1 and 3 on the same side?

<details class="answer">
<summary>Show answer</summary>

Yes. The side of 3 relative to the root is `flip[3] ^ flip[2] = 1 ^ 1 = 0`, the same as the root's side.

</details>

**2. Odd cycle.** The rivalries are (1,2), (2,3), (3,1). Which one is the first impossible?

<details class="answer">
<summary>Show answer</summary>

The third. After (1,2) and (2,3), players 1 and 3 are forced onto the same side, but the third rivalry asks them to differ.

</details>

**3. Same-kind statements.** What is `flip[rb]` after joining two separate groups with the statement `(a, b, 0)` when `sa = 1` and `sb = 0`?

<details class="answer">
<summary>Show answer</summary>

`flip[rb] = sa ^ sb ^ t = 1 ^ 0 ^ 0 = 1`. Then `b` has side `sb ^ flip[rb] = 1` relative to `ra`, equal to the side `sa = 1` of `a`, which is what "same kind" needs.

</details>

**4. Counting.** There are 6 islanders and the consistent statements (1,2,1) and (3,4,1). How many assignments fit?

<details class="answer">
<summary>Show answer</summary>

16. The groups are {1,2}, {3,4}, {5} and {6}, so `2^4 = 16`.

</details>

**5. The doubled-nodes trick.** In the doubled-node version, which test shows a contradiction?

<details class="answer">
<summary>Show answer</summary>

`find(a) == find(a')`: node `a` (side A) and node `a'` (side B) have been united, so `a` would have to be on both sides at once.

</details>

**6. Spot the bug.** A student writes `find` with compression but forgets to update `flip`. Rivalries (1,2), (2,3) are added and then `separate(1, 3)` is asked. What can happen?

<details class="answer">
<summary>Show answer</summary>

After compression `parent[3]` points to the root but `flip[3]` still holds the old bit relative to its previous parent. The side of 3 is computed wrongly, so a consistent rivalry may be reported as impossible or an impossible one accepted. `flip` must be rewritten whenever the parent changes.

</details>

### Variants and extensions

- **Printing a split.** After all rivalries, call `find` for every player and print `side`. The root's side is 0, and the two sides are the same up to renaming.
- **More relations.** "Different from `a`" for three classes and "differs by `d` modulo `k`" are handled by the weighted union-find with values modulo `k` ([[DS-06.06]]).
- **Offline check.** For a fixed graph, a BFS or DFS two-colouring does the same job ([[GR-02]]). The union-find wins when edges arrive over time and the answer is needed after each.
- **Pairs of groups.** "Enemies of enemies are friends" puzzles use the same bit with `t = 1` for enmity.
- **With deletions.** Combine with the reverse-time method of [[DS-06.04]] to find the last moment a graph is bipartite when edges are removed.
- **Parity of path length.** The flip bit is the parity of the length of any path to the root, so it also answers "is the distance between `a` and `b` odd or even in the spanning forest?".

### What to practise next

- Go on to [[DS-06.06]], where the bit becomes a full number: the difference between two values.
- Solve the rivalry problem again with the doubled-node version and compare the code.
- Add a counter for the number of players on each side of a group, to answer "how many players are on the smaller team?".

### Quick recap

- Keep for every item one bit: the same side as the parent (0) or the opposite side (1).
- The side relative to the root is the XOR of the bits on the path; `find` compresses and keeps the bits relative to the root.
- Joining two groups with relation `t` sets `flip[rb] = sa ^ sb ^ t`.
- Two items already in one group give a contradiction when `sa ^ sb != t`: an odd cycle.
- With no contradiction, the number of valid labellings is `2^g` for `g` groups.
- The doubled-node trick does the same with an ordinary union-find on `2n` nodes.
