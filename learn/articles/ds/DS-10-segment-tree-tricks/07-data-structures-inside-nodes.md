---
id: DS-10.07
title: "Data structures inside nodes"
level: L5
hard: false
prereqs: [DS-10.04]
cues: ["count occurrences of x in a range with updates", "smallest value at least x in a range with updates", "segment tree of sets", "segment tree with a map in each node", "range queries on values with point changes"]
---
> [!story] The library shelf
> A shelf holds n books in order, each labelled with a shelf-mark code. Staff keep swapping books: position i gets a new code. In between, they ask two things. "How many copies of code x are between positions l and r?" And: "what is the smallest code at least x in that stretch?"

The merge sort tree of [[DS-10.04]] answers the second question, but it cannot be changed. Rewriting a sorted vector means shifting elements. The repair is to keep the same tree and put a **changeable** container in each node.

In [[DS-10.04]] each node held a sorted list. Here each node holds a `std::map` from code to the number of copies in its range. A map stays sorted, and can add or remove one entry in O(log n).

### The picture: a stock book at every level

> [!picture] Every section keeps an index of its own shelves
> Each shelf section has a small index book, listing each code it contains and how many copies. A floor has its own index, combining its sections. When a book is swapped on one shelf, only the index books of that shelf, its floor, and the library need a line changed.
>
> | In the library | In the tree |
> |---|---|
> | An index book | `node[k]`, a map |
> | A line "code, number of copies" | A key and its count |
> | Swapping one book | Erase the old code, add the new code, on one path |
> | Asking a few sections | The cover of [l, r] |
> | "First code at or after x" | `lower_bound(x)` in each map |
>
> The picture has limits. They are listed under "Where the picture breaks".

![A tree over 4 1 3 1 4 2 1 3 where every node holds a map of values to counts, with the cover of indices 1 to 6 highlighted](img/07.svg)

### The idea in plain words

A segment tree node can hold any structure that answers a question about its range, provided you can update it and combine answers from several nodes. The time is the number of nodes touched, O(log n), times the cost of one structure operation.

### A tiny example by hand

The array is 4, 1, 3, 1, 4, 2, 1, 3. Ask about indices 1 to 6: how many 1s, and what is the smallest value at least 2?

{{trace: DS-10/07.trace.md}}

Each row is one covering node. The counts add up to 3, and the smallest candidate over the rows is 2. By hand: indices 1 to 6 hold 1, 3, 1, 4, 2, 1. Three 1s, and the smallest value at least 2 is 2.

> [!pause] Predict
> Change position 5 from 2 to 5. Which maps change?
>
> <details class="answer">
> <summary>Follow the path from the leaf up</summary>
>
> The maps of leaf 13, node 6, node 3 and the root. In each, the count of 2 falls by one, and is removed if it reaches zero, and the count of 5 rises by one.
>
> </details>

### The precise version

`node[k]` is a map from value to the number of positions in the node's range holding it. A map never contains a zero count.

**Build.** For every position i and every ancestor k of its leaf, including the leaf, add one to `node[k][a[i]]`.

**Update set(i, v).** Walk from the leaf to the root. In each map, reduce the count of the old value `a[i]`, erasing the entry when it reaches zero, and raise the count of v. Then set `a[i] = v`.

**Count x in [l, r].** For each covering node, look x up and add its count, or 0 if absent.

**Smallest value at least x in [l, r].** For each covering node, take the first key not smaller than x. Return the minimum of these.

```pseudo
set(i, v):
    for k from leaf(i) up to the root:
        node[k][a[i]] −= 1; erase if 0
        node[k][v] += 1
    a[i] ← v
```

### An update by hand

Now change position 5 from 2 to 5. The path is leaf 13, node 6, node 3 and the root.

| Node | Range | Before | After |
|---|---|---|---|
| 13 | 5 | 2:1 | 5:1 |
| 6 | 4–5 | 2:1 4:1 | 4:1 5:1 |
| 3 | 4–7 | 1:1 2:1 3:1 4:1 | 1:1 3:1 4:1 5:1 |
| 1 | 0–7 | 1:3 2:1 3:2 4:2 | 1:3 3:2 4:2 5:1 |

In every map the key 2 disappeared, because its count reached zero. Ask the same question again for indices 1 to 6, which now hold 1, 3, 1, 4, 5, 1. There are still three 1s. The smallest value at least 2 has moved from 2 to 3.

Nodes such as 2 and 7 were not touched. Their ranges do not include position 5.

### Why it works

**The reason in one breath:** each node's map is a count table of exactly the values in its range, an update touches only the nodes whose range contains i, and a query adds or compares over disjoint pieces that cover [l, r].

The ranges containing position i are the leaf of i and its ancestors, so only those maps change, and each changes in the same way: one copy of the old value leaves and one of v arrives. So the invariant survives. Counts over disjoint pieces add up, and the smallest of the per-piece smallest values is the smallest overall.

The map must not keep a zero entry. `lower_bound` would return that key and report a value that is not there.

### What it costs

| Operation | Time |
|---|---|
| Build by inserting | O(n log² n) |
| set | O(log² n) |
| count, smallest ≥ x | O(log² n) |

Each of the n values is in O(log n) maps, so memory is O(n log n) entries. A `std::map` entry is a separate node of roughly 40 to 50 bytes. For n = 2·10^5 and 18 levels that can reach about 3.6·10^6 entries and more than 150 MB. That is near common limits. Check yours.

The exponent matters: O(log² n) is about 300 for n = 2·10^5, and each step here follows pointers. It is slower than the flat arrays of [[DS-10.04]].

### The code

{{code: DS-10/nodemaps.hpp region=maps}}

{{code: DS-10/nodemaps.hpp region=ask}}

{{code: DS-10/07.cpp region=main}}

It was checked against scanning the array on 1,000 random arrays with 35 operations each, plus 2 hand-made inputs that repeat and remove values.

Note two habits. `countEqual` uses `find`, never `m[x]`, because reading with `[]` inserts a zero entry. And `if (--old->second == 0) node[k].erase(old);` removes an entry through its iterator, without searching twice.

### Which structure should go in the node?

| You need to answer | Put in the node | One node costs |
|---|---|---|
| Count of exactly x, array fixed | Nothing: keep positions per value and binary search | O(log n) total |
| Count ≤ x or smallest ≥ x, array fixed | Sorted vector ([[DS-10.04]]) | O(log n) |
| Count of x or smallest ≥ x, with updates | `std::map` or `std::multiset` | O(log n) |
| Sum of values ≤ x, with updates | Fenwick tree over the node's values, compressed offline | O(log n) |
| Best xor with a given number | Binary trie per node | O(bits) |
| Lines: best line at point x | List or envelope of lines | depends |

The first row is worth a second look. To count x in a **fixed** array, store for every value the sorted list of its positions, and subtract two binary searches. No tree is needed. Use a tree only when the question or the updates force it.

A `std::multiset` can replace the count map. Then erase one copy with `node[k].erase(node[k].find(old))`, never `erase(old)`, which removes **all** copies. A multiset cannot count copies in a sub-range of values quickly, since `std::distance` walks element by element. For "how many at most x with updates" you need a structure with ranks, such as the value tree of [[DS-10.05]] in each node, or a policy tree (DS-15).

### Example problem E1: the price watch

**The statement.** n shops along a road each have a current price. Messages change one shop's price, or ask: "among shops l to r, what is the cheapest price that is at least x?" A traveller cannot buy below x because of a minimum charge.

**Choosing.** Updates rule out the sorted vector. The answer is a smallest-at-least query, exactly what a map gives with `lower_bound`. So each node holds a map of prices with counts, and the query is `smallestAtLeast`.

**Check a case.** Prices 7, 3, 9, 3 and the question [1, 3] with x = 4: the stretch holds 3, 9, 3, so the answer is 9. After changing shop 3 to 5, the answer is 5.

### Worked example: how many different values?

The question "how many **different** values lie in l..r?" seems to fit no node structure, because the counts of two halves cannot be added: a value may be in both.

A change of view helps. For each index i, store `prev[i]`, the place of the previous equal value, or −1. Among equal values in the range, exactly **one** has its predecessor outside: the first. So the number of different values is the number of indices i in l..r with `prev[i] < l`.

For 4, 1, 3, 1, 4, 2, 1, 3 the list `prev` is −1, −1, −1, 1, 0, −1, 3, 2. Ask about 1 to 6: the entries are −1, −1, 1, 0, −1, 3. Four of them are below 1. And indeed the values there are 1, 3, 4 and 2. ✓

Now it is a plain "count below x" question, and it can be answered with sorted lists in the nodes. With updates, changing one value alters at most three entries of `prev`: its own, that of its old successor and that of its new one. So use a structure in the nodes that can insert and delete.

Before choosing a structure for the node, ask whether the question can be rewritten so that a **simpler** one will do.

### Where the picture breaks

- **An index book per floor costs real paper.** Memory is a serious limit here. Count your entries.
- **Libraries update indexes whenever convenient.** Here every update must change every index on the path before the next question.
- **One question at a time.** Several conditions, such as value range and position range with updates and ranks, push towards a tree inside a tree, the next section.
- **A range of positions cannot be updated at once.** Changing all of [l, r] would touch whole maps. That needs other ideas.

### Mistakes and misconceptions

> [!watch] Reading with operator[]
> `node[k][x]` creates an entry for x even when only asking. Memory grows with every question, and zero entries break `lower_bound`.

> [!watch] Leaving a zero entry
> Smallest breaking case: one value 1, changed to 0, then "smallest at least 1". The dead key 1 is still returned.

> [!watch] `erase(value)` on a multiset
> Node {4, 4, 7}, and one 4 changes. `s.erase(4)` removes both, and later questions miss one element. Use `s.erase(s.find(4))` for a single copy.

> [!watch] Overwriting the array too early
> `a[i] = 7` comes first, and then you remove `a[i]` from the nodes. That is already the 7, and the old 1 stays in all maps for ever. Note `old = a[i]`, remove it, insert the new value, and only then write the array.

> [!watch] Counting with `std::distance`
> "How many elements are smaller than `x`?" on a `set`: `distance` walks from element to element, up to 100,000 steps per question. The answers are right, the time is not. Use sorted vectors, or an ordered tree that knows its sizes.

> [!watch] Changing only the leaf
> Cell 3 changes from 1 to 7. If only the leaf learns of it, the nodes above still count a 1 there. A question for [3, 3] is right, one for [2, 3] is wrong. Go up to the root, and change every map on the way.

> [!watch] Forgetting the price of the maps
> 200,000 elements stand in 18 levels each: 3.6 million entries. In a `map` each one takes about 48 bytes or more, some 170 MB. The time is fine, the memory is not. Sorted vectors need 4 bytes per entry.

### Check yourself

**1. How many maps does one update touch for n = 8?**

<details class="answer">
<summary>Count the levels</summary>

Four: the leaf and three ancestors.

</details>

**2. What does a query with no matching code return for count?**

<details class="answer">
<summary>Add up empty lookups</summary>

0, since every covering map lacks the key.

</details>

**3. Predict.**
A node's map is {2: 1, 5: 3}. After one 2 becomes 7, what is it?

<details class="answer">
<summary>Zero entries go</summary>

`{5: 3, 7: 1}`. The 2 is gone, since its count fell to 0.

</details>

**4. Why not a single map over the whole array?**

<details class="answer">
<summary>What would it forget?</summary>

It would know how many copies of each value exist, but not where. A range question needs position information, which the tree provides.

</details>

**5. Which tool?**
Array fixed, questions "how many copies of x in [l, r]".

<details class="answer">
<summary>No tree needed</summary>

A sorted list of positions for each value, and two binary searches: the first position after `r` minus the first one at `l` or later. As the array never changes, no tree is needed.

</details>

**6. Explain the cost.**
Why O(log² n) and not O(log n)?

<details class="answer">
<summary>Multiply the two levels</summary>

There are O(log n) nodes, and each map operation costs O(log n).

</details>

### Change one thing

The question becomes "the **largest** code at most x in [l, r]". In each covering map, take `upper_bound(x)` and step one place back, but only if that is not the beginning of the map. Take the maximum of the candidates. The structure and the update do not change at all.
