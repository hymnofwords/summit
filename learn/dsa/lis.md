# Longest Increasing Subsequence
icon: ascent
tier: 3
order: 6
needs: linear-dp, binary-search
line: Find the longest rising selection, and speed the search up from n² to n log n.
---
A subsequence keeps some elements of a list in their order and leaves out the rest. The longest increasing one, LIS for short, is a classic because it can be solved in two ways, and the step from the slow one to the fast one is used in many other tasks.

**The direct way.** Let `dp[i]` be the length of the longest rising subsequence that **ends** at element `i`. Its predecessor is an earlier, smaller element with the largest `dp`. Search all of them, and you need $O(n^2)$ time.

**The fast way.** For each length remember only one number: the smallest value with which a rising subsequence of this length can end. The smaller the end, the easier it is to continue. These numbers are always sorted. So binary search finds the place of each new element.

| Kind | What you search | Good for |
| --- | --- | --- |
| Strictly rising | first end that is `>=` the new value | LIS |
| Equal values allowed | first end that is `>` the new value | longest non-falling subsequence |
| Sorted by end, with rewards | the last interval that ends in time | choosing intervals with rewards |

The second pattern behind it is more general: **sort first, then find the best predecessor by binary search.**

| Approach | Time | Extra memory |
| --- | --- | --- |
| Try all selections | $O(2^n)$ | $O(n)$ |
| Best predecessor by searching | $O(n^2)$ | $O(n)$ |
| Smallest ends with binary search | $O(n \log n)$ | $O(n)$ |

Think of it when elements have to be chosen in an order in which each one fits the one before: rising numbers, boxes that fit into each other, appointments that follow each other.

First comes the classic itself. Then intervals with rewards, where the same idea of searching for the predecessor helps.

=== longest-increasing-subsequence | silver | core
You get a list of integers. Leave out any of them, but keep the order of the rest. What remains must be strictly rising, so equal values are not allowed next to each other. Return the largest number of elements that can remain.
@sig int longestRise(vector<int>& nums)
@ex nums = [4,1,3,2,6] => 3 :: For example 1, 3, 6.
@ex nums = [5,5] => 1
@ex nums = [2,8,3,4,5] => 4 :: 2, 3, 4, 5.
@lim
- 1 to 1,000 values between -10,000 and 10,000
@lesson
## Idea

Keep a list `ends`. Its entry number `k` is the smallest value with which a rising selection of length `k + 1` can end so far. For each new value there are two cases:

- It is larger than all entries. Then it extends the longest selection, so append it.
- Otherwise it replaces the first entry that is not smaller. A selection of that length can now end lower.

```cpp
int longestRise(vector<int>& nums) {
    vector<int> ends;
    for (int v : nums) {
        auto it = lower_bound(ends.begin(), ends.end(), v);
        if (it == ends.end()) ends.push_back(v);
        else *it = v;
    }
    return ends.size();
}
```

Time $O(n \log n)$.

## An example

For `[2, 8, 3, 4, 5]`:

| New value | `ends` afterwards |
| --- | --- |
| 2 | 2 |
| 8 | 2 8 |
| 3 | 2 3 |
| 4 | 2 3 4 |
| 5 | 2 3 4 5 |

The 3 replaces the 8. Two elements ending in 3 are better than two ending in 8, because the 4 fits only behind the 3.

## Careful: `ends` is not the answer itself

Its **length** is right, but its content is often not a real selection. For `[2, 5, 1]` it ends as `1 5`, although the 1 comes after the 5. Each entry is the best end for its own length, and they may come from different selections.

## The direct way

`dp[i] = 1 + ` the largest `dp[j]` with `j < i` and `nums[j] < nums[i]`. With 1,000 values these are only half a million comparisons, so that would be fast enough here. It is also the easier one to change when the condition is more complicated.

## Strict or not

`lower_bound` finds the first entry that is not smaller. An equal value is replaced, so it never makes the selection longer. If equal values are allowed, use `upper_bound`.

## Try next

Return the selection itself. For each element, remember its predecessor.

=== maximum-nonoverlapping-interval-reward | gold
You get a list of jobs `[start, end, reward]`. A job occupies all days from `start` to `end`, both included. Choose jobs so that no two of them share a day and the sum of the rewards is as large as possible. Return this sum.
@sig long long bestJobs(vector<vector<int>>& intervals)
@ex intervals = [[1,3,5],[4,6,6],[2,8,10]] => 11 :: The first two together beat the 10.
@ex intervals = [[1,4,5],[4,7,5]] => 5 :: Both need day 4.
@lim
- 1 to 200,000 jobs with 1 ≤ `start` ≤ `end` ≤ 1,000,000,000
- Rewards are between 1 and 1,000,000,000
@lesson
## Idea

Sort the jobs by their **end**. Let `dp[k]` be the best sum with the first `k` jobs. For the last of them there are two choices:

- Leave it: `dp[k - 1]`.
- Take it: its reward plus the best sum of all jobs that end **before** it starts. In the sorted list these are the first `p` jobs, and binary search finds `p`.

```cpp
long long bestJobs(vector<vector<int>>& intervals) {
    sort(intervals.begin(), intervals.end(), [](auto& x, auto& y) { return x[1] < y[1]; });
    int n = intervals.size();
    vector<long long> dp(n + 1, 0);
    for (int k = 1; k <= n; k++) {
        auto& job = intervals[k - 1];
        int p = partition_point(intervals.begin(), intervals.end(), [&](auto& x) { return x[1] < job[0]; }) - intervals.begin();
        dp[k] = max(dp[k - 1], dp[p] + job[2]);
    }
    return dp[n];
}
```

Sorting and searching both cost $O(n \log n)$.

## Why the greedy way fails now

In [[max-non-overlapping-intervals]] you always took the job that ended first. That was right, because all jobs were worth the same. Now a long job with a large reward can beat several short ones, or lose to them. No simple rule decides this in advance. So compare both choices.

## Why sort by the end

Then all jobs that end before a certain day form a beginning of the list. And for beginnings the table already has an answer. Sorted by start this would not be true.

## Mistakes to avoid

- The end day belongs to the job. So the earlier one must end **strictly** before the start. If it said "may begin on the same day", it would be `<=`.
- The sum can reach 200 trillion.

## The common pattern

| Problem | Order | What binary search finds |
| --- | --- | --- |
| [[longest-increasing-subsequence]] | given | the length that the value can continue |
| this one | sorted by end | the last job that fits before |

## Try next

You may take at most `k` jobs. Which direction does the table need in addition?
