# Monotonic Stack
icon: mono
tier: 3
order: 1
needs: stacks-queues
line: Keep the waiting elements sorted, and let every newcomer settle the ones it beats.
---
A monotonic stack finds for every element the next larger or next smaller one, all in a single pass. The stack contains the elements that are still waiting for their answer. A new element removes all those it beats, and for them it **is** the answer. What stays is therefore always sorted. Every element goes in once and out at most once, so the whole pass takes $O(n)$.

| Kind | Order inside | Good for |
| --- | --- | --- |
| Falling stack | the largest at the bottom | next or previous larger value |
| Rising stack | the smallest at the bottom | next smaller value, areas |
| Monotonic deque | sorted, and the front can expire | largest or smallest value of each window |

Most mistakes are about **equal** values. Should an equal one be removed or not? If you count for how many stretches an element is the smallest, equal values must not claim the same stretch twice, but no stretch may be forgotten either. So one side stops at strictly smaller values and the other at smaller or equal ones.

A deque adds a second exit. When the window moves on, the front element can be too old and is thrown out there.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Search on from each element | $O(n^2)$ | $O(1)$ |
| Heap or sorted set | $O(n \log n)$ | $O(n)$ |
| Monotonic stack or deque | $O(n)$ | $O(n)$ |

Use it when a task asks for the nearest larger or smaller element, for how far a value remains the smallest, or for the extreme value of every window.

You begin with the next larger and the next smaller value. Then come a ring, the sum of all minimums and the largest rectangle. After that the deque takes over, first for windows and finally for prefix sums.

=== distance-to-next-greater | bronze | core | Monotonic stack
You get a list of integers. For each position return how many steps you have to go to the right to reach a larger value. If there is none, the entry is 0.
@sig vector<int> stepsToLarger(vector<int>& nums)
@ex nums = [50,42,47,61] => [3,1,1,0]
@ex nums = [60,60] => [0,0] :: Equal is not larger.
@lim
- 1 to 100,000 values between 30 and 100
@lesson
## Idea

Turn it around: an element does not search for its answer, it waits for it. All waiting positions lie on a stack. When a new value comes, it is the answer for everyone on top who is smaller. Take them off. Then the new one waits too.

```cpp
vector<int> stepsToLarger(vector<int>& nums) {
    vector<int> steps(nums.size(), 0), waiting;    // positions, their values fall from bottom to top
    for (int i = 0; i < (int)nums.size(); i++) {
        while (!waiting.empty() && nums[waiting.back()] < nums[i]) {
            steps[waiting.back()] = i - waiting.back();
            waiting.pop_back();
        }
        waiting.push_back(i);
    }
    return steps;
}
```

## Why this is linear

There is a loop inside a loop, but count the positions instead. Each one is put on once and taken off at most once. All inner rounds together are at most `n`. So the total is $O(n)$, although a single step may take off many.

## Why only the top has to be checked

The values on the stack fall from bottom to top, equal ones included. If the top is not beaten, nobody below it is beaten either.

## Four questions, one loop

| You want | Take off while the top is |
| --- | --- |
| the next larger value | smaller than the new one |
| the next smaller value | larger than the new one |
| the previous larger value | smaller or equal, then the rest of the stack has the answer |
| the previous smaller value | larger or equal, then the rest of the stack has the answer |

## Try next

Find the distance to the **previous** larger value. When do you read the answer now?

=== subtract-next-smaller-or-equal | bronze | | Monotonic stack
You get a list of integers. For each position look to the right for the first value that is smaller or equal. If there is one, subtract it from your value. If not, your value stays. Always use the original numbers. Return the results.
@sig vector<int> reduced(vector<int>& nums)
@ex nums = [9,5,5,7,1] => [4,0,4,6,1]
@ex nums = [1,2,3] => [1,2,3]
@lim
- 1 to 500 values between 1 and 1,000
@lesson
## Idea

This is [[distance-to-next-greater]] with the comparison turned around. The new value settles all waiting ones that are larger or equal.

```cpp
vector<int> reduced(vector<int>& nums) {
    vector<int> result = nums, waiting;
    for (int i = 0; i < (int)nums.size(); i++) {
        while (!waiting.empty() && nums[waiting.back()] >= nums[i]) {
            result[waiting.back()] -= nums[i];
            waiting.pop_back();
        }
        waiting.push_back(i);
    }
    return result;
}
```

Time $O(n)$. With 500 values two simple loops would do as well, but the pattern is worth practicing.

## The equals sign

The task says "smaller **or equal**", so the comparison is `>=`. With `>` two equal neighbours would not settle each other. Whenever you write such a loop, ask what should happen to equal values, and test it with a list like `[5, 5]`.

## Mistakes to avoid

Compare the values in `nums`, not those in `result`. The results have already been changed.

## Try next

Subtract the **previous** smaller or equal value instead. Can you still do it from left to right in one pass?

=== circular-next-greater-values | silver | | Monotonic stack
You get a list of integers that is closed to a ring: after the last value comes the first. For each position return the first larger value you meet when you walk forwards, at most once around. If there is none, the entry is -1.
@sig vector<int> nextLargerInRing(vector<int>& nums)
@ex nums = [5,3,4] => [-1,4,5] :: The 4 finds the 5 after the jump to the front.
@ex nums = [2,2] => [-1,-1]
@lim
- 1 to 10,000 values between -1,000,000,000 and 1,000,000,000
@lesson
## Idea

Walk around the ring twice. In the first round everyone gets onto the stack. In the second round the values come by once more and settle those who are still waiting.

```cpp
vector<int> nextLargerInRing(vector<int>& nums) {
    int n = nums.size();
    vector<int> result(n, -1), waiting;
    for (int i = 0; i < 2 * n; i++) {
        int v = nums[i % n];
        while (!waiting.empty() && nums[waiting.back()] < v) {
            result[waiting.back()] = v;
            waiting.pop_back();
        }
        if (i < n) waiting.push_back(i);
    }
    return result;
}
```

There are `2n` steps, and each position goes on the stack only once: $O(n)$.

## Why two rounds are enough

Whoever waits after the first round has seen everything to the right. In the second round the values to the left come by. After that each position has seen every other one. A third round would bring nothing new.

Those who are left have the largest value of all. Their answer stays -1.

## Good to know

You could also copy the list behind itself. That needs twice the memory and does the same. `i % n` saves the copy.

## Try next

Return the distance instead of the value. What has to be stored so that the jump to the front is counted correctly?

=== sum-of-subarray-minimums | silver | | Monotonic stack
You get a list of positive integers. For every stretch of neighbours take its smallest value, and add all of them up. Return the sum as the remainder after dividing by 1,000,000,007.
@sig int minimumsTotal(vector<int>& nums)
@ex nums = [2,4,1] => 11 :: 2 + 4 + 1 for the single values, 2 + 1 for the pairs, 1 for all three.
@ex nums = [5,5] => 15
@lim
- 1 to 30,000 values between 1 and 30,000
@lesson
## Idea

Do not ask each stretch for its smallest value. Ask each value: in how many stretches are **you** the smallest?

To the left the value may reach as far as nothing smaller stands in the way, and to the right as well. If it has `a` possible starts and `b` possible ends, it is the smallest in `a * b` stretches.

```cpp
int minimumsTotal(vector<int>& nums) {
    const long long MOD = 1'000'000'007;
    int n = nums.size();
    long long total = 0;
    vector<int> stack;
    for (int i = 0; i <= n; i++) {
        while (!stack.empty() && (i == n || nums[stack.back()] >= nums[i])) {
            int mid = stack.back(); stack.pop_back();
            int before = stack.empty() ? -1 : stack.back();
            total = (total + (long long)nums[mid] * (mid - before) % MOD * (i - mid)) % MOD;
        }
        stack.push_back(i);
    }
    return total;
}
```

Time $O(n)$. When a value is taken off, both borders are known: the newcomer is the right one, and what lies below it on the stack is the left one.

## Equal values

In `[5, 5]` the whole stretch has two smallest values, but it must count only once. The code takes off equal values too (`>=`). So the first 5 ends at the second one, while the second 5 reaches back over the first. The stretch with both belongs to the second only.

If you were strict on both sides, it would count twice. If you were generous on both sides, it would not count at all.

## Good to know

The extra round with `i == n` clears the stack at the end. It saves a second loop.

## Try next

Add up the **largest** values instead. Then combine both, and you have [[sum-of-subarray-spreads]].

=== largest-rectangle-area | gold | | Monotonic stack
Bars of width 1 stand side by side. `heights[i]` is the height of bar `i`. Return the area of the largest rectangle that lies completely inside the bars. Its sides are horizontal and vertical.
@sig int widestBlock(vector<int>& heights)
@ex heights = [3,4,4,1] => 9 :: Three bars wide and 3 high.
@ex heights = [0,5] => 5
@lim
- 1 to 100,000 bars with heights from 0 to 10,000
@lesson
## Idea

The largest rectangle is as high as some bar in it, otherwise you could make it higher. So for each bar ask: how far can a rectangle of **my** height stretch to both sides? Up to the next lower bar on each side. These are the borders from [[sum-of-subarray-minimums]].

```cpp
int widestBlock(vector<int>& heights) {
    int n = heights.size(), best = 0;
    vector<int> stack;                             // positions with rising heights
    for (int i = 0; i <= n; i++) {
        int now = i == n ? -1 : heights[i];
        while (!stack.empty() && heights[stack.back()] >= now) {
            int h = heights[stack.back()]; stack.pop_back();
            int before = stack.empty() ? -1 : stack.back();
            best = max(best, h * (i - before - 1));
        }
        stack.push_back(i);
    }
    return best;
}
```

Each bar goes on and off once: $O(n)$.

## The width

The rectangle lies strictly between two lower bars. The left one is at `before`, the right one at `i`. Between them there are `i - before - 1` places. If there is no lower bar on the left, `before` is -1, and the formula still works.

## What about equal heights?

With two bars of equal height the first one is taken off too early and gets too small a width. That does no harm: the last of the equal bars reaches over all of them and finds the right area. For a maximum one correct candidate is enough. For a sum, as in the last problem, every value had to be exact.

## Try next

Find the largest rectangle of 1s in a grid of 0 and 1. Each row is the ground line of such a picture of bars.

=== maximum-window-minimum | silver | | Monotonic deque
You get a list of integers and a number `k`. Look at all windows of `k` neighbours and take the smallest value of each. Return the largest of these smallest values.
@sig int bestLow(vector<int>& nums, int k)
@ex nums = [4,7,6,2,8], k = 2 => 6 :: The smallest values are 4, 6, 2 and 2.
@ex nums = [3,9,5], k = 1 => 9
@lim
- 1 to 100,000 values between -1,000,000,000 and 1,000,000,000
- `k` is between 1 and the number of values
@lesson
## Idea

Keep the candidates for the smallest value in a deque, with their positions. Their values rise from front to back.

- **At the back:** a new value throws out all that are larger or equal. They can never be the smallest again, because the new one is smaller and stays longer.
- **At the front:** whoever has left the window is thrown out.
- **The front is the smallest value** of the window.

```cpp
int bestLow(vector<int>& nums, int k) {
    deque<int> dq;                                 // positions, values rise
    int best = INT_MIN;
    for (int i = 0; i < (int)nums.size(); i++) {
        while (!dq.empty() && nums[dq.back()] >= nums[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - k) dq.pop_front();
        if (i >= k - 1) best = max(best, nums[dq.front()]);
    }
    return best;
}
```

Every position goes in once and out once: $O(n)$. A heap would need $O(n \log n)$ and extra care with old entries.

## Why the stack becomes a deque

In a stack an element leaves only when a better one comes. In a window it can also leave because it is **too old**. The oldest is always at the front, so a second exit there is enough. One `if` will do, since at most one position gets too old per step.

## Mistakes to avoid

- Store positions and not values. Otherwise you cannot tell who is too old.
- Read a result only when the first window is complete, from position `k - 1` on.

## Try next

You want this answer for every `k` from 1 to `n`. Think of the borders from [[sum-of-subarray-minimums]].

=== maximum-of-each-window | silver | | Monotonic deque
You get a list of integers and a number `k`. A window of `k` neighbours moves over the list from left to right. Return the largest value for each position of the window.
@sig vector<int> highPoints(vector<int>& nums, int k)
@ex nums = [4,2,6,1,5], k = 2 => [4,6,6,5]
@ex nums = [4,2,6,1,5], k = 5 => [6]
@lim
- 1 to 100,000 values between -10,000 and 10,000
- `k` is between 1 and the number of values
@lesson
## Idea

This is the mirror image of [[maximum-window-minimum]]: the values in the deque fall, and the largest is at the front.

```cpp
vector<int> highPoints(vector<int>& nums, int k) {
    deque<int> dq;                                 // positions, values fall
    vector<int> out;
    for (int i = 0; i < (int)nums.size(); i++) {
        while (!dq.empty() && nums[dq.back()] <= nums[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - k) dq.pop_front();
        if (i >= k - 1) out.push_back(nums[dq.front()]);
    }
    return out;
}
```

Time $O(n)$, memory $O(k)$.

## Read the deque as a line of successors

The front is the largest value now. The second one is the largest as soon as the front has left. The third one comes after that. Somebody who is older **and** not larger never gets a turn, so you may forget them at once.

## Good to know

- With equal values it does not matter for the result whether you remove the old one. Removing it keeps the deque shorter.
- Why is a sliding window with counters not enough? You can add a value to a maximum easily, but you cannot take one out. The deque knows who comes next.

## Try next

Solve it without a deque. Cut the list into blocks of length `k` and compute the largest value from the start of each block and from its end.

=== longest-limited-range-window | silver | | Monotonic deque
You get a list of integers and a number `limit`. Return the length of the longest stretch of neighbours in which the largest and the smallest value differ by at most `limit`.
@sig int calmStretch(vector<int>& nums, int limit)
@ex nums = [4,6,5,7,12], limit = 3 => 4 :: From 4 to 7.
@ex nums = [1,9], limit = 0 => 1
@lim
- 1 to 100,000 values between 1 and 1,000,000,000
- `limit` is between 0 and 1,000,000,000
@lesson
## Idea

Use a window that grows on the right and shrinks on the left when the difference gets too large. For that you need the largest **and** the smallest value at any time. So run two deques next to each other.

```cpp
int calmStretch(vector<int>& nums, int limit) {
    deque<int> high, low;                          // positions, front = largest / smallest
    int left = 0, best = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        while (!high.empty() && nums[high.back()] <= nums[i]) high.pop_back();
        while (!low.empty() && nums[low.back()] >= nums[i]) low.pop_back();
        high.push_back(i);
        low.push_back(i);
        while (nums[high.front()] - nums[low.front()] > limit) {
            left++;
            if (high.front() < left) high.pop_front();
            if (low.front() < left) low.pop_front();
        }
        best = max(best, i - left + 1);
    }
    return best;
}
```

Each position goes into each deque once and out once: $O(n)$.

## Why shrinking helps

If you take values away, the largest can only fall and the smallest can only rise. So the difference never grows. And if a stretch is not allowed, no longer stretch around it is allowed either. That is exactly what a window like this needs.

## Mistakes to avoid

Both deques must be checked each time the left edge moves. A value can be at the front of only one of them.

## Try next

The left edge could jump straight behind the older of the two front positions. Is that right, and is it faster in the end?

=== shortest-subarray-reaching-sum | gold | | Monotonic deque
You get a list of integers, which may be negative, and a positive number `k`. Return the length of the shortest stretch of neighbours whose sum is at least `k`, or -1 if there is none.
@sig int shortestReach(vector<int>& nums, int k)
@ex nums = [3,-2,5,1], k = 6 => 2 :: 5 + 1.
@ex nums = [2,-1], k = 3 => -1
@ex nums = [4,-1,4], k = 7 => 3
@lim
- 1 to 100,000 values between -100,000 and 100,000
- `k` is between 1 and 1,000,000,000
@lesson
## Idea

With negative numbers the usual window fails, because a longer stretch can have a smaller sum. So use running totals. You look for two of them, `P[i] - P[j] >= k` with `j < i`, as close together as possible.

Keep the possible starts `j` in a deque, with rising totals. Two thoughts empty it:

- **At the front:** if `P[i] - P[front] >= k`, you have a stretch. Note its length and throw this start away. Every later end would only make it longer.
- **At the back:** if `P[back] >= P[i]`, the start `back` is useless. The start `i` is later **and** has a smaller total, so it is better for every later end.

```cpp
int shortestReach(vector<int>& nums, int k) {
    int n = nums.size(), best = n + 1;
    vector<long long> P(n + 1, 0);
    for (int i = 0; i < n; i++) P[i + 1] = P[i] + nums[i];
    deque<int> starts;                             // totals rise from front to back
    for (int i = 0; i <= n; i++) {
        while (!starts.empty() && P[i] - P[starts.front()] >= k) {
            best = min(best, i - starts.front());
            starts.pop_front();
        }
        while (!starts.empty() && P[starts.back()] >= P[i]) starts.pop_back();
        starts.push_back(i);
    }
    return best > n ? -1 : best;
}
```

Every start goes in and out once: $O(n)$.

## Why only the front has to be checked

The totals rise from front to back. So the front has the smallest total and reaches `k` first. If it does not reach it, nobody behind it does.

## What is new here

In the window problems a position left at the front because it was too old. Here it leaves because it has **done its job**. Its best result is noted, and it cannot improve.

## Mistakes to avoid

- The total 0 before the first number is also a possible start. So the loop runs over `n + 1` totals.
- The totals go up to 10 billion, more than 32 bits can hold.

## Looking back at this topic

| Problem | Order inside | What happens |
| --- | --- | --- |
| [[distance-to-next-greater]] | falling | the newcomer is the answer |
| [[subtract-next-smaller-or-equal]] | rising | equal values count too |
| [[circular-next-greater-values]] | falling | two rounds |
| [[sum-of-subarray-minimums]] | rising | both borders, equal values with care |
| [[largest-rectangle-area]] | rising | both borders give a width |
| [[maximum-window-minimum]] | rising | the front expires |
| [[maximum-of-each-window]] | falling | the front expires |
| [[longest-limited-range-window]] | both | two deques |
| this one | rising totals | the front is finished |

## Try next

Suppose all numbers are positive. Which of the two loops never runs, and to which simple method does the solution shrink?
