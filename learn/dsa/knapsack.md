# Knapsack
icon: knapsack
tier: 3
order: 2
needs: linear-dp
line: Spend a limited budget as well as possible, one item at a time.
---
A knapsack problem adds a **budget** to dynamic programming. `dp[c]` is the best result, or the number of ways, with the budget `c`. You go through the items one after the other and update the whole row for each.

| Kind | Rule | Loop over the budget |
| --- | --- | --- |
| Unlimited | an item may be used again and again | from small to large |
| 0/1 | each item once at most | from large to small |
| Combinations or sequences | does the order count? | items outside, or budget outside |

The direction of the loop makes all the difference. If you go from small to large, `dp[c - w]` may already contain the current item. For coins that is right, because you may use one twice. For single items it is wrong. If you go from large to small, `dp[c - w]` is still the value from before this item.

The order of the two loops matters when you **count**. With the items outside, every combination is counted once. With the budget outside, every order counts separately.

The table is as wide as the budget. So this works only for budgets that are not too large.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Try every selection | $O(2^n)$ | $O(n)$ |
| Table of items and budget | $O(nW)$ | $O(nW)$ |
| One row that is reused | $O(nW)$ | $O(W)$ |

Use it when choosing something costs part of a limited amount, like weight, money or a number of characters, and you want the best value or the number of ways to hit a target.

First come coins that never run out: the fewest for a sum, then the ways with and without regard to order. Then every item exists only once: the best value, the fairest split and finally two budgets at the same time.

=== fewest-values-summing-to-target | silver | core | Unlimited use
You get different positive integers `values` and a number `target`. Each value may be used as often as you like. Return the smallest number of values whose sum is exactly `target`, or -1 if it cannot be reached.
@sig int leastCoins(vector<int>& values, int target)
@ex values = [1,6,10], target = 13 => 3 :: 6 + 6 + 1. Starting with 10 would take four.
@ex values = [4], target = 6 => -1
@lim
- 1 to 100 different values between 1 and 10,000
- `target` is between 1 and 10,000
@lesson
## Idea

Let `dp[s]` be the smallest number of values for the sum `s`. One of them is the last one, say `c`. Before it the sum was `s - c`, and that answer is already known. So try every value as the last one.

$$dp[s] = 1 + \min_{c}\ dp[s - c], \qquad dp[0] = 0$$

```cpp
int leastCoins(vector<int>& values, int target) {
    const int NONE = target + 1;                   // more than can ever be needed
    vector<int> dp(target + 1, NONE);
    dp[0] = 0;
    for (int s = 1; s <= target; s++)
        for (int c : values)
            if (c <= s) dp[s] = min(dp[s], dp[s - c] + 1);
    return dp[target] == NONE ? -1 : dp[target];
}
```

Time $O(n \cdot target)$, memory $O(target)$.

## Why always taking the largest fails

In the first example the greedy way takes 10 and then three 1s. That is four values, but 6 + 6 + 1 needs only three. With ordinary money the greedy way works, because the coins were chosen for it. In general you have to check all of them.

## Another view

Imagine the sums from 0 to `target` as places and every value as a step forward. You are looking for the shortest way from 0 to `target`. Breadth-first search would find the same numbers.

## Mistakes to avoid

Do not use the largest integer for "impossible". Adding 1 to it overflows. `target + 1` is enough, since no solution needs more than `target` values.

## Try next

Return the values themselves. You need no extra table: walk back from `target` and look for a step that fits.

=== count-sum-sequences | silver | | Unlimited use
You get different positive integers `values` and a number `target`. Count the sequences of values whose sum is `target`. Each value may be used as often as you like, and the **order counts**: 1, 3 and 3, 1 are two sequences. Return the number as the remainder after dividing by 1,000,000,007.
@sig int orderedWays(vector<int>& values, int target)
@ex values = [1,3], target = 4 => 3 :: 1 1 1 1, then 1 3, then 3 1.
@ex values = [4], target = 3 => 0
@lim
- 1 to 100 different values between 1 and 100,000
- `target` is between 1 and 100,000
@lesson
## Idea

Sort the sequences by their **last** value. If it is `c`, the rest is any sequence with the sum `s - c`. So add up the numbers for all possible last values.

```cpp
int orderedWays(vector<int>& values, int target) {
    const int MOD = 1'000'000'007;
    vector<int> dp(target + 1, 0);
    dp[0] = 1;                                     // the empty sequence
    for (int s = 1; s <= target; s++)
        for (int c : values)
            if (c <= s) dp[s] = (dp[s] + dp[s - c]) % MOD;
    return dp[target];
}
```

Time $O(n \cdot target)$.

## Compared with the last problem

The table is the same as in [[fewest-values-summing-to-target]]. There you took the smallest value and added 1, here you add up. Whether you look for the best or count the ways changes only this one line.

## Why the order counts here

The sums are in the outer loop. For every sum you try every value as the last one, no matter which values came before. So the sequence 1, 3 is found through its last value 3, and 3, 1 through its last value 1.

## Mistakes to avoid

- `dp[0]` must be 1. There is exactly one way to have nothing: choose nothing. With 0 everything would stay 0.
- Take the remainder at each step.

## Try next

Swap the two loops. The code still runs, but the number gets smaller. What does it count now?

=== count-sum-combinations | silver | | Unlimited use
You get different positive integers `values` and a number `target`. Count the combinations of values whose sum is `target`. Each value may be used as often as you like, and the **order does not count**: 1, 3 and 3, 1 are the same. Return the number as the remainder after dividing by 1,000,000,007.
@sig int unorderedWays(vector<int>& values, int target)
@ex values = [1,3], target = 4 => 2
@ex values = [2,3,4], target = 8 => 4 :: 2 2 2 2, then 2 2 4, then 2 3 3, then 4 4.
@lim
- 1 to 100 different values between 1 and 10,000
- `target` is between 1 and 10,000
@lesson
## Idea

Take the loops from [[count-sum-sequences]] and swap them: values outside, sums inside.

```cpp
int unorderedWays(vector<int>& values, int target) {
    const int MOD = 1'000'000'007;
    vector<int> dp(target + 1, 0);
    dp[0] = 1;
    for (int c : values)
        for (int s = c; s <= target; s++) dp[s] = (dp[s] + dp[s - c]) % MOD;
    return dp[target];
}
```

Time $O(n \cdot target)$.

## Why this counts each combination once

After the first `k` rounds, `dp[s]` says how many ways there are with the first `k` values **only**. In the next round the new value is added, after all earlier ones. So every combination is built in one fixed order: first all copies of the first value, then all of the second, and so on. The order 3, 1 never appears if 1 comes before 3 in the list.

## Which one do you need?

| Question | Does the order count? | Outer loop |
| --- | --- | --- |
| In how many ways can dice show the sum? | yes, first and second throw differ | sums |
| In how many ways can you pay an amount? | no, only which coins | values |

Try both on a tiny example by hand. That is the safest way to find out which one the task means.

## Try next

Swap the loops in [[fewest-values-summing-to-target]]. Why does the answer stay the same there?

=== knapsack-maximum-value | silver | | Each item once
There are `n` items. Item `i` weighs `weights[i]` and is worth `values[i]`. Choose items whose total weight is at most `capacity`. Each item exists once and cannot be divided. Return the highest total value.
@sig int bestLoad(vector<int>& weights, vector<int>& values, int capacity)
@ex weights = [5,4,3], values = [60,40,35], capacity = 7 => 75 :: The two lighter items together beat the 60.
@ex weights = [9], values = [100], capacity = 5 => 0
@lim
- 1 to 1,000 items with weights and values from 1 to 1,000
- `capacity` is between 1 and 1,000
@lesson
## Idea

Go through the items. For each one there are two choices: leave it, then nothing changes. Or take it, then its weight is missing from the budget and its value is added.

$$dp[c] = \max(dp[c],\ dp[c - w] + v)$$

The right side needs the values from **before** this item. So go through the budget from large to small.

```cpp
int bestLoad(vector<int>& weights, vector<int>& values, int capacity) {
    vector<int> dp(capacity + 1, 0);
    for (size_t i = 0; i < weights.size(); i++)
        for (int c = capacity; c >= weights[i]; c--)
            dp[c] = max(dp[c], dp[c - weights[i]] + values[i]);
    return dp[capacity];
}
```

Time $O(nW)$, memory $O(W)$.

## Why backwards

Take one item with weight 2 and value 10. Going forwards you set `dp[2] = 10`, and then `dp[4] = dp[2] + 10 = 20`. The same item has been packed twice. Going backwards, `dp[4]` comes first and still sees the old `dp[2]`.

You can also keep a second row and always read from the old one. The backward loop saves this row.

## Why not by value per weight

Taking the items with the most value per weight first is right if they can be divided, like gold dust. With whole items a gap may remain, and a different choice fills it better.

## At most or exactly

Here `dp[c]` means "at most `c`", so everything begins with 0. If the budget had to be filled exactly, only `dp[0]` would be 0 and everything else "impossible".

## Try next

The weights reach a billion, but the values stay small. What could the table count then?

=== minimum-subset-sum-difference | silver | | Each item once
You get a list of positive integers. Divide them into two groups so that the sums of the groups differ as little as possible. Every number belongs to exactly one group, and a group may be empty. Return the smallest possible difference.
@sig int fairestSplit(vector<int>& nums)
@ex nums = [8,6,5] => 3 :: 8 against 11.
@ex nums = [4,4] => 0
@ex nums = [7] => 7
@lim
- 1 to 20 values between 1 and 1,000,000,000
@lesson
## Idea

If one group has the sum `s`, the other one has `total - s`. The difference is `|total - 2s|`. So you only need to know which sums a group can have. Start with the sum 0. Each number doubles the list: every sum so far, without it and with it.

```cpp
int fairestSplit(vector<int>& nums) {
    vector<long long> sums{0};
    long long total = 0;
    for (int v : nums) {
        total += v;
        size_t count = sums.size();
        for (size_t i = 0; i < count; i++) sums.push_back(sums[i] + v);
    }
    long long best = total;
    for (long long s : sums) best = min(best, llabs(total - 2 * s));
    return best;
}
```

With 20 numbers there are about a million sums: $O(2^n)$.

## Why no table by sum

The sums reach 20 billion, so a table over the budget would be far too large. But there are only 20 numbers, so you can list the sums instead. Look at the limits first: small numbers call for the table, few numbers call for the list.

With small numbers it would be the usual loop, with yes or no instead of a value: `can[s] = can[s] or can[s - v]`, from large to small.

## Mistakes to avoid

The answer fits into 32 bits, but the sums on the way do not.

## Try next

With 40 numbers there are a trillion sums. Split the list into two halves of 20, list the sums of both, and match them with two pointers.

=== largest-subset-limited-zeros-ones | silver | | Each item once
You get a list of strings that contain only `0` and `1`, and two numbers. Choose as many strings as possible, so that together they contain at most `maxZeros` zeros and at most `maxOnes` ones. Each string may be chosen once. Return the number of strings.
@sig int mostStrings(vector<string>& strs, int maxZeros, int maxOnes)
@ex strs = ["10","0","1","000"], maxZeros = 2, maxOnes = 1 => 2
@ex strs = ["11"], maxZeros = 3, maxOnes = 1 => 0
@lim
- 1 to 100 strings of 1 to 100 characters
- Both limits are between 1 and 100
@lesson
## Idea

This is a knapsack with **two** budgets. Every string costs some zeros and some ones, and each is worth 1. So the table has two directions.

```cpp
int mostStrings(vector<string>& strs, int maxZeros, int maxOnes) {
    vector<vector<int>> dp(maxZeros + 1, vector<int>(maxOnes + 1, 0));
    for (string& s : strs) {
        int zeros = count(s.begin(), s.end(), '0'), ones = s.size() - zeros;
        for (int z = maxZeros; z >= zeros; z--)
            for (int o = maxOnes; o >= ones; o--)
                dp[z][o] = max(dp[z][o], dp[z - zeros][o - ones] + 1);
    }
    return dp[maxZeros][maxOnes];
}
```

Time $O(n \cdot maxZeros \cdot maxOnes)$, that is a million steps at most.

## Why the short ones first does not work

Taking the shortest strings first ignores **what** they cost. A string with one 1 may use up the scarce budget, while longer strings with only 0s would still fit.

## Why both loops run backwards

`dp[z - zeros][o - ones]` must be the value from before this string. A string may contain only zeros. Then only `z` changes, and that loop alone has to protect you. The same holds for a string with only ones. So go backwards in both.

## Looking back at this topic

| Problem | Items | Combine | Loops |
| --- | --- | --- | --- |
| [[fewest-values-summing-to-target]] | unlimited | minimum | any order |
| [[count-sum-sequences]] | unlimited | sum | budget outside |
| [[count-sum-combinations]] | unlimited | sum | items outside |
| [[knapsack-maximum-value]] | once | maximum | budget backwards |
| [[minimum-subset-sum-difference]] | once | reachable or not | list of sums |
| this one | once | maximum | two budgets, both backwards |

## Try next

Every string now has its own value. Which single character in the code changes?
