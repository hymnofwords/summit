# Two Pointers
icon: pointer
tier: 1
order: 3
needs:
line: Walk through a list with two positions at once and save yourself the inner loop.
---
Two positions move through the same list. Neither of them ever goes back, so together they take at most about $n$ steps for the whole job. A task that seems to need every pair is then done in a single pass and without extra memory.

@figure

Follow the two ends as they close in. Each step throws out one number for good, together with all the pairs it belongs to. That is why the answer turns up although most pairs were never looked at.

| Kind | How the two move | Good for |
| --- | --- | --- |
| Closing in | one from each end, towards the middle | pairs with a given sum, palindromes, containers |
| Read and write | both from the left, the writer behind | filtering or tidying a list in place |
| Slow and fast | same direction, one at double speed | finding a cycle or the middle of a linked list |

Closing in usually needs a **sorted** list. A step is allowed only if you can prove that nothing useful gets lost. In a sorted list that is easy: if the sum of both ends is too small, the left number is already paired with the largest partner it can have, so it can go. The other two kinds work without sorting.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Try all pairs with two loops | $O(n^2)$ | $O(1)$ |
| Sort, then two pointers | $O(n \log n)$ | $O(1)$ |
| Two pointers on a sorted list | $O(n)$ | $O(1)$ |

Try this method when the list is sorted, or when the question is about places: turning around, squeezing together, splitting into parts, or joining elements from both ends.

The first two problems are a palindrome test and a cleanup in place. Then you pair numbers in sorted lists, and at the end you split a list into three parts and measure trapped water.

=== alphanumeric-palindrome-check | bronze
You get a string `s`. Look only at its letters and digits, and treat capital letters like small ones. Return `true` if what remains reads the same forwards and backwards. If nothing remains, the answer is `true` as well.
@sig bool isCleanPalindrome(string s)
@ex s = "No lemon, no melon!" => true :: nolemonnomelon is the same from both sides.
@ex s = "1a2" => false :: 1 and 2 differ.
@ex s = "?!" => true :: No letter and no digit is left.
@lim
- `s` has 1 to 200,000 printable ASCII characters
@lesson
## Idea

Put one finger on each end and move them towards each other. Jump over everything that is not a letter or a digit, then compare.

```cpp
bool isCleanPalindrome(string s) {
    int l = 0, r = (int)s.size() - 1;
    while (l < r) {
        if (!isalnum((unsigned char)s[l])) l++;
        else if (!isalnum((unsigned char)s[r])) r--;
        else if (tolower(s[l++]) != tolower(s[r--])) return false;
    }
    return true;
}
```

Time $O(n)$, no extra memory, and it stops at the first difference.

You could also build the cleaned string and compare it with its reverse. That is correct and short, but it makes two copies and always reads everything, even if the first letters already differ.

This is the easiest problem of its kind, because both fingers always move. In the later ones you must decide which finger may move.

## Mistakes to avoid

- If you skip characters with inner loops, each of them must check `l < r` too. A string of only dots would otherwise run off the end.
- Stop at `l < r`. When both meet at the middle letter there is nothing to compare.
- Lower the letters with a proper function. A well-known trick ignores one bit of the character code, but `0` and `P` differ in just that bit, so it calls them equal.

## Try next

May the string become a palindrome if you delete at most one character? At the first difference you now have two choices. How much extra work is it to try both?

=== shift-zeros-to-end | bronze
You get a list of integers `nums`. Move all zeros to the end. All other numbers must stay in the order they had. Return the new list, which has the same length.
@sig vector<int> zerosLast(vector<int>& nums)
@ex nums = [0,5,0,0,8,2] => [5,8,2,0,0,0]
@ex nums = [3,-1] => [3,-1] :: There is no zero to move.
@lim
- `nums` has 1 to 10,000 values that fit in a 32-bit integer
@lesson
## Idea

Both pointers start on the left, at different speeds. The reader visits every number. The writer marks the place for the next number we keep. When the reader finds a number that is not zero, copy it to the writer's place and move the writer on. At the end, fill the rest with zeros.

```cpp
vector<int> zerosLast(vector<int>& nums) {
    size_t write = 0;
    for (int x : nums)
        if (x != 0) nums[write++] = x;
    while (write < nums.size()) nums[write++] = 0;
    return nums;
}
```

Everything before the writer is final at any moment. The writer is never ahead of the reader, so no number is overwritten before it was read. One pass, $O(n)$.

## What the order rule changes

If the order did not matter, you could swap each zero with the last number not yet looked at. That is fine too, but it mixes up the rest. The words "in the order they had" are the reason for a writer that moves from left to right.

## One loop, many tasks

Only the question "do I keep this?" depends on the task:

| Keep the number when | The task becomes |
| --- | --- |
| it is not 0 | this one |
| it is not `v` | delete a value |
| it differs from the one before | remove repeats from a sorted list |
| it differs from the one two places before the writer | keep every value at most twice |

This is worth learning by heart.

## Try next

If the list has no zeros at all, the code copies every number onto itself. Does that matter? How would you avoid it?

=== sorted-pair-sum-indices | bronze | core
You get a list `numbers`, sorted from small to large, and a number `target`. Exactly one pair of different positions adds up to `target`. Return the two positions, counted from 0, the smaller one first. Two equal values may form the pair if they stand at different positions.
@sig vector<int> sortedPair(vector<int>& numbers, int target)
@ex numbers = [1,3,4,8,12], target = 11 => [1,3] :: 3 + 8 = 11.
@ex numbers = [-5,2,2,7], target = 4 => [1,2] :: The two 2s stand at different positions.
@lim
- 2 to 30,000 numbers, each between -1,000 and 1,000
- `target` is between -1,000 and 1,000
- There is exactly one answer
@lesson
## Idea

Start with the smallest and the largest number and look at their sum. Too small? Then only a larger left number can help. Too big? Then only a smaller right number can help.

```cpp
vector<int> sortedPair(vector<int>& numbers, int target) {
    int l = 0, r = (int)numbers.size() - 1;
    while (l < r) {
        int sum = numbers[l] + numbers[r];
        if (sum == target) return {l, r};
        if (sum < target) l++;
        else r--;
    }
    return {};
}
```

Every step drops one number, so there are at most $n$ steps: $O(n)$ time and no extra memory.

## Why nothing gets lost

Say the sum is too small. The left number is standing with the largest partner that is still available. Every other partner is smaller or equal, so all its sums are too small as well. The left number cannot be in the answer, and dropping it is safe. The same argument, turned around, covers the other case.

Remember its form: *the best that this element can still do is not good enough, so it can go.* Every problem in this topic where two ends close in rests on it.

## Compared with the unsorted version

[[two-sum]] solves the same task for any list with a hash map, also in $O(n)$, but with $O(n)$ memory. If the list is sorted, take the pointers. If it is not, sorting would cost $O(n \log n)$ and lose the positions, so take the map.

## Mistakes to avoid

- The loop runs while `l < r`. With `l <= r` a number could be paired with itself.
- Many versions of this task online count positions from 1. This one counts from 0.

## Try next

Now several pairs may be correct, and you should return each pair of values once. Where do you have to skip equal numbers? If you also fix one more number in front, you have solved the famous 3Sum.

=== max-matches-within-tolerance | bronze
You get two lists of positive integers, `targets` and `candidates`, and a number `tolerance`. A target and a candidate fit together if they differ by at most `tolerance`. Everybody may be used in at most one pair. Return the largest possible number of pairs.
@sig int mostMatches(vector<int>& targets, vector<int>& candidates, int tolerance)
@ex targets = [20,50,33], candidates = [30,22,90], tolerance = 4 => 2 :: 20 goes with 22 and 33 with 30. Nothing is close to 50.
@ex targets = [7,7], candidates = [7], tolerance = 0 => 1 :: The one candidate can be used only once.
@lim
- Both lists have 1 to 200,000 values between 1 and 1,000,000,000
- `tolerance` is between 0 and 1,000,000,000
@lesson
## Idea

Sort both lists and walk along both at the same time. Look at the smallest target and the smallest candidate that are still free. If they fit, join them. If not, the smaller of the two is hopeless and goes.

```cpp
int mostMatches(vector<int>& targets, vector<int>& candidates, int tolerance) {
    sort(targets.begin(), targets.end());
    sort(candidates.begin(), candidates.end());
    size_t i = 0, j = 0;
    int pairs = 0;
    while (i < targets.size() && j < candidates.size()) {
        if (abs(targets[i] - candidates[j]) <= tolerance) { pairs++; i++; j++; }
        else if (targets[i] < candidates[j]) i++;
        else j++;
    }
    return pairs;
}
```

The walk costs $O(n + m)$. Sorting before it costs more: $O(n \log n + m \log m)$.

## Why taking the first fit is right

Suppose a best solution joins our target with a later candidate and gives our candidate to a later target. Swap the two partners. Because both lists are sorted, both new pairs still fit, and the number of pairs is the same. So there is always a best solution that agrees with our choice. An argument like this is called an exchange argument. Without one, "take the first that fits" is only a guess.

## Mistakes to avoid

When the two do not fit, drop the **smaller** one. It is already too far below the smallest partner left, and all others are even larger. Dropping the wrong one gives a number that looks right and fails only on some tests.

Many tasks are this same walk with another body: merging two sorted lists, finding what they share, or finding what only one of them has.

## Try next

What if a candidate may serve several targets? And what if you want the pairs to be as close as possible in total, not as many as possible? One of these is still a simple walk.

=== fewest-pairs-within-capacity | bronze
You get a list `values` of positive integers and a number `capacity`. No value is larger than `capacity`. Put all values into groups of one or two, so that no group adds up to more than `capacity`. Return the smallest possible number of groups.
@sig int fewestGroups(vector<int>& values, int capacity)
@ex values = [6,1,4,5,8], capacity = 9 => 3 :: For example 8 + 1, then 5 + 4, and 6 alone.
@ex values = [5,5,5], capacity = 9 => 3 :: No two of them fit together.
@lim
- 1 to 200,000 values
- `capacity` is between 1 and 1,000,000,000
@lesson
## Idea

Nobody told you to sort, but sorting creates the order that two pointers need. Then look at the largest value left. It must go into some group. The only question is whether it can take the smallest value along.

```cpp
int fewestGroups(vector<int>& values, int capacity) {
    sort(values.begin(), values.end());
    int l = 0, r = (int)values.size() - 1, groups = 0;
    while (l <= r) {
        if (l < r && values[l] + values[r] <= capacity) l++;   // the smallest comes along
        r--;                                                   // the largest is placed
        groups++;
    }
    return groups;
}
```

Sorting costs $O(n \log n)$, the walk $O(n)$.

## Why largest with smallest is best

If the smallest value does not fit next to the largest one, nothing does, so the largest goes alone. If it does fit, imagine a best solution where the largest has another partner $x$. Swap $x$ with the smallest value. The group of the largest gets lighter, so it is fine. And $x$ moves to a place where it stands next to something no larger than the largest value, with which $x$ already fitted. The number of groups stays the same, so our choice was as good as the best.

## Mistakes to avoid

Keep the test `l < r` inside. When one value is left, both pointers stand on it. Without the test it could be joined with itself. The loop itself must run with `l <= r`, or this last value is never placed.

## Try next

Allow three values per group and this method breaks down. The task turns into bin packing, for which no fast method is known. Which sentence of the proof above is no longer true?

=== container-with-most-water | silver
You get a list `height`. At every position `i` stands a thin wall of height `height[i]`. Choose two walls. Together with the ground they hold water up to the top of the shorter wall. The amount is the distance between the walls times the height of the shorter one. The walls in between do not matter. Return the largest amount possible.
@sig int mostWater(vector<int>& height)
@ex height = [3,9,4,7,2] => 14 :: Walls 1 and 3 hold 2 x 7 = 14.
@ex height = [5,0,0,5] => 15 :: Distance 3 times height 5.
@lim
- 2 to 100,000 walls
- Each height is between 0 and 10,000
@lesson
## Idea

Start with the widest container, one wall at each end. Note its water. Then move the **shorter** wall inwards and repeat.

```cpp
int mostWater(vector<int>& height) {
    int l = 0, r = (int)height.size() - 1, best = 0;
    while (l < r) {
        best = max(best, (r - l) * min(height[l], height[r]));
        if (height[l] < height[r]) l++;
        else r--;
    }
    return best;
}
```

Time $O(n)$, no extra memory. The loop is the one from [[sorted-pair-sum-indices]], but this list is not sorted. So we need a new reason why a step is safe.

## Why the shorter wall can go

The shorter wall sets the water level. Every other container it could still be part of is narrower, and its level cannot rise above that same short wall. So all of them hold less than the one just measured. The short wall has shown its best and can go.

Moving the taller wall instead would be a real mistake, not just a slow choice. The short wall would stay, but containers of the tall wall with better partners would be thrown away unseen.

If both walls are equally high, either may go: each has already had its best partner.

## Good to know

- A loop with two pointers that merely looks right is not a solution yet. You need the sentence "what I drop cannot be part of anything better". In a sorted list it comes for free. Here it comes from the shape.
- Do not mix this up with [[trapped-volume-between-heights]]. There the walls in the middle count, and every place has its own water level.

## Try next

There are about $n^2 / 2$ containers, and the loop measures fewer than $n$. Explain in your own words why the best one is always among them.

=== three-value-partition | silver
You get a list `nums` in which every value is 0, 1 or 2. Return the list sorted: first all 0s, then all 1s, then all 2s. Try to do it in one pass, without counting first.
@sig vector<int> splitInThree(vector<int>& nums)
@ex nums = [1,2,0,2,1,0,0] => [0,0,0,1,1,2,2]
@ex nums = [2,2,1] => [1,2,2]
@lim
- `nums` has 1 to 100,000 values
@lesson
## Idea

Divide the list into four zones and keep their meaning fixed all the time:

```text
0 0 0 | 1 1 1 | ? ? ? ? | 2 2 2
        low     mid     high
```

Before `low` are the finished 0s, from `low` up to `mid` the finished 1s, after `high` the finished 2s. Between `mid` and `high` lies what nobody has looked at. Each step looks at the number at `mid` and makes the unknown zone one smaller.

```cpp
vector<int> splitInThree(vector<int>& nums) {
    int low = 0, mid = 0, high = (int)nums.size() - 1;
    while (mid <= high) {
        if (nums[mid] == 0) swap(nums[low++], nums[mid++]);
        else if (nums[mid] == 1) mid++;
        else swap(nums[mid], nums[high--]);        // mid stays: the new number is unknown
    }
    return nums;
}
```

One pass, $O(n)$, no extra memory. This is known as the Dutch national flag problem.

## Why `mid` waits after a swap with `high`

The number that comes from `high` was in the unknown zone. It may be a 0 that still has to go to the front, so it must be looked at in the next step. In the case of a 0, the number that comes from `low` is a 1 we already know, or the very same place, so `mid` may move on.

Do not guess these pointer steps. Write down the zones first, and the steps follow from them.

## Counting works too

You can count the three values and write the list anew. That is also $O(n)$ and very easy. The version with zones wins when you may read the data only once, or when the parts are not single known values, for example "smaller than 50, equal to 50, larger than 50".

It also continues an idea you know: the part for 0 is the writer from [[shift-zeros-to-end]].

## Try next

Take any number of the list as a pivot and split into smaller, equal and larger. That is the central step of quicksort and quickselect. Write it without looking at the code above.

=== trapped-volume-between-heights | silver
Bars stand side by side, each one unit wide. The bar at position `i` has the height `heights[i]`. It rains until nothing more stays. Water remains above a bar only if there are higher bars somewhere on both sides, and it rises to the lower of the highest bars on the left and on the right. At both ends it runs off. Return how many units of water remain.
@sig int trappedWater(vector<int>& heights)
@ex heights = [4,1,0,2,3] => 6 :: The water level between the bars 4 and 3 is 3, which gives 2 + 3 + 1.
@ex heights = [1,2,3] => 0 :: Everything runs off to the left.
@ex heights = [2,0,2,0,1] => 3 :: 2 units in the first dip and 1 in the second.
@lim
- 1 to 20,000 bars
- Each height is between 0 and 100,000
@lesson
## Idea

Look at one place at a time. The water above it reaches the smaller of two numbers: the highest bar to its left and the highest bar to its right, both counted with the bar itself. So the place holds

$$\min(\text{highest left}, \text{highest right}) - \text{own height}$$

Compute the two highest values for every place in advance and you have a correct solution with $O(n)$ time and $O(n)$ memory. Write that one first. It is easy to trust, and you can test the faster one against it.

## Without the two helper lists

Let two pointers close in, and let each side remember its own highest bar so far.

```cpp
int trappedWater(vector<int>& heights) {
    int l = 0, r = (int)heights.size() - 1;
    int highL = 0, highR = 0, water = 0;
    while (l < r) {
        highL = max(highL, heights[l]);
        highR = max(highR, heights[r]);
        if (highL <= highR) { water += highL - heights[l]; l++; }
        else { water += highR - heights[r]; r--; }
    }
    return water;
}
```

## Why a place can be settled early

Say `highL` is not larger than `highR`. For the place `l` we know its left side completely. We have not seen all of its right side, but we know that a bar of height `highR` stands there. The right maximum can only be that or more. The smaller of both sides is therefore `highL`, whatever comes later. The water above `l` is final.

It is the thought from [[container-with-most-water]]: the lower side is already decided. There it allowed us to drop a wall, here it lets us fix a value.

## Mistakes to avoid

- Update both highest values before you compare them. Then `highL - heights[l]` can never be negative, and a new highest bar adds 0.
- Check the size of the answer. With 20,000 places and a height of 100,000 it comes close to two billion, which only just fits into a 32-bit `int`.

A stack solves this task as well, filling each dip when its right edge appears. You will meet that idea in the topic Monotonic Stack.

## Try next

Give every bar its own width. That changes one line. Then let the bars stand in a circle, so the last is a neighbour of the first. Why is that so much harder?
