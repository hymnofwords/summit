# Prefix Sums
icon: list
tier: 2
order: 1
needs: binary-search
line: Add up once, then answer every range question with a single subtraction.
---
A prefix array holds running totals. `P[i]` is the sum of the first `i` numbers, so `P[0]` is 0. The sum of any slice is then the total up to its end minus the total before its start. One subtraction, no matter how long the slice is.

@figure

First P is built, once. Then two slices are answered. Everything in front of a slice is part of both totals, so it cancels out.

| Kind | What you prepare | Good for |
| --- | --- | --- |
| Prefix sums | running totals `P[0..n]` | sums of many slices |
| Difference array | the steps between neighbours | many changes to whole ranges |
| Prefix sums and a hash map | how often each total appeared | counting slices with a given sum |
| Prefix sums and binary search | rising totals of positive numbers | how far a budget reaches |

Most mistakes here are off by one. The leading 0 prevents them: the slice from `l` to `r`, both included, is `P[r+1] - P[l]`, and a slice that starts at the very front needs no special case.

A difference array is the same idea backwards. To add `d` to a whole range, note `+d` at its start and `-d` just behind its end. When all changes are noted, one running total turns the notes into the final values.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Add up again for each of $q$ questions | $O(nq)$ | $O(1)$ |
| Prefix sums | $O(n + q)$ | $O(n)$ |
| Difference array with $m$ changes | $O(n + m)$ | $O(n)$ |

Use these tools when a task asks for many range sums, compares one part with the rest, applies many changes to ranges, or counts slices whose sum has some property.

The ladder begins with range sums and a balance point. Products, range changes and sums in a grid follow. Then you count slices with a hash map, and the last problem adds binary search.

=== range-sum-queries | bronze | core
You get a list of integers `nums` and a list `queries`. Each query `[l, r]` asks for the sum of the values at positions `l` to `r`, both included. Return the answers in the order of the queries.
@sig vector<int> sliceSums(vector<int>& nums, vector<vector<int>>& queries)
@ex nums = [4,-1,6,2], queries = [[0,1],[1,3],[2,2]] => [3,7,6]
@ex nums = [5], queries = [[0,0]] => [5]
@lim
- `nums` has 1 to 10,000 values between -100,000 and 100,000
- 1 to 10,000 queries with valid positions
@lesson
## Idea

Spend one pass on running totals. After that each question costs one subtraction:

$$\text{sum}(l..r) = P[r+1] - P[l]$$

```cpp
vector<int> sliceSums(vector<int>& nums, vector<vector<int>>& queries) {
    vector<int> P(nums.size() + 1, 0);
    for (size_t i = 0; i < nums.size(); i++) P[i + 1] = P[i] + nums[i];
    vector<int> answers;
    for (auto& q : queries) answers.push_back(P[q[1] + 1] - P[q[0]]);
    return answers;
}
```

Building costs $O(n)$, each query $O(1)$. Adding up each slice anew could take 100 million steps here.

## Why P has one extra place

`P[i]` means "the sum of the first `i` numbers", and the first 0 numbers add up to 0. With this extra entry, a slice that begins at position 0 works like any other: subtract `P[0]`. Without it you would need an `if`.

## Good to know

- In this task both ends belong to the slice, so the end becomes `r + 1`. If the end is not included, the `+ 1` disappears. Decide which one you have before you write.
- Negative numbers are no problem. Nothing here needs the totals to grow.
- The biggest total is a billion here and fits into an `int`. With larger limits use `long long`.
- The list must not change between queries. If it does, you need a Fenwick tree or a segment tree.

## Try next

Is there a slice with sum 0? You do not have to test all slices: look for a value that appears twice in P.

=== balance-point-index | bronze
You get a list of integers `nums`. A position is a balance point if the numbers to its left and the numbers to its right have the same sum. The number at the position itself belongs to neither side, and a side without numbers has the sum 0. Return the first balance point, or -1 if there is none.
@sig int balancePoint(vector<int>& nums)
@ex nums = [2,5,9,3,4] => 2 :: 2 + 5 = 7 and 3 + 4 = 7.
@ex nums = [6,3,-3] => 0 :: Nothing is on the left, and 3 + (-3) = 0.
@ex nums = [1,4] => -1
@lim
- `nums` has 1 to 10,000 values between -1,000 and 1,000
@lesson
## Idea

If you know the sum of everything and the sum of the left side, the right side needs no adding up:

$$\text{right} = \text{total} - \text{left} - \text{own number}$$

```cpp
int balancePoint(vector<int>& nums) {
    int total = accumulate(nums.begin(), nums.end(), 0), left = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        if (left == total - left - nums[i]) return i;
        left += nums[i];                           // only after the test
    }
    return -1;
}
```

Two passes, $O(n)$ time and no extra memory. You do not always need the whole prefix array. Here one running total is enough, because you visit the positions in order.

## Mistakes to avoid

- Test first, then add. If you add first, the number itself lands on the left side.
- The empty side needs no special code, because `left` starts at 0.
- Going from left to right and stopping at the first hit gives the first balance point, as the task wants.
- Do not try to be clever by stopping when the left side gets too large. With negative numbers it can shrink again.

## Try next

Find the position where the two sides differ as little as possible, even if they are never equal.

=== product-of-all-other-elements | silver
You get a list of integers `nums`. For each position return the product of all **other** numbers. You may not divide, and the time must be $O(n)$. All products of a beginning or an end of the list fit into a 32-bit integer.
@sig vector<int> othersProduct(vector<int>& nums)
@ex nums = [3,5,2] => [10,6,15]
@ex nums = [4,0,6] => [0,24,0] :: Only the position of the 0 avoids multiplying by it.
@lim
- `nums` has 2 to 100,000 values between -30 and 30
@lesson
## Idea

All others means: everything to the left times everything to the right. So walk twice. The first pass carries the product of the left side, the second one, from the other end, the product of the right side.

```cpp
vector<int> othersProduct(vector<int>& nums) {
    int n = nums.size();
    vector<int> result(n, 1);
    int left = 1, right = 1;
    for (int i = 0; i < n; i++) { result[i] = left; left *= nums[i]; }
    for (int i = n - 1; i >= 0; i--) { result[i] *= right; right *= nums[i]; }
    return result;
}
```

Time $O(n)$, and besides the answer only two numbers of memory.

## Write first, then update

In both loops the result is written before the number itself is multiplied in. Turn the two around and every number is part of its own product.

## Why dividing is no way out

You could multiply everything and divide by each number. One zero ruins this, because you cannot divide by it. With two zeros every answer is 0, with one zero exactly one answer is not. The two passes need no special cases.

There is a deeper point. Sums can be undone by subtracting. For products that works only without zeros, and for a minimum or maximum not at all. Going from both sides works for all of them.

## Try next

Return for each position the minimum of all other numbers. Which lines change?

=== range-cyclic-letter-shifts | silver
You get a string `s` of lowercase letters and a list `operations`. Each operation `[start, end, direction]` changes all letters from position `start` to `end`, both included. With direction 1 each of them becomes the next letter of the alphabet, with direction 0 the one before. After `z` comes `a`, and before `a` comes `z`. Return the string after all operations.
@sig string turnLetters(string s, vector<vector<int>>& operations)
@ex s = "cat", operations = [[0,1,1],[1,2,1]] => "dcu" :: c moves by one, a by two, t by one.
@ex s = "az", operations = [[0,0,0],[1,1,1]] => "za"
@lim
- 1 to 50,000 letters and 1 to 50,000 operations
@lesson
## Idea

Changing each letter of each range takes up to 2.5 billion steps. But in the end only one number matters per letter: how far it has moved in total. So note each operation at two places only. Write `+1` where the change begins and `-1` just behind its end. A running total then gives the shift of every letter.

```cpp
string turnLetters(string s, vector<vector<int>>& operations) {
    vector<int> diff(s.size() + 1, 0);
    for (auto& op : operations) {
        int d = op[2] ? 1 : -1;
        diff[op[0]] += d;
        diff[op[1] + 1] -= d;
    }
    int shift = 0;
    for (size_t i = 0; i < s.size(); i++) {
        shift += diff[i];
        s[i] = 'a' + ((s[i] - 'a' + shift) % 26 + 26) % 26;
    }
    return s;
}
```

Time $O(n + m)$ for $n$ letters and $m$ operations.

## Why two notes are enough

The running total picks up `+1` at the start and carries it along. At the place behind the end it meets the `-1` and loses it again. So exactly the letters of the range feel the change. All operations can be added on top of each other, because the order of shifts does not matter.

This is a prefix sum the other way round. In [[range-sum-queries]] you prepared once and read many ranges. Here you write many ranges and read once.

## Mistakes to avoid

- `diff` needs one place more than the string, because the note behind the last letter must go somewhere.
- In C++, Java and several other languages `-3 % 26` is -3. Add 26 and take the remainder again. Do this once at the end, not at every step.

## Try next

Now the operations and the questions about single letters are mixed. Why is one pass at the end no longer enough?

=== square-neighborhood-sums | silver
You get a grid of numbers and a number `radius`. For each cell, add up all numbers whose row and whose column differ by at most `radius` from that cell. This is a square around the cell. Parts outside the grid do not count. Return the sums as a grid of the same size.
@sig vector<vector<int>> squareSums(vector<vector<int>>& grid, int radius)
@ex grid = [[1,2],[3,4],[5,6]], radius = 1 => [[10,10],[21,21],[18,18]] :: The top left cell adds 1 + 2 + 3 + 4.
@ex grid = [[7]], radius = 3 => [[7]]
@lim
- The grid has 1 to 100 rows and columns with numbers from 1 to 100
- `radius` is between 1 and 100
@lesson
## Idea

Use prefix sums in two directions. Let `P[r][c]` be the sum of the rectangle from the top left corner that contains the first `r` rows and the first `c` columns. Then every rectangle in the grid can be put together from four of these.

```cpp
vector<vector<int>> squareSums(vector<vector<int>>& grid, int radius) {
    int m = grid.size(), n = grid[0].size();
    vector<vector<int>> P(m + 1, vector<int>(n + 1, 0)), sums(m, vector<int>(n));
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++)
            P[r + 1][c + 1] = grid[r][c] + P[r][c + 1] + P[r + 1][c] - P[r][c];
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            int top = max(0, r - radius), bottom = min(m, r + radius + 1);
            int lft = max(0, c - radius), rgt = min(n, c + radius + 1);
            sums[r][c] = P[bottom][rgt] - P[top][rgt] - P[bottom][lft] + P[top][lft];
        }
    return sums;
}
```

Building costs $O(mn)$, and each square costs four lookups, however large the radius is.

## Where the plus comes from

Start with the large rectangle that ends at the lower right corner. Take away what is above, then what is to the left. The part that is both above and to the left has now been taken away twice, so add it once. The same thought explains the minus when P is built.

## Mistakes to avoid

- Cut the square at the edges before you look anything up. That is what the `max` and `min` are for.
- `top` and `lft` belong to the square, `bottom` and `rgt` stand just behind it. Keep it this way for both directions and no further `+ 1` is needed.

## Try next

Add up the cells of a diamond instead of a square. Is there still a constant number of lookups per cell?

=== count-subarrays-with-sum-k | silver
You get a list of integers `nums`, which may be negative, and a number `k`. Count the stretches of neighbours whose sum is exactly `k`. Stretches at different places count separately, even if they contain the same numbers.
@sig int stretchesWithSum(vector<int>& nums, int k)
@ex nums = [3,-1,2,-1], k = 1 => 2 :: The stretches -1, 2 and 2, -1.
@ex nums = [0,0], k = 0 => 3 :: Each 0 alone and both together.
@lim
- `nums` has 1 to 200,000 values between -1,000 and 1,000
- `k` is between -10,000,000 and 10,000,000
@lesson
## Idea

A stretch is the difference of two running totals. It has the sum `k` if

$$P[\text{end}] - P[\text{start}] = k, \quad \text{so} \quad P[\text{start}] = P[\text{end}] - k$$

Walk along and keep the current total. Ask a hash map how often the value `total - k` has already appeared as a total. Each time marks the start of a fitting stretch.

```cpp
int stretchesWithSum(vector<int>& nums, int k) {
    unordered_map<int, int> seen{{0, 1}};          // the empty beginning
    int total = 0, count = 0;
    for (int x : nums) {
        total += x;
        auto it = seen.find(total - k);
        if (it != seen.end()) count += it->second;
        seen[total]++;
    }
    return count;
}
```

One pass, $O(n)$ on average. It is [[two-sum]] again, played with running totals.

## Two lines that matter

- **The entry for 0.** Before the first number the total is 0, and that has happened once. It stands for stretches that begin at the very front. Without it they are all missed.
- **Look first, store second.** If you store the total first, then for `k = 0` it finds itself and counts an empty stretch.

## Why a counter and not a position

The same total can appear many times, and every appearance is another start. In `[0,0]` the total stays 0 all the time, so the counts matter.

## Why no sliding window

A window relies on the sum growing when it takes in a number. With negative numbers that is not true, so it cannot know whether to grow or shrink.

## Try next

Find the **longest** stretch with sum `k`. What should the map store now, and when must you not overwrite it?

=== count-subarrays-divisible-by-length | silver
You get a list `nums` of `n` integers, which may be negative. Count the stretches of neighbours whose sum can be divided by `n` without a remainder. `n` is always the length of the whole list, not of the stretch.
@sig long long divisibleStretches(vector<int>& nums)
@ex nums = [2,1,3] => 3 :: 2 + 1 = 3, then 3 alone, and 2 + 1 + 3 = 6.
@ex nums = [1,-1] => 1 :: Only the whole list, with sum 0.
@lim
- `nums` has 1 to 200,000 values between -1,000,000,000 and 1,000,000,000
@lesson
## Idea

The sum of a stretch is `P[end] - P[start]`. This can be divided by `n` exactly when both totals leave the **same remainder**. So do not store the totals, store their remainders, and count how often each one has appeared.

```cpp
long long divisibleStretches(vector<int>& nums) {
    int n = nums.size();
    vector<long long> seen(n, 0);
    seen[0] = 1;
    long long rest = 0, count = 0;
    for (int x : nums) {
        rest = ((rest + x) % n + n) % n;           // always 0 to n - 1
        count += seen[rest]++;
    }
    return count;
}
```

Remainders lie between 0 and `n - 1`, so a simple array does the job. Time and memory are $O(n)$.

## You can also count at the end

If a remainder appears `c` times, any two of these totals form a stretch: that makes $c(c-1)/2$. Adding this up for all remainders gives the same answer. In [[count-subarrays-with-sum-k]] this was not possible, because there the two totals had to differ by `k`. Here they simply belong to the same group.

## Mistakes to avoid

- `-7 % 3` is -1 in C++ and Java. Used as an index, that is out of range. Python gives 2 and needs no repair.
- With many zeros the answer is about 20 billion, so use `long long`.

## What to remember

The trick was to store not the total but something computed from it. If a condition compares two prefixes, ask which feature of them has to be equal. That feature is your key.

## Try next

The stretch must also have an even length. What do you add to the key?

=== farthest-reach-within-budget | silver
You walk along a row of places. Being at place `i` costs `costs[i]`. Each query `[start, budget]` asks: if you begin at `start` and go right, one place after the other, how far do you get? You pay for every place, including the first one, and stop before the first place you cannot pay for. Return for each query the last position you reach, or -1 if you cannot even pay for `start`.
@sig vector<int> lastPlaces(vector<int>& costs, vector<vector<int>>& queries)
@ex costs = [2,5,1,1,9], queries = [[0,8],[1,4],[2,100]] => [2,-1,4] :: 2 + 5 + 1 = 8 fits exactly.
@lim
- 1 to 100,000 places with costs from 1 to 10,000
- 1 to 50,000 queries with budgets from 0 to 1,000,000,000
@lesson
## Idea

The costs from `start` to `j` are `P[j+1] - P[start]`. All costs are positive, so P rises all the time, and you can search in it. You want the last total that is at most `P[start] + budget`.

```cpp
vector<int> lastPlaces(vector<int>& costs, vector<vector<int>>& queries) {
    vector<long long> P(costs.size() + 1, 0);
    for (size_t i = 0; i < costs.size(); i++) P[i + 1] = P[i] + costs[i];
    vector<int> answers;
    for (auto& q : queries) {
        long long most = P[q[0]] + q[1];
        int behind = upper_bound(P.begin(), P.end(), most) - P.begin();   // first total that is too large
        int last = behind - 2;
        answers.push_back(last < q[0] ? -1 : last);
    }
    return answers;
}
```

Building costs $O(n)$, each query $O(\log n)$. Walking step by step could take five billion steps.

## Where the 2 comes from

`upper_bound` gives the first total that is too large. The one before it, `P[behind - 1]`, is the last that fits. It is the sum of the first `behind - 1` places, and the last of these has the number `behind - 2`. When such a number confuses you, test it on a list with a single place.

## Why positive costs are needed

"Can I pay up to `j`?" is yes, yes, yes, no, no: once it is no, it stays no, because every step costs something. With negative costs you could be broke and later rich again, and binary search would be wrong.

## Looking back at this topic

| Problem | What is new |
| --- | --- |
| [[range-sum-queries]] | the formula itself |
| [[balance-point-index]] | one running total instead of an array |
| [[product-of-all-other-elements]] | from both sides, because nothing can be undone |
| [[range-cyclic-letter-shifts]] | write ranges, read once |
| [[square-neighborhood-sums]] | two directions |
| [[count-subarrays-with-sum-k]] | look up the matching earlier total |
| [[count-subarrays-divisible-by-length]] | store the remainder, not the total |
| this one | search in the totals |

## Try next

Suppose places can cost 0. Does the code still return the last place you reach, not just some place with the same total?
