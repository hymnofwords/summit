# Kadane's Algorithm
icon: segment
tier: 2
order: 11
needs: prefix-sums
line: Find the best stretch in one pass by asking what the best one ending here is.
---
Kadane's algorithm finds the best stretch of neighbours in a single pass. At each position it asks only one thing: what is the best stretch that ends **exactly here**? Either you extend the best one that ended just before, or you start again with the current number.

| Kind | What is carried along | Good for |
| --- | --- | --- |
| Extend or restart | best sum ending here | largest sum |
| Smallest so far | the lowest value up to now | largest rise |
| Two values | the best and the worst ending here | products, where a minus turns them around |
| Total minus smallest total | running total and lowest earlier total | when only some starts are allowed |

Starting again is safe because a negative sum only spoils what comes after it. So the whole past shrinks to a single number. It is the smallest dynamic program there is: one state, one rule.

You can also see it through prefix sums. The best sum ending at `j` is the total up to `j` minus the smallest total before it. This view helps when not every start is allowed.

If the chosen numbers must **not** be neighbours, this is the wrong tool. That case opens 1D Linear DP.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Add up every stretch | $O(n^3)$ | $O(1)$ |
| All pairs of prefix sums | $O(n^2)$ | $O(n)$ |
| Kadane | $O(n)$ | $O(1)$ |

Use it when the best connected stretch is asked for, as a sum, a product or a rise, and "best ending here" can be kept in one or two numbers.

You begin with the classic sum. Then you carry a smallest value, then two values for products. In the last problem both ends of the stretch must follow a rule.

=== maximum-subarray | silver | core
You get a list of integers. Return the largest sum that a stretch of neighbours can have. The stretch must contain at least one number.
@sig int bestStretch(vector<int>& nums)
@ex nums = [3,-5,4,-1,2] => 5 :: 4 - 1 + 2.
@ex nums = [-4,-2,-7] => -2 :: You must take at least one number.
@lim
- 1 to 100,000 values between -10,000 and 10,000
@lesson
## Idea

Every stretch ends somewhere. For each position find the best one that ends there. It either continues the best stretch ending one place earlier, or it consists of the current number alone.

```cpp
int bestStretch(vector<int>& nums) {
    int here = nums[0], best = nums[0];
    for (size_t i = 1; i < nums.size(); i++) {
        here = max(nums[i], here + nums[i]);
        best = max(best, here);
    }
    return best;
}
```

One pass, two numbers: $O(n)$ time, $O(1)$ memory.

## Why you may forget the past

If the sum so far is negative, everything after it is better off without it. If it is positive, keeping it always helps. So for the future only this one number matters, not where the stretch began.

## Mistakes to avoid

- Do not start with `best = 0`. Then an all-negative list would give 0, as if an empty stretch were allowed.
- `best` and `here` are two different things. `here` may fall again, `best` never does.

## Seen through prefix sums

`here` is the running total minus the smallest earlier total. Restarting is the moment when the running total reaches a new low. The two views are the same algorithm.

## Try next

The stretch must have at least 2 numbers. Restarting with a single number is not allowed then. What do you have to remember instead?

=== maximum-rise | bronze
You get a list of integers. Choose two positions `i < j` so that `nums[j] - nums[i]` is as large as possible, and return this difference. If the values never rise, return 0.
@sig int largestRise(vector<int>& nums)
@ex nums = [6,2,9,4,12] => 10 :: From 2 up to 12.
@ex nums = [5,5,3] => 0
@lim
- 1 to 100,000 values between 0 and 10,000
@lesson
## Idea

Go through the list and treat each value as the end of the rise. The best beginning is the smallest value that came before. So one number is enough to remember.

```cpp
int largestRise(vector<int>& nums) {
    int low = nums[0], best = 0;
    for (int v : nums) {
        best = max(best, v - low);
        low = min(low, v);
    }
    return best;
}
```

Time $O(n)$ and no extra memory.

## Why not just largest minus smallest?

Because the order matters. In `[9, 1, 3]` the largest value comes before the smallest. The rise is only 2.

## This is Kadane too

Write down the differences between neighbours. For `[6, 2, 9, 4, 12]` they are `-4, 7, -5, 8`. A rise from `i` to `j` is the sum of the differences between them. So the largest rise is the best stretch in this new list: 7 - 5 + 8 = 10. A new lowest value is exactly the moment when Kadane restarts.

## Try next

Find the largest **fall**. Which two words in the code have to change?

=== maximum-subarray-product | silver
You get a list of integers. Return the largest product that a stretch of neighbours can have. The stretch must contain at least one number. All products of stretches fit into a 32-bit integer.
@sig int bestProduct(vector<int>& nums)
@ex nums = [3,-1,-4,0,5] => 12 :: 3 times -1 times -4.
@ex nums = [4,-3,2] => 4
@ex nums = [-2] => -2
@lim
- 1 to 20,000 values between -10 and 10
@lesson
## Idea

With products a negative number turns everything around: the largest product becomes the smallest and the other way round. So a very bad product can become the best one with the next number. Carry both along, the largest and the smallest product ending here.

```cpp
int bestProduct(vector<int>& nums) {
    int high = nums[0], low = nums[0], best = nums[0];
    for (size_t i = 1; i < nums.size(); i++) {
        int v = nums[i], a = high * v, b = low * v;
        high = max({v, a, b});
        low = min({v, a, b});
        best = max(best, high);
    }
    return best;
}
```

Time $O(n)$, memory $O(1)$.

## Why two numbers are enough

The new largest product is the number itself, or the number times an earlier product. For a positive number the largest earlier one is best, for a negative number the smallest. Those in between can never win.

In general, ask which parts of the past can still become the best. With sums there was one, with products there are two.

## Zeros

A 0 needs no special case. All three candidates become 0, and the next number starts again, because the number alone is always one of the candidates.

## Mistakes to avoid

Compute `a` and `b` first. If you overwrite `high` and then use it for `low`, you calculate with the wrong value.

## Try next

If there are no zeros, only the number of negative values matters. Find a solution that looks only at the products from the front and from the back.

=== max-subarray-sum-endpoint-diff | silver
You get a list of integers and a number `k`, which is not negative. Look at all stretches of neighbours whose first and last values differ by exactly `k`, no matter which one is larger. A single number is such a stretch only if `k` is 0. Return the largest sum of such a stretch. There is always at least one.
@sig int bestMatchedStretch(vector<int>& nums, int k)
@ex nums = [2,5,-1,4,3], k = 1 => 13 :: The whole list begins with 2 and ends with 3.
@ex nums = [6,-9,6], k = 0 => 6
@ex nums = [1,-5,3], k = 2 => -1
@lim
- 1 to 100,000 values between -10,000 and 10,000
- `k` is between 0 and 20,000
@lesson
## Idea

The sum of a stretch is the total up to its end minus the total before its start. For a fixed end you want the **smallest** total before the start. But only starts with the value `nums[j] - k` or `nums[j] + k` are allowed. So do not keep one smallest total, keep one for every value.

```cpp
int bestMatchedStretch(vector<int>& nums, int k) {
    unordered_map<int, int> lowest;                // value at the start -> smallest total before it
    int total = 0, best = INT_MIN;
    for (int v : nums) {
        auto [it, isNew] = lowest.try_emplace(v, total);
        if (!isNew) it->second = min(it->second, total);
        total += v;
        for (int start : {v - k, v + k}) {
            auto found = lowest.find(start);
            if (found != lowest.end()) best = max(best, total - found->second);
        }
    }
    return best;
}
```

One pass, $O(n)$ on average.

## Why plain Kadane fails

Kadane throws the past away when it becomes negative. But here the thrown away part might contain the only allowed start. The view with totals separates the two questions: where may I start, and what does it cost?

## Mistakes to avoid

- First store the total before the current number, then add the number. In this way a stretch of a single number is possible, which is needed for `k = 0`.
- The answer can be negative. So start with the smallest possible number and not with 0.

## Looking back at this topic

| Problem | What is carried along |
| --- | --- |
| [[maximum-subarray]] | best sum ending here |
| [[maximum-rise]] | smallest value so far |
| [[maximum-subarray-product]] | largest and smallest product ending here |
| this one | smallest total for each start value |

## Try next

Another rule: the two ends must be at least `k` places apart. Now a single number is enough again. When may a total be used for the first time?
