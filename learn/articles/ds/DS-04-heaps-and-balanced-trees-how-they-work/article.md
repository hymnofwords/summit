## The 60-second version

A dispatcher needs the most urgent job. A heap keeps that job at the root and repairs one path when it is removed. A customer asks for the cheapest ticket **at or above** a budget threshold. A balanced search tree can follow the ordering to that boundary. A linked list lets you change links cheaply once you have the required position, but finding that position can take a full scan.

- A heap is a complete binary tree stored in an array. With places from 1, the parent of `i` is `i / 2` and the children are `2i` and `2i + 1`. Every node is not larger than its children (min-heap), so the top is the minimum ([[DS-04.01]]).
- Push: append and **sift up**. Pop: move the last element to the root and **sift down** by the **smaller** child. Both are `O(log n)`. Building from `n` numbers, from place `n / 2` down to 1, is `O(n)`, not `O(n log n)` ([[DS-04.01]]).
- To keep the `k` largest of a stream, use a **min**-heap of size `k`: its root is the k-th largest. `O(n log k)` ([[DS-04.01]]).
- Heapsort: build a max-heap, then swap the root to the end, shrink, and sink, `n − 1` times. `O(n log n)` in the worst case, no extra memory, not stable. Stopped after `m` rounds, it gives the `m` smallest in order ([[DS-04.02]]).
- A binary search tree keeps smaller keys on the left and larger on the right. Its operations cost `O(height)`, and the height is `n` when the keys arrive sorted. A rotation changes the shape in `O(1)` and keeps the order ([[DS-04.03]]).
- AVL trees (subtree heights differ by at most 1, height at most `1.44 log2 n`) and red-black trees (colour rules, height at most `2 log2(n + 1)`) repair the shape after every change. `std::set` and `std::map` are balanced trees, so every operation is `O(log n)` ([[DS-04.03]], [[DS-04.04]]).
- A set has no `k`-th element and no cheap rank: `distance` on its iterators costs `O(n)`. For fixed keys use a sorted vector. For changing keys use an order-statistic tree, a Fenwick tree over compressed keys, or a treap ([[DS-04.04]]).
- A linked list stores order in `next` and `prev` links. Insert or erase at a held position is `O(1)`. Reaching a position by index is `O(k)`. A sentinel node removes all special cases ([[DS-04.05]]).
- `std::list` keeps iterators valid and has `splice`, but it costs memory and cache misses. For an editor with one cursor, two stacks are simpler ([[DS-04.05]]).

## Use this when

**You need the smallest or the largest element again and again while the data changes.** A heap, or `priority_queue` ([[DS-04.01]]).

**You keep the best** `k` **of a stream.** A heap of size `k`, with the worst of them at the root ([[DS-04.01]]).

**You need the first** `m` **of a sorted order and not the whole order.** Heap pops or `partial_sort` ([[DS-04.02]]).

**You need a worst-case** `O(n log n)` **sort with no extra memory, or you wonder what the library's fallback is.** Heapsort ([[DS-04.02]]).

**You need the next larger or smaller key, an ordered walk, or erase by key, on a set that changes.** `set` or `map`, and know that each step costs `O(log n)` ([[DS-04.03]], [[DS-04.04]]).

**You must explain or estimate the height of a search tree.** The balance rules and the rotations ([[DS-04.03]]).

**You need the rank of a key, or the k-th smallest.** Not a plain `set`. See the options in [[DS-04.04]].

**You remove items from a sequence one by one and need their neighbours, or you move big blocks around.** Arrays `next` and `prev`, or `std::list` with `splice` ([[DS-04.05]]).

**Not this article:**
- The `priority_queue`, `set` and `map` interfaces and their custom comparators: [[LNG-17]] and [[LNG-18]].
- Sorting methods and order statistics: [[SRT-01]] and [[SRT-03]].
- Counting keys below a value over time with a Fenwick tree: [[DS-07]].
- A balanced tree you can extend yourself: [[DS-15]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the bug.

1. **Does a sift down pick the child on the right side of the comparison?** In a min-heap, take the smaller child ([[DS-04.01]]).
2. **Is the index arithmetic from the right base?** From 1: `2i` and `2i + 1`. From 0: `2i + 1` and `2i + 2` ([[DS-04.01]]).
3. **Is the heap the right kind for the job?** The `k` largest need a **min**-heap. `priority_queue<int>` is a max-heap ([[DS-04.01]]).
4. **Does the program ask a set for a rank or an index?** `distance` is `O(n)`. Use a sorted vector or another structure ([[DS-04.04]]).
5. **Does it call the free function lower_bound on a set?** Use the member `s.lower_bound(x)` ([[DS-04.04]]).
6. **Does a tree or a recursion see a sorted input?** A plain tree becomes a chain of height `n`, and recursion may overflow the stack ([[DS-04.03]]).
7. **Does a linked list update its links in the wrong order, or lack a sentinel?** Read the old neighbour before you overwrite the link ([[DS-04.05]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Parent and children (places from 1) | `i / 2`, `2 * i`, `2 * i + 1` |
| Parent and children (places from 0) | `(i - 1) / 2`, `2 * i + 1`, `2 * i + 2` |
| Min-heap in the library | `priority_queue<int, vector<int>, greater<int>> pq;` |
| Build a heap in `O(n)` | `for (int i = n / 2; i >= 1; --i) siftDown(h, i, n);` |
| Keep the `k` largest of a stream | `pq.push(x); if ((int)pq.size() > k) pq.pop();` with a min-heap |
| The `m` smallest in order | `partial_sort(a.begin(), a.begin() + m, a.end());` |
| Heapsort in the library | `make_heap(v.begin(), v.end()); sort_heap(v.begin(), v.end());` |
| First key not below `x` | `s.lower_bound(x)`, the member function |
| Key before an iterator | `*prev(it)`, after a check that `it != s.begin()` |
| Erase while walking | `it = s.erase(it);` |
| `k`-th smallest of fixed keys | sort once, then `a[k - 1]` |
| Rank of `x` among fixed keys | `lower_bound(a.begin(), a.end(), x) - a.begin()` |
| Insert after place `p` in arrays | `nx[id] = nx[p]; pv[id] = p; pv[nx[p]] = id; nx[p] = id;` |
| Erase place `p` | `nx[pv[p]] = nx[p]; pv[nx[p]] = pv[p];` |
| Move a whole list into another | `a.splice(a.end(), b);` |

**Numbers to remember.** A heap of `10^6` elements is about 20 levels deep. Building it takes at most `10^6` swaps, and `10^6` pushes of decreasing numbers about `2·10^7`. A red-black tree of `10^6` keys is at most about 40 levels deep. A search of a sorted `vector` needs at most 20 comparisons. In a test on one PC, `10^6` random look-ups took about `0.65` seconds in a `set` and about `0.11` seconds in a sorted `vector`. An AVL tree of height `h` has at least 1, 2, 4, 7, 12, 20 nodes for `h` = 1 to 6.

**The three most common bugs.** A sift down that follows the larger child. A rank taken with `distance` on a set. A plain binary search tree fed sorted keys.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a heap of free times (01), the exact bottom-up heap build (02), the nearest key in a changing set (03), and a linked list with a sentinel (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/DS-04/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Busy counters

Read `k` and `n` (`1 ≤ k ≤ n ≤ 2·10^5`), then `n` service times between `1` and `10^9`. There are `k` counters, all free at time `0`. The customers come in the given order. Each customer goes to the counter that becomes free first (any of them if several are free at once), starts at that moment, and needs the given time. Print the time at which each customer finishes, one per line. The times can reach `2·10^14`.

**Sample input**

```input
2 5
4 2 3 1 5
```

**Sample output**

```output
4
2
5
5
10
```

<details class="spoiler">
<summary>Hint for 01</summary>

Keep the times at which the counters become free in a **min**-heap, with `k` zeros at the start. For each customer, take the smallest time, add the service time, push it back, and print it. The sum needs `long long`. With `priority_queue`, the min-heap form is `priority_queue<ll, vector<ll>, greater<ll>>`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One counter, so the customers wait in line

```input
1 3
7 7 7
```

```output
7
14
21
```

**Test 2** — Four counters and four customers, nobody waits

```input
4 4
5 4 3 2
```

```output
5
4
3
2
```

**Test 3** — One counter and three service times of the largest size, so the total passes the `int` limit

```input
1 3
1000000000 1000000000 1000000000
```

```output
1000000000
2000000000
3000000000
```

**Test 4** — Three counters and seven equal service times

```input
3 7
2 2 2 2 2 2 2
```

```output
2
2
2
4
4
4
6
```

</details>

#### 02 · Build the heap

Read `n` (`1 ≤ n ≤ 2·10^5`), then `n` integers between `−10^9` and `10^9`. Treat them as the places `1` to `n` of a min-heap and build it in place with the bottom-up method: for `i` from `n / 2` down to `1`, sink the element at place `i`. A sink looks at the children `2i` and `2i + 1` that exist, takes the smaller child (the left one if they are equal), and swaps with it only if the child is **strictly smaller** than the element. Then it continues from the child's place, and stops when no swap is made. Print the number of swaps on the first line, and the array after the build on the second line.

**Sample input**

```input
9
9 6 8 2 4 1 7 3 5
```

**Sample output**

```output
5
1 2 7 3 4 8 9 6 5
```

<details class="spoiler">
<summary>Hint for 02</summary>

Use places from 1 and keep `a[0]` unused, so that the children of `i` are `2i` and `2i + 1`. Check `c + 1 <= n` before you read the second child. The comparisons must be strict, so equal numbers never swap. The number of swaps fits in `int`, but `long long` is safe.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — One number

```input
1
5
```

```output
0
5
```

**Test 2** — An increasing array, which is a heap already

```input
4
1 2 3 4
```

```output
0
1 2 3 4
```

**Test 3** — A decreasing array

```input
5
5 4 3 2 1
```

```output
3
1 2 3 5 4
```

**Test 4** — Six equal numbers, so no swap is allowed

```input
6
2 2 2 2 2 2
```

```output
0
2 2 2 2 2 2
```

</details>

#### 03 · Closest key

Read `q` (`1 ≤ q ≤ 2·10^5`), then `q` commands on a set of integers that starts empty. `+ x` adds `x` (nothing happens if it is already there). `- x` removes `x` (nothing happens if it is absent). `? x` prints the key of the set that is closest to `x`. If two keys are equally close, print the smaller one. If the set is empty, print `none`. All numbers `x` lie between `−10^9` and `10^9`.

**Sample input**

```input
7
? 5
+ 10
+ 20
? 14
? 15
- 10
? 14
```

**Sample output**

```output
none
10
10
20
```

<details class="spoiler">
<summary>Hint for 03</summary>

Use a `set<int>` and the **member** function `lower_bound`. It returns the first key that is not below `x`. The closest key is either that one or the key before it. Handle the cases where there is no key before it, or none at or after it. The difference `x − key` can be `2·10^9`, which fits in `int` with little room to spare, so `long long` is the safe choice.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — The extreme values as queries

```input
4
+ 7
? -1000000000
? 1000000000
? 7
```

```output
7
7
7
```

**Test 2** — The two extreme keys and a query in the middle

```input
3
+ -1000000000
+ 1000000000
? 0
```

```output
-1000000000
```

**Test 3** — Adding and removing the same key twice

```input
5
+ 3
+ 3
- 3
- 3
? 3
```

```output
none
```

**Test 4** — Queries below, between and above the keys

```input
6
+ 1
+ 4
? 2
? 3
? 100
? -100
```

```output
1
4
4
1
```

</details>

#### 04 · Row of friends

Read `n` and `q` (`1 ≤ n, q ≤ 2·10^5`). A row holds the items `1` to `n` from left to right. Each of the `q` commands names an item that is still in the row. `D x` prints two numbers: the item on the left of `x` and the item on the right of `x`, with `0` where there is none. Then `x` leaves the row. `F x` moves the item `x` to the front of the row (nothing changes if it is there already) and prints nothing. After all the commands, print the items that remain, from left to right, on one line, or `empty` if none remain.

**Sample input**

```input
5 4
D 3
F 5
D 2
D 5
```

**Sample output**

```output
2 4
1 4
0 1
1 4
```

<details class="spoiler">
<summary>Hint for 04</summary>

Keep two arrays `nx` and `pv`, with place `0` as a sentinel that stands for both ends, so that the row is a ring. Erasing an item is two assignments. Moving to the front is an erase, followed by an insert after the sentinel. Read the old neighbour before you overwrite a link. A final walk from the sentinel prints the row.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — The only item leaves

```input
1 1
D 1
```

```output
0 0
empty
```

**Test 2** — Moving items to the front, including one that is first already

```input
3 3
F 3
F 3
F 1
```

```output
1 3 2
```

**Test 3** — Every item leaves, from the front

```input
4 4
D 1
D 2
D 3
D 4
```

```output
0 2
0 3
0 4
0 0
empty
```

**Test 4** — A mix of moves and removals

```input
6 6
F 4
D 3
F 6
D 4
F 1
D 5
```

```output
2 5
6 1
2 0
1 6 2
```

</details>
