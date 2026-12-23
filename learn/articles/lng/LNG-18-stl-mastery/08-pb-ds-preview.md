---
id: LNG-18.08
title: "pb_ds preview"
level: L3
hard: false
prereqs: [LNG-18.07]
cues: ["pb_ds", "policy based data structures", "order statistics tree", "find_by_order", "order_of_key", "k-th smallest in a changing set", "rank of an element in a set", "ordered set in C++", "tree_order_statistics_node_update", "gnu_pbds", "multiset with order statistics", "pb_ds not available", "indexed set", "how many elements are smaller than x in a set", "kth element of a dynamic set"]
---

> [!story] The leaderboard that knows places
> A running club keeps a leaderboard of scores. New scores arrive all day, and a score can be withdrawn. Two kinds of question come in constantly. "Which score holds **place 5**?" And "I scored 31: what place am I in?"
>
> The club's first program keeps the scores in a `set<int>`. Adding and withdrawing are fast. But "what place is 31?" means counting the scores below it, and `distance(begin, lower_bound(31))` walks one score at a time ([[LNG-18.04]]). With 10^5 scores and 10^5 questions that is 10^10 steps. And "who holds place 5?" is `next(begin, 4)`, which is a slow walk again.
>
> The fix is one change to the tree: every node also remembers **how many scores lie in the part of the tree below it**. With that number, the tree can find "place k" and "place of x" by going down a single path: about 17 steps instead of 10^5.

The C++ standard library has no such container. The GNU compiler ships one as an extension, called **pb_ds** (policy-based data structures). It is not standard C++. It works on GCC, which most judges use, and it does not work on MSVC. This section is a **preview**: the two calls you need, how to keep duplicates, what to use when it is not available, and the honest cost.

### The picture: a leaderboard with place numbers

> [!picture] A leaderboard with place numbers
> A leaderboard lists runners by score. A normal list can find a runner by score or by place, but only by counting from the top. This one has a small number written next to each name: the number of runners below that name, kept up to date as the list changes. With those numbers a clerk can say "place 2 is 31" or "31 is at place 2" without counting from the top.
>
> | On the leaderboard | In pb_ds |
> |---|---|
> | the list of scores, in order | `tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>` |
> | "who is at place k?" (counting from 0) | `*s.find_by_order(k)` |
> | "what place does score x have?" | `s.order_of_key(x)`: the number of scores smaller than x |
> | the number written next to each name | the **node update**: a subtree size kept in each node |
> | adding or withdrawing a score | `insert`, `erase`: also O(log n) |
> | a score cannot appear twice | the tree holds **distinct** keys |

![A sorted list of scores 12, 25, 31, 47 and 60 with place numbers 0 to 4. find_by_order of 2 gives 31. order_of_key of 31 gives 2.](img/board.svg)

### The idea in plain words

`pb_ds` has a tree container that looks like `set` and has two extra calls:

- `find_by_order(k)` returns an **iterator** to the element with k elements before it. Counting starts at 0, so `find_by_order(0)` is the smallest. If k is out of range, it returns `end()`.
- `order_of_key(x)` returns the **number of elements smaller than x**. It does not matter whether x is in the set. For x in the set it is the position of x, counted from 0.

Everything else works as in a set: `insert`, `erase`, `find`, `lower_bound`, `begin`, `end`, `size`, and iteration in order. The cost of all of them is O(log n).

You need three lines before your code: two includes, `#include <ext/pb_ds/assoc_container.hpp>` and `#include <ext/pb_ds/tree_policy.hpp>`, and the namespace line `using namespace __gnu_pbds;`. Then you need a type that names the container.

### A tiny example by hand

Scores 12, 25, 31, 47, 60 are in the set.

- `*find_by_order(2)` is 31: two scores are smaller (12 and 25).
- `order_of_key(31)` is 2: the same two scores.
- `order_of_key(40)` is 3: 12, 25 and 31 are smaller than 40, although 40 is not in the set.
- `find_by_order(5)` is `end()`, because the set has only 5 elements, with positions 0 to 4.

Insert 20 and the places change: `find_by_order(2)` is now 25, and `order_of_key(31)` is 3. The tree has updated its counts on the way.

### The precise version

**The type and the two calls.**

{{code: LNG-18/snippets.cpp region=pbds-order}}

The six template arguments are: the key type, `null_type` (no mapped value, so it is a set and not a map), the comparator, the tree kind (`rb_tree_tag`, the red-black tree), and the node update (`tree_order_statistics_node_update`, the one that keeps the subtree sizes). In a contest you copy this line and change only the key type.

**Duplicates.** The tree is a **set**: a second insert of the same key is ignored. To keep copies, make each key unique by pairing it with a serial number.

{{code: LNG-18/snippets.cpp region=pbds-multi}}

`order_of_key({x, INT_MIN})` counts the elements whose pair is smaller than `(x, INT_MIN)`: all copies of values below x, and none of x. To count all elements of value at most x, use `order_of_key({x, INT_MAX})`, since every pair with first part x is smaller than that. To delete **one** copy, find it with `lower_bound({x, INT_MIN})` and erase that iterator.

**A map version.** Put a value type in place of `null_type` to get an order-statistics **map**: `tree<int, int, less<int>, rb_tree_tag, tree_order_statistics_node_update>`. The same two calls work on keys.

**Do not use** `std::lower_bound` **or** `distance` **on it**, for the reasons in [[LNG-18.04]]. Use the member functions.

**A median that follows the data.** With the tree, the median of the current set is one call: `*s.find_by_order(s.size() / 2)`. For an odd size this is the middle element. For an even size it is the upper of the two middle elements, and `(s.size() - 1) / 2` gives the lower one. Read the statement to see which one it wants. A `std::set` would need a walk of `size() / 2` steps for the same answer.

**When pb_ds is not available.** Some judges do not use GCC, and a few forbid headers outside the standard. There are three ways out.

1. If the data does not change after you read it, use a **sorted vector**. `lower_bound(...) - begin()` is `order_of_key`, and `v[k]` is `find_by_order`. This is the cheapest answer. [[LNG-18.07]] has the recipe.
2. If the values come offline, compress them and use a **Fenwick tree** (binary indexed tree) over the ranks. It answers "how many below x" and "k-th" in O(log n), with its own code and no special header. It is taught in [[DS-07]].
3. For a full **balanced tree** you write yourself, see [[DS-15]].

### Why it works

A balanced binary tree stores keys in order. Add one number to each node: the **size of its subtree**, the count of nodes in its left part plus its right part plus itself.

- `order_of_key(x)` goes down from the root as in a normal search. Whenever it goes **right**, it adds the size of the left part and one for the node it passes. When it ends, the sum is the number of keys smaller than x.
- `find_by_order(k)` goes down too. At a node, let L be the size of its left part. If k < L, the answer is in the left part. If k = L, the answer is this node. If k > L, subtract L + 1 from k and go right.

Both walk one path, so they take O(height) = O(log n). An insert or an erase changes the sizes on the path from the root to the changed node, so the "node update" recalculates only those sizes: also O(log n).

**Check on the tiny example.** The five scores are in a tree with 31 at the root, 12 and 25 on the left (size 2), 47 and 60 on the right. For `find_by_order(2)`: L = 2 and k = 2, so the answer is the root, 31. For `order_of_key(40)`: at 31 (smaller than 40) go right and add 2 + 1 = 3; at 47 (not smaller than 40) go left, which is empty. The sum is 3, the three scores 12, 25 and 31.

### What it costs

| Operation | Time |
|---|---|
| `insert`, `erase`, `find`, `lower_bound` | O(log n) |
| `find_by_order(k)` | O(log n) |
| `order_of_key(x)` | O(log n) |
| `std::distance`, `std::next(it, k)` | O(n) or O(k): avoid |

The constants are larger than for `std::set`: each node holds an extra number, and the extra calls do pointer chasing. For 10^6 operations, expect a time of roughly one to two times that of a plain set. It stays fast enough for n = 2·10^5.

Laaksonen presents this structure as an "indexed set" that can be used like a sorted array, and states that both calls run in logarithmic time [[book:GCP:80|(p. 66)]]. The book does not cover duplicates: the serial-number trick above is the usual way to handle them.

### Example problem E1: an indexed set

> **Problem.** Start with an empty set of integers. Process q operations, each one of these:
> - `I x`: insert x if it is absent. Print 1 if it was added, 0 if it was already there.
> - `D x`: delete x if present. Print 1 if it was removed, 0 if it was not there.
> - `K k`: print the k-th smallest element, counting from 1, or -1 if the set has fewer than k elements.
> - `R x`: print how many elements are smaller than x. The number x need not be in the set.
>
> Limits: q up to 2·10^5, values between −10^9 and 10^9.

**Plan.**
1. A `set<int>` does the inserts and deletes, but not `K` and `R` quickly. Use the order-statistics tree.
2. `I x`: `insert` returns a pair; its second part tells whether the key was new.
3. `D x`: `erase(x)` returns how many keys were removed (0 or 1).
4. `K k`: check that 1 ≤ k ≤ size. Then `*find_by_order(k - 1)`, because the call counts from 0 and the problem counts from 1.
5. `R x`: `order_of_key(x)`.

{{code: LNG-18/orderset.teach.cpp region=solve}}

The off-by-one in step 4 is the place to look first when a result is wrong: the problem says "k-th smallest, from 1" and the library says "place k, from 0". The range check protects `find_by_order`, which returns `end()` for a place that does not exist and cannot be read.

The program was checked against a brute-force program that keeps a sorted vector and does a linear scan, on 1,000 random small operation lists and 7 hand-made ones. The hand-made ones include an empty set, deleting something absent, inserting something present, asking for the 0th or too-large place, and a query for a value that is not in the set.

**Cost.** Every operation is O(log n): about 2·10^5 × 18 = 3.6 million steps.

**Contest version, without pb_ds.** A sorted vector. Insert and erase move elements, so each costs O(n), but with a small n and a fast memmove this can be quick for n up to a few ten thousand. It is the version to use if the header is not available.

{{code: LNG-18/orderset.contest.cpp region=snippet}}

It passed the same tests. For n = 2·10^5 inserts the vector version does about 10^10 element moves in the worst case, so use it only when q is small or the inserts come in a favourable order.

### Where the picture breaks

- **A paper leaderboard needs a clerk.** The tree updates the place numbers by itself, but it pays O(log n) for it on every insert, including inserts you will never ask about.
- **A leaderboard may hold equal scores.** The tree cannot. The serial trick fixes that, at the price of a pair as the key.
- **Every judge sells the same book.** Not every judge has pb_ds. Check before you rely on it. It is a GCC extension, and a compiler without it will refuse the headers.
- **A leaderboard has a first place.** `find_by_order` counts from 0, and many problems count from 1. The offset is yours to handle.

### Mistakes and misconceptions

> [!watch] Counting from 1 when the call counts from 0
> `find_by_order(k)` gives the element with k smaller ones, so `find_by_order(0)` is the minimum. For "k-th smallest from 1", pass `k - 1`.

> [!watch] Reading find_by_order out of range
> For k ≥ size the call returns `end()`, and `*end()` is not allowed. Check the range first.

> [!watch] Expecting duplicates
> A second `insert(5)` is ignored. Use pairs with a serial number if copies matter, and remember to count with `{x, INT_MIN}` or `{x, INT_MAX}`.

> [!watch] Calling the standard distance or lower_bound
> `distance(s.begin(), s.find(x))` is O(n). Use `order_of_key(x)` (O(log n)).

> [!watch] Forgetting the headers
> Without `<ext/pb_ds/assoc_container.hpp>` and `<ext/pb_ds/tree_policy.hpp>`, and the `using namespace __gnu_pbds;` line, nothing compiles. On a judge without GCC, none of it exists.

> [!watch] Using the special tree for fixed data
> All numbers are known before the first question. "How many are below `x`?" is then `lower_bound` on a sorted vector: the same number of steps, but no pointers, and it compiles everywhere. Take the tree only if elements are added in between.

> [!watch] Believing that `x` must be in the set
> `order_of_key(6)` for {2, 5, 9} returns 2, although 6 does not occur: two elements are smaller. If you add a test "is it there?" and return −1, correct questions get wrong answers.

### Check yourself

**1. Predict the output.**
The set holds 5, 10, 20, 30. What do `*find_by_order(1)` and `order_of_key(25)` return?

<details class="answer">
<summary>Show answer</summary>

The answers are 10 and 3. The tree numbers positions from zero, so position 1 holds the second key, 10. The keys strictly below 25 are 5, 10 and 20. A rank query works even though 25 itself is absent.

</details>

**2. Find the bug.**
A student answers "the k-th smallest, from 1" with `*s.find_by_order(k)`. For the set 5, 10, 20, 30 and k = 1, the program prints 10 instead of 5. Why, and what is the fix?

<details class="answer">
<summary>Show answer</summary>

`find_by_order` counts from 0, so `find_by_order(1)` is the second smallest. Fix: `*s.find_by_order(k - 1)`, after checking that 1 ≤ k ≤ size.

</details>

**3. Choose the tool.**
The numbers are all known in advance, and the only questions are "how many numbers are smaller than x". Which is better: pb_ds or a sorted vector?

<details class="answer">
<summary>Show answer</summary>

A sorted vector with `lower_bound`. Nothing changes between questions, so the tree's advantage (fast updates) is not used, and the vector is simpler and works on every judge.

</details>

**4. Complexity.**
You use `distance(s.begin(), s.lower_bound(x))` on a `std::set` for 10^5 queries over 10^5 elements. About how many steps, and what replaces it in pb_ds?

<details class="answer">
<summary>Show answer</summary>

Up to 10^5 steps per query and 10^10 in all. In pb_ds, `s.order_of_key(x)` does the same in O(log n), so about 1.7 million steps in all.

</details>

**5. Duplicates.**
With the pair-with-serial set, how do you delete exactly one copy of the value 7?

<details class="answer">
<summary>Show answer</summary>

`auto it = s.lower_bound({7, INT_MIN}); if (it != s.end() && it->first == 7) s.erase(it);`. The first pair whose first part is 7 is the copy with the smallest serial.

</details>

**6. Why the node update?**
What number does `tree_order_statistics_node_update` keep in each node, and why does it make `order_of_key` fast?

<details class="answer">
<summary>Show answer</summary>

It keeps the number of nodes in the subtree below (and including) that node. While going down to x, each step to the right adds the size of the left part plus one, so the walk collects the count of smaller keys without visiting them.

</details>

### Variants and extensions

- **An indexed map.** Replace `null_type` by a value type.
- **Reverse order.** Use `greater<int>` as the comparator and `find_by_order(0)` becomes the **largest**.
- **Median of a changing set.** The median is `*find_by_order(size() / 2)` (lower or upper, as the problem defines it).
- **Fenwick tree on ranks.** The standard-C++ alternative, with compression. It is lighter and faster, and needs the values offline: see [[DS-07]].
- **Writing the tree yourself.** Treaps and other balanced trees are in [[DS-15]].

### What to practise next

- **Drill 1:** write the `OrderSet` typedef and the two calls from memory and test on 5 numbers.
- **Drill 2:** write the median of a changing set with `find_by_order`.
- **Drill 3:** write the sorted-vector fallback and check it gives the same answers on 20 random operations.

### Quick recap

- pb_ds is a GCC extension. It gives a `set`-like tree with two extra calls.
- `find_by_order(k)` is the element at place k (from 0). `order_of_key(x)` is how many elements are smaller than x.
- Both cost O(log n), against O(n) for `distance` and `next(it, k)` on a `std::set`.
- The tree holds distinct keys. For duplicates, key on (value, serial).
- Without pb_ds, use a sorted vector if the data is fixed, or a Fenwick tree over compressed ranks.
- Never count from the wrong base: the call counts from 0.
