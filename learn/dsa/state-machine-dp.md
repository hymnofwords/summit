# State Machine DP
icon: automaton
tier: 3
order: 3
needs: linear-dp
line: Walk along a sequence and always know which of a few situations you are in.
---
In linear dynamic programming one number per position is often enough. Sometimes it is not: what you may do next depends on the situation you are in. Do you hold a share or not? Is a pass still valid? Has the neighbour already been switched on? Then keep one number **for each situation**.

Think of a small machine with a few states and arrows between them. Every element of the list moves it along one arrow, and each arrow has a cost or a gain. For each state you remember the best total with which you can be there. One step computes all new numbers from the old ones.

| Part | The question behind it | Example: buying and selling |
| --- | --- | --- |
| States | What decides what is allowed next? | holding a share, or not |
| Arrows | What can happen with one element? | buy, sell, do nothing |
| Start | Where are you before the first element? | not holding, with 0 |
| End | In which states may you finish? | not holding |

The hard part is choosing the states. Two histories belong in the same state if everything that can follow is the same for both. Then only the better of the two matters. If you leave something out, the rules cannot be checked. If you put too much in, the table becomes unnecessarily large.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Try all decisions | $O(2^n)$ or more | $O(n)$ |
| Table with $s$ states per position | $O(n \cdot s)$ | $O(n \cdot s)$ |
| Only the numbers of the last position | $O(n \cdot s)$ | $O(s)$ |

Think of it when a rule links each decision to the one before, when something can be open or closed, or when an action may happen only `k` times.

First you buy passes that last several days. Then the states must be found in a task about orders. The last problem limits the number of rounds.

=== minimum-cost-to-cover-days | silver
You get a rising list `days` of days between 1 and 365 on which you need a ticket. There are three kinds: for 1 day at `costs[0]`, for 7 days in a row at `costs[1]` and for 30 days in a row at `costs[2]`. A ticket bought on day `d` is valid from day `d` on. Tickets may start on any day, and they may overlap. Return the lowest total price so that all days are covered.
@sig int cheapestTickets(vector<int>& days, vector<int>& costs)
@ex days = [1,2,3,4,20], costs = [4,9,30] => 13 :: One week and one single day.
@ex days = [2,3,5,9,30], costs = [3,10,25] => 15 :: Five single days.
@ex days = [1], costs = [5,3,9] => 3 :: The week costs less than the day.
@lim
- 1 to 365 days, in rising order
- Prices are between 1 and 1,000
@lesson
## Idea

Let `dp[d]` be the lowest price that covers everything up to day `d`. If you do not need a ticket on day `d`, nothing changes. If you do, some ticket ends its validity with this day. It lasted 1, 7 or 30 days, so go back that far and add its price.

```cpp
int cheapestTickets(vector<int>& days, vector<int>& costs) {
    int last = days.back();
    vector<char> needed(last + 1, 0);
    for (int d : days) needed[d] = 1;
    vector<int> dp(last + 1, 0);
    for (int d = 1; d <= last; d++) {
        if (!needed[d]) { dp[d] = dp[d - 1]; continue; }
        dp[d] = min({dp[d - 1] + costs[0], dp[max(0, d - 7)] + costs[1], dp[max(0, d - 30)] + costs[2]});
    }
    return dp[last];
}
```

At most 365 steps with three choices each.

## Why you go through all days and not only the needed ones

The calendar is small, and "7 days earlier" is then a simple index. If you went through the list `days` instead, you would have to search for the last day that the ticket does not cover.

## May a ticket start before you need it?

Yes, and the formula allows it: `dp[d - 7]` lets the week begin on any day. That never costs more. You could always shift the ticket so that it starts on a needed day.

## Mistakes to avoid

- Near the beginning `d - 7` is negative. Then nothing lies before the ticket, so the price so far is 0.
- Do not assume that longer tickets are more expensive. The third example shows the opposite.

## Try next

Days up to a billion, but only a few of them needed. How do you organize the table now?

=== maximum-activation-order-score | gold
`n` lamps stand in a row. You switch on each of them once, in any order. When you switch on lamp `i`, you get points. They depend on how many of its direct neighbours are already on:

- none: `zeroBefore[i]`
- exactly one: `oneBefore[i]`
- both: `twoBefore[i]`

The first and the last lamp have only one neighbour. Return the highest total.
@sig long long bestOrderScore(vector<int>& zeroBefore, vector<int>& oneBefore, vector<int>& twoBefore)
@ex zeroBefore = [5,1], oneBefore = [2,8], twoBefore = [0,0] => 13 :: First lamp 0, then lamp 1.
@ex zeroBefore = [1,4,1], oneBefore = [3,2,6], twoBefore = [0,9,0] => 13 :: The middle one first: 4 + 3 + 6.
@ex zeroBefore = [7], oneBefore = [9], twoBefore = [9] => 7
@lim
- 1 to 100,000 lamps with points from 0 to 1,000,000,000
@lesson
## Idea

There are `n!` orders, but the points of a lamp depend only on two questions: was the left neighbour on before it, and was the right one? So for every pair of neighbours only one thing matters: **who came first?**

Go from left to right. For each lamp keep two totals of everything to its left:

- `leftFirst`: the left neighbour is switched on before this lamp
- `selfFirst`: this lamp is switched on before the left neighbour

```cpp
long long bestOrderScore(vector<int>& zeroBefore, vector<int>& oneBefore, vector<int>& twoBefore) {
    long long leftFirst = LLONG_MIN / 2, selfFirst = 0;    // the first lamp has nobody on its left
    for (size_t i = 0; i < zeroBefore.size(); i++) {
        long long beforeRight = max(leftFirst + oneBefore[i], selfFirst + zeroBefore[i]);
        long long afterRight = max(leftFirst + twoBefore[i], selfFirst + oneBefore[i]);
        leftFirst = beforeRight;                   // for the next lamp, this one came first
        selfFirst = afterRight;
    }
    return leftFirst;                              // the last lamp has nobody on its right
}
```

Time $O(n)$, memory $O(1)$.

## May you decide every pair freely?

Yes. Choose for each pair of neighbours who comes first. Is there always an order that fits? In a row these arrows cannot form a circle, so a topological order exists. In a ring it would fail: everybody before the next one, all the way around, is impossible.

## How to find the states

Ask: what does the total need to know about the order? Not the whole order, only one bit per pair. And what does the **next** lamp need to know about the past? Only the bit between itself and its left neighbour. That gives two states.

## Mistakes to avoid

The first lamp has no left neighbour, which counts as "not on before". So `selfFirst` begins with 0, and `leftFirst` is impossible. The totals need 64 bits.

## Try next

The lamps stand in a ring. Which two combinations have to be excluded, and how do you do that?

=== maximum-k-rises | gold
You get a list of integers and a number `k`. Choose up to `k` pairs of positions. In each pair the first position comes before the second, and a pair must be finished before the next one begins. A pair brings the value at its second position minus the value at its first. Return the highest total. You may also choose no pair.
@sig int bestRounds(int k, vector<int>& nums)
@ex k = 2, nums = [1,6,4,9] => 10 :: 1 to 6 and 4 to 9.
@ex k = 1, nums = [1,6,4,9] => 8
@ex k = 3, nums = [5,2] => 0
@lim
- `k` is between 1 and 100
- 1 to 1,000 values between 0 and 1,000
@lesson
## Idea

While you go through the list, you are always in one of these situations: `t` pairs are finished and nothing is open, or the pair number `t` is open. Keep the best total for each.

- Opening pair `t` at value `v` costs `v`: `open[t] = max(open[t], closed[t - 1] - v)`
- Closing it at value `v` brings `v`: `closed[t] = max(closed[t], open[t] + v)`

```cpp
int bestRounds(int k, vector<int>& nums) {
    vector<int> open(k + 1, INT_MIN / 2), closed(k + 1, 0);
    for (int v : nums)
        for (int t = 1; t <= k; t++) {
            open[t] = max(open[t], closed[t - 1] - v);
            closed[t] = max(closed[t], open[t] + v);
        }
    return closed[k];
}
```

Time $O(nk)$, memory $O(k)$.

## Is it a problem that new values are used at once?

In the same step a pair could be opened and closed at the same value. That brings 0 and changes nothing. A pair could also close and the next one open at the same value. Together they are worth as much as one long pair, which uses even fewer rounds. So no forbidden total can win.

## Why "at most k" comes for free

`closed` starts with 0 everywhere. So "`t` pairs finished" also contains the case that some of them did nothing.

## Good to know

If `k` is at least half as large as the list, the limit does not matter any more. Then simply add up all rises between neighbours.

## Looking back at this topic

| Problem | States |
| --- | --- |
| [[minimum-cost-to-cover-days]] | one per day, with three ways to get there |
| [[maximum-activation-order-score]] | who came first, me or my left neighbour |
| this one | number of rounds, open or closed |

## Try next

After closing a pair you must rest for one step. Which state is missing? See [[maximum-profit-with-cooldown]]. With a fee per pair it becomes [[max-trading-profit-with-fee]].
