## The 60-second version

A disjoint set union (union-find) keeps a collection of groups and answers two questions in almost constant time: are these two items in the same group, and merge these two groups. It stores one tree per group in a single `parent` array, and the root of a tree names the group.

- `find(x)` climbs to the root. Path compression (or path halving) points every item on the way at the root, so later climbs are short ([[DS-06.01]]).
- `unite(a, b)` hangs the root of the smaller tree under the root of the larger one and adds the sizes. Together with compression, the cost per operation is nearly constant ([[DS-06.02]], [[DS-06.07]]).
- A small record at each root (size, sum, smallest, largest, count of marked items) is merged inside `unite`; a query is `find` and then a read at the root ([[DS-06.03]]).
- The structure cannot delete, but a list of events known in advance can be read backwards, so that removals become unites ([[DS-06.04]]).
- A bit per item (same side or opposite side as the parent) answers "is it still bipartite?" and same-or-different statements ([[DS-06.05]]).
- A number per item (the difference to the parent) answers "how much more is `b` than `a`?" and detects contradicting facts ([[DS-06.06]]).
- If a problem needs undo, drop compression, keep union by size, and record every change on a stack ([[DS-06.07]]).

## Use this when

**Items are joined into groups over time and the question is about who is together**, such as friends, roads, cables or accounts ([[DS-06.01]], [[DS-06.02]]).

**Each group has a total, a minimum, a count or a flag** that must be known after every merge ([[DS-06.03]]).

**Something is removed, flooded or burnt one step at a time**, and you may read the whole list first ([[DS-06.04]]).

**Pairs are marked as the same or as different**, as with rivals, opposite sides, knights and liars ([[DS-06.05]]).

**Facts give exact differences between unknown numbers**, as with heights, positions in a queue or stacks of boxes ([[DS-06.06]]).

**You need the cost of the structure, or an undo operation** ([[DS-06.07]]).

**Not this article:**
- Finding components of a fixed graph by traversal: [[GR-02]] and [[GR-03]].
- Choosing which edges to keep in a spanning tree: [[GR-05]].
- Merging sets of values small into large, divide and conquer over time, and link-cut trees: [[DS-14]] and [[DS-18]].
- Inequality constraints between unknowns: [[GR-04.03]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the problem.

1. **What is an item, and what is a group?** Write both in words. Items must be numbered so that an array can hold them ([[DS-06.01]]).
2. **Do groups only grow?** If something is removed, can you read all the events first and run time backwards ([[DS-06.04]])?
3. **What must a group remember?** Name each quantity and write its merge rule: add, `min`, `max`, `xor`, or a flag ([[DS-06.03]]).
4. **Is there a relation inside a group?** A same-or-different relation needs a bit per item. An exact difference needs a number per item ([[DS-06.05]], [[DS-06.06]]).
5. **What is the representative?** It can change at every `unite`, so never store it. Keep the data at the root and read it after a `find` ([[DS-06.03]]).
6. **How big is the input?** For `10^6` items use an iterative `find` and a fast reader ([[DS-06.07]]).
7. **What can the input hold?** Links from an item to itself, the same link twice, one item, and sums that overflow 32 bits ([[DS-06.02]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Start | `parent[x] = x` and `size[x] = 1` for every `x` |
| Find with halving | `while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; } return x;` |
| Find, recursive | `return parent[x] == x ? x : parent[x] = find(parent[x]);` |
| Unite by size | `a = find(a); b = find(b); if (a == b) return false; if (size[a] < size[b]) swap(a, b); parent[b] = a; size[a] += size[b];` |
| Data at the root | after the link: `sum[a] += sum[b]; lo[a] = min(lo[a], lo[b]); hi[a] = max(hi[a], hi[b]);` |
| Next free cell | `next[x] = x`; to take `x`: `next[x] = x + 1`; free cell at or after `y` is `find(y)` |
| Parity join | `flip[rb] = sa ^ sb ^ t` with `t = 1` for "different", `t = 0` for "same" |
| Difference join | `pot[rb] = d + pot[a] - pot[b]`, then read `pot[b] - pot[a]` after `find` |
| Undo | no compression; push `(child, root)` on every `unite`, and `(0, 0)` for a no-op |

**Numbers to remember.** With union by size the height is at most `log2 n`, which is 20 for a million items. With size and compression together, the cost is about one or two parent links per find. A sum of `2 * 10^5` values of `10^9` needs `long long`.

**The three most common bugs.** Writing `parent[a] = b` without calling `find` on both first. Reading the record or the size of an item that is not a root. Forgetting to update the flip or the gap while compressing a path.

### Practice assignment · Four problems

These four tasks read their input from standard input and print the answer. They practise the next free spot in both directions (01), a counter kept in the unite (02), same-or-different statements with questions (03), and positions in merged queues (04).

**Run your code locally.** Open `learn/work/DS-06/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Parking lot

A parking lot has `n` spots numbered 1 to `n` in a row, all empty (`1 ≤ n ≤ 2 * 10^5`). `q` cars arrive one at a time (`1 ≤ q ≤ 2 * 10^5`). Car `i` would like spot `p_i`. It parks in the free spot nearest to `p_i`, where the distance between spots `a` and `b` is `|a - b|`. If two free spots are equally near, the car takes the one with the smaller number. If the lot is full, the car drives away. Parked cars never leave. For every car print the spot it takes, or 0 if it drives away.

The first line holds `n` and `q`. Each of the next `q` lines holds one number `p_i`.

**Sample input**

```input
6 7
3
3
3
3
1
6
6

```

**Sample output**

```output
3
2
4
1
5
6
0
```

<details class="spoiler">
<summary>Hint for 01</summary>

Keep two union-finds over the spots. In the first, a taken spot points at the spot to its right, so `find(p)` is the nearest free spot at or after `p` (use `n + 1` for none). In the second, a taken spot points at the spot to its left, so `find(p)` is the nearest free spot at or before `p` (use 0 for none). Compare the two distances, prefer the left spot on a tie, and when a spot is taken update **both** structures. Use path halving so that there is no deep recursion.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A lot of two spots with four cars: the third and fourth cars find it full

```input
2 4
1
1
1
2

```

```output
1
2
0
0
```

**Test 2** — One spot and two cars

```input
1 2
1
1

```

```output
1
0
```

**Test 3** — Cars at both ends of a lot of seven spots

```input
7 6
7
7
7
1
1
4

```

```output
7
6
5
1
2
4
```

**Test 4** — A big input: 200,000 spots, 110,000 cars, one third of them aimed at the middle

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 02 · Everyone in a crowd

There are `n` people (`1 ≤ n ≤ 2 * 10^5`), and no two know each other at the start. `m` introductions follow in order (`0 ≤ m ≤ 3 * 10^5`). Introduction `a b` makes the groups of `a` and `b` one group (it does nothing if they are already together, and `a` may equal `b`). You are given a number `k` with `2 ≤ k ≤ n`. Print the number of the first introduction after which **every** group has at least `k` people, or `-1` if that never happens.

The first line holds `n`, `m` and `k`. Each of the next `m` lines holds `a b`.

**Sample input**

```input
6 6 2
1 2
3 4
1 2
5 6
2 3
1 1

```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 02</summary>

Keep the size of every group at its root, and one more number: how many groups are still smaller than `k`. At the start every group has size 1, so that number is `n`. When two groups of sizes `s` and `t` merge, subtract one for each of them that was smaller than `k`, then add one if the new group of size `s + t` is still smaller than `k`. The first time the number is 0 is the answer. Look at the groups that changed, not only at the merged one: every other group has to be big enough too.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — With `k = 3`, the merged group is already big enough after link 3, but one small group is left

```input
6 5 3
1 2
3 4
5 6
1 3
5 1

```

```output
5
```

**Test 2** — Introductions that join a person to themselves, so the answer is `-1`

```input
3 2 2
1 1
2 2

```

```output
-1
```

**Test 3** — With `k = n`, one group must hold everyone

```input
4 3 4
1 2
2 3
3 4

```

```output
3
```

**Test 4** — A big input: 200,000 people joined along a random path, with `k = 5`

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 03 · Friends and enemies

There are `n` people (`1 ≤ n ≤ 2 * 10^5`) who belong to one of two camps, but nobody knows who belongs to which. You get `q` messages in order (`1 ≤ q ≤ 1.5 * 10^5`), each with two numbers `a` and `b` (they may be equal).
- `F a b`: a report that `a` and `b` are in the **same** camp.
- `E a b`: a report that `a` and `b` are in **different** camps.
- `Q a b`: a question. Print `SAME` if the reports accepted so far force `a` and `b` into one camp, `DIFF` if they force different camps, and `?` otherwise.

For a report, print `OK` if it agrees with the reports accepted so far (or adds new information), and `BAD` if it contradicts them. A `BAD` report is ignored.

The first line holds `n` and `q`. Each of the next `q` lines holds one message.

**Sample input**

```input
5 10
F 1 2
E 2 3
Q 1 3
Q 1 4
F 1 3
E 4 5
F 3 4
Q 1 5
Q 2 4
E 5 1

```

**Sample output**

```output
OK
OK
DIFF
?
BAD
OK
OK
SAME
DIFF
BAD
```

<details class="spoiler">
<summary>Hint for 03</summary>

This is the parity union-find: for every person keep a bit that says whether they are in the same camp as their parent. `find` returns the root and the camp relative to the root, and it must update the bit when it compresses the path. A report between two separate groups joins them with `flip[rb] = sa ^ sb ^ t`, where `t` is 1 for an enemy report. A report inside one group is only a check: it is `OK` when `sa ^ sb == t`. A question gives `?` for two different groups. Do not change anything for a `BAD` report, and remember that `a` and `b` can be the same person.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — One person: a report that someone is an enemy of themselves is bad

```input
1 3
E 1 1
F 1 1
Q 1 1

```

```output
BAD
OK
SAME
```

**Test 2** — Chains of reports that build a deeper tree, followed by questions

```input
6 9
F 1 2
E 3 4
E 2 4
Q 1 3
F 5 6
E 1 5
Q 4 6
Q 3 5
F 4 6

```

```output
OK
OK
OK
SAME
OK
OK
SAME
DIFF
OK
```

**Test 3** — Questions about people nobody has reported on

```input
4 3
Q 1 2
Q 3 3
Q 2 4

```

```output
?
SAME
?
```

**Test 4** — A big input: 200,000 people and 150,000 random messages

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 04 · Merged queues

There are `n` people (`1 ≤ n ≤ 2 * 10^5`), and each stands in a queue of one. You get `q` commands in order (`1 ≤ q ≤ 1.5 * 10^5`).
- `J x y`: the whole queue that contains `x` joins the **end** of the queue that contains `y`, keeping its own order. Nothing happens if they are in the same queue.
- `D x y`: if `x` and `y` are in the same queue, print the position of `y` minus the position of `x`, where the first person in the queue has position 0 (the number can be negative). Otherwise print `?`.

The first line holds `n` and `q`. Each of the next `q` lines holds one command.

**Sample input**

```input
5 9
J 2 1
J 3 2
D 1 3
D 3 1
D 1 4
J 4 5
J 5 3
D 1 4
D 5 4

```

**Sample output**

```output
2
-2
?
4
1
```

<details class="spoiler">
<summary>Hint for 04</summary>

Use a weighted union-find where the root is the first person of the queue and `pot[x]` is the position of `x` minus the position of its parent. For `J x y`, find the roots `rx` and `ry` and hang `rx` under `ry` with `pot[rx] = size[ry]`, because the first person of the joined queue stands right behind all `size[ry]` people of the other queue. Add the sizes. For `D x y`, call `find` on both; if the roots agree, the answer is `pot[y] - pot[x]`. The queues can be 100,000 people long, so write `find` without deep recursion, or make sure the recursion is safe.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — One person asking about themselves, and a join of a person with themselves

```input
1 2
D 1 1
J 1 1

```

```output
0
```

**Test 2** — Two pairs are built and then joined; distances are read in several directions

```input
4 6
J 1 2
J 3 4
J 2 4
D 2 1
D 3 1
D 4 1

```

```output
1
2
3
```

**Test 3** — A join inside one queue that must change nothing, and questions in both directions

```input
3 5
J 1 2
J 2 1
D 3 1
D 2 1
D 1 2

```

```output
?
1
-1
```

**Test 4** — A big input: 100,000 people and 150,000 commands, mostly joins at first

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>
