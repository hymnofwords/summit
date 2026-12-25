# Heaps & Priority Queues
icon: heap
tier: 2
order: 9
needs: hash-maps
line: Keep the smallest or largest value within reach while the collection keeps changing.
---
A heap always shows you the smallest (or the largest) value of a collection, even while values come and go. Inside it is a plain array that is read as a tree: the children of position `i` stand at `2i + 1` and `2i + 2`, and no parent is worse than its children. More order than that does not exist. That is why adding and removing only touch one path from top to bottom.

| | C++ | Python | Java |
| --- | --- | --- | --- |
| Name | `priority_queue` | `heapq` | `PriorityQueue` |
| On top without settings | the largest | the smallest | the smallest |

A heap shows only its top. You cannot look up a value in the middle or delete it. If you have to delete, use **lazy deletion**: write down that the value is gone, and throw it away only when it reaches the top.

For the `k` largest values of a stream, use a heap with the **smallest** on top and never let it grow beyond `k`. The top is the weakest of the chosen ones, so it is the one a new value has to beat.

| Operation | Heap | Sorted array |
| --- | --- | --- |
| Look at the extreme value | $O(1)$ | $O(1)$ |
| Add a value, or remove the extreme one | $O(\log n)$ | $O(n)$ |
| Build from $n$ values | $O(n)$ | $O(n \log n)$ |

Use a heap when you need the extreme value again and again while the collection changes: the best `k` of a stream, merging many sorted lists, or correcting the worst of your earlier decisions.

First you take out the largest values repeatedly and limit a heap to size `k`. Then several sorted lists are merged, and heaps help greedy algorithms. At the end two heaps together hold the median of a window.

=== last-remaining-weight | bronze | core
You get a list of positive integers. As long as at least two are left, take out the two largest. If they are equal, both are gone. If not, put their difference back. Return the last number that is left, or 0 if none is.
@sig int finalWeight(vector<int>& weights)
@ex weights = [5,9,3] => 1 :: 9 - 5 = 4 goes back. Then 4 - 3 = 1.
@ex weights = [6,6] => 0
@ex weights = [4] => 4
@lim
- 1 to 30 values between 1 and 1,000
@lesson
## Idea

The question is always the same: which two are the largest right now? Sorting once does not help for long, because every difference lands somewhere in the middle. A heap answers it again and again.

```cpp
int finalWeight(vector<int>& weights) {
    priority_queue<int> heap(weights.begin(), weights.end());
    while (heap.size() > 1) {
        int y = heap.top(); heap.pop();
        int x = heap.top(); heap.pop();
        if (y > x) heap.push(y - x);
    }
    return heap.empty() ? 0 : heap.top();
}
```

Each round removes at least one number, so there are at most `n` rounds: $O(n \log n)$.

## How a heap keeps its promise

**Adding:** put the value at the end and let it rise as long as it beats its parent. **Removing the top:** move the last value to the top and let it sink, always towards the better child. Both ways are as long as the tree is high, about $\log_2 n$.

| | Find the largest | Remove it | Add a value |
| --- | --- | --- | --- |
| Unsorted array | $O(n)$ | $O(n)$ | $O(1)$ |
| Sorted array | $O(1)$ | $O(1)$ | $O(n)$ |
| Heap | $O(1)$ | $O(\log n)$ | $O(\log n)$ |

## Good to know

In Python the smallest value is on top. Store the negative numbers there to get the largest.

## Try next

What changes if you take out the largest and the **smallest** in every round?

=== k-rows-with-fewest-ones | bronze
You get a grid of 0 and 1. In every row all 1s come before all 0s. Sort the rows by their number of 1s, the smallest number first. For equal numbers the row with the smaller index comes first. Return the indexes of the first `k` rows.
@sig vector<int> weakestRows(vector<vector<int>>& mat, int k)
@ex mat = [[1,1,0],[1,0,0],[1,1,1],[1,0,0]], k = 3 => [1,3,0] :: The rows have 2, 1, 3 and 1 ones.
@ex mat = [[0,0],[0,0]], k = 1 => [0]
@lim
- The grid has 2 to 100 rows and columns
- `k` is between 1 and the number of rows
@lesson
## Idea

Keep a heap with at most `k` rows and the **worst** of them on top. Add each row and, if there are too many, throw out the top. What remains are the `k` best.

```cpp
vector<int> weakestRows(vector<vector<int>>& mat, int k) {
    priority_queue<pair<int, int>> heap;           // the worst kept row is on top
    for (int i = 0; i < (int)mat.size(); i++) {
        heap.push({accumulate(mat[i].begin(), mat[i].end(), 0), i});
        if ((int)heap.size() > k) heap.pop();
    }
    vector<int> rows(heap.size());
    for (int i = (int)rows.size() - 1; i >= 0; i--) { rows[i] = heap.top().second; heap.pop(); }
    return rows;
}
```

Counting costs $O(mn)$, the heap $O(m \log k)$.

## Why the worst is on top

The top is the one you may have to throw out. If a new row is better than it, the top goes. If the new row is worse, it becomes the top itself and goes at once. You never compare with the other rows.

## Two keys in one

A pair is compared by its first number and, if that is equal, by its second. So `{ones, index}` contains both rules of the task.

## Details

- The heap gives back the worst first, so fill the answer from the back.
- The 1s stand in front, so binary search could count them in $O(\log n)$.

## Try next

Return the `k` rows with the **most** ones instead. What has to be turned around, and what happens to the rule for equal rows?

=== kth-largest-element | bronze
You get a list of integers and a number `k`. Return the `k`-th largest value. Equal values count separately: in `[5, 5, 4]` the second largest is 5.
@sig int rankedValue(vector<int>& nums, int k)
@ex nums = [8,3,8,5], k = 2 => 8
@ex nums = [8,3,8,5], k = 3 => 5
@lim
- 1 to 100,000 values between -10,000 and 10,000
- `k` is between 1 and the number of values
@lesson
## Idea

Sorting everything would be more than was asked. Keep only the `k` largest values so far, in a heap with the **smallest** on top. At the end the top is the `k`-th largest.

```cpp
int rankedValue(vector<int>& nums, int k) {
    priority_queue<int, vector<int>, greater<int>> heap;   // smallest on top
    for (int v : nums) {
        if ((int)heap.size() < k) heap.push(v);
        else if (v > heap.top()) { heap.pop(); heap.push(v); }
    }
    return heap.top();
}
```

Time $O(n \log k)$, memory $O(k)$. The heap never needs the whole list at once, so this also works for a stream.

## Why the smallest on top, if we want the largest?

The heap holds the winners. The one you need to see is the weakest winner, because a new value competes with it. With the largest on top you would know the best value, but not whom to throw out.

## The other way: quickselect

Choose a random element and move larger ones to one side and smaller ones to the other. Then you know on which side the answer lies, and you go on with that side only. On average this takes $O(n)$. In C++ this is `nth_element`. It needs the whole list in memory.

## Try next

You want the `k`-th **smallest** value of a stream. Which value must be on top now?

=== k-smallest-across-sorted-arrays | silver
You get several lists of integers, each one sorted in rising order. Some may be empty. Return the `k` smallest values from all lists together, in rising order. Equal values count separately.
@sig vector<int> firstOfAll(vector<vector<int>>& arrays, int k)
@ex arrays = [[2,9],[],[1,2,6]], k = 4 => [1,2,2,6]
@ex arrays = [[-5,0],[-7]], k = 1 => [-7]
@lim
- 1 to 100 lists with 1 to 100,000 values in total
- `k` is between 1 and the number of all values
@lesson
## Idea

The next value of the result can only be at the front of one of the lists. So put the first value of each list into a heap. Take out the smallest, write it down, and put in the next one from the **same** list.

```cpp
vector<int> firstOfAll(vector<vector<int>>& arrays, int k) {
    using Cursor = array<int, 3>;                  // value, list, position
    priority_queue<Cursor, vector<Cursor>, greater<Cursor>> heap;
    for (int i = 0; i < (int)arrays.size(); i++)
        if (!arrays[i].empty()) heap.push({arrays[i][0], i, 0});
    vector<int> out;
    while ((int)out.size() < k) {
        auto [value, i, j] = heap.top(); heap.pop();
        out.push_back(value);
        if (j + 1 < (int)arrays[i].size()) heap.push({arrays[i][j + 1], i, j + 1});
    }
    return out;
}
```

The heap never holds more than one entry per list. With `m` lists that makes $O((m + k) \log m)$.

## Cursors, not values

What lies in the heap is a cursor: the value, and where it comes from. Without the origin you would not know which value comes next.

This is the merging step of merge sort, with many lists instead of two. External sorting uses it for data that does not fit into memory.

## Mistakes to avoid

Skip empty lists at the start.

## Try next

The lists are sorted in **falling** order now. Why does it no longer work to start with the first values? What do you do instead?

=== furthest-ascent-index | silver
You start at position 0 of a list of heights and always go one position to the right. A step to the same height or lower is free. A step up costs as many `units` as the height difference, or one of your `skips`, which pays for any single step up. Return the last position you can reach if you spend both as well as possible.
@sig int highestReach(vector<int>& heights, int units, int skips)
@ex heights = [3,8,5,9,10], units = 4, skips = 1 => 3 :: Skip the rise of 5 and pay 4 for the next one. The last rise of 1 is too much.
@ex heights = [5,4,3], units = 0, skips = 0 => 2
@lim
- 1 to 100,000 heights between 1 and 1,000,000
- `units` is between 0 and 1,000,000,000
- `skips` is between 0 and the number of heights
@lesson
## Idea

A skip is worth most on the largest rise. But you do not know the later ones yet. So decide preliminarily: use a skip for every rise. If you run out of them, take the skip back from the **smallest** rise and pay for that one with units. A heap with the smallest on top finds it.

```cpp
int highestReach(vector<int>& heights, int units, int skips) {
    priority_queue<int, vector<int>, greater<int>> skipped;
    long long paid = 0;
    for (int i = 0; i + 1 < (int)heights.size(); i++) {
        int rise = heights[i + 1] - heights[i];
        if (rise <= 0) continue;
        skipped.push(rise);
        if ((int)skipped.size() > skips) {
            paid += skipped.top();                 // the smallest one is paid after all
            skipped.pop();
        }
        if (paid > units) return i;
    }
    return (int)heights.size() - 1;
}
```

Every rise goes in once and out at most once: $O(n \log n)$.

## Why you may change your mind

At every moment the skips cover the largest rises so far, and all the others are paid. No other split of the same rises is cheaper. If even this costs too much, nobody gets further. You are not travelling back in time: you only decide late which rise the skip was for.

## The tempting mistake

Using the skips at once, on the first rises, is wrong. With the heights `[1, 2, 9]`, 1 unit and 1 skip, the first rise costs 1 and the second needs the skip. Skipping the first one leaves you stuck.

## Try next

Why can a later step never make an unaffordable moment affordable again?

=== minimum-total-division-cost | silver
You have one piece of length `x`. In each step you divide one piece into two pieces with positive whole lengths, and the step costs the length of the piece you divide. In the end you want exactly the pieces from `targetLengths`, in any order. Their sum is `x`. Return the lowest total cost.
@sig long long cheapestCuts(int x, vector<int>& targetLengths)
@ex x = 10, targetLengths = [1,2,3,4] => 19 :: 10 into 4 and 6, then 6 into 3 and 3, then 3 into 1 and 2.
@ex x = 4, targetLengths = [4] => 0
@lim
- `x` is between 1 and 1,000,000,000
- 1 to 200,000 target pieces
@lesson
## Idea

Run the film backwards. Dividing then becomes **joining**: two pieces become one, and it costs their total length. You start with the target pieces and want one single piece. Now the rule is simple: always join the two smallest.

```cpp
long long cheapestCuts(int x, vector<int>& targetLengths) {
    priority_queue<long long, vector<long long>, greater<long long>> heap(targetLengths.begin(), targetLengths.end());
    long long cost = 0;
    while (heap.size() > 1) {
        long long a = heap.top(); heap.pop();
        long long b = heap.top(); heap.pop();
        cost += a + b;
        heap.push(a + b);
    }
    return cost;
}
```

Time $O(n \log n)$.

## Why the two smallest

Draw the steps as a tree with the target pieces as leaves. A piece pays in every step above it, so it costs its length times its depth. The deepest leaves pay most often. So the smallest pieces belong there, and the two smallest can be next to each other at the very bottom. If a larger piece lies deeper than a smaller one, swapping them never makes it more expensive.

The same method builds the Huffman code, which gives frequent letters short codes.

## What the turning around achieved

Forwards you would have to know which pieces belong together later. Backwards you see at each moment everything there is. If a task gets confusing, look at it from the end.

## Mistakes to avoid

The total goes beyond 32 bits: a billion can be paid about 18 times or more.

## Try next

For which lengths does the tree become a long chain instead of being balanced?

=== minimum-pickups-to-reach-target | gold
You travel along a line from 0 to `target` and start with `initialUnits` units of fuel. One step uses one unit. Along the way there are stores: `[position, amount]`. When you are at one, you may take everything in it, and that counts as one stop. You can carry any amount. Return the smallest number of stops, or -1 if you cannot get there. Arriving with exactly 0 units is fine, both at a store and at the target.
@sig int fewestStops(int target, int initialUnits, vector<vector<int>>& supplies)
@ex target = 20, initialUnits = 8, supplies = [[3,2],[6,9],[15,5]] => 2 :: Take the 9, then the 5.
@ex target = 10, initialUnits = 4, supplies = [[5,10]] => -1
@ex target = 7, initialUnits = 7, supplies = [[2,3]] => 0
@lim
- `target` and `initialUnits` are between 1 and 1,000,000,000
- 0 to 500 stores, sorted by position, all between 0 and `target`
@lesson
## Idea

While you pass a store, you do not know yet whether you need it. So decide later. Drive past everything and remember the amounts in a heap with the largest on top. When you are stuck, take the **largest amount you have passed**, as if you had stopped there back then.

```cpp
int fewestStops(int target, int initialUnits, vector<vector<int>>& supplies) {
    priority_queue<int> passed;
    long long reach = initialUnits;                // how far the fuel lasts
    size_t i = 0;
    int stops = 0;
    while (reach < target) {
        while (i < supplies.size() && supplies[i][0] <= reach) passed.push(supplies[i++][1]);
        if (passed.empty()) return -1;
        reach += passed.top();
        passed.pop();
        stops++;
    }
    return stops;
}
```

Each store goes in and out once: $O(n \log n)$.

## Why the largest is right

When you are stuck, you need at least one more stop, and it can only be one of the stores you have passed. All of them count as one stop, and the largest gets you furthest. Everything you can reach with a smaller one you can reach with the largest too. So it is never a mistake.

It is the same trick as in [[furthest-ascent-index]]: decide when you must, not when you pass by.

## Mistakes to avoid

- `<= reach` and not `<`, because you may arrive with 0 units.
- After every stop new stores can come within reach. That is why the inner loop stands inside the outer one.
- The sum can be 500 billion, so use `long long`.

## Try next

Your tank holds only a limited amount. Why does this solution no longer work?

=== sliding-window-medians | gold
You get a list of integers and a number `k`. A window of `k` neighbouring values moves over the list from left to right. Return the median for each position of the window. The median is the value in the middle after sorting. If `k` is even, take the smaller of the two middle values.
@sig vector<int> windowMiddles(vector<int>& nums, int k)
@ex nums = [5,1,4,2], k = 3 => [4,2]
@ex nums = [5,1,4,2], k = 2 => [1,1,2]
@lim
- 1 to 200,000 values between 1 and 1,000,000,000
- `k` is between 1 and the number of values
@lesson
## Idea

Split the window into two halves. `low` holds the smaller half with the largest on top, `high` holds the larger half with the smallest on top. The two tops meet in the middle, and the median is the top of `low`.

When the window moves on, one value leaves it. It may lie deep in a heap, where you cannot reach it. So only write down that it is dead, and remove it when it gets to the top. The numbers `lowSize` and `highSize` count only the living.

```cpp
vector<int> windowMiddles(vector<int>& nums, int k) {
    priority_queue<int> low;
    priority_queue<int, vector<int>, greater<int>> high;
    unordered_map<int, int> dead;
    int lowSize = 0, highSize = 0;
    auto clean = [&](auto& heap) {                 // throw dead values off the top
        while (!heap.empty()) {
            auto it = dead.find(heap.top());
            if (it == dead.end() || it->second == 0) break;
            it->second--;
            heap.pop();
        }
    };
    vector<int> out;
    for (int i = 0; i < (int)nums.size(); i++) {
        if (lowSize == 0 || nums[i] <= low.top()) { low.push(nums[i]); lowSize++; }
        else { high.push(nums[i]); highSize++; }
        if (i >= k) {
            int gone = nums[i - k];
            dead[gone]++;
            if (gone <= low.top()) lowSize--; else highSize--;
            clean(low); clean(high);
        }
        while (lowSize > highSize + 1) { high.push(low.top()); low.pop(); lowSize--; highSize++; clean(low); }
        while (lowSize < highSize) { low.push(high.top()); high.pop(); highSize--; lowSize++; clean(high); }
        if (i >= k - 1) out.push_back(low.top());
    }
    return out;
}
```

Each value goes in, dies and is removed once, and it changes the heap only a few times: $O(n \log n)$.

## The rules that must hold

1. Nothing in `low` is larger than anything in `high`.
2. `low` has as many living values as `high`, or one more.
3. Both tops are alive.

Every line either changes the content or repairs one of these rules. If something goes wrong, check which rule is broken.

## Mistakes to avoid

- Balance by the number of **living** values, not by `size()`.
- Compare the leaving value with the top of `low` before you clean. At that moment the top still tells you on which side the value lies.
- With an even `k` the smaller middle is asked for. That is why `low` may be the larger half.

## Looking back at this topic

| Problem | What is on top | Trick |
| --- | --- | --- |
| [[last-remaining-weight]] | the largest | take out twice, put back |
| [[k-rows-with-fewest-ones]] | the worst one kept | size at most `k` |
| [[kth-largest-element]] | the smallest winner | size at most `k` |
| [[k-smallest-across-sorted-arrays]] | the smallest front value | cursors |
| [[furthest-ascent-index]] | the smallest skipped rise | change your mind |
| [[minimum-total-division-cost]] | the shortest piece | think backwards |
| [[minimum-pickups-to-reach-target]] | the largest amount passed | decide late |
| this one | the middle | two heaps, dead values |

## Try next

Return the value below which 90 percent of the window lies. Which sizes must the two heaps have?
