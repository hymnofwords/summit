# Merge Intervals
icon: interval
tier: 2
order: 3
needs: two-pointers
line: Sort ranges on a number line, then join, insert, subtract or choose them in one pass.
---
An interval has a start and an end on the number line: a meeting, a booking, a painted piece of wall. Unsorted, every interval could touch every other one. Sorted by start, only the one you are building right now can still reach the next one. That turns the comparison of all pairs into a single pass.

@figure

Everything here rests on one question: do two intervals share a point? Take the later of the two starts and the earlier of the two ends. If that start is not behind that end, they overlap. In code: `max(starts) <= min(ends)`. The picture shows it for four cases.

| Kind | How it moves | Good for |
| --- | --- | --- |
| Sort by start, one pass | carry the end reached so far | finding overlaps, merging, inserting |
| Two sorted lists | one pointer in each list | subtracting or intersecting |
| Sort by end, one pass | keep whoever finishes first | choosing as many as possible |

Without sorting, the single pass is not slow but wrong. And before you write anything, find out whether the ends belong to the intervals. If they do, `[1, 4]` and `[4, 5]` share the point 4. If the end does not belong, `[1, 4)` and `[4, 5)` share nothing. In the code this is only the difference between `<=` and `<`, but it decides about right and wrong.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Compare all pairs | $O(n^2)$ | $O(1)$ |
| Sort, then one pass | $O(n \log n)$ | $O(n)$ |
| Insert into a sorted list | $O(n)$ | $O(n)$ |

Think of this topic when ranges may collide, when you need what they cover together, what remains after taking some away, or how many fit without touching. If the question is how many are open at the same time, look at Line Sweep.

First you find, merge and insert within one list. Then you subtract one list from another, and finally you choose as many intervals as possible.

=== detect-overlapping-intervals | bronze | | One sorted list
You get a list of intervals `[start, end]` in any order. Both ends belong to the interval, so `[1,4]` and `[4,5]` share the point 4. Return `true` if at least two of the intervals share a point.
@sig bool anyOverlap(vector<vector<int>>& intervals)
@ex intervals = [[7,9],[1,3],[4,6]] => false
@ex intervals = [[5,8],[1,5]] => true :: Both contain 5.
@ex intervals = [[2,2]] => false :: There is only one interval.
@lim
- 1 to 10,000 intervals with numbers from 0 to 100,000
@lesson
## Idea

Sort by start. Then compare each interval only with the one right before it. If it starts before the other one has ended, they overlap.

```cpp
bool anyOverlap(vector<vector<int>>& intervals) {
    sort(intervals.begin(), intervals.end());
    for (size_t i = 1; i < intervals.size(); i++)
        if (intervals[i][0] <= intervals[i - 1][1]) return true;
    return false;
}
```

Sorting costs $O(n \log n)$, the pass $O(n)$. Comparing all pairs would take 50 million steps here.

## Why neighbours are enough

Suppose no two neighbours overlap. Then each interval ends before the next one starts, that one ends before the one after it starts, and so on. The whole chain is cleanly separated, so no pair at all can overlap. Turned around: if any pair overlaps, some two neighbours do too.

This proof is only about **whether** there is an overlap. It does not say that you can count all overlapping pairs by looking at neighbours. `[0,100]` overlaps with everything inside it, not only with the next one.

## Mistakes to avoid

Use `<=`, because the ends belong to the intervals. For meetings that may follow each other directly, it would be `<`.

## Try next

Return how many pairs overlap. What is the largest possible number, and which type do you need for it?

=== merge-overlapping-intervals | silver | core | One sorted list
You get a list of intervals `[start, end]` in any order. Both ends belong to the interval. Join all intervals that share a point, including those that only touch, until no two share a point any more. Return the result sorted by start.
@sig vector<vector<int>> joinAll(vector<vector<int>>& intervals)
@ex intervals = [[6,8],[1,4],[3,5]] => [[1,5],[6,8]]
@ex intervals = [[1,9],[2,3],[9,10]] => [[1,10]] :: 2 to 3 lies inside, and 9 to 10 touches the end.
@lim
- 1 to 10,000 intervals with numbers from 0 to 10,000
@lesson
## Idea

Sort by start and keep the interval you are building. If the next one starts inside it or at its end, extend it. If not, it is finished and a new one begins.

```cpp
vector<vector<int>> joinAll(vector<vector<int>>& intervals) {
    sort(intervals.begin(), intervals.end());
    vector<vector<int>> out;
    for (auto& cur : intervals) {
        if (!out.empty() && cur[0] <= out.back()[1]) out.back()[1] = max(out.back()[1], cur[1]);
        else out.push_back(cur);
    }
    return out;
}
```

Time $O(n \log n)$ because of the sorting.

## Do not forget the `max`

The next interval can lie completely inside the current one, like `[2,3]` in `[1,9]`. If you simply take over its end, the large interval shrinks to 3. Many simple tests do not notice this.

## Why sort by start?

When you reach an interval, everything that starts earlier is already part of the result. So only the last interval in the result can touch the new one: all earlier ones ended before the last one began. Sorted by end, a long interval that comes late could reach back over many finished ones.

The result needs no more sorting. New intervals are only added at the end, and always further right.

## Try next

Return for each joined interval how many of the original ones it contains.

=== insert-into-disjoint-intervals | silver | | One sorted list
You get a list of intervals that is already sorted by start and in which no two share a point. A further interval `newInterval` is added. Both ends belong to an interval, so touching ones must be joined. Return the new list, again sorted and without shared points.
@sig vector<vector<int>> addInterval(vector<vector<int>>& intervals, vector<int>& newInterval)
@ex intervals = [[1,2],[4,6],[8,9],[12,15]], newInterval = [5,8] => [[1,2],[4,9],[12,15]] :: The new one connects 4 to 6 with 8 to 9.
@ex intervals = [], newInterval = [3,7] => [[3,7]]
@lim
- 0 to 10,000 intervals with numbers from 0 to 100,000
@lesson
## Idea

The list is already in order, so do not sort it again. Walk through it once in three parts:

1. Intervals that end before the new one starts: copy them.
2. Intervals that touch the new one: swallow them, so that the new one grows.
3. All others: copy them.

```cpp
vector<vector<int>> addInterval(vector<vector<int>>& intervals, vector<int>& newInterval) {
    vector<vector<int>> out;
    size_t i = 0, n = intervals.size();
    int start = newInterval[0], end = newInterval[1];
    while (i < n && intervals[i][1] < start) out.push_back(intervals[i++]);
    while (i < n && intervals[i][0] <= end) {
        start = min(start, intervals[i][0]);
        end = max(end, intervals[i][1]);
        i++;
    }
    out.push_back({start, end});
    while (i < n) out.push_back(intervals[i++]);
    return out;
}
```

Every interval is looked at once: $O(n)$.

## Why there are only three parts

The old intervals are sorted and separate. So those that touch the new one stand next to each other in the list. Before them are only earlier ones, after them only later ones.

## Mistakes to avoid

- Both ends can move. The first swallowed interval may start earlier than the new one, the last one may end later.
- The new interval is written once, after the second part. This also works when nothing touches it, or when the list is empty.
- The first loop uses `<` and the second `<=`. An interval that ends exactly at `start` must be swallowed.

You could find the place with binary search. But the result has to be copied anyway, so the total stays $O(n)$.

## Try next

Insert many intervals at once. When is it better to add them all and merge?

=== interval-set-subtraction | silver | | Two sorted lists
You get two lists of intervals, `a` and `b`. Each list is sorted, and its intervals do not overlap. Here the start belongs to the interval and the end does not: `[2, 5)` covers 2, 3 and 4. Return the parts of `a` that `b` does not cover, sorted, as intervals of the same kind.

Two intervals of `a` may touch. Do not join what remains of them.
@sig vector<vector<int>> cutAway(vector<vector<int>>& a, vector<vector<int>>& b)
@ex a = [[0,8],[10,12]], b = [[2,3],[6,11]] => [[0,2],[3,6],[11,12]]
@ex a = [[4,7]], b = [[1,9]] => [] :: Everything is covered.
@ex a = [[1,3],[3,5]], b = [] => [[1,3],[3,5]] :: They touch but stay separate.
@lim
- Both lists have 0 to 100,000 intervals
- Numbers are between 0 and 1,000,000,000
@lesson
## Idea

Go through `a`, and for each interval move a cursor from its start to its end. Everything the cursor passes before the next interval of `b` begins is left over. Then the cursor jumps to the end of that interval.

```cpp
vector<vector<int>> cutAway(vector<vector<int>>& a, vector<vector<int>>& b) {
    vector<vector<int>> out;
    size_t j = 0;
    for (auto& iv : a) {
        int at = iv[0], end = iv[1];
        while (j < b.size() && b[j][1] <= at) j++;            // completely before us
        for (size_t k = j; k < b.size() && b[k][0] < end; k++) {
            if (b[k][0] > at) out.push_back({at, b[k][0]});
            at = max(at, b[k][1]);
        }
        if (at < end) out.push_back({at, end});
    }
    return out;
}
```

## Why there are two indexes for `b`

`j` skips what lies completely before the current interval. It never goes back, because later intervals of `a` start even further right. `k` runs over the ones that cut into the current interval. Only the last of these can also reach into the next interval of `a`, so only that one is looked at again. The total is $O(|a| + |b|)$.

If you moved `j` itself past an interval that is still needed for the next one of `a`, you would lose it.

## Why the end does not belong here

With such half-open intervals, cutting is clean. `[0, 8)` without `[2, 3)` is `[0, 2)` and `[3, 8)`, and the numbers are simply taken over. If both ends belonged, you would have to write 1 and 4 here, and with decimal numbers it would not work at all.

## Mistakes to avoid

Write a piece only when it is not empty. That is what `b[k][0] > at` and `at < end` are for.

## Try next

Return what both lists have in common. Which pointer moves on after each comparison?

=== max-non-overlapping-intervals | silver | core | Sorting by end
You get a list of time intervals `[start, end]`. Choose as many as possible so that no two overlap. One may begin at the very moment another one ends. Return how many you can choose.
@sig int mostCompatible(vector<vector<int>>& intervals)
@ex intervals = [[1,8],[2,4],[4,6],[5,9]] => 2 :: Take 2 to 4 and 4 to 6.
@ex intervals = [[1,3],[1,3]] => 1
@lim
- 1 to 200,000 intervals with 1 ≤ `start` < `end` ≤ 1,000,000,000
@lesson
## Idea

This time sort by the **end**. Then go through the list and take every interval that starts after the last chosen one has ended.

```cpp
int mostCompatible(vector<vector<int>>& intervals) {
    sort(intervals.begin(), intervals.end(), [](auto& x, auto& y) { return x[1] < y[1]; });
    int count = 0, freeFrom = 0;
    for (auto& iv : intervals)
        if (iv[0] >= freeFrom) { count++; freeFrom = iv[1]; }
    return count;
}
```

Sorting costs $O(n \log n)$, the pass $O(n)$.

## Why the earliest end is right

Take the interval that ends first, and any best solution. If that solution does not contain it, replace its first interval with ours. Ours ends no later, so everything after it still fits, and the number is the same. So there is always a best solution that begins with our choice. After that the same argument holds for the rest.

In plain words: whoever finishes first leaves the most room for the others.

## Two rules that sound good and are wrong

- **Take the one that starts first.** `[1,100]` would block `[2,3]` and `[4,5]`.
- **Take the shortest one.** In `[1,5]`, `[4,7]`, `[6,10]` the shortest one in the middle blocks both others.

## Looking back at this topic

| Problem | Sorted by | What is carried along |
| --- | --- | --- |
| [[detect-overlapping-intervals]] | start | the previous interval |
| [[merge-overlapping-intervals]] | start | the interval being built |
| [[insert-into-disjoint-intervals]] | already sorted | the growing new interval |
| [[interval-set-subtraction]] | both sorted | a cursor |
| this one | end | the last end |

## Try next

Give each interval a reward and look for the largest total. Find a small example where our rule fails. This becomes a dynamic program: [[maximum-nonoverlapping-interval-reward]].
