# Segment Trees
icon: segtree
tier: 4
order: 4
needs: binary-search
line: Answer questions about ranges while the values keep changing.
---
Prefix sums answer range questions at once, but only as long as nothing changes. After each change you would have to rebuild them. A segment tree can do both in $O(\log n)$: change a value, and combine a range.

It is a binary tree over the list. The leaves are the single values. Each node above holds the combined result of its two children, for example their sum or their maximum. The root covers the whole list.

| Operation | What happens |
| --- | --- |
| Change a value | renew the leaf and all nodes above it, one per level |
| Ask about a range | put it together from a few finished nodes, at most two per level |

You can store the tree in a simple array without pointers. With `size` leaves, leaf `i` stands at `size + i`, the parent of node `p` at `p / 2` and its children at `2p` and `2p + 1`.

The way of combining must allow brackets to be moved: `(a + b) + c = a + (b + c)`. That is true for sum, minimum, maximum, gcd and many others. An operation that can be undone, like subtracting, is **not** needed. This is the advantage over prefix sums.

| Tool | Change | Question | Can do |
| --- | --- | --- | --- |
| Plain array | $O(1)$ | $O(n)$ | everything |
| Prefix sums | $O(n)$ | $O(1)$ | sums |
| Fenwick tree | $O(\log n)$ | $O(\log n)$ | mainly sums, very short code |
| Segment tree | $O(\log n)$ | $O(\log n)$ | everything that can be combined |

If whole ranges are changed at once, a note is left at large nodes and passed down later. That is called lazy propagation, and it is the next step after this topic.

Think of it when changes and range questions alternate. Often it is also hidden inside a dynamic program: the table entry you need is the best one within a **range** of earlier values.

The problem here is exactly of this kind.

=== longest-bounded-step-subsequence | gold
You get a list of integers and a number `k`. Leave out any elements, but keep the order of the rest. What remains must be strictly rising, and each element may be at most `k` larger than the one before. Return the largest number of elements that can remain.
@sig int longestGentleRise(vector<int>& nums, int k)
@ex nums = [1,3,9,4,6], k = 2 => 4 :: 1, 3, 4, 6.
@ex nums = [5,5], k = 1 => 1
@ex nums = [1,10], k = 3 => 1
@lim
- 1 to 100,000 values between 1 and 100,000
- `k` is between 1 and 100,000
@lesson
## Idea

Let `best[v]` be the length of the longest allowed selection so far that ends with the **value** `v`. A new element `v` can continue every selection that ends between `v - k` and `v - 1`:

$$best[v] = 1 + \max_{v-k \le u \le v-1} best[u]$$

So for each element you ask for the largest entry in a range and then change one entry. That is precisely what a segment tree can do.

```cpp
int longestGentleRise(vector<int>& nums, int k) {
    const int size = 1 << 17;                      // more than the largest value
    vector<int> tree(2 * size, 0);
    int answer = 0;
    for (int v : nums) {
        int best = 0;
        for (int l = size + max(0, v - k), r = size + v; l < r; l /= 2, r /= 2) {   // l included, r not
            if (l & 1) best = max(best, tree[l++]);
            if (r & 1) best = max(best, tree[--r]);
        }
        best++;
        answer = max(answer, best);
        for (int p = size + v; p > 0; p /= 2) tree[p] = max(tree[p], best);
    }
    return answer;
}
```

With values up to `V` this takes $O(n \log V)$.

## How the question works

`l` and `r` are the borders of the range at the lowest level. If `l` is a **right** child, its parent also covers something outside the range. So take `l` alone and move on. If `r` is a right child, take the one just before it. Then both go up one level. On each level at most two nodes are taken.

## Why the fast method for the longest rise fails

In [[longest-increasing-subsequence]] only the smallest end was kept for each length, because a smaller end was always better. Here an end may be **too small**: from 1 you cannot jump to 9 if `k` is 2. So you need the ends in a certain range, and not only the smallest.

## Mistakes to avoid

- First ask, then change. And the range ends before `v`, so an equal value never continues itself.
- Change with `max`. A later element with the same value can have a shorter selection.
- `v - k` can be negative. Cut it off at 0.

## Try next

Equal neighbours are allowed now, so the selection only must not fall. Which border of the range changes? After that, try [[count-smaller-to-the-right]], where the tree stores sums.
