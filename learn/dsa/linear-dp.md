# 1D Linear DP
icon: dp
tier: 2
order: 15
needs: backtracking, kadanes
line: Solve every beginning of a list, each from a few answers you already have.
---
Dynamic programming solves small versions of a problem first and builds the larger ones from them. In the simplest form the small versions are the beginnings of a list: the best result with the first 1, 2, 3 elements, and so on. Each answer needs only a few earlier ones, and a single pass from left to right fills everything in.

The classic example: choose numbers with the largest sum, but never two neighbours. If you take element `i`, you must leave out the one before. So the best result for the first `i` elements is the better of two: leave the last one out, or take it and add it to the best result from two places earlier.

| Part | The question behind it | In the example |
| --- | --- | --- |
| State | What does the future have to know? | the best sum of the first `i` values |
| Rule | What does one more element change? | leave it out, or take it without its neighbour |
| Order | Which answers must be there first? | from left to right, two are enough |

The state must contain **enough**. If a rule asks what you did with the previous element, the state has to remember that. Otherwise you cannot check the rule. If a budget or a second list comes in, the table gets another dimension. Tier III deals with that.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Try taking and leaving out | $O(2^n)$ | $O(n)$ |
| The same with stored results | $O(n)$ | $O(n)$ |
| From the front with two variables | $O(n)$ | $O(1)$ |

Use it when decisions along a list affect only the next few elements, and the best total or the number of ways is asked for.

First comes the classic without neighbours. Then a rule turns up that forbids leaving out two in a row. The last problem counts ways and adds up instead of taking a maximum.

=== maximum-non-adjacent-sum | bronze | core
You get a list of numbers that are not negative. Choose some of them so that no two chosen ones are neighbours. Return the largest possible sum. You may also choose none.
@sig int bestApart(vector<int>& nums)
@ex nums = [4,1,1,9,3] => 13 :: 4 and 9.
@ex nums = [3,10,3,1] => 11 :: 10 and the last 1.
@ex nums = [5] => 5
@lim
- 1 to 100 values between 0 and 400
@lesson
## Idea

Look at the last element. Either you leave it out, then the best sum of the rest counts. Or you take it, then its neighbour is out, and the best sum from two places earlier is added. So

$$\text{best}_i = \max(\text{best}_{i-1},\ \text{best}_{i-2} + \text{nums}_i)$$

```cpp
int bestApart(vector<int>& nums) {
    int before = 0, last = 0;                      // best sum up to two places back, and one place back
    for (int v : nums) {
        int now = max(last, before + v);
        before = last;
        last = now;
    }
    return last;
}
```

One pass, two numbers: $O(n)$ time, $O(1)$ memory.

## From trying to a table

Written as a recursion, "take or leave out" has two branches per element, and that makes $2^n$ ways. But the calls differ only in the position. There are just `n` of them. If each is solved once, $O(n)$ remains. If you then go from small to large, you no longer need the recursion.

## A tempting mistake

"All even places or all odd places" sounds right, but it is not. In the first example the best choice is places 0 and 3. Sometimes it pays to leave out two in a row.

## Try next

The list is now a ring, so the first and the last element are neighbours. Solve it with two passes: [[maximum-non-adjacent-sum-circular]].

=== max-sum-no-two-consecutive-skips | silver
You go through a list of integers, which may be negative, from left to right. You may take or leave out each number. But you must never leave out two numbers in a row. Return the largest possible sum.
@sig long long bestFewGaps(vector<int>& nums)
@ex nums = [6,-2,-3,5] => 9 :: Leave out only the -3.
@ex nums = [2,-7,-1,8] => 9 :: Leave out only the -7.
@ex nums = [-4] => 0
@lim
- 1 to 100,000 values between -1,000,000,000 and 1,000,000,000
@lesson
## Idea

Whether you may leave a number out depends on what you did with the one before. So the state must remember it. Keep two sums: the best if the last number was **taken**, and the best if it was **left out**.

- Take the current number: allowed after both. `taken = max(taken, skipped) + v`
- Leave it out: allowed only if the last one was taken. `skipped = taken`, using the old value.

```cpp
long long bestFewGaps(vector<int>& nums) {
    long long taken = 0, skipped = 0;
    for (int v : nums) {
        long long take = max(taken, skipped) + v;
        skipped = taken;
        taken = take;
    }
    return max(taken, skipped);
}
```

Time $O(n)$, memory $O(1)$.

## Why one number is not enough

In [[maximum-non-adjacent-sum]] the best sum up to two places back was enough, because after leaving something out everything is allowed. Here leaving out has a consequence. When a rule talks about your last decision, split the state by that decision.

## Mistakes to avoid

- Use the **old** `taken` for `skipped`. That is why the new value waits in `take`.
- At the start nothing has been left out yet, so the first number may be left out. Both sums therefore begin with 0.
- The sum can reach 100 trillion.

## Try next

You may now leave out two in a row, but not three. How many sums do you need?

=== count-digit-string-decodings | silver
You get a string of digits. Cut it into pieces so that every piece is a number from 1 to 26. No piece may begin with a 0. All digits must be used, in their order. Return in how many ways that can be done.
@sig int cutWays(string s)
@ex s = "1123" => 5 :: 1 1 2 3, 11 2 3, 1 12 3, 1 1 23 and 11 23.
@ex s = "207" => 1 :: 20 7.
@ex s = "100" => 0 :: Nothing can go with the last 0.
@lim
- `s` has 1 to 100 digits
- The answer fits in a signed 32-bit integer
@lesson
## Idea

Look at the last piece. It has one digit or two. If one digit is allowed, all ways for the string without it count. If two digits are allowed, all ways for the string without both of them count too. Add the two.

```cpp
int cutWays(string s) {
    int before = 0, last = 1;                      // ways for two digits less, one digit less
    for (size_t i = 0; i < s.size(); i++) {
        int now = 0;
        if (s[i] != '0') now += last;
        if (i > 0 && (s[i - 1] == '1' || (s[i - 1] == '2' && s[i] <= '6'))) now += before;
        before = last;
        last = now;
    }
    return last;
}
```

Time $O(n)$, memory $O(1)$.

## Why you may add

Every way ends either with a one-digit piece or with a two-digit piece, never with both. So nothing is counted twice, and nothing is missing. The best result needs a maximum, a number of ways needs a sum. The rest of the frame stays the same.

## The zero

A 0 cannot stand alone. It must be the second digit of 10 or 20. If the digit before it is something else, no way is left. Then `now` is 0, and soon everything behind it is 0 too.

The empty string has one way: do nothing. That is why `last` begins with 1.

## Looking back at this topic

| Problem | State | How it is combined |
| --- | --- | --- |
| [[maximum-non-adjacent-sum]] | best sum so far | maximum |
| [[max-sum-no-two-consecutive-skips]] | best sum, by last decision | maximum |
| this one | number of ways so far | sum |

## Try next

A `*` may stand for any digit from 1 to 9. How many ways does it bring alone, and how many together with its neighbour?
