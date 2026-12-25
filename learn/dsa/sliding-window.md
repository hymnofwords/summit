# Sliding Window
icon: window
tier: 1
order: 4
needs: two-pointers, hash-maps
line: Keep a moving stretch of a list or text valid while it slides from left to right.
---
A window is a stretch of neighbours in a list or a text. Its right end takes in new elements, its left end lets old ones go, and neither end ever moves back. So each element comes in once and leaves at most once, and the whole walk is linear.

@figure

Watch the right end take in one number at a time. When the sum gets too large, the left end lets numbers go until the rule holds again. The best size seen on the way is the answer.

| Kind | Size of the window | Typical question |
| --- | --- | --- |
| Fixed | always $k$ | the best sum or count among $k$ neighbours |
| Growing and shrinking | depends on the data | the longest or shortest stretch that obeys a rule |
| Counting | depends on the data | how many stretches obey a rule |

What you remember about the window must be cheap to update when one element comes in and one goes out. A sum, a counter or a table of counts can be updated in $O(1)$. The largest value of a window cannot: when it leaves, you do not know the next one. That needs a monotonic deque, which comes in a later topic.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Check every stretch | $O(n^2)$ or worse | $O(1)$ |
| Window with a sum or a counter | $O(n)$ | $O(1)$ |
| Window with a table of counts | $O(n)$ | $O(k)$ for $k$ different values |

Think of it when a question asks for the longest, the shortest or the number of stretches "in a row" or "without gaps". The whole art is in three decisions: when to grow, when to shrink and when to write down the answer.

The first two problems keep the size fixed. Then the window starts to breathe, with a counter first and a table of counts after that. The last ones count windows and look for the shortest one.

=== fewest-changes-for-uniform-window | bronze
A string `s` consists of the letters `W` and `B`. In one change you turn a `W` into a `B`. Return the smallest number of changes after which `s` contains at least `k` letters `B` in a row.
@sig int fewestRepaints(string s, int k)
@ex s = "BWWBBWB", k = 4 => 1 :: Positions 3 to 6 are BBWB. Changing one W is enough.
@ex s = "WWW", k = 2 => 2
@ex s = "WBBB", k = 3 => 0 :: Three in a row are already there.
@lim
- `s` has 1 to 100 letters
- `k` is at least 1 and at most the length of `s`
@lesson
## Idea

In the end some `k` neighbours must all be `B`. Suppose you have decided which ones. Then every `W` among them costs one change and nothing else matters. So the task really asks: which window of length `k` holds the fewest `W`?

Do not count each window from scratch. When the window moves one step, one letter comes in and one goes out. Correct the count by these two.

```cpp
int fewestRepaints(string s, int k) {
    int white = 0, best = k;
    for (int i = 0; i < (int)s.size(); i++) {
        white += s[i] == 'W';                      // comes in
        if (i >= k) white -= s[i - k] == 'W';      // goes out
        if (i >= k - 1) best = min(best, white);
    }
    return best;
}
```

Counting anew costs $O(nk)$, sliding costs $O(n)$. With 100 letters both are fast. Practice the sliding version anyway, because the later problems need it.

## Which letter goes out?

If `i` has just come in, the window covers `i - k + 1` to `i`. The letter that is no longer inside stands one place before, at `i - k`. With an index that is off by one, a wrong letter stays in the count for good. If you find this confusing, loop over the left end instead. Just do not mix the two styles.

## What will change in this topic

Two things describe a window: its size and what you remember about it. Here both are as simple as possible, a fixed size and one number. The next problems make first one and then the other harder.

## Try next

Now you may also turn a `B` into a `W`, and a row of either letter counts. What changes?

=== tightest-k-value-spread | bronze
You get a list of integers `nums` and a number `k`. Choose `k` positions of the list. The spread of your choice is its largest value minus its smallest value. Return the smallest spread possible. For `k = 1` it is 0.
@sig int smallestSpread(vector<int>& nums, int k)
@ex nums = [20,3,14,9,11], k = 3 => 5 :: 9, 11 and 14 lie between 9 and 14.
@ex nums = [8,8,1], k = 2 => 0 :: Take both 8s.
@lim
- `nums` has 1 to 1,000 values between 0 and 100,000
- `k` is at least 1 and at most the length of `nums`
@lesson
## Idea

There are far too many ways to choose `k` values. But the task never mentions neighbours, so the order of the list means nothing and you may sort. In the sorted list the best choice is always `k` values in a row. Slide a window of size `k` over it: its smallest value stands at the left end and its largest at the right end.

```cpp
int smallestSpread(vector<int>& nums, int k) {
    sort(nums.begin(), nums.end());
    int best = INT_MAX;
    for (int i = 0; i + k <= (int)nums.size(); i++)
        best = min(best, nums[i + k - 1] - nums[i]);
    return best;
}
```

Sorting costs $O(n \log n)$, the rest $O(n)$.

## Why values in a row are enough

Take any choice, with smallest value `a` and largest value `b`. In the sorted list, start at `a` and take the next `k` values. The choice had `k` values between `a` and `b`, so these ones do not go beyond `b` either. Their spread is not larger. Leaving a gap can only push the far end further away.

## When may you sort?

Ask whether the answer depends on positions. "The longest stretch in a row" does, so sorting would destroy the question. "Which values, no matter where they stand" does not. A window needs some order to slide along, but you may create this order yourself. [[maximum-elements-made-equal]] uses the same trick.

## Good to know

- For `k` equal to the length there is exactly one window.
- Sorting changes the list that was given to you. Sort a copy if somebody still needs the original.

## Try next

Look for the largest spread instead. The window is no longer needed at all. Why?

=== longest-subarray-with-k-zeros | silver
You get a list `nums` of 0s and 1s and a number `k`. Return the length of the longest stretch of neighbours that contains at most `k` zeros.
@sig int longestWithZeros(vector<int>& nums, int k)
@ex nums = [1,0,1,1,0,0,1], k = 1 => 4 :: The first four numbers contain a single 0.
@ex nums = [0,0,1], k = 0 => 1
@ex nums = [1,0,0,1], k = 2 => 4
@lim
- `nums` has 1 to 100,000 values
- `k` is between 0 and the length of `nums`
@lesson
## Idea

Nobody tells you the size of the window now. You look for the largest one that obeys a rule, so the window has to breathe. The right end always moves on. When there are too many zeros inside, the left end follows until the rule holds again.

```cpp
int longestWithZeros(vector<int>& nums, int k) {
    int left = 0, zeros = 0, best = 0;
    for (int right = 0; right < (int)nums.size(); right++) {
        zeros += nums[right] == 0;
        while (zeros > k) zeros -= nums[left++] == 0;
        best = max(best, right - left + 1);
    }
    return best;
}
```

Time $O(n)$, no extra memory.

## Why the left end never has to go back

Say the window from `left` to `right` has too many zeros. Every window that starts further left contains all of these zeros too, so it also breaks the rule, now and for every later right end. A start that was given up never becomes useful again. That is why `left` only moves forward, and why the inner loop makes at most $n$ steps in the whole run, not in each round.

This property is what the method stands on. If a task does not have it, a sliding window is not slow but wrong.

## Mistakes to avoid

- Write `while`, not `if`. Here one step happens to be enough. As soon as the rule is about a sum or about different values, one new element can require several steps.
- Note the length only after shrinking. Before that, the window may break the rule.

## The same loop for other rules

| Rule | What you remember |
| --- | --- |
| at most `k` zeros | the number of zeros |
| at most `k` letters that have to be replaced | the number of wrong letters |
| at most `k` different values | a table of counts |
| sum at most `k`, no negative numbers | the sum |

## Try next

Ask for exactly `k` zeros. Which windows does the loop now accept by mistake?

=== longest-subarray-two-distinct | silver
You get a list of integers `nums`. Return the length of the longest stretch of neighbours in which at most two different values occur.
@sig int longestTwoKinds(vector<int>& nums)
@ex nums = [3,3,0,3,1,1] => 4 :: The stretch 3, 3, 0, 3.
@ex nums = [2,1,1,0,1,0,0] => 6 :: Everything after the 2 is a 0 or a 1.
@lim
- `nums` has 1 to 100,000 values
- Each value is at least 0 and smaller than the length of `nums`
@lesson
## Idea

It is the loop from [[longest-subarray-with-k-zeros]]. Only the rule is new, and a single counter cannot check it. Remember how many copies of each value are inside. The number of entries in that table is the number of different values.

```cpp
int longestTwoKinds(vector<int>& nums) {
    unordered_map<int, int> inside;
    int left = 0, best = 0;
    for (int right = 0; right < (int)nums.size(); right++) {
        inside[nums[right]]++;
        while (inside.size() > 2) {
            int out = nums[left++];
            if (--inside[out] == 0) inside.erase(out);
        }
        best = max(best, right - left + 1);
    }
    return best;
}
```

Every value comes in once and leaves at most once, so the time is $O(n)$. The table never holds more than three entries.

## Remove what is gone

An entry whose count has dropped to 0 must be deleted. Otherwise the size of the table also counts values that left long ago. The window then shrinks although it is fine, and the answers come out too small.

You can also keep a number `kinds` yourself: add one when a count goes from 0 to 1, take one away when it goes from 1 to 0. With small values an array plus this number is even faster than a map.

## The 2 is only a number

Replace it with `k` and you have solved "at most `k` different values". It comes from the task, not from the method.

## Try next

Now there must be exactly two different values. It is not enough to ignore windows with only one. Hint: count the windows with at most 2 and those with at most 1.

=== longest-distinct-substring | silver | core
You get a string `s`. Return the length of the longest piece of neighbours in which no character appears twice. For the empty string the answer is 0.
@sig int longestNoRepeat(string s)
@ex s = "banana" => 3 :: ban. After that the letters start to repeat.
@ex s = "abba" => 2
@ex s = "zzz" => 1
@lim
- `s` has 0 to 50,000 characters: letters, digits, symbols and spaces
@lesson
## Idea

Remember for each character the place where you saw it last. When a character comes in that is already inside the window, the left end can jump right behind its older copy. No step by step shrinking is needed.

```cpp
int longestNoRepeat(string s) {
    vector<int> last(256, -1);
    int left = 0, best = 0;
    for (int right = 0; right < (int)s.size(); right++) {
        unsigned char c = s[right];
        left = max(left, last[c] + 1);             // never move back
        last[c] = right;
        best = max(best, right - left + 1);
    }
    return best;
}
```

Time $O(n)$. The table has a fixed size, however long the text is.

## Why the jump is allowed

If the older copy stands at place `p`, every window that starts at `p` or before contains the character twice. All these starts are finished at once. Shrinking step by step would get to the same place, only without knowing it in advance.

## The left end must not go back

The table also remembers characters that are no longer inside. Look at `abba`:

| Comes in | Last seen | Left end | Window |
| --- | --- | --- | --- |
| a | never | 0 | a |
| b | never | 0 | ab |
| b | 1 | 2 | b |
| a | 0 | stays at 2 | ba |

At the last `a`, the older copy at place 0 has already left the window. Without `max`, the left end would go back to 1, and the window `bba` would count with its two b's. This is the most common mistake in this famous problem.

If you prefer the safe way, use a table of counts and a `while` loop as in [[longest-subarray-two-distinct]]. It is a little slower but has no such trap.

## Try next

Return the piece itself. If two are equally long, which one do you give back? Decide that before you start to write.

=== maximum-sum-distinct-window | silver
You get a list `nums` of positive integers and a number `k`. Look at all stretches of exactly `k` neighbours whose values are all different. Return the largest sum among them, or 0 if there is none.
@sig long long bestDistinctSum(vector<int>& nums, int k)
@ex nums = [4,4,7,2,7,1], k = 3 => 13 :: 4 + 7 + 2 = 13. The stretch 7, 2, 7 is not allowed.
@ex nums = [5,5,5], k = 2 => 0
@lim
- `nums` has 1 to 100,000 values between 1 and 100,000
- `k` is at least 1 and at most the length of `nums`
@lesson
## Idea

This joins two things you know. The size is fixed, as in the first problems. What you remember is a table of counts, and in addition the sum. Both change only at the two ends.

```cpp
long long bestDistinctSum(vector<int>& nums, int k) {
    unordered_map<int, int> inside;
    long long sum = 0, best = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        inside[nums[i]]++;
        sum += nums[i];
        if (i >= k) {
            int out = nums[i - k];
            if (--inside[out] == 0) inside.erase(out);
            sum -= out;
        }
        if (i >= k - 1 && (int)inside.size() == k) best = max(best, sum);
    }
    return best;
}
```

A full window holds `k` numbers. If the table has `k` entries as well, no number comes twice. Time $O(n)$, memory $O(k)$.

## Skip, do not repair

When the size may change, a bad window is made smaller until it is good. Here the size is given, so nothing can be repaired. A window with a repeat is simply not counted, and the next one gets its chance. That is why there is no `while`.

## Mistakes to avoid

- Something leaves only from `i = k` on. At `i = k - 1` the window is full for the first time and nothing has gone yet.
- Do not add up each window again. That is $O(nk)$, which is up to 2.5 billion steps here.
- 100,000 values of 100,000 make ten billion, so the sum needs `long long`.
- Starting with `best = 0` gives the 0 the task wants, but only because all values are positive.

## Try next

Allow one value to appear twice in the window. Can you still check that in constant time?

=== minimum-end-removals-to-target | silver
You get a list `nums` of positive integers and a number `target`. In one move you take away the first or the last number of the list and subtract it from `target`. Return the smallest number of moves that brings `target` to exactly 0, or -1 if that is impossible.
@sig int fewestEndMoves(vector<int>& nums, int target)
@ex nums = [2,6,1,1,3], target = 5 => 2 :: Take the 2 on the left and the 3 on the right.
@ex nums = [4,4,4], target = 6 => -1
@ex nums = [1,2,3], target = 6 => 3 :: Everything has to go.
@lim
- `nums` has 1 to 100,000 values between 1 and 10,000
- `target` is between 1 and 1,000,000,000
@lesson
## Idea

There is no window in this task until you turn it around. What you take away is a part at the front and a part at the end. So what **stays** is one stretch in the middle. Few moves means a long middle. And its sum is known: the sum of everything minus `target`.

So look for the longest stretch with exactly that sum.

```cpp
int fewestEndMoves(vector<int>& nums, int target) {
    long long keep = accumulate(nums.begin(), nums.end(), 0LL) - target;
    if (keep < 0) return -1;
    int n = nums.size(), left = 0, longest = -1;
    long long sum = 0;
    for (int right = 0; right < n; right++) {
        sum += nums[right];
        while (sum > keep) sum -= nums[left++];
        if (sum == keep) longest = max(longest, right - left + 1);
    }
    return longest < 0 ? -1 : n - longest;
}
```

Time $O(n)$, no extra memory.

## Why turning it around helps so much

Read literally, each move is a choice between left and right, and the number of ways explodes. But the order of the moves has no effect on the result. All that matters is how many were taken on each side, and that is described completely by the middle that is left. When a task describes a process, ask which final states are possible. Often there are far fewer of them than ways to get there.

## Why an exact sum works here

All numbers are positive. So the sum grows with every number that comes in and falls with every number that goes out, and one pass cannot miss the exact value. With a single negative number that is no longer true, and you need prefix sums with a hash map instead: [[count-subarrays-with-sum-k]].

## Two special cases

- If everything together is smaller than `target`, the answer is -1.
- If `keep` is 0, all numbers must go. The loop then shrinks the window to length 0, and `longest = 0` counts as found. That is why "nothing found" has to be -1 and not 0.

## Try next

Allow zeros in the list. Is the window still correct? And what if you want as many moves as possible?

=== count-subarrays-max-k-times | silver
You get a list `nums` of positive integers and a number `k`. Let `M` be the largest value of the whole list. Count the stretches of neighbours that contain `M` at least `k` times.
@sig long long countWithTop(vector<int>& nums, int k)
@ex nums = [5,2,5], k = 2 => 1 :: Only the whole list contains both 5s.
@ex nums = [7,7,1], k = 1 => 5 :: All six stretches except the one that is just 1.
@lim
- `nums` has 1 to 100,000 values between 1 and 1,000,000
- `k` is between 1 and 100,000
@lesson
## Idea

Now we want a number of windows, not one window. Listing them is too slow, but they can be counted in groups: every stretch has exactly one right end. So for each right end, count the starts that work, and add these numbers up.

If a start works, every start further left works as well, because the stretch only gets longer. The good starts are therefore 0, 1, 2 and so on up to some border. Let `left` be the first start that does **not** work. Then exactly `left` starts do.

```cpp
long long countWithTop(vector<int>& nums, int k) {
    int top = *max_element(nums.begin(), nums.end());
    long long total = 0;
    int left = 0, inside = 0;
    for (int x : nums) {
        inside += x == top;
        while (inside >= k) inside -= nums[left++] == top;
        total += left;
    }
    return total;
}
```

Both ends only move forward: $O(n)$.

## Shrink one step too far

| You want | Shrink while the window is | Then `left` is |
| --- | --- | --- |
| the longest good window | not good | the first good start |
| the number of good windows | still good | the first bad start |

This is the only real difference to the earlier problems, and it is easy to mix up.

## Good to know

- `M` is the largest value of the whole list. Find it first. The largest value of the current window would change all the time.
- There can be about five billion stretches, so count in `long long`.
- "Add up over right ends" is useful far beyond this problem. Use it whenever you count stretches.

## Try next

Count the stretches that contain `M` exactly `k` times. Hint: at least `k` minus at least `k + 1`.

=== maximum-elements-made-equal | silver
You get a list of integers `nums` and a number `k`. You may change each number once, by at most `k` up or down. Return the largest number of elements that can have the same value afterwards.
@sig int mostEqual(vector<int>& nums, int k)
@ex nums = [10,3,7,1], k = 2 => 2 :: 3 and 7 can meet at 5. 10, 7 and 3 are too far apart to meet.
@ex nums = [6,6,9], k = 0 => 2 :: Nothing can change, but two are equal already.
@lim
- `nums` has 1 to 100,000 values between 0 and 100,000
- `k` is between 0 and 100,000
@lesson
## Idea

When can a group of numbers meet at one value? The smallest of them reaches up to `smallest + k`, the largest down to `largest - k`. If these two can meet, everything in between can come along. So the condition is

$$\text{largest} - \text{smallest} \le 2k$$

Positions do not matter, so sort. Then a group is a window, its smallest and largest number stand at the two ends, and you want the longest window that obeys the rule.

```cpp
int mostEqual(vector<int>& nums, int k) {
    sort(nums.begin(), nums.end());
    int left = 0, best = 0;
    for (int right = 0; right < (int)nums.size(); right++) {
        while (nums[right] - nums[left] > 2 * k) left++;
        best = max(best, right - left + 1);
    }
    return best;
}
```

Sorting costs $O(n \log n)$, the window $O(n)$.

## Another way to see it

Every number can become anything between `x - k` and `x + k`. That is an interval of width `2k` around it. You look for the point that lies in as many of these intervals as possible. The topic Line Sweep solves exactly such questions. The window is a short form of it, because all intervals have the same width.

## Good to know

- You remember nothing about this window except its two ends. Sorting made that possible.
- The window lies in the sorted list. In the original list its numbers may stand anywhere. As in [[tightest-k-value-spread]], that is allowed only because the task never asks for neighbours.

## Try next

Give every number its own limit instead of one shared `k`. The window no longer works. Which view of the problem still does?

=== smallest-covering-window | gold
You get two strings, `s` and `t`. Find the shortest piece of `s` that contains all characters of `t`. If a character appears several times in `t`, the piece must contain it at least that often. Capital and small letters are different.

If several pieces are equally short, return the first one. If there is none, return the empty string.
@sig string shortestCover(string s, string t)
@ex s = "XAYBZCAB", t = "ABC" => "CAB" :: The other candidates are longer, for example AYBZC.
@ex s = "baab", t = "aab" => "baa" :: baa and aab both fit. baa comes first.
@ex s = "abc", t = "cc" => "" :: There is only one c.
@lim
- Both strings have 1 to 100,000 English letters
@lesson
## Idea

So far the window should be as large as possible. This time it should be small, and that turns the loop around. Let the window grow until it contains everything. Then shrink it **as long as it still does**, and note its length each time.

```cpp
string shortestCover(string s, string t) {
    vector<int> need(128, 0);
    for (char c : t) need[c]++;
    int missing = t.size(), left = 0, bestAt = 0, bestLen = INT_MAX;
    for (int right = 0; right < (int)s.size(); right++) {
        if (need[s[right]]-- > 0) missing--;       // this copy was really needed
        while (missing == 0) {
            if (right - left + 1 < bestLen) { bestLen = right - left + 1; bestAt = left; }
            if (++need[s[left++]] > 0) missing++;  // now it is needed again
        }
    }
    return bestLen == INT_MAX ? "" : s.substr(bestAt, bestLen);
}
```

Each position is visited at most twice: $O(|s| + |t|)$.

## What the negative numbers mean

`need[c]` says how many copies of `c` are still wanted. It may fall below 0. Then the window has more copies than necessary. When one of these leaves, nothing goes missing, and the number shows it at once: only when it climbs above 0 has a needed copy been lost.

Thanks to `missing`, you never have to compare two whole tables. One number tells you whether the window is complete.

## Mistakes to avoid

- `t` can contain a letter several times. A set of letters is not enough, and `missing` starts with the length of `t`, not with the number of different letters.
- Compare with `<`. With `<=` a later piece of the same length would replace the first one.

## All windows of this topic

| Problem | Size | What is remembered | What is noted |
| --- | --- | --- | --- |
| [[fewest-changes-for-uniform-window]] | fixed | one counter | the smallest count |
| [[longest-subarray-with-k-zeros]] | changes | one counter | the largest length |
| [[longest-subarray-two-distinct]] | changes | table of counts | the largest length |
| [[longest-distinct-substring]] | changes | last places | the largest length |
| [[count-subarrays-max-k-times]] | changes | one counter | the sum of all left ends |
| this one | changes | needs and what is missing | the smallest length, while shrinking |

## Try next

The characters of `t` must now appear in their given order. Why is shrinking from the left no longer enough?
