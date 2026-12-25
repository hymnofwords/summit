# Binary Search
icon: search
tier: 1
order: 5
needs:
line: Cut the possibilities in half again and again, in a list or among all possible answers.
---
Binary search asks one question in the middle and throws away half of what is left. All it needs is a question whose answers look like no, no, no, yes, yes, yes: once it is yes, it stays yes. The search then finds the place where the answer flips.

@figure

Each look at the middle settles half of the numbers. Nine numbers need at most four looks. A billion numbers need about thirty.

| | C++ | Python | Java |
| --- | --- | --- | --- |
| First place with a value of at least $x$ | `lower_bound` | `bisect_left` | `Arrays.binarySearch`, if $x$ is there once |
| First place with a value above $x$ | `upper_bound` | `bisect_right` | write it yourself |

Sometimes the numbers stand in a sorted list. More often you search among **possible answers**: a speed, a size, a number of days. You try one value and check whether it would be enough. Words like "the smallest maximum" or "the largest minimum" are a strong hint. Library functions only search in lists, so you write this loop yourself.

| Approach | Time |
| --- | --- |
| Look at everything | $O(n)$ |
| Binary search in a sorted list | $O(\log n)$ |
| Binary search among $A$ possible answers, each checked in $O(n)$ | $O(n \log A)$ |

Use it when the data is sorted, or when "would this value be enough?" changes its answer only once as the value grows.

You begin with sorted lists, continue with lists that were rotated or that rise and fall, and finish by searching for the answer itself.

=== binary-search | bronze | core | Searching a list
You get a list `nums` of different integers, sorted from small to large, and a number `target`. Return the position of `target`, or -1 if it is not in the list. The time must be $O(\log n)$.
@sig int findSorted(vector<int>& nums, int target)
@ex nums = [2,5,8,13,21], target = 13 => 3
@ex nums = [2,5,8,13,21], target = 6 => -1 :: 6 would stand between 5 and 8.
@lim
- `nums` has 1 to 100,000 values
- All numbers are between -1,000,000,000 and 1,000,000,000
@lesson
## Idea

Keep a range that must contain the target, if it exists at all. Look at the middle of the range and throw one half away.

We write the range half open: `lo` belongs to it, `hi` does not. At the beginning it is the whole list, from 0 to `n`.

```cpp
int findSorted(vector<int>& nums, int target) {
    int lo = 0, hi = nums.size();                  // the range [lo, hi)
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] == target) return mid;
        if (nums[mid] < target) lo = mid + 1;
        else hi = mid;
    }
    return -1;
}
```

After each look at most half of the range is left, so $O(\log n)$ looks are enough.

## Why half of it may go

If the middle value is too small, everything to its left is even smaller. None of it can be the target. The other case is the same in the mirror. So one sentence stays true all the time: *if the target is in the list, it is in the range.* When the range is empty, the target is not in the list.

## Why the loop ends

The range must become smaller in every round. The middle is always at least `lo` and smaller than `hi`. So `lo = mid + 1` makes the range smaller, and `hi = mid` does too. If you ever write `lo = mid`, a range of two can stay the same forever.

## Mistakes to avoid

- Do not mix two styles. `hi = n`, `lo < hi` and `hi = mid` belong together. `hi = n - 1`, `lo <= hi` and `hi = mid - 1` belong together as well.
- `(lo + hi) / 2` can overflow for huge ranges. `lo + (hi - lo) / 2` cannot.

## Try next

Let the list be `2, 2, 2, 2, 2` and search for 2. Which position do you get? The next two problems give you control over that.

=== lower-bound-index | bronze | | Searching a list
You get a list `nums` of different integers, sorted from small to large, and a number `target`. Return the first position whose value is at least `target`. If there is none, return the length of the list.

In other words: return where `target` stands, or where you would have to insert it. The time must be $O(\log n)$.
@sig int firstAtLeast(vector<int>& nums, int target)
@ex nums = [4,7,10,15], target = 8 => 2 :: 10 is the first value that is at least 8.
@ex nums = [4,7,10,15], target = 4 => 0
@ex nums = [4,7,10,15], target = 99 => 4 :: Every value is smaller.
@lim
- `nums` has 1 to 10,000 values
- All numbers are between -10,000 and 10,000
@lesson
## Idea

[[binary-search]] asked whether a value is there. This one asks for a border: where do the values stop being smaller than the target? Such a border always exists, even if the target is missing. That makes this version the more useful one.

```cpp
int firstAtLeast(vector<int>& nums, int target) {
    int lo = 0, hi = nums.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] < target) lo = mid + 1;      // mid is too small, so is all before it
        else hi = mid;                             // mid may be the answer: keep it
    }
    return lo;
}
```

Three things differ from the simple search. There is no early exit when the target is found, because an even earlier place could be right. The case "at least" keeps `mid` in play. And the answer may be `n`, so `hi` starts there.

## What stays true

The border always lies between `lo` and `hi`, both included. If the middle value is too small, the border is behind it. Otherwise it is at the middle or before it. In the end `lo` and `hi` are equal, and only the border is left.

If all values are too small, `lo` walks to `n` by itself. No special case is needed.

## Good to know

- C++ has it ready: `lower_bound(nums.begin(), nums.end(), target) - nums.begin()`. You should still be able to write it, because the later problems need the loop with another question in it.
- The result is also a count: exactly that many values are smaller than the target.

## Try next

Change `<` into `<=`. Now the result is the first value **above** the target. How do you use both versions to count how often a value appears?

=== first-and-last-occurrence | silver | | Searching a list
You get a list `nums` of integers, sorted from small to large, in which values may repeat, and a number `target`. Return the first and the last position of `target` as a list of two numbers, or `[-1,-1]` if it does not appear. The list may be empty. The time must be $O(\log n)$.
@sig vector<int> firstAndLast(vector<int>& nums, int target)
@ex nums = [1,4,4,4,9], target = 4 => [1,3]
@ex nums = [1,4,4,4,9], target = 5 => [-1,-1]
@ex nums = [], target = 0 => [-1,-1]
@lim
- `nums` has 0 to 100,000 values
- All numbers are between -1,000,000,000 and 1,000,000,000
@lesson
## Idea

Do not look for the value, look for two borders. The first position is the border "at least `target`". The position after the last one is the border "at least `target + 1`". So the search from [[lower-bound-index]] does all the work, twice.

```cpp
vector<int> firstAndLast(vector<int>& nums, int target) {
    auto border = [&](long long value) {
        int lo = 0, hi = nums.size();
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] < value) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    };
    int first = border(target);
    if (first == (int)nums.size() || nums[first] != target) return {-1, -1};
    return {first, border(target + 1LL) - 1};
}
```

Two searches, $O(\log n)$.

## Why it works with repeated values

Write down for each position whether the value is at least 4:

```text
nums         1    4    4    4    9
at least 4   no   yes  yes  yes  yes
at least 5   no   no   no   no   yes
```

Each line changes from no to yes only once. Binary search finds the place of this change and does not care how often a value repeats.

## Do not skip the check

The border search tells you where the target **would** stand. It gives an answer even if the target is missing. So look at that place: is there one, and does it hold the target?

A tempting other way is to find any copy and then walk left and right. If the whole list consists of the target, that walk takes $O(n)$.

## Try next

How many numbers of the list lie between `a` and `b`? Answer it with two calls of the border search.

=== rotated-array-minimum | silver | | Searching a list
A list of different integers was sorted from small to large. Then its last element was moved to the front, and this was repeated between 1 and `n` times. So `[1,2,3,4]` may have become `[3,4,1,2]`, or it may look sorted again. You get the result as `nums`. Return its smallest value in $O(\log n)$ time.
@sig int rotatedMin(vector<int>& nums)
@ex nums = [8,11,2,5,6] => 2
@ex nums = [3,6,9] => 3 :: After three moves the list is sorted again.
@lim
- `nums` has 1 to 5,000 different values between -5,000 and 5,000
@lesson
## Idea

The list consists of two rising parts, and every value of the first part is larger than every value of the second. The smallest value is where the second part begins. To find out in which part you are, compare the middle with the **last** value of the range.

```cpp
int rotatedMin(vector<int>& nums) {
    int lo = 0, hi = (int)nums.size() - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] > nums[hi]) lo = mid + 1;    // the drop comes after mid
        else hi = mid;                             // mid may be the smallest itself
    }
    return nums[lo];
}
```

Time $O(\log n)$.

## Why the last value and not the first?

If the middle is larger than the last value, the list must drop somewhere between them, and the smallest value is behind the middle. If it is smaller, everything from the middle to the end rises, so the smallest value is at the middle or before it.

Comparing with the first value looks just as good, but it fails when the list was turned all the way round. In `[3,6,9]` the middle is larger than the first value. That would send you to the right, away from the 3.

## Good to know

- Here `hi` starts at `n - 1`, because the code reads `nums[hi]`, and because the answer is always a real element.
- The values are all different. With repeats, the middle can equal the last value, and then you cannot tell the side. All you can do is lower `hi` by one, and in the worst case the search becomes $O(n)$.

## Try next

Return how many times the last element was moved to the front. You need almost no new code.

=== rotated-array-search | silver | | Searching a list
A list of different integers was sorted from small to large and then cut at some place, and the two pieces were swapped. For example `[1,3,5,7,9]` became `[7,9,1,3,5]`. It is also possible that nothing was changed. You get the result `nums` and a number `target`. Return the position of `target`, or -1 if it is missing, in $O(\log n)$ time.
@sig int findRotated(vector<int>& nums, int target)
@ex nums = [7,9,1,3,5], target = 3 => 3
@ex nums = [7,9,1,3,5], target = 8 => -1
@ex nums = [6,2], target = 6 => 0
@lim
- `nums` has 1 to 100,000 different values
- All numbers are between -1,000,000,000 and 1,000,000,000
@lesson
## Idea

The list is not sorted, but there is only one place where it drops. Cut it at the middle, and this place lies in at most one of the halves. So **at least one half is sorted**. In a sorted half you can see from its two ends whether the target would be in there. If yes, go there. If not, go to the other half.

```cpp
int findRotated(vector<int>& nums, int target) {
    int lo = 0, hi = (int)nums.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] == target) return mid;
        if (nums[lo] <= nums[mid]) {               // the left half is sorted
            if (nums[lo] <= target && target < nums[mid]) hi = mid - 1;
            else lo = mid + 1;
        } else {                                   // the right half is sorted
            if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;
            else hi = mid - 1;
        }
    }
    return -1;
}
```

Time $O(\log n)$.

## Look closely at the comparisons

- `nums[lo] <= nums[mid]` needs the equals sign. In a range of two, `lo` and `mid` are the same place, and this half of one element is sorted.
- The test for "in here" includes the outer end but not the middle, because the middle has already been compared with the target.

Try the code by hand on a list of two elements. Most wrong versions fail there.

## What binary search really needs

Not a sorted list. It needs a look at the middle that rules out one side. In [[binary-search]] the target itself decided it, in [[rotated-array-minimum]] the last value, and here a half of which you know that it is sorted.

You can also find the smallest value first and then search in the correct part with the normal method. That is two searches, and maybe easier to get right.

## Try next

Allow repeated values, as in `[2,2,2,0,2]`. Which comparison no longer tells you anything? What can you still do, and what does it cost?

=== bitonic-peak-index | silver | | Searching a list
A list `nums` first rises and then falls, always strictly, so that exactly one value is the largest. One of the two parts may be missing: the list may only rise or only fall. Return the position of the largest value in $O(\log n)$ time.
@sig int peakPlace(vector<int>& nums)
@ex nums = [3,8,12,7] => 2
@ex nums = [9,6,1] => 0 :: The list only falls.
@ex nums = [1,5] => 1 :: The list only rises.
@lim
- `nums` has 1 to 1,000 values that fit in a 32-bit integer
@lesson
## Idea

Compare the middle with its right neighbour. If the neighbour is larger, you are still climbing and the peak lies further right. If it is smaller, you are at the peak or already past it.

```cpp
int peakPlace(vector<int>& nums) {
    int lo = 0, hi = (int)nums.size() - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] < nums[mid + 1]) lo = mid + 1;
        else hi = mid;                             // mid may be the peak
    }
    return lo;
}
```

There is no target here and the list is not sorted, yet $O(\log n)$ looks are enough.

## Where is the yes-or-no question?

Ask at every place: "is the next value smaller?"

```text
nums          1    4    9    12   7    5
next smaller  no   no   no   yes  yes  yes
```

The values go up and down, but the answers change only once. This is all that binary search needs. The peak is the first yes.

## Never read past the end

The code reads `nums[mid + 1]`. That is safe because `mid` is rounded down and therefore always smaller than `hi`, and `hi` is a real place. If you started with `hi = n`, it could go wrong.

## Good to know

The same loop also works on a list with many hills, as long as neighbours are never equal. It then finds some peak, not necessarily the highest.

## Try next

A target is hidden in a list that rises and falls. Find it in $O(\log n)$. How many searches do you need?

=== minimum-processing-rate | bronze | core | Searching for the answer
You get a list `batches`, the sizes of some piles of work, and a number `hours`. You choose one whole number as your speed. In each hour you work on a single pile and take away as many units as your speed. If fewer are left, the pile is finished and the rest of the hour is lost.

Return the lowest speed with which all piles are finished in at most `hours` hours.
@sig int lowestSpeed(vector<int>& batches, int hours)
@ex batches = [5,9,2], hours = 6 => 3 :: At speed 3 the piles take 2 + 3 + 1 = 6 hours. At speed 2 they would take 9.
@ex batches = [4,10], hours = 2 => 10 :: Each pile has only one hour.
@lim
- 1 to 10,000 piles, each with 1 to 1,000,000,000 units
- `hours` is between the number of piles and 1,000,000,000
@lesson
## Idea

There is no list to search in. Search among the possible speeds instead. For one given speed it is easy to check whether the time is enough: a pile of size $b$ takes $b / \text{speed}$ hours, rounded up. Add these up and compare.

If a speed is enough, every higher speed is enough as well. So the answers look like no, no, no, yes, yes, yes, and you want the first yes.

```cpp
int lowestSpeed(vector<int>& batches, int hours) {
    auto enough = [&](int speed) {
        long long total = 0;
        for (int b : batches) total += (b + speed - 1LL) / speed;   // rounded up
        return total <= hours;
    };
    int lo = 1, hi = *max_element(batches.begin(), batches.end());
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (enough(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
```

With $n$ piles and a largest pile $B$ this costs $O(n \log B)$: 10,000 piles times about 30 checks. Trying the speeds one after another could take ten trillion steps.

## You must prove the yes-or-no part yourself

In a sorted list the order is given. Here you have to argue: a higher speed never makes any pile take longer, so the total never grows. One such sentence is enough, but do not leave it out. If the check can go back from yes to no, binary search gives nonsense without any warning.

## Choosing the ends

- The lowest speed is 1. Speed 0 finishes nothing, and dividing by it crashes.
- The highest speed that makes sense is the largest pile. Then each pile takes one hour, and faster does not help.

## Good to know

- `(b + speed - 1) / speed` rounds up without decimals.
- At speed 1 the total can reach ten trillion hours, so add up in `long long`.

## Try next

Suppose you know the speed, and want the smallest number of helpers who work at the same time. Which part of the code changes?

=== min-max-segment-sum | silver | | Searching for the answer
You get a list `values` of positive integers and a number `groups`. Cut the list into exactly `groups` pieces of neighbours, none of them empty. The cost of a cut is the largest sum of a piece. Return the smallest cost possible.
@sig int fairestCut(vector<int>& values, int groups)
@ex values = [4,2,7,3,5], groups = 3 => 8 :: For example 4 + 2, then 7, then 3 + 5. The largest sum is 8.
@ex values = [6,1,1], groups = 1 => 8
@ex values = [9,1,1,1], groups = 2 => 9 :: The 9 alone already costs 9.
@lim
- `values` has 1 to 50,000 numbers between 1 and 500
- `groups` is between 1 and the length of `values`
@lesson
## Idea

"The smallest possible largest sum" is the classic hint to search for the answer. Suppose no piece may be larger than some limit. How many pieces do you need at least? Go from left to right and put as much as possible into each piece. If you need no more than `groups` pieces, the limit is large enough.

```cpp
int fairestCut(vector<int>& values, int groups) {
    auto enough = [&](int limit) {
        int pieces = 1, sum = 0;
        for (int v : values) {
            if (sum + v > limit) { pieces++; sum = 0; }
            sum += v;
        }
        return pieces <= groups;
    };
    int lo = *max_element(values.begin(), values.end());
    int hi = accumulate(values.begin(), values.end(), 0);
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (enough(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
```

A check takes $O(n)$, and there are about $\log(\text{sum of all})$ of them.

## Two things to prove

**A larger limit is never worse.** Every cut that was fine before is still fine. So the answers change only once.

**Filling each piece as far as possible is best.** Suppose someone cuts earlier than necessary. Move that cut further right until the piece is full. The next piece gets shorter, so it still obeys the limit, and the number of pieces does not grow.

## "At most" and "exactly"

The task wants exactly `groups` pieces, but the check accepts fewer. That is fine. If you have too few pieces, cut any piece with several numbers in two. No sum grows, and there are always enough numbers to cut.

## The lower end must be the largest number

If you start at 1, the check meets limits that are smaller than a single number. It would then open a new piece for this number and go on as if it fitted. The result is wrong, and nothing tells you so. Every piece must hold its numbers, so the limit cannot be lower than the largest one.

## Looking back at this topic

| Problem | The question that changes only once |
| --- | --- |
| [[lower-bound-index]] | is this value at least the target? |
| [[rotated-array-minimum]] | is this value at most the last one? |
| [[bitonic-peak-index]] | is the next value smaller? |
| [[minimum-processing-rate]] | is this speed enough? |
| this one | is this limit enough? |

The loop is always the same. Only the question is new.

## Try next

Turn the task around: cut the list so that the **smallest** sum of a piece is as large as possible. What does the check do now?
