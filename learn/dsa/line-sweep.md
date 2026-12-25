# Line Sweep
icon: sweep
tier: 3
order: 10
needs: intervals, binary-search
line: Move a line over all intervals and stop only where something begins or ends.
---
Imagine a vertical line that moves over the intervals from left to right. It counts how many of them it touches. This number changes only where an interval begins or ends. So you do not have to look at every point, only at these events. An interval becomes two of them: +1 at its start, -1 at its end. Sort them, walk through them and keep the current number.

@figure

An interval lights up as long as the line touches it. The number changes only at a start or an end. So a single pass over the sorted events finds the largest value.

| Kind | What the line carries | Good for |
| --- | --- | --- |
| Counter | a number that goes up and down | most at the same time, limits |
| Heap of open intervals | which ones are still running | assigning rooms, highest one |
| Two sorted lists | all starts, all ends | how many cover a certain point |

Most mistakes happen when a start and an end lie at the **same** place. Does `[1, 4]` overlap with `[4, 6]`? If the end belongs to the interval, yes: then the starts come first. If it does not belong, no: then the ends come first.

And if the line has to know **which** interval has just ended, a counter is not enough. Then it carries a heap.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Check all intervals at each start | $O(n^2)$ | $O(1)$ |
| Sort the events, one pass | $O(n \log n)$ | $O(n)$ |
| Difference array, small numbers up to $C$ | $O(n + C)$ | $O(C)$ |

Use it when a task asks how much is going on at the same time, whether a load ever gets too high, which room becomes free next, or how an outline changes along a line.

You begin with the largest overlap and with covered points. Then come loads and the assignment of groups with a heap. After that you answer questions about single points, and the outline of many blocks closes the ladder.

=== maximum-concurrent-intervals | bronze
You get a list of time intervals `[start, end]`. All starts and ends are different numbers. An interval is active from its start to its end. Return the largest number of intervals that are active at the same time.
@sig int busiest(vector<vector<int>>& intervals)
@ex intervals = [[1,6],[3,9],[7,10],[4,5]] => 3 :: Between 4 and 5.
@ex intervals = [[1,2],[3,4]] => 1
@lim
- 1 to 200,000 intervals with numbers from 1 to 1,000,000,000
@lesson
## Idea

Forget which start belongs to which end. All you need is a sorted list of changes: somebody comes, somebody leaves. Walk through it, count, and remember the largest number.

```cpp
int busiest(vector<vector<int>>& intervals) {
    vector<pair<int, int>> events;
    for (auto& iv : intervals) { events.push_back({iv[0], 1}); events.push_back({iv[1], -1}); }
    sort(events.begin(), events.end());
    int now = 0, best = 0;
    for (auto& [at, change] : events) {
        now += change;
        best = max(best, now);
    }
    return best;
}
```

Sorting `2n` events costs $O(n \log n)$.

## Why the events are enough

Between two events nothing changes. So every number that ever occurs also occurs directly after an event. You miss nothing if you look only there.

## Equal times

All times are different here, so the order is clear. In other tasks it is not. A pair is sorted by time and then by change, so at equal times the -1 comes first. That fits intervals whose end does **not** belong to them. If the end belongs, the +1 must come first.

## Try next

Return also a moment at which the largest number is reached. Then return all periods with the largest number.

=== count-covered-points | bronze
You get a list of intervals `[start, end]`. Each one covers all whole numbers from `start` to `end`, both included. Return how many different whole numbers are covered by at least one interval.
@sig int coveredCount(vector<vector<int>>& intervals)
@ex intervals = [[2,4],[4,6],[9,9]] => 6 :: 2, 3, 4, 5, 6 and 9.
@ex intervals = [[1,3],[2,2]] => 3
@lim
- 1 to 100 intervals with numbers from 1 to 100
@lesson
## Idea

The numbers are small, so you need no sorting. Write the changes straight into an array: `+1` at the start and `-1` right behind the end. Then walk over it with a running total. Every number at which the total is positive is covered.

```cpp
int coveredCount(vector<vector<int>>& intervals) {
    vector<int> change(102, 0);
    for (auto& iv : intervals) { change[iv[0]]++; change[iv[1] + 1]--; }
    int now = 0, covered = 0;
    for (int x = 1; x <= 100; x++) {
        now += change[x];
        covered += now > 0;
    }
    return covered;
}
```

Time $O(n + C)$ for numbers up to `C`.

## Why one place behind the end

The end itself is covered. So the change comes only at `end + 1`. With `-1` at `end` you would lose the last number of each interval. In the example `[9, 9]` nothing would be left at all.

## Why nothing is counted twice

You count numbers and not intervals. Whether a number is covered once or five times, `now > 0` is true exactly once.

## When an array is not possible

With numbers up to a billion the array would be too large. Then merge the intervals as in [[merge-overlapping-intervals]] and add up the lengths.

## Try next

Count the numbers covered by at least two intervals. Which character changes?

=== load-stays-within-capacity | silver
You get a list of loads `[amount, from, to]` and a number `capacity`. A load is there from position `from` on, but no longer at position `to`. Return `true` if the sum of all loads is never larger than `capacity`.
@sig bool staysBelow(vector<vector<int>>& demands, int capacity)
@ex demands = [[5,0,4],[3,4,8]], capacity = 5 => true :: At 4 the first one is gone already.
@ex demands = [[5,0,4],[3,3,8]], capacity = 7 => false :: At 3 both are there.
@lim
- 1 to 1,000 loads with amounts from 1 to 100
- Positions are between 0 and 1,000
- `capacity` is between 1 and 100,000
@lesson
## Idea

Now each change has a weight: `+amount` where the load is put on, `-amount` where it is taken off. The running total is the current load. As soon as it is too large, the answer is no.

```cpp
bool staysBelow(vector<vector<int>>& demands, int capacity) {
    vector<int> change(1001, 0);
    for (auto& d : demands) { change[d[1]] += d[0]; change[d[2]] -= d[0]; }
    int now = 0;
    for (int c : change) {
        now += c;
        if (now > capacity) return false;
    }
    return true;
}
```

Time $O(n + C)$ with positions up to `C`.

## Compare with the last problem

| | [[count-covered-points]] | here |
| --- | --- | --- |
| Does the end belong? | yes | no |
| Where does the minus stand? | at `end + 1` | at `to` |

So read exactly what happens at the end. In a car, the passenger who gets out at stop 4 makes room for the one who gets in there.

## Good to know

All changes at one position are added up before the test. So it does not matter in which order loads come and go at the same place. With sorted events you would have to handle the minus first.

## Try next

Return the smallest capacity that is enough.

=== assign-intervals-to-groups | silver
You get a list of intervals `[start, end]`. Both ends belong to them. Two intervals collide if they share a point, so touching is a collision too. Give each interval the number of a group, 1, 2, 3 and so on, so that no two in a group collide.

Do it like this: go through the intervals by rising start, and for equal starts in the order of the list. Each one gets the **smallest** number that is free. Only if every group used so far collides, open a new one. Return the numbers in the order of the input.
@sig vector<int> groupNumbers(vector<vector<int>>& intervals)
@ex intervals = [[1,5],[2,3],[4,8],[6,7]] => [1,2,2,1]
@ex intervals = [[1,2],[2,4]] => [1,2] :: They touch at 2.
@lim
- 1 to 200,000 intervals with numbers from 1 to 1,000,000,000
@lesson
## Idea

When an interval begins, you must know which groups have become free. A counter does not tell you that. Use two heaps:

- `busy`: the running groups, with the earliest end on top
- `free`: the free group numbers, with the smallest on top

```cpp
vector<int> groupNumbers(vector<vector<int>>& intervals) {
    int n = intervals.size(), groups = 0;
    vector<int> order(n), answer(n);
    iota(order.begin(), order.end(), 0);
    stable_sort(order.begin(), order.end(), [&](int x, int y) { return intervals[x][0] < intervals[y][0]; });
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> busy;   // end, group
    priority_queue<int, vector<int>, greater<int>> free;
    for (int i : order) {
        while (!busy.empty() && busy.top().first < intervals[i][0]) {
            free.push(busy.top().second);
            busy.pop();
        }
        if (free.empty()) free.push(++groups);
        answer[i] = free.top(); free.pop();
        busy.push({intervals[i][1], answer[i]});
    }
    return answer;
}
```

Every interval goes into each heap at most once: $O(n \log n)$.

## Why there are as few groups as possible

A new group is opened only when all others are busy. At this moment all their current intervals contain the start of the new one. So that many really overlap at one point, and they all need different groups. Nobody can do with fewer.

This also means: the number of groups is the largest overlap, as in [[maximum-concurrent-intervals]].

## Mistakes to avoid

- The end belongs to the interval. So a group is free only if its end is **smaller** than the start, not if it is equal.
- Return the numbers in the order of the input. So sort the positions and not the intervals themselves.
- For equal starts the order of the list counts. `stable_sort` keeps it.

## Try next

You only need the number of groups. Which of the two heaps can you leave out?

=== count-intervals-covering-points | silver
You get a list of intervals `[start, end]`, both ends included, and a list of points `queries`. Return for each point how many intervals contain it.
@sig vector<int> coverCounts(vector<vector<int>>& intervals, vector<int>& queries)
@ex intervals = [[2,5],[4,9],[5,6]], queries = [5,1,9] => [3,0,1]
@lim
- 1 to 50,000 intervals and 1 to 50,000 points
- All numbers are between 1 and 1,000,000,000
@lesson
## Idea

An interval contains the point `q` if it has begun and has not ended yet. So count those that have begun by `q`, and subtract those that ended **before** `q`. For that you need all starts and all ends, each sorted on its own.

```cpp
vector<int> coverCounts(vector<vector<int>>& intervals, vector<int>& queries) {
    vector<int> starts, ends, answers;
    for (auto& iv : intervals) { starts.push_back(iv[0]); ends.push_back(iv[1]); }
    sort(starts.begin(), starts.end());
    sort(ends.begin(), ends.end());
    for (int q : queries) {
        int begun = upper_bound(starts.begin(), starts.end(), q) - starts.begin();
        int over = lower_bound(ends.begin(), ends.end(), q) - ends.begin();
        answers.push_back(begun - over);
    }
    return answers;
}
```

Sorting costs $O(n \log n)$, each point $O(\log n)$.

## Why you may tear the pairs apart

Whoever has ended before `q` has certainly begun before `q`. So the second group is completely contained in the first, and subtracting is right. Which end belongs to which start does not matter.

This is the counter from [[maximum-concurrent-intervals]] at the place `q`: all +1 up to there minus all -1. Instead of walking there, you jump with binary search.

## Two different searches

- Starts: `upper_bound`, because a start exactly at `q` counts as begun.
- Ends: `lower_bound`, because an end exactly at `q` does **not** count as over.

## The other way

Sort the points as well and walk through everything in one pass. That is a true sweep. You then have to bring the answers back into the original order.

## Try next

Return for each point the **shortest** interval that contains it. Why is counting not enough then?

=== maximum-height-outline | gold
You get blocks `[start, end, servers]`. A block stands from `start` up to, but not including, `end` and has the height `servers`. They may overlap. Now look only at the outline: at every place the height of the tallest block there, or 0 if there is none.

Return the outline as a list of points `[position, height]`, one for each place where the height changes, from left to right. The last point has the height 0. The blocks are sorted by `start`.
@sig vector<vector<int>> outline(vector<vector<int>>& deployments)
@ex deployments = [[1,5,4],[3,8,6],[10,12,2]] => [[1,4],[3,6],[8,0],[10,2],[12,0]]
@ex deployments = [[0,3,5],[3,6,5]] => [[0,5],[6,0]] :: At 3 the height stays the same.
@lim
- 1 to 10,000 blocks
- All numbers fit in a signed 32-bit integer, and heights are at least 1
@lesson
## Idea

The height can change only where a block begins or ends. Go through these places from left to right. Keep the blocks that have begun in a heap with the tallest on top. At each place throw out those on top that have already ended. Then the top is the current height. If it differs from the last one, write down a point.

```cpp
vector<vector<int>> outline(vector<vector<int>>& deployments) {
    vector<int> places;
    for (auto& d : deployments) { places.push_back(d[0]); places.push_back(d[1]); }
    sort(places.begin(), places.end());
    places.erase(unique(places.begin(), places.end()), places.end());
    priority_queue<pair<int, int>> standing;       // height, end
    vector<vector<int>> points;
    size_t i = 0;
    int last = 0;
    for (int x : places) {
        for (; i < deployments.size() && deployments[i][0] == x; i++) standing.push({deployments[i][2], deployments[i][1]});
        while (!standing.empty() && standing.top().second <= x) standing.pop();
        int height = standing.empty() ? 0 : standing.top().first;
        if (height != last) { points.push_back({x, height}); last = height; }
    }
    return points;
}
```

Each block goes in and out once: $O(n \log n)$.

## Why ended blocks may stay in the heap

A block that has ended may be hidden somewhere in the middle, and a heap cannot remove it there. But it does no harm as long as a taller one is above it. When it comes to the top, you check its end and throw it out. This is lazy deletion, as in [[sliding-window-medians]].

## Mistakes to avoid

- First handle **everything** that happens at one place, then compare. Otherwise you get two points for one position.
- `<= x`: the end does not belong to the block, so at `x` it is already gone.
- Write a point only when the height really changes. A short block below a tall one changes nothing.

## Looking back at this topic

| Problem | What the line carries | Does the end belong? |
| --- | --- | --- |
| [[maximum-concurrent-intervals]] | a counter | does not matter |
| [[count-covered-points]] | a counter | yes |
| [[load-stays-within-capacity]] | a sum | no |
| [[assign-intervals-to-groups]] | two heaps | yes |
| [[count-intervals-covering-points]] | two sorted lists | yes |
| this one | a heap | no |

## Try next

Compute the area below the outline. You need only the points for that.
