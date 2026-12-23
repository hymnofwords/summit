---
id: DS-06.03
title: "Extra data per set (size, min, max, sum)"
level: L4
hard: false
prereqs: [DS-06.02]
cues: ["extra data per set", "data at the root", "size of a set", "sum of a set", "minimum of a set", "maximum of a set", "aggregate per component", "merge rule", "combine two records", "associative merge", "xor of a set", "gcd of a set", "number of components", "largest group so far", "group total exceeds a limit", "contiguous labels", "max minus min plus one equals size", "decomposable aggregate", "what cannot be kept at the root", "median of a set"]
---

> [!story] The treasurer's notebook
> Every club in a town keeps a single notebook, held by its president. The notebook says how many members the club has, how much money they have saved in total, who has saved the least and who has saved the most. When two clubs merge, the two presidents sit down and combine their notebooks into one: members add up, money adds up, the smaller minimum wins, the larger maximum wins. Nobody else in either club updates anything. To learn about Mehmet's club, you find its president and read the notebook.

Most problems with a union-find do not stop at "are these two together?". They ask for the **size** of a group, its total, its smallest or largest member, or whether the group meets some test. The answer is the same each time: keep a small record **at the root** and combine two records when two roots are joined.

### The picture: one notebook per set

> [!picture] The notebook at the president's desk
> Only the root keeps a record, and a merge combines two records.
>
> | In the club | In the program |
> |---|---|
> | the president of a club | the root of a tree |
> | the notebook on the president's desk | arrays indexed by the root: `size[r]`, `sum[r]`, `lo[r]`, `hi[r]` |
> | the members | the other items of the tree; their own entries are never read |
> | looking up Mehmet's club | `r = find(mehmet)`, then read `sum[r]` |
> | merging two notebooks | the lines added to `unite` after the two roots are linked |
> | the combined rule for each line | **merge rule**: add for sizes and sums, `min` for the smallest, `max` for the largest |

![Two root records on the left, each with size, sum, smallest and largest value. Arrows join them into one record on the right: the sizes and sums are added, the smallest takes the smaller minimum and the largest takes the larger maximum.](img/data.svg)

The trace joins five cities that carry the values 4, 7, 1, 9 and 3. After each join it prints the record of the new root.

{{trace: DS-06/data.trace.md}}

### The idea in plain words

**Where the data lives.** Next to `parent` and `size`, add one array per quantity: `sum[]`, `lo[]`, `hi[]`. At the start, the record of item `x` describes the one-item set `{x}`: `sum[x]` is the value of `x`, and so are `lo[x]` and `hi[x]`.

**What** `unite` **does.** After finding the two roots and deciding which one stays, add one line per quantity that merges the child's record into the root's record:
- size: `size[a] += size[b]`
- sum: `sum[a] += sum[b]`
- smallest: `lo[a] = min(lo[a], lo[b])`
- largest: `hi[a] = max(hi[a], hi[b])`

**What a query does.** For a question about the group of `x`, compute `r = find(x)` and read the record at `r`.

**Which data fit.** A quantity can be kept this way when the record of a union can be computed from the two records alone. This is true for:
- sizes and counts (add),
- sums and products modulo a number (add, multiply),
- minimum and maximum (`min`, `max`),
- bitwise `xor`, `and`, `or`, and `gcd`,
- the count of items with some property (add the counts),
- a flag such as "this set contains a marked item" (`or`).

**Which data do not fit.** The median, the mode and the number of distinct values cannot be found from the two records alone. They need a different structure, such as a merge of sorted lists or sets, joined small-into-large ([[DS-14]]).

**Global values.** Some problems ask about the whole collection: the number of groups, the largest group so far, whether any group has passed a limit. Keep one more variable and update it inside `unite`. The number of groups drops by one for each successful join. "Largest so far" is safe to keep because sets only grow.

**A derived test.** A group of labels `1..n` is a block of consecutive numbers exactly when `max - min + 1 == size`. Three small facts at the root give a test that would otherwise need a scan of the group.

**Keep the record correct after compression.** Compression changes parents only. It never touches the records, so nothing has to be updated when a path is flattened.

### A tiny example by hand

Five items with values 4, 7, 1, 9, 3.

1. **Start.** Each item is its own set: `size = 1`, `sum = value`, `lo = hi = value`.
2. **unite(1, 2).** Roots 1 and 2 have size 1 each: tie, so item 2 goes under item 1. Item 1 gets `size 2`, `sum 11`, `lo 4`, `hi 7`.
3. **unite(3, 4).** Item 3 gets `size 2`, `sum 10`, `lo 1`, `hi 9`.
4. **unite(2, 3).** Find gives roots 1 and 3, both of size 2: tie, so root 3 goes under root 1. The record of root 1 becomes `size 4`, `sum 21`, `lo 1`, `hi 9`.
5. **Query for item 4.** `find(4)` climbs 4 → 3 → 1. The record at 1 says the group has 4 items and a total of 21.

**The consecutive test.** Labels 2, 3, 4 joined: `lo = 2`, `hi = 4`, `size = 3`, and `4 - 2 + 1 = 3`, so the labels are consecutive. Labels 2, 4 joined: `4 - 2 + 1 = 3` but `size = 2`, so there is a gap.

### The precise version

The structure with all four quantities. The merge step is the only new code:

{{code: DS-06/snippets.cpp region=dsu-data}}

Rules to remember:

1. **Initialise each record from the item's own value.** A set of one item has size 1, and its minimum and maximum are that item's value.
2. **Read records only at roots.** After `find`, use `sum[r]`, not `sum[x]`.
3. **Merge into the root that stays,** and only after both roots have been found.
4. **The merge must use only the two records.** If you need to look inside the sets, the data does not fit.
5. **Use** `long long` **for sums.** Sizes up to `2 * 10^5` of values up to `10^9` reach `2 * 10^14`.
6. **Update global values inside** `unite`, and only when the join really happened.

### Why it works

**In one breath.** The record at every root always describes exactly the items of its tree, because it starts correct for one item and the merge step builds the record of the union from the records of the two parts.

**The invariant.** For every root `r`, `sum[r]` equals the sum of the values of all items of the tree of `r`, and likewise for `size`, `lo` and `hi`. At the start every tree has one item, and the record of that item is its own value. A `unite` joins two trees with roots `a` and `b` into one tree with root `a`. The new tree contains the items of both trees and no others. The new `sum[a] = sum[a] + sum[b]` is the sum over both trees. The new `lo[a] = min(lo[a], lo[b])` is the smallest value over both trees, and the same for `hi` and `size`. So the invariant holds after the unite. A `find` with compression changes only parents, so the sets of items and the records do not change.

**Why only the root.** The record of a non-root is out of date the moment its tree is hung under another. We never read it, and we never update it, so no work is wasted on it.

**The consecutive test.** A set of `size` distinct integers with smallest value `lo` and largest value `hi` lies inside the range `lo..hi`, which holds `hi - lo + 1` integers. The set is the whole range exactly when `size = hi - lo + 1`.

**Check on the tiny examples.** The record of root 1 after the three joins is `(4, 21, 1, 9)`, the same as the sum, the minimum and the maximum of 4, 7, 1, 9 computed directly. The stress tests compare the budget and the consecutive-group programs with plain ones that relabel whole groups, on a thousand random inputs each.

### What it costs

Each `unite` does one `find` per side and a constant number of extra operations on the records, so the cost is the same as without data: nearly constant on average. Memory grows by one array per quantity. For `n = 10^6` and four extra `long long` arrays that is about 32 MB, so keep only what the problem needs.

### Example problem E1: the budget burst

> **Problem.** There are `n` people, each with a cost `c_i` (at most `B`). The people are linked into teams by `m` links `a b`, applied in order: each link merges the team of `a` with the team of `b`. A team is over budget when the total cost of its members is greater than `B`. Print the number of the first link after which some team is over budget, or 0 if that never happens.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`, `1 ≤ B ≤ 10^14`, `0 ≤ c_i ≤ B`.
>
> Example: `n = 5`, `B = 10`, costs 4, 4, 4, 3, 5 and links (1,2), (3,4), (2,3) give 3. After link 1 the team {1,2} costs 8, after link 2 the team {3,4} costs 7, and after link 3 the team {1,2,3,4} costs 15 > 10.

**Plan.**
1. **Union-find** with `total[root]` starting at the person's cost.
2. **For each link:** merge the two roots and add the totals. The merge returns the total of the resulting team.
3. **If that total exceeds** `B` and no answer has been recorded, record the link number.
4. **Print** the recorded number, or 0.

{{code: DS-06/budget.teach.cpp region=solve}}

Only the merged team can newly go over budget, so checking the total after each link is enough: no other team changed. A link between two people of the same team leaves the total alone and cannot change the answer.

The program was compared with a plain one that recomputes the total of every team after every link by relabelling. The random inputs have up to 7 people, up to 8 links, and either small costs with `B` between 3 and 11 or costs near `10^9` with `B = 10^9`. The hand-made inputs include one person with no link (answer 0), one person with two self-links (0), two people whose total equals `B` exactly (0, because the limit is "greater than"), two people whose total is one above `B` (answer 1), three people of cost 4 with `B = 10` (answer 2), three people of cost `10^9` with `B = 10^9` (answer 1, and the sum needs `long long`), four people of cost 2 with `B = 7` (answer 3), and two links between the same two people.

**Cost.** `O(m log n)` in the worst case, nearly `O(m)` with compression.

**Contest version.**

{{code: DS-06/budget.contest.cpp region=snippet}}

### Example problem E2: contiguous groups

> **Problem.** There are `n` people labelled 1 to `n`. First `m` links `a b` merge groups. Then `q` queries `x` arrive. For each query print `YES` if the labels in the group of `x` are consecutive numbers (for example 4, 5, 6, with no gaps), and `NO` otherwise.
>
> Limits: `1 ≤ n, m, q ≤ 2 * 10^5`.
>
> Example: `n = 5`, links (1,3) and (4,5), queries 1, 2, 4 give `NO`, `YES`, `YES`. The group of 1 is {1, 3}, which misses 2. The group of 2 is {2} alone. The group of 4 is {4, 5}.

**Plan.**
1. **Record at each root:** `size`, `low` (smallest label) and `high` (largest label). A one-person group has `low = high =` its own label.
2. **Merge rule:** add the sizes, take the smaller `low` and the larger `high`.
3. **Query** `x`: find the root `r`. Print `YES` if `high[r] - low[r] + 1 == size[r]`.

{{code: DS-06/contiguous.teach.cpp region=solve}}

Because the labels in a group are all different, a group of `size` labels fills the range `low..high` completely exactly when the range has `size` numbers.

The program was compared with a plain one that lists the members of the group and checks the gaps. The random inputs have up to 8 people, up to 6 links and up to 5 queries, with half of the links joining neighbouring labels. The hand-made inputs include one person alone (`YES`), the link (1,3) with queries 1, 2, 3 (`NO`, `YES`, `NO`), a chain 1-2-3 (all `YES`), two interleaved pairs {1,3} and {2,4} (all four `NO`), a chain 2-3-4-5 with all five queries (all `YES`), a repeated link (1,2), and the links (1,5) and (2,4) with queries for every label (`NO`, `NO`, `YES`, `NO`, `NO`).

**Cost.** `O((m + q) log n)`.

**Contest version.**

{{code: DS-06/contiguous.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the notebook stops helping
> The notebook explains what goes at the root. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the president's notebook is always right | only until another merge. A copy of a record taken earlier is stale after the next `unite` |
> | anything can go in the notebook | only data whose merge needs only the two records. A median or a mode cannot be merged this way |
> | the members know nothing | they know their own value, but the structure never reads it after the first merge. Changing an item's value later is not supported |
> | clubs only merge | a person cannot leave. Removing an item from a set needs another idea, such as the reverse-time trick in [[DS-06.04]] |
> | the notebook costs nothing | every extra array costs memory and a line of code in `unite`. Keep only what is needed |
> | the president is the best person | the root is chosen by the size rule, not by any property of the person. Keep "the best person" as data if you need it |

### Mistakes and misconceptions

> [!watch] Reading the record of a non-root
> `sum[x]` is only meaningful when `x` is a root. After a `unite` the old root's numbers are never updated. Always read `sum[find(x)]`.

> [!watch] Merging before finding the roots
> `sum[a] += sum[b]` for items `a` and `b` that are not roots adds stale values. Find the roots first, check they differ, then merge.

> [!watch] Merging the same set with itself
> If `find(a) == find(b)`, joining must do nothing. Adding `sum[a] += sum[a]` doubles the sum and the answer is wrong.

> [!watch] Checking the budget before the merge
> The total that matters is the total of the **merged** team. Compare it after the merge, not the totals of the two parts before it.

> [!watch] Overflow in the sum
> `2 * 10^5` items of value `10^9` have a total of `2 * 10^14`. A 32-bit `int` overflows long before that. Use `long long` for every sum.

> [!watch] Using "largest group so far" with removals
> The trick works because sets only grow. If a problem lets items leave or links be undone, the stored maximum can be too large, and you need another method.

> [!watch] A record that cannot be merged
> You want the **median** of each group and store it at the root. From the medians 3 and 10 of two groups nobody can compute the median of both. Sum, size, minimum and maximum can be merged. For others, store more, for example a sorted structure, and pour the smaller one into the larger one.

### Check yourself

**1. Average.** What do you store at each root to answer "what is the average value of the group of `x`?"

<details class="answer">
<summary>Show answer</summary>

The sum and the size. The average is `sum[r] / size[r]`. The average itself cannot be merged from two averages without the sizes, but the sum and the size can.

</details>

**2. Why not everywhere?** Why do we keep the data only at the root and not at every item?

<details class="answer">
<summary>Show answer</summary>

Updating every item of a set on every merge would cost the size of the set each time, and the total would be quadratic in the worst case. Keeping the record at the root costs a constant amount per merge.

</details>

**3. A hand run.** Values 4, 7, 1, 9, 3 on items 1 to 5. After `unite(1,2)`, `unite(3,4)` and `unite(2,3)`, what is the record of the group of item 4?

<details class="answer">
<summary>Show answer</summary>

Size 4, sum `4 + 7 + 1 + 9 = 21`, smallest 1, largest 9.

</details>

**4. A median.** Can you keep the median of each group at the root with a merge rule on two medians?

<details class="answer">
<summary>Show answer</summary>

No. The median of the union cannot be found from the two medians alone. It depends on all the values. A median needs a structure that keeps the values, such as two sorted lists or a balanced tree merged small into large.

</details>

**5. Consecutive.** The group {3, 4, 6} has size 3, `low = 3`, `high = 6`. Is it a block of consecutive labels?

<details class="answer">
<summary>Show answer</summary>

No. `high - low + 1 = 4`, which is more than the size 3, so one label (5) is missing.

</details>

**6. Spot the bug.** A student writes `unite(a, b)` as: find the roots `ra`, `rb`; hang `rb` under `ra`; then `sum[a] += sum[b]` (using the original items). What goes wrong?

<details class="answer">
<summary>Show answer</summary>

The totals are added to and read from the items `a` and `b`, which may not be roots. The root record `sum[ra]` is never updated, so later queries read a total that is too small. The merge must use `sum[ra] += sum[rb]`.

</details>

### Variants and extensions

- **Number of groups.** Keep a counter that starts at `n` and drops by one for every `unite` that joins two different groups.
- **Largest group.** Keep `best = max(best, size[a])` inside `unite`. This is valid because sets only grow.
- **Bitwise data.** Keep the `xor`, `and` or `or` of the values. The merge rule is the same operator.
- **Gcd of a group.** Keep `g[a] = gcd(g[a], g[b])`, as in the problems of [[NT-01]].
- **A flag.** Keep "contains a special item" with `or`, and answer "can this person reach a special item?".
- **Counting pairs.** When two groups of sizes `s` and `t` merge, `s * t` new pairs become connected. Add it to a running total.
- **Merging sets of values.** For data that cannot be summarised, keep a `set` per root and merge the smaller set into the larger ([[DS-14]]).

### What to practise next

- Go on to [[DS-06.04]], where the same structure answers questions about deletions by running time backwards.
- Add a field that counts the items with a marked property, and use it to answer "how many marked items are in the group of `x`?".
- Prove to yourself that `max - min + 1 == size` is both necessary and sufficient for distinct labels.

### Quick recap

- Keep a small record per root: size, sum, minimum, maximum, or any data that two records can merge.
- `unite` finds both roots, links them, and combines the two records into the root that stays.
- A query is `find` followed by a read at the root.
- Compression changes parents only, so the records stay correct.
- Medians, modes and distinct counts do not fit; they need sets merged small into large.
- The test `high - low + 1 == size` finds groups of consecutive labels from three numbers.
