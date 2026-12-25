# Backtracking
icon: backtrack
tier: 2
order: 10
needs: dfs-i
line: Make a choice, explore it, undo it, and cut off branches that cannot work.
---
Backtracking tries out all possibilities in an orderly way. Think of a tree of decisions: each call makes one choice, goes on from there and then **takes the choice back**. The tree itself is never stored. At any moment you hold only the current path.

| Kind | What is decided | Good for |
| --- | --- | --- |
| Take it or leave it | two branches per element | all subsets |
| Who comes next | one branch per unused element | all orders |
| Cut and go on | one branch per allowed next piece | sums, splitting words, placing queens |

The art lies in **pruning**, cutting off branches early. If the values are sorted, you can end a loop as soon as the sum gets too large. A start index prevents you from going back to earlier elements, so nothing is found twice in a different order. A list of used elements does the job for orders. If equal values stand next to each other, skip the repeats.

If many branches arrive at the same state again and again, store its result. Then the search has become dynamic programming.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Generate everything, then filter | $O(2^n)$ or $O(n!)$ | the whole output |
| Search with pruning | as large as the tree that remains | $O(n)$ for the path |
| Search with stored results | states times choices | one entry per state |

Use it when all selections, orders or placements with a certain property are wanted, or their number, and the input is small. Limits like 10 or 20 are a clear hint.

First come subsets and orders. Then you skip duplicates, cut off sums that are too large and split words with stored results. Finally you place queens on a board.

=== total-xor-over-all-subsets | bronze
The operation XOR compares two numbers bit by bit and gives a 1 wherever exactly one of them has a 1. Take every subset of `nums`, combine its numbers with XOR and add up all results. The empty subset counts as 0. Subsets are chosen by position, so equal values at different places make different subsets. Return the sum.
@sig int sumOfXors(vector<int>& nums)
@ex nums = [2,6] => 12 :: 0, 2, 6 and 2 XOR 6 = 4.
@ex nums = [3] => 3
@lim
- 1 to 12 values between 1 and 20
@lesson
## Idea

For each number there are two possibilities: it is in the subset or it is not. That gives a tree of decisions with two branches at every step. Carry the XOR so far along. When all numbers are decided, you are at a leaf and return its value.

```cpp
int walkSubsets(vector<int>& nums, size_t i, int value) {
    if (i == nums.size()) return value;
    return walkSubsets(nums, i + 1, value) + walkSubsets(nums, i + 1, value ^ nums[i]);
}

int sumOfXors(vector<int>& nums) {
    return walkSubsets(nums, 0, 0);
}
```

There are $2^n$ leaves, here at most 4096.

## Where is the undoing?

`value` is passed on as a copy, so each branch has its own. There is nothing to undo. If you used one shared variable instead, you would have to restore it after the first branch. With a single number the copy is cheaper. With a whole list it is the other way round, as in [[all-subsets]].

## There is a formula

If any number has a certain bit, exactly half of all subsets end up with this bit set. So the sum is the OR of all numbers times $2^{n-1}$. For `[2, 6]` that is 6 times 2, which is 12. Such a formula is nice, but the search also works for questions without one.

## Try next

Use AND instead of XOR. Why is there no such simple formula now?

=== all-subsets | silver | core
You get a list of different integers. Return all its subsets, including the empty one and the whole list. The order of the subsets does not matter, but within a subset the values keep their order from `nums`.
@any
@sig vector<vector<int>> everySubset(vector<int>& nums)
@ex nums = [4,9] => [[],[4],[4,9],[9]]
@ex nums = [7] => [[],[7]]
@lim
- 1 to 10 different values between -10 and 10
@lesson
## Idea

The tree is the same as in [[total-xor-over-all-subsets]]: every element is left out or taken. This time collect the subset itself. There is one shared `path`. Before the branch with the element, add it, and afterwards take it out again.

```cpp
void collect(vector<int>& nums, size_t i, vector<int>& path, vector<vector<int>>& out) {
    if (i == nums.size()) { out.push_back(path); return; }
    collect(nums, i + 1, path, out);               // without nums[i]
    path.push_back(nums[i]);                       // choose
    collect(nums, i + 1, path, out);               // explore
    path.pop_back();                               // undo
}

vector<vector<int>> everySubset(vector<int>& nums) {
    vector<int> path;
    vector<vector<int>> out;
    collect(nums, 0, path, out);
    return out;
}
```

There are $2^n$ subsets with up to `n` values: $O(n \cdot 2^n)$. It cannot be faster, because the output is that large.

## Choose, explore, undo

This three-step pattern carries the whole topic. When a call returns, `path` must look exactly as it did before the call. Then the other branches can rely on it.

In C++, `push_back(path)` stores a copy. In Python, Java and JavaScript you must make the copy yourself, or all entries refer to the same list, which is empty at the end.

## A second way

Count from 0 to $2^n - 1$. Each number has `n` bits, and bit `i` says whether element `i` is in. This needs no recursion.

## Try next

Return only the subsets with exactly `k` elements. When can you give up on a branch?

=== all-orderings | silver | core
You get a list of different integers. Return all orders in which its values can stand. Sort the orders like words in a dictionary: the first place where two of them differ decides, and the smaller value comes first.
@sig vector<vector<int>> everyOrder(vector<int>& nums)
@ex nums = [5,2] => [[2,5],[5,2]]
@ex nums = [3,1,2] => [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
@lim
- 1 to 6 different values between -10 and 10
@lesson
## Idea

This time you do not ask "is it in?", but "who comes next?". At each place there is one branch for every value that has not been used yet. A list `used` keeps track of that.

```cpp
void arrange(vector<int>& nums, vector<char>& used, vector<int>& path, vector<vector<int>>& out) {
    if (path.size() == nums.size()) { out.push_back(path); return; }
    for (size_t i = 0; i < nums.size(); i++) {
        if (used[i]) continue;
        used[i] = 1; path.push_back(nums[i]);
        arrange(nums, used, path, out);
        used[i] = 0; path.pop_back();
    }
}

vector<vector<int>> everyOrder(vector<int>& nums) {
    sort(nums.begin(), nums.end());
    vector<char> used(nums.size(), 0);
    vector<int> path;
    vector<vector<int>> out;
    arrange(nums, used, path, out);
    return out;
}
```

There are $n!$ orders with `n` values each: $O(n \cdot n!)$. For 6 values that is 720 orders.

## Why the output is sorted

The values are sorted once at the start, and the loop goes through them from small to large. So all orders that begin with the smallest value come first, and within these the same rule holds for the second place. You get the dictionary order for free.

## Mistakes to avoid

Two things are changed before the call, so **both** must be undone after it. A forgotten `used[i] = 0` gives far too few orders.

## Try next

Instead of `used` you can swap each value to the front in turn. That saves memory. What happens to the order of the output?

=== distinct-permutations | silver
You get a string of lowercase letters. Return all different strings that use exactly its letters, in alphabetical order. If letters occur more than once, the same string must not appear twice.
@sig vector<string> shuffles(string s)
@ex s = "aba" => ["aab","aba","baa"]
@ex s = "zz" => ["zz"]
@lim
- `s` has 1 to 8 lowercase letters
@lesson
## Idea

This is [[all-orderings]] with one more rule. Sort the letters, so that equal ones stand next to each other. At each place use every **kind** of letter only once: skip a letter if its equal left neighbour is still unused.

```cpp
void arrange(string& s, vector<char>& used, string& path, vector<string>& out) {
    if (path.size() == s.size()) { out.push_back(path); return; }
    for (size_t i = 0; i < s.size(); i++) {
        if (used[i] || (i > 0 && s[i] == s[i - 1] && !used[i - 1])) continue;
        used[i] = 1; path += s[i];
        arrange(s, used, path, out);
        used[i] = 0; path.pop_back();
    }
}

vector<string> shuffles(string s) {
    sort(s.begin(), s.end());
    vector<char> used(s.size(), 0);
    string path;
    vector<string> out;
    arrange(s, used, path, out);
    return out;
}
```

At worst all 8 letters are different: 40,320 strings.

## What the rule means

Give equal letters numbers in your mind: a1, a2, a3. The strings a1 a2 b and a2 a1 b look the same. The rule allows only one of them: a2 may be used only if a1 is already in use. So the copies always appear in the order of their numbers, and each string is made exactly once.

If the left neighbour is unused, it has just been tried at this place and put back. Trying its twin would repeat the whole branch.

## Why not simply filter?

You could generate all orders and remove duplicates with a set. For `aaaaaaab` that means 40,320 strings for only 8 results. Pruning never enters the useless branches.

## Try next

With `used[i - 1]` instead of `!used[i - 1]` the result is still right. Which copies are allowed first now, and why does it take longer?

=== all-sum-combinations | silver
You get different positive integers `values` and a number `target`. Find all combinations whose sum is exactly `target`. Every value may be used as often as you like. Two combinations are different if some value appears a different number of times.

Write each combination in rising order, and sort the combinations like words in a dictionary. If there is none, return an empty list.
@sig vector<vector<int>> waysToSum(vector<int>& values, int target)
@ex values = [4,2,3], target = 6 => [[2,2,2],[2,4],[3,3]]
@ex values = [5,7], target = 9 => []
@lim
- 1 to 30 different values between 2 and 40
- `target` is between 1 and 40
@lesson
## Idea

Build the combination piece by piece and never take a value smaller than the last one. Then each combination is found only once, in rising order. If a value is larger than what is still missing, stop the loop: all later values are larger too.

```cpp
void fill(vector<int>& values, size_t from, int missing, vector<int>& path, vector<vector<int>>& out) {
    if (missing == 0) { out.push_back(path); return; }
    for (size_t i = from; i < values.size() && values[i] <= missing; i++) {
        path.push_back(values[i]);
        fill(values, i, missing - values[i], path, out);   // i again: it may be repeated
        path.pop_back();
    }
}

vector<vector<int>> waysToSum(vector<int>& values, int target) {
    sort(values.begin(), values.end());
    vector<int> path;
    vector<vector<int>> out;
    fill(values, 0, target, path, out);
    return out;
}
```

The work depends on how many beginnings still fit. Each call but the first belongs to one of them.

## Three details, three jobs

| Detail | What it does |
| --- | --- |
| Start at `from` | `[2, 4]` is found, `[4, 2]` is not |
| Pass on `i`, not `i + 1` | the same value may come again |
| `values[i] <= missing` | cuts off everything that is too large |

The last one works only because the values are sorted and positive. Sorting also gives the output its order.

## Try next

Now each value may be used only once, but the list may contain equal values. Combine `i + 1` with the rule from [[distinct-permutations]].

=== all-dictionary-segmentations | silver
You get a string `s` and a list `words` of different words. Split `s` completely into words from the list. Each word may be used several times. Return all ways, each as one string with single spaces between the words, in any order. If there is no way, return an empty list.
@any
@sig vector<string> everySplit(string s, vector<string>& words)
@ex s = "redoor", words = ["red","re","do","door","or","o"] => ["red o or","re do or","re door"]
@ex s = "abc", words = ["ab","bc"] => [] :: After ab only c is left, and that is no word.
@lim
- `s` has 1 to 20 lowercase letters
- 1 to 1,000 words of 1 to 10 letters
- All results together have at most 100,000 letters
@lesson
## Idea

Stand at a position and try every word that begins there. For each one, solve the rest of the string. The rest depends only on the **position**, not on how you got there. So store the result for each position and never compute it twice.

```cpp
vector<string>& splitFrom(int i, string& s, vector<string>& words, vector<vector<string>>& memo, vector<char>& done) {
    if (done[i]) return memo[i];
    done[i] = 1;
    for (string& w : words) {
        if (s.compare(i, w.size(), w)) continue;
        int next = i + w.size();
        if (next == (int)s.size()) { memo[i].push_back(w); continue; }
        for (string& rest : splitFrom(next, s, words, memo, done)) memo[i].push_back(w + " " + rest);
    }
    return memo[i];
}

vector<string> everySplit(string s, vector<string>& words) {
    vector<vector<string>> memo(s.size());
    vector<char> done(s.size(), 0);
    return splitFrom(0, s, words, memo, done);
}
```

Each position is solved once. Besides that, the time depends on the size of the output.

## What is new here

So far there was one shared path with an undo. Now each call **returns** all ways for the rest of the string. A returned result can be stored, a path cannot. That is the step from backtracking to dynamic programming.

Without storing, a string like `aaaaaaaaab` with the words `a` and `aa` would solve the same rests again and again, only to find out each time that the `b` cannot be matched.

## Mistakes to avoid

Store "no way" as well. That is what `done` is for: an empty list alone could also mean "not computed yet".

## Try next

You only want to know whether there is a way, or how many. What do you store then, and how long can `s` be?

=== count-queen-placements | gold
Place `n` queens on a board with `n` rows and `n` columns so that none attacks another. Two queens attack each other if they stand in the same row, in the same column or on the same diagonal. Return the number of ways. Mirrored or turned placements count separately.
@sig int queenWays(int n)
@ex n = 5 => 10
@ex n = 3 => 0
@ex n = 6 => 4
@lim
- `n` is between 1 and 9
@lesson
## Idea

Each row holds exactly one queen, so go row by row and choose the column. Remember which columns and which diagonals are taken. Then one look tells you whether a cell is free.

```cpp
int place(int row, int n, vector<char>& col, vector<char>& down, vector<char>& up) {
    if (row == n) return 1;
    int ways = 0;
    for (int c = 0; c < n; c++) {
        int d = row - c + n, u = row + c;
        if (col[c] || down[d] || up[u]) continue;
        col[c] = down[d] = up[u] = 1;
        ways += place(row + 1, n, col, down, up);
        col[c] = down[d] = up[u] = 0;
    }
    return ways;
}

int queenWays(int n) {
    vector<char> col(n, 0), down(2 * n, 0), up(2 * n, 0);
    return place(0, n, col, down, up);
}
```

## How a diagonal gets a number

On a diagonal that falls to the right, row and column grow together, so `row - c` stays the same. On one that rises to the right, `row + c` stays the same. The `+ n` only prevents negative indexes. Now three small arrays replace every search on the board.

## Why this is fast enough

Placing one queen per column in all orders would give $9! = 362{,}880$ boards. But most branches end after a few rows, because each queen blocks many cells below it. For `n = 9` only 352 placements remain.

## Looking back at this topic

| Problem | What is decided | What prevents duplicates or cuts off |
| --- | --- | --- |
| [[total-xor-over-all-subsets]] | in or out | nothing needed |
| [[all-subsets]] | in or out | nothing needed |
| [[all-orderings]] | who is next | list of used ones |
| [[distinct-permutations]] | who is next | skip equal neighbours |
| [[all-sum-combinations]] | which value is next | start index, sum too large |
| [[all-dictionary-segmentations]] | which word is next | results per position |
| this one | which column | columns and diagonals |

## Try next

Every placement has a mirror image. Count only those whose first queen stands in the left half. What do you do with the middle column if `n` is odd?
