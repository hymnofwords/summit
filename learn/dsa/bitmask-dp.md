# Bitmask DP
icon: mask
tier: 4
order: 2
needs: linear-dp, bit-manipulation
line: Use a whole set as the state, written as the bits of a single number.
---
Sometimes neither a position nor a sum is enough as a state. You have to know exactly **which** elements have been used. Then the set itself is the state. A set of up to about 20 elements fits into one integer: bit `i` is 1 if element `i` is in it. This number is called a mask, and it can be used directly as an index of a table.

| What you want | In code |
| --- | --- |
| Is `i` in it? | `mask >> i & 1` |
| Add `i` | `mask \| (1 << i)` |
| Remove `i` | `mask & ~(1 << i)` |
| All `n` elements | `(1 << n) - 1` |
| Go through all subsets of `mask` | `for (s = mask; s; s = (s - 1) & mask)` |

The order comes for free. If you add an element, the number gets larger. So go through the masks from 0 upwards, and all smaller sets are ready.

Why does it help? There are $n!$ orders in which elements can be used, but only $2^n$ sets. All orders of the same set lead to the same state. For 15 elements that means about 33,000 states instead of more than a trillion orders.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Try all orders | $O(n!)$ | $O(n)$ |
| One set as the state, add one element | $O(2^n \cdot n)$ | $O(2^n)$ |
| Set and last element | $O(2^n \cdot n^2)$ | $O(2^n \cdot n)$ |
| Split every set into two | $O(3^n)$ | $O(2^n)$ |

The limits give it away: if `n` is at most 20 or so, and everything else can be large, think of masks. Typical tasks are assigning people to jobs, round trips through all places, and packing things into boxes.

The one problem here packs numbers into groups with a limit. It also shows how to keep **two** things per set and which of them comes first.

=== minimum-groups-within-sum-limit | silver
You get a list of positive integers and a number `limit`. No value is larger than `limit`. Divide all values into groups so that the sum of each group is at most `limit`. Return the smallest number of groups.
@sig int fewestBoxes(vector<int>& values, int limit)
@ex values = [5,4,6,3], limit = 9 => 2 :: 5 + 4 and 6 + 3.
@ex values = [7,7], limit = 9 => 2
@lim
- 1 to 17 values
- `limit` and the values are between 1 and 1,000,000,000
@lesson
## Idea

Pack the values one after the other. Only the last group is open: a value either fits into it, or it opens a new one. For every set of packed values remember the best situation as a pair: **how many groups**, and **how full the last one is**. Fewer groups are better. With the same number, a less full last group is better.

```cpp
int fewestBoxes(vector<int>& values, int limit) {
    int n = values.size();
    vector<pair<int, long long>> dp(1 << n, {INT_MAX, 0});
    dp[0] = {1, 0};                                // one empty group is open
    for (int mask = 0; mask < (1 << n); mask++)
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) continue;
            auto [groups, load] = dp[mask];
            if (load + values[i] <= limit) load += values[i];
            else { groups++; load = values[i]; }
            auto& target = dp[mask | 1 << i];
            target = min(target, {groups, load});
        }
    return dp[(1 << n) - 1].first;
}
```

Time $O(2^n \cdot n)$: with 17 values about two million steps.

## Why the better pair is really better

- **Same number of groups, less load:** whatever still fits for the fuller one fits here too.
- **One group fewer, however full:** you can simply open a new group. Then you have as many groups as the other one, and yours is empty.

So a set needs only its best pair. Without this argument you would have to keep all of them.

A pair in C++ is compared by its first part and then by its second. That is exactly this order.

## Why trying largest first is not safe

Packing the large values first and putting each into the first group with room is a good rule of thumb, but it can need one group too many. Take the limit 10 and the values 5, 4, 3, 3, 3, 2. The rule fills one group with 5 and 4, the next with three 3s, and the 2 needs a third. But 5 + 3 + 2 and 4 + 3 + 3 use only two.

## Mistakes to avoid

- Start with **one** empty group. With 0 groups the first value would be put into a group that does not exist.
- Two values can add up to two billion. That is just below the limit of 32 bits, but use 64 bits to be safe.

## Try next

Write a second version: first mark all sets that fit into one group. Then `dp[mask]` is the smallest `dp[mask without s] + 1` over all fitting subsets `s`. Compare the time, $O(3^n)$.
