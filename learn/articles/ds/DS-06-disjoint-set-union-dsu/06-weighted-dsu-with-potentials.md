---
id: DS-06.06
title: "Weighted DSU with potentials"
level: L4
hard: false
prereqs: [DS-06.05]
cues: ["weighted DSU with potentials", "weighted union find", "potential", "potentials", "difference to the root", "offset to the root", "relative value", "difference constraints equalities", "height differences", "known gap between two items", "contradicting fact", "consistency of equations", "x_b minus x_a equals d", "cube stacking", "stack of boxes", "how many below", "distance in a chain", "values modulo k", "group of offsets", "path compression with weights"]
---

> [!story] The mountain guide's notebook
> A mountain guide meets walkers who each know a little about each other: "Berta is 5 metres higher than Aino", "Carl is 2 metres lower than Berta". Nobody knows the height of anyone above sea level. The guide keeps a card for each walker: "my boss is X, and I am d metres higher than X". Following the cards up to the head of the group gives, for any walker, the height above the head. To learn how much higher Carl is than Aino, the guide finds the head for both and subtracts their heights above it. A new fact that connects two groups is easy: the guide only needs to write one new card, for one head. A fact inside one group is a check, not news.

The parity union-find of [[DS-06.05]] stored one bit per item: same side or opposite side. This section stores a **number** instead: the difference between the item's value and its parent's value. With it the union-find answers questions about differences between unknown values: "how much larger is `b` than `a`?", and detects facts that contradict what is known.

### The picture: heights above the head of the group

> [!picture] A number on every link to the boss
> Each item stores its gap to its parent. After `find`, the gap is to the root.
>
> | In the notebook | In the program |
> |---|---|
> | the card "I am d higher than my boss" | `pot[x] = value(x) - value(parent[x])` |
> | the head of the group, who is the reference | the root, with `pot = 0` |
> | the height of a walker above the head | `pot[x]` after `find(x)` |
> | how much higher Carl is than Aino | `pot[c] - pot[a]`, both relative to the same head |
> | a new fact between two walkers of one group | a check: `pot[b] - pot[a] == d` |
> | a new fact between two groups | one new card: the head of one group gets a gap to the other head |
> | walkers in different groups | no known difference: the answer is "unknown" |

![A tree with root hiker one. Each city is labelled with its height above the root: hiker two is five above, hiker three is four above, hiker four is zero above.](img/weighted.svg)

The trace feeds five facts about four hikers. Facts 1 to 3 build one tree. Fact 4 repeats what the tree already implies, and fact 5 contradicts it.

{{trace: DS-06/weighted.trace.md}}

### The idea in plain words

**The data.** Keep `parent[x]` and `pot[x]`. The invariant is `pot[x] = value(x) - value(parent[x])`, where the values are unknown but their differences are not. The root has `pot = 0`.

**find with compression.** Climb to the root. On the way back, add the parent's gap to the root into the item's own gap, and set the item's parent to the root. The new `pot[x]` is `value(x) - value(root)`:

    pot[x] = pot[x] + pot[p]   (where p was x's parent, and pot[p] is already relative to the root)

**A query.** For items `a` and `b`, call `find` on both. If the roots differ, the difference is unknown. If they are equal, `value(b) - value(a) = pot[b] - pot[a]`, because both are measured from the same root and the root's value cancels.

**A new fact** `value(b) - value(a) = d`. Find the roots.
- If the roots are equal, the fact is a **check**: it is consistent when `pot[b] - pot[a] == d`. A mismatch is a contradiction. The structure does not change.
- If the roots differ, join the groups. Let `gap = value(rb) - value(ra)`. Since `value(b) = value(rb) + pot[b]` and `value(a) = value(ra) + pot[a]`, the fact gives `value(rb) + pot[b] - value(ra) - pot[a] = d`, so `gap = d + pot[a] - pot[b]`. Hang `rb` under `ra` with `pot[rb] = gap`. If you prefer to hang `ra` under `rb` (the larger one stays the root), set `pot[ra] = -gap`.

**The group behind it.** In the parity structure the values were bits and the combination was XOR. Here the values are integers and the combination is addition. The same code works for any set of values that can be added and subtracted (an Abelian group): XOR, sums, and sums modulo `k`. With the sums modulo `k`, store the gaps modulo `k` and reduce after each addition.

**Another view: distance in a stack.** In the cube-stack problem below, a cube's `pot` is the number of cubes below it. The root is the cube at the bottom of its stack. Moving a whole stack onto another stack hangs the bottom cube of the first stack under the second stack's root, with `pot` equal to the size of the second stack.

**Overflow.** Gaps add up along paths: `n` facts of size `10^9` give `10^14`. Use `long long`.

**Equalities, not inequalities.** This structure handles exact differences (`value(b) - value(a) = d`). Inequalities such as `value(b) - value(a) ≤ d` are a shortest-path problem ([[GR-04.03]]).

### A tiny example by hand

Three walkers, no known heights.

1. **Fact: Berta (2) is 5 higher than Aino (1).** Roots are 1 and 2: different groups. `gap = d + pot[a] - pot[b] = 5 + 0 - 0 = 5`. Hang 2 under 1 with `pot[2] = 5`.
2. **Fact: Carl (3) is 2 lower than Berta (2).** `find(2)` gives root 1 with `pot[2] = 5`. `find(3)` gives root 3 with `pot[3] = 0`. `gap = d + pot[a] - pot[b] = -2 + 5 - 0 = 3`. Root 3 is 3 higher than root 1. Hang 3 under 1 with `pot[3] = 3`.
3. **Query: how much higher is Carl than Aino?** Both in the group of root 1. `pot[3] - pot[1] = 3 - 0 = 3`. Check: Carl = Berta - 2 = (Aino + 5) - 2 = Aino + 3. ✓.
4. **Fact: Carl is 3 higher than Aino.** Same group: a check. `pot[3] - pot[1] = 3`, matches. Accepted, nothing changes.
5. **Fact: Carl is 4 higher than Aino.** Check: 3 is not 4. **Contradiction.** Refuse it.

**Cube stacks.** Cubes 1, 2, 3, each alone. "Move the stack of 1 onto the stack of 2": root 1 hangs under root 2 with `pot[1] = size of the stack of 2 = 1`. Cube 1 has one cube below it. "Move the stack of 2 onto the stack of 3": root 2 hangs under root 3 with `pot[2] = size of the stack of 3 = 1`. Now cube 2 has one below it, and cube 1 has `pot[1] + pot[2] = 2` below it after `find`.

### The precise version

The weighted structure. `find` adds the parent's gap on the way back; `relate` records a fact and returns whether it fits:

{{code: DS-06/snippets.cpp region=weighted}}

Rules to remember:

1. `pot[x]` **means** `value(x) - value(parent[x])`. Fix the direction once and keep it.
2. **After** `find(x)`, `pot[x]` **is relative to the root.** Read it only after a `find`.
3. **A query is** `pot[b] - pot[a]` **when the roots agree,** and "unknown" otherwise.
4. **When joining,** `gap = d + pot[a] - pot[b]`. The sign of the gap depends on which root hangs under which.
5. **A fact inside a group is a check.** Compare, and leave the structure alone.
6. **Use** `long long` **for gaps.**

### Why it works

**In one breath.** Along any path to the root the gaps add up to the difference between the item and the root, so the difference between two items in one group is the difference of their gaps to the root; the root's own value cancels.

**The invariant.** For every item `x` in a group with root `r`, summing `pot` along the path from `x` to `r` gives `value(x) - value(r)`, in every assignment of values that fits all the facts accepted so far. At the start every group is one item with an empty path. A link `parent[rb] = ra` with `pot[rb] = gap` keeps the invariant: an item `y` below `rb` now reaches `ra` through `rb`, and its sum becomes `(value(y) - value(rb)) + (value(rb) - value(ra)) = value(y) - value(ra)`.

**Compression keeps the invariant.** Let `p` be the parent of `x`. After the recursive call, `pot[p] = value(p) - value(root)`. Then `pot[x] + pot[p] = value(x) - value(p) + value(p) - value(root) = value(x) - value(root)`. Pointing `x` at the root with this gap leaves the sum along `x`'s path the same.

**Contradictions.** If `a` and `b` are in the same group, the invariant says `value(b) - value(a) = pot[b] - pot[a]` in every assignment that fits. A new fact `value(b) - value(a) = d` is then consistent exactly when `d = pot[b] - pot[a]`. If `d` is different, no assignment fits both the old facts and the new one.

**The merge formula.** Writing `value(a) = value(ra) + pot[a]` and `value(b) = value(rb) + pot[b]`, the fact becomes `value(rb) - value(ra) = d + pot[a] - pot[b]`. This is the gap to store for the root that becomes a child.

**Check on the tiny examples.** The notebook run gives 3 for Carl and Aino, and the check by hand agrees. The cube run gives `pot` sums of 2 for the top cube of three, the number of cubes below it. The stress tests compare both programs with plain ones: one walks the accepted facts as a graph, the other keeps explicit stacks, on a thousand random inputs each.

### What it costs

The same as the ordinary structure: nearly constant on average with union by size and compression. Memory: one `long long` extra per item. The recursive `find` goes as deep as the tree, at most `log2 n` with union by size, so recursion is safe here.

### Example problem E1: known height gaps

> **Problem.** There are `n` hikers whose heights are unknown. You process `q` operations in order.
> - `1 a b d`: a new fact, "hiker `b` is `d` taller than hiker `a`" (the height of `b` minus the height of `a` is `d`; `d` may be negative). If the fact fits what is known, or if it adds new knowledge, print `YES` and keep it. If it contradicts the known facts, print `NO` and ignore it.
> - `2 a b`: print the height of `b` minus the height of `a` if the facts determine it, otherwise `?`.
>
> Limits: `1 ≤ n, q ≤ 2 * 10^5`, `-10^9 ≤ d ≤ 10^9`.
>
> Example: `n = 3` with the operations `1 1 2 3`, `1 2 3 4`, `2 1 3`, `1 1 3 7`, `1 1 3 8` prints `YES`, `YES`, `7`, `YES`, `NO`. The two facts give 3 + 4 = 7 for hikers 1 and 3. A fact that says 7 is consistent, and a fact that says 8 is not.

**Plan.**
1. **Weighted union-find** with `pot[x]` as described.
2. **Type 1:** `addFact(a, b, d)`; print `YES` or `NO`.
3. **Type 2:** `query(a, b, d)`; print `d` or `?`.

{{code: DS-06/heights.teach.cpp region=solve}}

A refused fact leaves everything unchanged, so later facts are judged against the earlier accepted ones only. The gaps can reach `2 * 10^14`, so everything is `long long`.

The program was compared with a plain one that keeps the list of accepted facts and finds the gap by a graph search for every operation. The random inputs have 1 to 6 hikers and up to 10 operations, with gaps from −3 to 3 or of size `10^9`. The hand-made inputs include one hiker asking about itself (answer 0) and the fact "hiker 1 is 0 taller than hiker 1" (`YES`), the fact "hiker 1 is 5 taller than hiker 1" (`NO`), one fact with both queries (`5` and `-5`), the example above, two facts of −`10^9` with queries for the sum in both directions (−`2 * 10^9` and `2 * 10^9`), two separate pairs with an unknown query and then a joining fact (`7` and `-7`), and a fact repeated, reversed and contradicted.

**Cost.** `O((n + q) log n)`.

**Contest version.**

{{code: DS-06/heights.contest.cpp region=snippet}}

### Example problem E2: cube stacks

> **Problem.** There are `n` cubes numbered 1 to `n`, each in a stack of its own. You process `q` operations.
> - `M x y`: lift the whole stack that contains cube `x` and put it on top of the stack that contains cube `y`. If they are the same stack, do nothing.
> - `C x`: print the number of cubes below cube `x` in its stack.
>
> Limits: `1 ≤ n, q ≤ 2 * 10^5`.
>
> Example: `n = 4` with `M 1 2`, `M 3 4`, `M 2 4`, `C 1`, `C 3`, `C 4` prints 3, 1, 0. After the first two moves the stacks are (2, 1) and (4, 3), written from the bottom. After `M 2 4` the stack of 2 goes on the stack of 4, giving (4, 3, 2, 1).

**Plan.**
1. **Weighted union-find** where the root of a tree is the cube at the bottom of its stack, and `below[x]` is the gap: how many cubes are below `x` counting from its parent.
2. `M x y`: find the roots `rx`, `ry`. If different, hang `rx` under `ry` with `below[rx] = size[ry]`, because the bottom cube of the moved stack rests on all of `ry`'s stack. Add the sizes.
3. `C x`: call `find(x)`, then print `below[x]`.

{{code: DS-06/cubes.teach.cpp region=solve}}

The direction of the link is fixed by the problem (the moved stack goes on top), not by the sizes, so this version does not use union by size. Compression alone keeps the cost at `O(log n)` amortised.

The program was compared with a plain one that keeps every stack as a list. The random inputs have 1 to 7 cubes and up to 12 operations. The hand-made inputs include one cube with one query (answer 0), two cubes with one move (answers 1 and 0), a chain of two moves (answers 2, 1, 0), moves inside one stack that must be ignored, the four-cube example, a stack built from the top down by moves 4 onto 3, 3 onto 2 and 2 onto 1 (answers 3 and 0), and a move of a cube onto itself.

**Cost.** `O((n + q) log n)` amortised.

**Contest version.**

{{code: DS-06/cubes.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the notebook stops helping
> The notebook explains the gaps. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the guide knows the heights | nobody knows the real heights. Only differences are stored, and the root's height is free: any shift of all values in a group fits the facts |
> | every pair has a difference | only pairs in the same group. Different groups answer "unknown" |
> | a new fact within a group is news | it is only a check, which passes or fails. It cannot change the stored gaps |
> | gaps only add | true for sums. For ratios you multiply (and divide) with fractions or modular inverses; for XOR the same bit trick as before |
> | the gap is stable | after compression it is relative to the root, which may change when groups are joined. Always read it after `find` |
> | inequalities fit | no. "At least 3 higher" is a constraint with a range of values, not an exact gap. See [[GR-04.03]] |

### Mistakes and misconceptions

> [!watch] Reading `pot[x]` without calling `find`
> Before `find(x)`, `pot[x]` is the gap to the parent, not to the root. Call `find` on both items first, then subtract.

> [!watch] A sign error in the merge formula
> The gap is `d + pot[a] - pot[b]` for `value(rb) - value(ra)`. If the other root hangs under the first, the stored value is the negative. Test with a two-item example by hand.

> [!watch] Compressing without adding the parent's gap
> Setting `parent[x] = root` without `pot[x] += pot[p]` makes the gap point to the wrong place. Add the gap after the recursive call returns, and before changing the parent.

> [!watch] Checking a fact between two groups as if it were a check
> A fact between two separate groups is never a contradiction. It joins them. Only facts inside one group can fail.

> [!watch] Using `int` for the gaps
> A gap of `10^9` is fine, but sums along a path reach `10^14`. Use `long long`.

> [!watch] Changing something before the test
> The fact "b is 5 above a" contradicts what is known and shall be ignored. But you have already changed `pot[b]`, and all later answers are wrong. First compare, and change only if the two are in different groups.

> [!watch] Giving back a difference with the wrong sign
> You store "height above the head". Then `value(b) − value(a) = pot[b] − pot[a]`. With the two swapped, every answer has the wrong sign, and tests with the difference 0 still pass. Check it with one fact: "b is 5 above a" must give +5 for the question (a, b).

### Check yourself

**1. Reading a gap.** After `find`, `pot[a] = 2` and `pot[b] = 7` with a common root. What is `value(b) - value(a)`?

<details class="answer">
<summary>Show answer</summary>

`7 - 2 = 5`. Both gaps are measured from the same root, and the root's value cancels.

</details>

**2. A chain of facts.** Hiker 2 is 5 taller than hiker 1, and hiker 3 is 2 shorter than hiker 2. How much taller is hiker 3 than hiker 1?

<details class="answer">
<summary>Show answer</summary>

3. Hiker 3 is `5 - 2 = 3` above hiker 1.

</details>

**3. A contradiction.** The facts say hiker 2 is 3 taller than hiker 1, and later that hiker 2 is 4 taller than hiker 1. What happens to the second?

<details class="answer">
<summary>Show answer</summary>

The two hikers are in one group, so it is a check: the known gap is 3, not 4. It is a contradiction, the program prints `NO`, and the fact is ignored.

</details>

**4. Cubes by hand.** Three cubes, `M 1 2`, `M 2 3`. How many cubes are below cube 1, and below cube 2?

<details class="answer">
<summary>Show answer</summary>

2 and 1. After the first move the stack is (2, 1) from the bottom. After the second, the stack of 2 goes on 3: (3, 2, 1). Cube 1 has cubes 3 and 2 below it, and cube 2 has cube 3 below it.

</details>

**5. The merge formula.** Root `ra` has `pot[a] = 4`, root `rb` has `pot[b] = 1`, and the fact is `value(b) - value(a) = 10`. What is `value(rb) - value(ra)`?

<details class="answer">
<summary>Show answer</summary>

`d + pot[a] - pot[b] = 10 + 4 - 1 = 13`. Check: `value(a) = value(ra) + 4` and `value(b) = value(rb) + 1`, so `value(rb) + 1 - value(ra) - 4 = 10` gives `value(rb) - value(ra) = 13`.

</details>

**6. Spot the bug.** A student writes `find` as `parent[x] = find(parent[x]); pot[x] += pot[parent[x]];`. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

The parent has already been replaced by the root when the second statement runs, so the code adds the gap of the root (which is 0) instead of the gap of the old parent. The gap of `x` is never corrected. Save the old parent first, or add the gap before changing the parent.

</details>

### Variants and extensions

- **Ratios.** For "`b` is `r` times `a`" facts, keep the multiplicative gap and multiply along the path. With integers, use fractions or modular inverses.
- **Values modulo** `k`. Keep gaps modulo `k`. With `k = 2` this is the parity structure of [[DS-06.05]].
- **XOR facts.** For "`a xor b = d`" statements, the gap combination is XOR, and the structure is the same.
- **Groups of items with offsets.** Cube stacks, "distance from the head of a queue", and conveyor belts all keep a count per link.
- **Minimum along the path.** For the smallest weight on the path to the root, keep a running minimum instead of a sum, with care: compression changes it.
- **Equations in several unknowns.** Facts that involve more than two unknowns need linear algebra, such as Gaussian elimination, and not a union-find.

### What to practise next

- Go on to [[DS-06.07]] for a closer look at the cost of the whole structure.
- Redo the parity problem of [[DS-06.05]] with the weighted structure and `k = 2`.
- Write the cube-stack problem again with `C x` asking for the number of cubes *above* `x`.

### Quick recap

- Store for every item the difference between its value and its parent's value; after `find`, the difference to the root.
- A query is the difference of two gaps in one group, or "unknown" across groups.
- A new fact across groups hangs one root under the other with `gap = d + pot[a] - pot[b]`; inside a group it is only a check.
- Compression adds the parent's gap before redirecting to the root.
- The same code works for sums, XOR and values modulo `k`.
- Use `long long`, and read gaps only after `find`.
