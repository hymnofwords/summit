# Greedy
icon: greedy
tier: 2
order: 4
needs:
line: Take what looks best now and never go back, after proving that this is safe.
---
A greedy algorithm takes the best option it sees at each step and keeps it. It never tries again. That is fast, but it is only correct if you can show that no early choice costs you something later.

The usual proof is an **exchange argument**. Take any best solution that decides differently from yours. Swap its choice for your choice, and show that the result gets no worse. Then your choice was fine, and you go on with the rest in the same way.

| Kind | How it decides | Good for |
| --- | --- | --- |
| Sort, then take | order by a key and handle each item once | pairing, scheduling |
| Build from the front | fix the best first piece, then the next one | smallest number, first word in the alphabet |
| Carry a range | keep the lowest and highest state still possible | wildcards, running balances |

So greedy is less a data structure than a way of arguing. Often a sort decides the order, and the exchange shows that you may commit at once. A rule without this check is a guess. If an early choice can harm a later one and no swap repairs it, you need dynamic programming.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Try every order or every selection | $O(n!)$ or $O(2^n)$ | $O(n)$ |
| Dynamic programming over the choices | often $O(n^2)$ or $O(nW)$ | up to $O(nW)$ |
| Sort, then one greedy pass | $O(n \log n)$ | $O(1)$ |

Try greedy when a task wants the largest number or the lowest cost, when each item is decided only once, and when a short swap argument supports your rule.

The first problems pair sorted values and move numbers to their median. Then you build a number digit by digit, order tasks with deadlines and carry a range of possible balances. The last problem asks which pair of letters should go first.

=== max-satisfiable-demands | bronze
You get two lists of integers. `demands[i]` is the smallest size that satisfies demand `i`, and `supplies[j]` is the size of supply `j`. A supply satisfies a demand if it is at least as large. Each supply goes to one demand at most, and each demand takes one supply at most. Return the largest number of demands you can satisfy. `supplies` may be empty.
@sig int servedDemands(vector<int>& demands, vector<int>& supplies)
@ex demands = [5,2,9], supplies = [6,1,3] => 2 :: 3 satisfies 2, and 6 satisfies 5. Nothing is large enough for 9.
@ex demands = [4], supplies = [] => 0
@lim
- 1 to 30,000 demands and 0 to 30,000 supplies
- All sizes are positive and fit in a signed 32-bit integer
@lesson
## Idea

Sort both lists. Look at the smallest open demand and the smallest unused supply. If the supply is large enough, pair them. If not, throw this supply away and try the next one.

```cpp
int servedDemands(vector<int>& demands, vector<int>& supplies) {
    sort(demands.begin(), demands.end());
    sort(supplies.begin(), supplies.end());
    size_t served = 0;
    for (int size : supplies)
        if (served < demands.size() && size >= demands[served]) served++;
    return served;
}
```

Sorting costs $O(n \log n + m \log m)$, the walk $O(n + m)$.

## Why this is safe

**Throwing away.** A supply that is too small for the smallest open demand is too small for all of them. Nobody misses it.

**Pairing.** Let `s` be the smallest supply that satisfies the smallest demand `d`. Take any best solution.

- If it gives `s` to someone else, give `s` to `d` instead and hand over what `d` had. That is at least as large, so the other demand is still satisfied.
- If it does not use `s`, let `d` have it.
- If it does not satisfy `d` at all, let `d` take the place of whoever has `s`. The number stays the same.

So there is always a best solution that contains our pair.

## Mistakes to avoid

Check the end of `demands` before you compare. There may be more supplies than demands, or no supplies at all.

## Try next

Satisfy as many demands as before, but waste as little size as possible. Does the same pairing still win?

=== max-total-of-pair-minimums | bronze
You get a list with an even number of integers. Put all of them into pairs. Each pair counts with its smaller number. Return the largest total you can reach.
@sig int bestPairTotal(vector<int>& nums)
@ex nums = [7,1,5,2] => 6 :: The pairs 1, 2 and 5, 7 count 1 + 5.
@ex nums = [-3,4] => -3
@ex nums = [2,2,2,2] => 4
@lim
- 2 to 20,000 values between -10,000 and 10,000
@lesson
## Idea

In each pair the larger number is lost. So lose as little as possible: pair every number with the next larger one. After sorting, these are neighbours, and every second number counts.

```cpp
int bestPairTotal(vector<int>& nums) {
    sort(nums.begin(), nums.end());
    int total = 0;
    for (size_t i = 0; i < nums.size(); i += 2) total += nums[i];
    return total;
}
```

Time $O(n \log n)$. Here the sorting is the whole algorithm.

## Why neighbours

Look at the smallest number `a`. It will be the smaller one in its pair, whatever you do. Its partner is lost completely, so give it the cheapest partner, the second smallest number `b`.

As an exchange: suppose `a` is paired with `x` and `b` with `y`. The two pairs count `a + b`. Pair `a` with `b` and `x` with `y` instead, and they count `a + min(x, y)`. Both `x` and `y` are at least `b`, so nothing gets worse. Then go on with the remaining numbers.

## Good to know

The values lie in a small range. Counting how often each one appears would even avoid the sorting.

## Try next

Now each pair counts with its **larger** number. Does it matter at all how you pair? Test all three ways for four numbers.

=== minimum-cost-to-equalize-values | bronze
You get a list of positive integers. Raising or lowering a value by 1 costs 1. Make all values equal, to any integer you like, and return the lowest total cost.
@sig long long levelCost(vector<int>& values)
@ex values = [4,9,5] => 5 :: Make all of them 5: 1 + 4 + 0.
@ex values = [2,2,10] => 8 :: Two values already agree, so move the third.
@lim
- 1 to 200,000 values between 1 and 1,000,000,000
@lesson
## Idea

Move everything to the **median**, the number in the middle after sorting.

```cpp
long long levelCost(vector<int>& values) {
    sort(values.begin(), values.end());
    long long middle = values[values.size() / 2], cost = 0;
    for (int v : values) cost += llabs(v - middle);
    return cost;
}
```

Time $O(n \log n)$ because of the sorting.

## Why the middle

Imagine the target moving to the right by 1. Every value on its left becomes 1 more expensive, every value on its right 1 cheaper. As long as more values are on the right, moving pays off. It stops paying off when both sides have the same number of values, and that is the median.

With an even number of values every target between the two middle ones costs the same, so either of them will do.

## Why not the average

Take `[1, 1, 1, 1, 100]`. The average is about 21. Then four values pay 20 each and the large one 79, together 159. The median 1 costs only 99. A single extreme value pulls the average, but not the median. The average would be right if the cost were the **square** of the distance.

## Mistakes to avoid

The total can reach 100 trillion, so use `long long`.

## Try next

Raising now costs 2 per step and lowering costs 1. Where is the balance point?

=== smallest-number-with-digit-sum | bronze
Build the smallest number that has exactly `numDigits` digits and whose digits add up to `digitSum`. The first digit must not be 0. Return the number as a string, or `"-1"` if there is no such number. A digit sum of 0 is therefore never possible.
@sig string leastNumber(int digitSum, int numDigits)
@ex digitSum = 12, numDigits = 3 => "129"
@ex digitSum = 1, numDigits = 4 => "1000"
@ex digitSum = 28, numDigits = 3 => "-1" :: Three digits add up to 27 at most.
@lim
- `numDigits` is between 1 and 100,000
- `digitSum` is between 0 and 1,000,000
@lesson
## Idea

The front digits matter most, so keep them small and push the large digits to the end. Go from left to right and always take the smallest digit that is still possible. It is possible if the places behind it can hold the rest of the sum, at most 9 each.

```cpp
string leastNumber(int digitSum, int numDigits) {
    if (digitSum < 1 || digitSum > 9LL * numDigits) return "-1";
    string number;
    for (int i = 0; i < numDigits; i++) {
        int behind = 9 * (numDigits - 1 - i);      // the most that later digits can take
        int digit = max(i == 0 ? 1 : 0, digitSum - behind);
        number += char('0' + digit);
        digitSum -= digit;
    }
    return number;
}
```

Each digit is decided once: $O(\text{numDigits})$.

## Why this is the smallest

Compare our number with any other valid one, at the first place where they differ. Our digit there is the smallest that can still work out, so the other digit is larger. With equal length, the first difference decides. So the other number is larger.

## Why it never gets stuck

After each step the rest of the sum still fits into the places that are left, because `digit` is at least `digitSum - behind`. And it never becomes negative. The test at the start makes sure that this is true from the beginning.

## Try next

Build the **largest** such number. Which limit do you have to watch now?

=== maximum-total-deadline-margin | silver
You get a list of tasks `[duration, deadline]`. You do them one after the other without breaks, starting at time 0, in any order. Each task gives `deadline - finish time` points, which is negative if it is late. All tasks must be done. Return the highest possible total.
@sig long long bestMargin(vector<vector<int>>& tasks)
@ex tasks = [[3,4],[1,6]] => 5 :: Short task first: 6 - 1 = 5, then 4 - 4 = 0.
@ex tasks = [[5,3]] => -2
@lim
- 1 to 200,000 tasks
- Durations and deadlines are between 1 and 100,000
@lesson
## Idea

Split the total:

$$\text{total} = \text{sum of all deadlines} - \text{sum of all finish times}$$

The first part is the same for every order. So the deadlines do not matter for the order at all. You only need small finish times, and for that you do the **shortest tasks first**.

```cpp
long long bestMargin(vector<vector<int>>& tasks) {
    sort(tasks.begin(), tasks.end());              // by duration
    long long now = 0, total = 0;
    for (auto& t : tasks) {
        now += t[0];
        total += t[1] - now;
    }
    return total;
}
```

Time $O(n \log n)$.

## Why short tasks come first

Suppose a task of length `x` stands directly before a shorter one of length `y`. Swap the two. Everything before and after them keeps its time, because together they still take `x + y`. Only the one that is finished first changes: it is now done after `y` instead of `x`. The sum of the finish times falls by `x - y`. So as long as a longer task stands before a shorter one, the order can be improved.

Swapping two neighbours is the standard proof for scheduling. If nothing changes outside the pair, you only have to compare two numbers.

## Mistakes to avoid

- The deadlines are tempting. Sorting by them is right for other questions, for example when the largest delay should be small.
- The sum of the finish times goes far beyond 32 bits.

## Try next

A late task now gives 0 points instead of negative ones. Why does the first step of the idea break down?

=== merging-arrival-groups | silver
Several points stand on a number line and all move right, towards `target`. Point `i` starts at `positions[i]` and moves with the constant speed `speeds[i]`. No point can overtake. When it catches up with the one in front, it takes on that speed, and from then on they travel together as a group. Catching up exactly at the target counts too. A single point is a group as well. Return how many groups arrive.
@sig int arrivingGroups(int target, vector<int>& positions, vector<int>& speeds)
@ex target = 10, positions = [6,2,0], speeds = [1,4,2] => 2 :: The point from 2 is stuck behind the one from 6. The point from 0 arrives later, alone.
@ex target = 5, positions = [3], speeds = [2] => 1
@lim
- 1 to 100,000 points at different positions, all before `target`
- `target` and the speeds are at most 1,000,000
@lesson
## Idea

Do not simulate the chase. Ask only: when would each point arrive if nobody were in its way? That is distance divided by speed.

Now go through the points from the front to the back. If a point needs no longer than the group before it, it catches up and joins. If it needs longer, it never reaches them and leads a new group.

```cpp
int arrivingGroups(int target, vector<int>& positions, vector<int>& speeds) {
    vector<pair<int, int>> points;
    for (size_t i = 0; i < positions.size(); i++) points.push_back({positions[i], speeds[i]});
    sort(points.rbegin(), points.rend());          // nearest to the target first
    long long dist = 0, speed = 1;                 // time of the last group: dist / speed
    int groups = 0;
    for (auto [pos, v] : points) {
        long long d = target - pos;
        if (d * speed > dist * v) { groups++; dist = d; speed = v; }
    }
    return groups;
}
```

Sorting costs $O(n \log n)$, the pass $O(n)$.

## Why one time is enough

A group arrives when its slowest member, the leader, arrives. Whoever joins does not change that. So you only have to remember the arrival time of the last group. It is the largest time so far.

## Mistakes to avoid

- **Equal times.** Catching up exactly at the target counts as joining. So only a really larger time starts a new group: `>` and not `>=`.
- **Rounding.** Two times can be so close that decimal numbers confuse them. Comparing `d1 * v2` with `d2 * v1` stays exact and needs no division. The products need 64 bits.

## Try next

Return the size of every group as well. What do you have to keep in addition?

=== wildcard-bracket-balance | silver
You get a string of `(`, `)` and `*`. Each `*` may stand for `(`, for `)` or for nothing. Return `true` if you can choose so that all brackets match: every `(` is closed later and every `)` has been opened before.
@sig bool canMatch(string s)
@ex s = "*)" => true :: The star becomes an opening bracket.
@ex s = ")*" => false :: Nothing can come before the first bracket.
@ex s = "((*" => false :: One star cannot close two brackets.
@lim
- `s` has 1 to 100 characters
@lesson
## Idea

Without stars you would count the open brackets. With stars there are several possible counts at the same time. You need not list them all: remember the lowest and the highest.

- `(` raises both by 1, `)` lowers both by 1.
- `*` lowers the lowest and raises the highest.
- If the highest falls below 0, there are too many closing brackets, even in the best case.
- The lowest never goes below 0, because such choices are not allowed.

```cpp
bool canMatch(string s) {
    int low = 0, high = 0;
    for (char c : s) {
        low += c == '(' ? 1 : -1;
        high += c == ')' ? -1 : 1;
        if (high < 0) return false;
        low = max(low, 0);
    }
    return low == 0;
}
```

One pass and two numbers, instead of $3^{100}$ ways to replace the stars.

## Why two numbers are enough

All counts between the lowest and the highest are possible, without gaps. At the start there is only 0. A bracket moves the whole range by one. A star turns every count into itself, one less and one more, so a range stays a range. In the end you ask whether 0 is in it, and that is true exactly when the lowest is 0.

## Mistakes to avoid

Do not forget to lift `low` back to 0. For `")("` the test of `high` already says no. But for `"(*)("` a negative `low` would hide the open bracket at the end.

## Try next

Return a possible replacement for every star, not only yes or no.

=== max-substring-removal-score | silver
You get a string `s` of lowercase letters and two numbers. As often as you like, and in any order, you may

- remove the neighbours `ab` and get `pointsAB` points, or
- remove the neighbours `ba` and get `pointsBA` points.

After that the rest closes up, so new pairs can form. Return the highest total.
@sig int bestRemoval(string s, int pointsAB, int pointsBA)
@ex s = "abba", pointsAB = 3, pointsBA = 5 => 8 :: Remove ba from the end, then ab.
@ex s = "babx", pointsAB = 2, pointsBA = 7 => 7
@ex s = "acb", pointsAB = 4, pointsBA = 4 => 0 :: The c stands between them.
@lim
- `s` has 1 to 100,000 letters
- Both numbers are between 1 and 10,000
@lesson
## Idea

First remove all pairs that give more points, then all pairs of the other kind from what is left. Each round is a pass with a stack: if the top and the new letter form the pair, take the top away, otherwise put the letter on it.

```cpp
int removePairs(string& s, char first, char second) {
    string rest;                                   // used as a stack
    int count = 0;
    for (char c : s)
        if (c == second && !rest.empty() && rest.back() == first) { rest.pop_back(); count++; }
        else rest += c;
    s = rest;
    return count;
}

int bestRemoval(string s, int pointsAB, int pointsBA) {
    char x = 'a', y = 'b';
    if (pointsBA > pointsAB) { swap(x, y); swap(pointsAB, pointsBA); }
    int score = removePairs(s, x, y) * pointsAB;   // the better pair first
    return score + removePairs(s, y, x) * pointsBA;
}
```

Two passes, $O(n)$ time and memory.

## Why the better pair goes first

Other letters cut the string into separate parts of only `a` and `b`. In one part every removal uses up one `a` and one `b`. As long as both letters are there, some `a` stands next to some `b`, so you can go on. In the end only one kind of letter is left. So the **number** of removals is always the same: the smaller of the two counts.

You can only decide how many of them are of the better kind. The first pass takes as many of those as there can be. Each one that you gave up for the other kind would lose the difference.

## Looking back at this topic

| Problem | Greedy rule | Why it is safe |
| --- | --- | --- |
| [[max-satisfiable-demands]] | smallest supply that fits | swap two supplies |
| [[max-total-of-pair-minimums]] | pair neighbours | lose the cheapest partner |
| [[minimum-cost-to-equalize-values]] | go to the median | count who is on which side |
| [[smallest-number-with-digit-sum]] | smallest digit possible | the first difference decides |
| [[maximum-total-deadline-margin]] | shortest first | swap two neighbours |
| [[merging-arrival-groups]] | only the last group counts | the front one sets the time |
| [[wildcard-bracket-balance]] | lowest and highest count | the range has no gaps |
| this one | better pair first | the number of removals is fixed |

## Try next

What changes if there is a third pair, `bc`? Look for a small string where our rule fails.
