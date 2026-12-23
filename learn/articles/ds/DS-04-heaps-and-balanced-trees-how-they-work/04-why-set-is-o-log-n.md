---
id: DS-04.04
title: "Why set is O(log n)"
level: L3
hard: false
prereqs: [DS-04.03]
cues: ["why is std::set O(log n)", "set complexity", "map complexity", "ordered set operations", "k-th smallest", "rank of a key", "order statistic", "subtree sizes", "set iterator distance O(n)", "lower_bound on set", "set vs sorted vector", "set vs hash table", "pbds tree", "find_by_order", "order_of_key", "descent comparisons"]
---

> [!story] Junction signs on a country road
> A traveller wants to reach village number 11 in a district of 15 villages. The road starts at a junction in the middle, village 8, with a sign: "lower numbers left, higher numbers right". She turns right. At the next junction, village 12, the sign sends her left. At the third, village 10, she turns right, and there stands village 11. Four junctions in all, among 15 villages. The district planner has a rule that no junction may have a side with more than twice as many villages as the other side. So each junction cuts the remaining villages roughly in half, and a district of a million villages is crossed in about twenty junctions.
>
> A `set` is that district. The traveller does not ask "where is village 11?" of every village. She asks one question at each junction, and the answer rules out half of what is left.

You know `set` and `map` from [[LNG-17]] and [[LNG-18]]: insert, erase, find, `lower_bound`, in `O(log n)`. This section answers **why** that number is true, what it hides (constants, pointer chasing), and what the tree can do that the library does not expose, such as "the `k`-th smallest" and "how many keys are smaller than `x`". It also tells you when a sorted vector is the better tool.

### The picture: junction signs

> [!picture] A road with a sign at every junction
> Every node is a junction. The sign says: "smaller keys this way, larger keys that way". You are never told where the key is. You get one direction per junction, and you move one step. The number of steps is the **depth** of the node you want, and a balanced tree promises that no depth is larger than about `2 log2 n`. The planner's rule is the balance rule of [[DS-04.03]].
>
> | On the road | In C++ |
> |---|---|
> | a junction with a sign | a node of the tree |
> | one turn | one comparison, `less(a, b)` |
> | the road to village 11 | the search path from the root |
> | the number of junctions passed | the depth, at most about `2 log2 n` |
> | a sign that also shows how many villages lie beyond | a subtree size, stored in each node |
> | adding a village at a dead end and re-planning nearby | insert and rebalance |
> | villages listed by a surveyor walking left to right | the in-order walk of `s.begin()` to `s.end()` |

![A balanced tree of fifteen keys with 8 at the root. The search for 11 goes from 8 to 12, to 10 and then to 11, highlighted. Each junction rules out one whole side.](img/junctions.svg)

### The idea in plain words

**Why** `O(log n)`. Each comparison at a node tells you which of its two subtrees can hold the key, and the other one is discarded. A balanced tree with `n` keys has height at most `c · log2 n`, and a search makes one comparison per level. So it makes at most `c · log2 n` comparisons. That is the whole argument. It is binary search again: halving the candidates at each step. The difference from a sorted array is that insertions and deletions also take `O(log n)` here, because rotations repair the shape locally.

A small program counts the steps. Over the 1,000 keys `1..1000`, the search that always takes the middle as its root needs at most 10 comparisons, since `2^10 = 1024 > 1000`.

{{code: DS-04/snippets.cpp region=set-descent}}

The search represents a balanced tree without allocating nodes. Each nonempty interval has its middle element as root and its two remaining intervals as children. The tree need not be perfect. With four keys, one side of the root has two keys and the other has one. The larger remaining interval still contains at most half the keys.

**What a set does for a user.** The standard interface (from `<set>`) gives you:

- `insert`, `erase(key)`, `find`, `count`: `O(log n)`.
- `lower_bound(x)` (first key `>= x`), `upper_bound(x)` (first key `> x`): `O(log n)`, **as member functions**.
- `begin()`, `end()`, `++it`, `--it`: the ordered walk. One step is `O(1)` amortised, and a full walk is `O(n)`.
- `erase(it)`: `O(1)` amortised when you already hold the iterator.
- `size()`: `O(1)`.

{{code: DS-04/snippets.cpp region=set-stl}}

The demo takes `lower_bound(25)` on `{10, 20, 30, 40}`, finds 30, steps back to 20, erases 30 by iterator, and walks the rest. The result vector is `30 20 3 10 20 40`.

**What a set cannot do.** There is no `s[k]`, and no cheap way to ask for the rank of a key. `std::distance(s.begin(), it)` walks the set one step at a time: `O(n)`. The tree could answer in `O(log n)`, but only if every node also stored the **size of its subtree**, and the standard set does not. Two things follow.

- If the keys never change, put them in a **sorted vector**. The `k`-th smallest is `v[k - 1]` and the rank of `x` is `lower_bound(v.begin(), v.end(), x) - v.begin()`, both `O(1)` or `O(log n)`.
- If keys are inserted and erased and you need ranks, you need an order-statistic tree. In a contest, that means the GNU extension `__gnu_pbds::tree` (with `tree_order_statistics_node_update`, which gives `find_by_order(k)` and `order_of_key(x)`), a Fenwick tree over compressed keys when the queries can be read in advance ([[DS-07]]), or a treap ([[DS-15]]).

**Subtree sizes.** Suppose each node `v` stores `size[v]`, the number of keys in its subtree. At node `v`, the left subtree holds `s = size[left[v]]` keys, all smaller than `key[v]`. So:

- the `k`-th smallest (from 1) lives in the left subtree if `k ≤ s`;
- it is `key[v]` itself if `k = s + 1`;
- otherwise it is the `(k − s − 1)`-th smallest of the right subtree.

That is a descent, one comparison per node. The sorted-array version of it is below. The array is the implicit tree, and the left subtree of `sorted[mid]` holds exactly `mid − lo` keys.

{{code: DS-04/snippets.cpp region=set-sizes}}

### A tiny example by hand

The keys `1..15` form a perfect tree with 8 on top. Find the 11th smallest.

- At 8, the left subtree has 7 keys. `k = 11 > 7 + 1`, so the answer is in the right subtree, and it is the `11 − 8 = 3`rd smallest there.
- The right subtree is rooted at 12, and its left subtree holds 3 keys (9, 10, 11). `k = 3 ≤ 3`, so go left.
- The left subtree is rooted at 10 with 1 key on its left (9). `k = 3`, which is `1 + 2`: so it is not here, and it is the `3 − 1 − 1 = 1`st smallest of the right subtree.
- The right subtree of 10 is the single node 11, and `k = 1`. Answer: 11.

Three comparisons below the root, in agreement with the picture. The same walk **counts** keys smaller than a value `x`: whenever the search goes right at a node, add `1 + size of left subtree`; when it goes left, add nothing. At the end you have the rank.

### The precise version

**Counting steps.** The first snippet above, `stepsToFind`, returns the number of nodes on the search path. The test in `main` checks that every key in `1..1000` is found in 10 steps or fewer.

`k`**-th smallest by descent.** `kthByDescent` is the second snippet. Each loop turn does one comparison on `k` and moves `lo` or `hi`, so the loop body runs at most the height of the tree.

**A full balanced tree with sizes.** For the example problem below the keys are static, so the shortest way to get a balanced tree with subtree sizes is to build it from the **sorted** keys, taking the middle as the root and doing the same for each half. The result has the lowest possible height, `ceil(log2(n + 1))`, and no rotations are ever needed. The tree is built once.

**On the cost of the pointer tree.** Each node of a `std::set` is a separate heap allocation: the key plus three pointers and a colour, which is 40 bytes for an `int` key in a common implementation, plus the allocator's own overhead. A search follows pointers into memory that may be far apart, and one cache miss costs far more than one arithmetic step. A sorted vector of the same keys is smaller, contiguous, and faster to search. On my PC, 10^6 random look-ups in a set of 10^6 integers took about 0.65 s with `set::lower_bound`, against about 0.11 s with `lower_bound` on a sorted vector: roughly six times slower. The set wins only when the data changes.

### Why it works

**The height bound is the only fact you need.** A search, an insert or an erase walks a path from the root to a node and does `O(1)` work per node. The rebalancing after an insert touches only the nodes on the same path, at most a constant number of rotations for a red-black tree ([[DS-04.03]]). So every operation costs `O(height) = O(log n)`.

**Why the descent for the** `k`**-th smallest is right.** The in-order walk lists keys in sorted order. The left subtree of `v` forms the first `size[left[v]]` entries of the in-order list of `v`'s subtree, then comes `v`, then the right subtree. So the `k`-th entry is in the left subtree if `k` is small enough, at `v` if it equals `size[left] + 1`, and in the right subtree otherwise, where it is entry number `k − size[left] − 1`. Each step shrinks the subtree and keeps this invariant: **the answer is the** `k`**-th entry of the in-order list of the current subtree.**

**Why the rank walk is right.** The keys smaller than `x` in the subtree of `v` are: all of the left subtree and `v` itself if `key[v] < x` (plus some keys from the right subtree), or only some keys from the left subtree if `key[v] ≥ x`. In the first case add `1 + size[left]` and go right. In the second case add nothing and go left.

**Check on the tiny example.** The walk for the 11th smallest used the sizes 7, 3 and 1 on its way and ended at the key 11, which is indeed the 11th smallest of `1..15`.

### What it costs

| Operation | `std::set` | sorted `vector` | `unordered_set` |
|---|---|---|---|
| find / count | `O(log n)` | `O(log n)` | `O(1)` expected |
| insert | `O(log n)` | `O(n)` | `O(1)` expected |
| erase by key | `O(log n)` | `O(n)` | `O(1)` expected |
| erase by iterator | `O(1)` amortised | `O(n)` | average `O(1)`, worst `O(n)` |
| `lower_bound` | `O(log n)` | `O(log n)` | not available |
| next / previous key | `O(1)` amortised | `O(1)` | not available |
| `k`-th smallest | `O(n)` | `O(1)` | not available |
| rank of a key | `O(n)` | `O(log n)` | not available |
| memory per key | about 40 bytes for an `int` key, plus allocator overhead | the key only | a node per key plus a bucket array |
| iteration order | sorted | sorted | unspecified |

The two rows for `k`-th smallest and rank are the places where the textbook structure (a tree with subtree sizes) beats the library one. The guarantee of a red-black tree with 10^6 keys is a height of at most `2 log2(n + 1) ≈ 40`. A typical search path is shorter, but you pay for the pointer-chasing each time.

### Example problem E1: k-th smallest and rank on fixed keys

> **Problem.** You are given `n` distinct integers. Then come `q` queries. A query `K k` asks for the `k`-th smallest number (1 ≤ k ≤ n). A query `R x` asks for how many of the numbers are smaller than `x`. Answer each query on its own line.
>
> Limits: n and q up to 2·10^5, numbers and `x` between −10^9 and 10^9.

A `std::set` cannot answer either query in `O(log n)`: `std::distance` is `O(n)`. Because the numbers never change, the structure can be built once.

**Plan.**
1. Sort the keys.
2. Build a balanced tree over the sorted array: the middle key is the root, the left half builds the left subtree, the right half the right one. Store the size of every subtree.
3. For `K k`, descend by sizes. For `R x`, descend by comparing keys, adding `1 + size of left subtree` each time you go right.

{{code: DS-04/rankselect.teach.cpp region=solve}}

`build` creates the nodes in the arrays `key`, `left`, `right` and `size`, picks `mid = (lo + hi) / 2` and builds both halves before it links them (the index `id` is taken before the recursive calls, so the links are written to the right slots after the vectors have grown). `kth` implements the three-way test on `k`. `countLess` adds up the left parts passed on the way.

The program was checked against a brute-force program on 1,000 random small inputs and 5 hand-made ones. The brute force removes the minimum `k − 1` times to find the `k`-th smallest, and counts smaller numbers with a plain loop. The random inputs have 1 to 12 distinct keys and up to 8 queries, in three kinds: small keys 0 to 29, the whole range of ±10^9, and clusters around five spread-out values. The hand-made ones cover a single key, `K` on every position of three keys, `R` below the minimum, equal to the minimum and above the maximum, the extreme values ±10^9, and the perfect seven-key tree.

**Cost.** Sorting `O(n log n)`, building `O(n)`, each query `O(log n)`.

**Contest version.** The keys are fixed, so the sorted array is the whole structure.

{{code: DS-04/rankselect.contest.cpp region=snippet}}

`a[v − 1]` answers `K v`, and `lower_bound` minus `begin` is exactly the number of keys smaller than `v`. It passed the same tests.

The tree version matters when the keys **change**: then the array is no longer enough, and subtree sizes must be kept up to date by the rebalancing, which is what an order-statistic tree does.

### Where the picture breaks

- **The traveller sees one sign at a time.** A computer sees only the node it holds. It cannot jump to the key's neighbourhood, so a search costs real memory reads, one per level. This is why `std::set` can be several times slower than a sorted vector for look-ups (about six times in the measurement above).
- **Roads are not renumbered.** When villages are added or removed, a real district must be re-planned. A tree repairs only the nodes it passes, and after a rotation, parent links change. Iterators stay valid, because no node is copied, only relinked.
- **A district knows its size.** A road map shows how many villages lie on each side only if someone counted. A `std::set` does not count, and the sizes need to be maintained by the tree code (or by a Fenwick tree if the keys are known in advance).
- **Villages have one name.** A `set` keeps one copy of each key. If duplicates matter, use `multiset`, and note that `erase(key)` removes all copies ([[LNG-18.02]]).

### Mistakes and misconceptions

> [!watch] Using std::lower_bound on a set
> The free function `lower_bound(s.begin(), s.end(), x)` steps through bidirectional iterators one by one, so it costs `O(n)`. Use the member `s.lower_bound(x)`, which descends the tree in `O(log n)` ([[LNG-18.01]]).

> [!watch] Using std::distance to get a rank
> `distance(s.begin(), s.lower_bound(x))` is `O(n)`. With `q = 2·10^5` queries and `n = 2·10^5` keys, the program does 4·10^10 steps. A sorted vector, a Fenwick tree or an order-statistic tree gives the rank in `O(log n)`.

> [!watch] Expecting O(1) from a set
> `O(log n)` per operation, with a high constant: a node allocation per key and scattered memory. For 10^6 operations the cost is real. If you only need membership and no order, `unordered_set` is faster (see [[LNG-18.06]] for its traps).

> [!watch] Erasing while iterating
> After `s.erase(it)`, the iterator `it` is invalid. Use `it = s.erase(it)` (it returns the next iterator), or save `next(it)` first. Other iterators are unaffected.

> [!watch] map's operator[] inserts
> `m[k]` adds the key with a default value if it is missing. Reading with `m[k]` in a loop can grow the map and change its size. To read without inserting, use `find` or `count`.

> [!watch] Using a comparison that is not a strict weak order
> A comparison that uses `<=` breaks the tree: equal elements are no longer found and the rules of the tree may be violated. The comparison must be strict (`<`), and it must be consistent.

> [!watch] Forgetting that equal elements are one key
> Inserting a key that is already present does nothing. If two records can tie on the compared field, put a tie-break (such as an id) into the key.

### Check yourself

**1. Predict.**
A `set<int>` holds `{5, 10, 15, 20}`. What does `*s.lower_bound(11)` give, and what does `*prev(s.lower_bound(11))` give?

<details class="answer">
<summary>Show answer</summary>

The first key at least 11 is 15. Moving its iterator back one place gives 10. Check for `end()` before dereferencing the search result, and for `begin()` before stepping back. With a query of 5 there is no predecessor.

</details>

**2. Find the bug.**
`int rank = distance(s.begin(), s.lower_bound(x));` is used in a loop over 2·10^5 queries on a set of 2·10^5 keys. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

`distance` on set iterators takes one step per key passed, so each query costs `O(n)`. The total is about 4·10^10 steps, which is far too slow. Use a Fenwick tree, a sorted vector (if the keys are fixed), or an order-statistic tree.

</details>

**3. Count the steps.**
At most how many comparisons does a binary search of a sorted array with 1,000,000 keys need?

<details class="answer">
<summary>Show answer</summary>

20, since `2^20 = 1,048,576 > 10^6`. A red-black tree with the same number of keys may need up to about 40, because its guarantee is `2 log2(n + 1)`.

</details>

**4. Descent by sizes.**
In a tree where the root has 6 keys in its left subtree and 5 in its right, which subtree holds the 9th smallest key, and which number do you look for there?

<details class="answer">
<summary>Show answer</summary>

The right subtree. The root is the 7th smallest (6 keys are smaller). The 9th smallest is the `9 − 6 − 1 = 2`nd smallest of the right subtree.

</details>

**5. Set or sorted vector?**
10^5 numbers are given and never change. Then 10^5 queries ask "how many numbers are below `x`?". Which structure, and why?

<details class="answer">
<summary>Show answer</summary>

A sorted vector with `lower_bound`: each query is `O(log n)`, the memory is small, and nothing needs to change. A set would be slower and, with `distance`, much slower.

</details>

**6. What does the tree promise?**
Why can't an adversary make `std::set` slow by choosing the insertion order?

<details class="answer">
<summary>Show answer</summary>

Because it rebalances after every insert and erase. The height stays at most about `2 log2(n + 1)` whatever the order, and every operation costs `O(height)`.

</details>

### Variants and extensions

- `multiset` **and** `multimap` allow equal keys. `count(x)` takes `O(log n + count)`, and `erase(key)` removes all copies. To remove one copy, erase by iterator ([[LNG-18.02]]).
- **Order-statistic trees** (GNU pbds `tree` with `tree_order_statistics_node_update`) add `find_by_order` and `order_of_key`, both `O(log n)`. They are a GNU extension, so they may not exist on every judge.
- **Fenwick tree over compressed keys** counts "how many keys are below `x`" for keys that come and go, when you know all keys in advance ([[DS-07]]).
- **Treaps** build a balanced tree from random priorities and are simple to extend with subtree data such as sizes ([[DS-15]]).
- **Interval maps** store disjoint ranges in a `map` keyed by the start of each range, and use `lower_bound` to find the one that contains a point.

### What to practise next

- **Drill 1:** write `kthByDescent` for a perfect tree stored as a sorted array, and check it against `v[k − 1]` for `n = 1..50`.
- **Drill 2:** write a loop that counts the comparisons `s.find(x)` would make in a set built by inserting sorted keys, and compare the maximum with `2 log2(n + 1)`.
- **Drill 3:** time 10^6 lookups in a `set<int>` and in a sorted `vector<int>` on your own machine, and write down the ratio.

### Quick recap

- `set` and `map` are balanced search trees, so insert, erase and find cost `O(height) = O(log n)`.
- A search is one comparison per node: a descent that discards one subtree at each step.
- The member `s.lower_bound(x)` is `O(log n)`. The free `lower_bound` and `distance` on set iterators are `O(n)`.
- A standard set cannot give the `k`-th smallest or the rank in `O(log n)`, because it stores no subtree sizes.
- With fixed keys, a sorted vector is smaller, faster and answers both queries.
- With changing keys, use an order-statistic tree, a Fenwick tree on compressed keys, or a treap.
