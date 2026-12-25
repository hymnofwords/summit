# Hash Maps
icon: hash
tier: 1
order: 1
needs:
line: Look things up, count them and group them in constant time with maps and sets.
---
A hash map is a table of key and value pairs. You hand it a key, it turns the key into a slot number, and it looks only at that slot. So "have I stored this key?" takes about the same time for ten entries and for a million. A hash set is the same table with the values left out: it only remembers which keys are present.

| | C++ | Python | Java |
| --- | --- | --- | --- |
| Hash map | `unordered_map` | `dict` | `HashMap` |
| Hash set | `unordered_set` | `set` | `HashSet` |
| Sorted map | `map` | none built in | `TreeMap` |

The price of that speed is order. Entries sit wherever their hash puts them, so you cannot ask a hash map for its smallest key. When you need that, use a sorted map. It is a balanced tree: every operation costs $O(\log n)$, but it can give you the first key, the last key, or the closest key on either side of a value.

| Operation | Hash map | Sorted map |
| --- | --- | --- |
| Insert, find, erase | $O(1)$ on average | $O(\log n)$ |
| Smallest, largest or closest key | not possible | $O(\log n)$ |
| Visit everything | $O(n)$, any order | $O(n)$, in key order |

Think of a hash map when a question sounds like "did this appear before?", "how many of each are there?" or "what goes together with this one?". The usual gain is one whole loop: the inner loop that searched for a partner becomes a single lookup, and $O(n^2)$ drops to $O(n)$. Pay for a sorted map only when the order of the keys is part of the question.

The ladder begins with plain membership and finding a partner, continues with counting and grouping, and finishes with problems where you must invent the key yourself.

=== contains-duplicate | bronze | core
You get a list of integers `nums`. Decide whether some value appears in it more than once. Return `true` if at least one value is repeated, and `false` if all values are different.
@sig bool hasRepeat(vector<int>& nums)
@ex nums = [4,9,2,9] => true :: 9 is at positions 1 and 3.
@ex nums = [8,3,5] => false :: No value comes back.
@ex nums = [6,6,6,1,1] => true
@lim
- `nums` has 1 to 100,000 values
- Each value is between -1,000,000,000 and 1,000,000,000
@lesson
## Idea

Walk through the list once and keep a set of everything you have met. Before you add a number, ask the set whether it is already there. If it is, you have found the repeat and can stop at once.

```cpp
bool hasRepeat(vector<int>& nums) {
    unordered_set<int> seen;
    for (int x : nums)
        if (!seen.insert(x).second) return true;   // insert says no: x was there
    return false;
}
```

Each step is one lookup, so the time is $O(n)$ on average. The set can grow to $n$ values, so the extra memory is $O(n)$ too.

## Other ways

- Compare every pair. That is $O(n^2)$: with 100,000 values, about five billion comparisons.
- Sort first. Equal values then stand next to each other and one scan finds them. This costs $O(n \log n)$ and throws away the original order.

The set buys time with memory. Most problems in this topic make the same trade.

## Good to know

- The $O(1)$ of a hash set is an average, not a promise. If many keys land in the same slot, a lookup slows down towards $O(n)$, and contest hackers can build such keys on purpose.
- The next problems change one detail each: [[two-sum]] looks up a different value from the one in hand, [[anagram-check]] stores a count instead of "yes", and [[anagram-index-groups]] stores a key you compute.

## Try next

Decide whether two equal values stand at most $k$ positions apart, still in one pass. Hint: the set must forget a value once it is too far behind.

=== two-sum | bronze | core
You get a list of integers `nums` and a number `target`. Exactly two different positions hold values that add up to `target`. Return these two positions, counted from 0. You may not use one position twice, and the order of the two answers does not matter.
@any
@sig vector<int> pairWithSum(vector<int>& nums, int target)
@ex nums = [5,1,8,3], target = 11 => [2,3] :: 8 + 3 = 11.
@ex nums = [4,6,4], target = 8 => [0,2] :: The two 4s are at different positions, so both may be used.
@ex nums = [-2,7,10], target = 5 => [0,1]
@lim
- `nums` has 2 to 100,000 values
- Values and `target` are between -1,000,000,000 and 1,000,000,000
- There is exactly one answer
@lesson
## Idea

When you stand on a value `x`, its partner is no mystery: it must be `target - x`. So do not search for it, look it up. Keep a map from each value already passed to its position.

```cpp
vector<int> pairWithSum(vector<int>& nums, int target) {
    unordered_map<int, int> where;                 // value -> position
    for (int i = 0; i < (int)nums.size(); i++) {
        auto it = where.find(target - nums[i]);
        if (it != where.end()) return {it->second, i};
        where[nums[i]] = i;
    }
    return {};
}
```

One pass, $O(n)$ time and $O(n)$ memory.

## Look first, store second

The order of the two steps matters. Say `target` is 10 and the first value is 5. If you stored 5 before looking, the lookup would find that same 5 and pair it with itself. By looking first, the map holds only earlier positions. Every hit is then a real pair, and no pair is met twice. The counting problems later in this topic rely on the same rule.

## Good to know

- A set would tell you that a partner exists, but not where. The answer is made of positions, so the map has to store them.
- You could fill the whole map first and search afterwards. That works too, but you then need an extra check that a value is not paired with itself.
- On a sorted list, [[sorted-pair-sum-indices]] solves this with two pointers and no map. Sorting here would lose the positions.

=== anagram-check | bronze
You get two words `s` and `t`. Say whether `t` is an anagram of `s`: the same letters, each used the same number of times, possibly in another order. Return `true` or `false`.
@sig bool isAnagram(string s, string t)
@ex s = "listen", t = "silent" => true :: Both use e, i, l, n, s and t once.
@ex s = "book", t = "boko" => true
@ex s = "aab", t = "abb" => false :: The letters are the same, but the counts of a and b differ.
@lim
- Each word has 1 to 50,000 letters
- Only lowercase English letters
@lesson
## Idea

The order of the letters does not matter, only how many of each there are. So count the letters of `s`, then let `t` use the counts up. If `t` ever asks for a letter that has run out, the words differ.

```cpp
bool isAnagram(string s, string t) {
    if (s.size() != t.size()) return false;
    array<int, 26> left{};
    for (char c : s) left[c - 'a']++;
    for (char c : t)
        if (--left[c - 'a'] < 0) return false;
    return true;
}
```

This takes $O(n)$ time and a table of 26 numbers.

## Why the lengths come first

Take `s = "aab"` and `t = "ab"`. Every letter of `t` is available, so the loop finds nothing wrong, yet one `a` is left over. Equal length closes that gap: if `t` is as long as `s` and never runs out, nothing can remain.

## Good to know

- Sorting both words and comparing them is correct as well and very short to write. It costs $O(n \log n)$.
- This table is a hash map without hashing. When the possible keys are few and known in advance, an array indexed by the key does the same work faster.
- Words with equal counts belong together. [[anagram-index-groups]] uses the counts as a group name.

## Try next

Suppose the words may contain any character in the world, not only 26 letters. Which line has to change, and which part of the argument stays?

=== most-negative-balance-names | bronze
A list of loans is written in three lists of the same length. In loan `i`, the person `borrowers[i]` takes `amounts[i]` from the person `lenders[i]`. A loan lowers the balance of the borrower and raises the balance of the lender by that amount. Everyone starts at 0.

After all loans, find the lowest balance and return the names of all people who have it, in alphabetical order.
@sig vector<string> deepestInDebt(vector<string>& borrowers, vector<string>& lenders, vector<int>& amounts)
@ex borrowers = ["mia","leo","mia"], lenders = ["leo","tom","tom"], amounts = [4,9,3] => ["mia"] :: mia is at -7, leo at 4 - 9 = -5, tom at 12.
@ex borrowers = ["zed","ann"], lenders = ["kim","kim"], amounts = [6,6] => ["ann","zed"] :: Both are at -6, so both names are returned in alphabetical order.
@lim
- 1 to 20,000 loans
- Each amount is between 1 and 1,000,000,000
- A name has 1 to 6 lowercase letters, and nobody lends to themselves
@lesson
## Idea

Keep one balance per name in a map. Each loan touches two entries: subtract from the borrower, add to the lender. When all loans are done, find the smallest balance, then collect everyone who has it.

```cpp
vector<string> deepestInDebt(vector<string>& borrowers, vector<string>& lenders, vector<int>& amounts) {
    map<string, long long> balance;                // sorted by name
    for (size_t i = 0; i < amounts.size(); i++) {
        balance[borrowers[i]] -= amounts[i];
        balance[lenders[i]] += amounts[i];
    }
    long long lowest = LLONG_MAX;
    for (auto& [name, b] : balance) lowest = min(lowest, b);
    vector<string> names;
    for (auto& [name, b] : balance)
        if (b == lowest) names.push_back(name);
    return names;
}
```

The sorted map gives the names in alphabetical order for free, at $O(n \log n)$. With an `unordered_map` the sums cost $O(n)$, and you sort the few tied names at the end.

## Good to know

- Nobody gives you a list of people. The map builds it: in C++, `balance[name]` creates a missing entry with the value 0.
- Search for the minimum first and collect the ties in a second loop. Doing both at once saves nothing and is an easy place for mistakes.
- Never rely on the order of a hash map. It can change between languages, versions and even runs.
- One person can owe up to 20,000 times a billion, so the balance needs `long long`.

## Try next

A person without any loan never enters the map. Read the task again: is that right here, or a bug?

=== count-equal-pairs | bronze
You get a list of integers `nums`. Count the pairs of positions `(i, j)` with `i < j` where both positions hold the same value.
@sig int equalPairs(vector<int>& nums)
@ex nums = [7,7,2,7] => 3 :: The three 7s make the pairs (0,1), (0,3) and (1,3).
@ex nums = [5,5,8,8] => 2
@ex nums = [1,2,3,4] => 0
@lim
- `nums` has 1 to 100 values
- Each value is between 1 and 100
@lesson
## Idea

Suppose you reach a value that you have already met $c$ times. It forms a new pair with each of those copies, so add $c$ to the answer. Only then count the new copy.

```cpp
int equalPairs(vector<int>& nums) {
    unordered_map<int, int> met;
    int pairs = 0;
    for (int x : nums) pairs += met[x]++;          // add the old count, then raise it
    return pairs;
}
```

That is one pass, $O(n)$.

## Why no pair is counted twice

When you are at position $j$, the map knows only positions before $j$. A pair is therefore counted once, at its later end. It is the rule from [[two-sum]] again, now used for adding instead of finding.

## The other way: count first, combine later

A value that appears $c$ times makes $\frac{c(c-1)}{2}$ pairs. You can fill the whole map first and add this formula for each value. Both ways are $O(n)$. Keep the running version for tasks with an order or a moving window, and the formula for tasks that hand you finished groups.

## Watch the size

Pairs grow with the square of the input. For 100 values the answer stays below 5,000. For 100,000 equal values it would be about five billion, too much for a 32-bit `int`.

## Try next

Count pairs that add up to `target` instead of pairs that are equal. One of the two ways needs a tiny change. The other breaks. Which one, and why?

=== top-k-by-frequency | silver
You get a list of integers `nums` and a number `k`. Return the `k` values that appear most often, starting with the most frequent. If two values appear equally often, the larger value goes first. This rule leaves exactly one correct answer.
@sig vector<int> mostFrequent(vector<int>& nums, int k)
@ex nums = [9,4,9,4,9,1], k = 2 => [9,4] :: 9 appears three times and 4 twice.
@ex nums = [3,8,3,8,5], k = 1 => [8] :: 3 and 8 both appear twice, and 8 is larger.
@ex nums = [-1,-1,-6], k = 2 => [-1,-6]
@lim
- `nums` has 1 to 100,000 values, each between -10,000 and 10,000
- `k` is at least 1 and at most the number of different values
@lesson
## Idea

There are two jobs here. A map does the counting, but a map has no order, so the ranking needs a second tool. With $n$ numbers and $m$ different values you can choose:

| Ranking tool | Cost | Good when |
| --- | --- | --- |
| Sort all entries | $O(m \log m)$ | $m$ is small or you need the full ranking |
| Heap that keeps $k$ entries | $O(m \log k)$ | $k$ is much smaller than $m$, or data keeps coming |
| Buckets by count | $O(n + m)$ and a little sorting | always, because no count is above $n$ |

Buckets are worth knowing. Put each value into the bucket with the number of its count, then empty the buckets from high to low.

```cpp
vector<int> mostFrequent(vector<int>& nums, int k) {
    unordered_map<int, int> count;
    for (int x : nums) count[x]++;
    vector<vector<int>> bucket(nums.size() + 1);
    for (auto& [x, c] : count) bucket[c].push_back(x);
    vector<int> best;
    for (int c = nums.size(); c > 0; c--) {
        sort(bucket[c].rbegin(), bucket[c].rend()); // equal counts: larger value first
        for (int x : bucket[c]) {
            best.push_back(x);
            if ((int)best.size() == k) return best;
        }
    }
    return best;
}
```

It is the trick from [[anagram-check]]: small, known keys turn a map into an array. Here the keys are the counts.

## Where is the tie decided?

You should be able to point at one line of your code that settles ties. In the bucket version it is the sort inside a bucket. In a sort it is the second part of the comparison. In a heap the comparison must be turned around, because the heap throws out its worst entry first, and that is where most mistakes happen.

## Try next

Now the numbers arrive forever and somebody may ask for the top $k$ at any moment. Which of the three tools still works?

=== anagram-index-groups | bronze
You get a list of words. Words that use the same letters the same number of times belong to one group. Two empty words also belong together.

Return the groups as lists of positions. Inside a group the positions go up, and the groups are ordered by their first position. That way only one answer is correct.
@sig vector<vector<int>> anagramGroups(vector<string>& words)
@ex words = ["pot","arc","top","car","opt","dog"] => [[0,2,4],[1,3],[5]] :: pot, top and opt share their letters, arc and car as well, and dog is alone.
@ex words = ["","a",""] => [[0,2],[1]]
@lim
- 1 to 10,000 words
- A word has 0 to 100 lowercase letters
@lesson
## Idea

Give every word a key that is the same for all its anagrams and different for all other words. Then grouping is just one map lookup per word. The simplest key is the word with its letters sorted: `pot`, `top` and `opt` all become `opt`.

```cpp
vector<vector<int>> anagramGroups(vector<string>& words) {
    unordered_map<string, int> groupOf;            // key -> number of the group
    vector<vector<int>> groups;
    for (int i = 0; i < (int)words.size(); i++) {
        string key = words[i];
        sort(key.begin(), key.end());
        auto [it, isNew] = groupOf.try_emplace(key, groups.size());
        if (isNew) groups.push_back({});
        groups[it->second].push_back(i);
    }
    return groups;
}
```

Sorting costs $O(L \log L)$ for a word of length $L$. The 26 letter counts are a key too, and they cost only $O(L)$. That is the answer when somebody asks whether you can avoid sorting.

## What makes a good key

- Same group, same key. Different group, different key. `aab` and `abb` must not collide, so the set of letters alone is not enough.
- It must be quick to compute and possible to hash.

## Getting the order right

Positions are added from left to right, so each group is sorted already. For the order of the groups, the code gives a new group the next free number when its key first shows up. Do not sort the keys instead: their alphabetical order has nothing to do with the first position.

## Try next

Put words together that become equal once repeated letters are removed, such as `aabb` and `ab`. What is the key? A harder one: group points that lie on the same line through the origin. Use a reduced fraction, not a decimal slope.

=== best-digit-sum-pair | silver
The digit sum of a number is what you get by adding its decimal digits: 358 has digit sum 3 + 5 + 8 = 16.

You get a list of positive integers `nums`. Pick two different positions whose values have the same digit sum, so that the two values add up to as much as possible. Return that sum, or -1 if no two positions match.
@sig int bestMatchingPair(vector<int>& nums)
@ex nums = [51,42,15,80,8] => 93 :: 51, 42 and 15 all have digit sum 6, and 51 + 42 is the best of them. 80 and 8 give only 88.
@ex nums = [1,22,333] => -1 :: The digit sums 1, 4 and 9 are all different.
@lim
- `nums` has 1 to 100,000 values
- Each value is between 1 and 1,000,000,000
@lesson
## Idea

Group the numbers by digit sum. You do not need whole groups, though. From a number `x`, the best partner among the earlier numbers of its group is simply the largest one. So remember one number per digit sum.

```cpp
int bestMatchingPair(vector<int>& nums) {
    vector<int> largest(100, 0);                   // digit sum -> largest value so far
    int best = -1;
    for (int x : nums) {
        int s = 0;
        for (int y = x; y; y /= 10) s += y % 10;
        if (largest[s]) best = max(best, largest[s] + x);
        largest[s] = max(largest[s], x);
    }
    return best;
}
```

One pass with at most ten digits per number.

This joins two ideas you already know: a key that you compute, from [[anagram-index-groups]], and pairing only with earlier values, from [[count-equal-pairs]]. The second one makes sure the two positions differ.

## Good to know

- Up to a billion, the digit sum is between 1 and 81. The key is small, so an array replaces the map.
- From that follows a nice fact: with 82 or more numbers, two of them must share a digit sum, so the answer cannot be -1.
- Two values of a billion add up to two billion. That still fits into a signed 32-bit `int`, but only just. Check the largest possible result before you choose a type.

## Try next

Ask for the same sum, but the two positions must be at least $k$ apart. What does the table have to remember now, and is one pass still enough?

=== longest-consecutive-run | silver
You get a list of integers `nums`. A run is a chain of numbers that go up by exactly one, such as 14, 15, 16. All its numbers must appear somewhere in `nums`. Return the length of the longest run.

The positions in the list play no role, and a repeated value counts only once. For an empty list return 0.
@sig int longestRun(vector<int>& nums)
@ex nums = [12,30,10,11,31,13] => 4 :: 10, 11, 12 and 13 are all present. 30 and 31 make a shorter run.
@ex nums = [5,5,6,4] => 3 :: 4, 5, 6. The second 5 adds nothing.
@ex nums = [] => 0
@lim
- `nums` has 0 to 100,000 values
- Each value is between -1,000,000,000 and 1,000,000,000
@lesson
## Idea

Put all values into a set, so you can ask for any number at once. Then start counting only at the first number of a run. A number `x` is a first number when `x - 1` is missing.

```cpp
int longestRun(vector<int>& nums) {
    unordered_set<int> has(nums.begin(), nums.end());
    int best = 0;
    for (int x : has) {
        if (has.count(x - 1)) continue;            // somewhere inside a run
        int len = 1;
        while (has.count(x + len)) len++;
        best = max(best, len);
    }
    return best;
}
```

## Two loops, still linear

It looks like $O(n^2)$, but it is not. The inner loop runs only from first numbers, and each value belongs to exactly one run. So all inner steps together are at most $n$. Remove the `x - 1` test and that breaks: every member would walk the rest of its run again.

This way of counting the total work instead of the work per step returns in sliding windows and monotonic stacks.

Sorting works too, in $O(n \log n)$. But it answers a bigger question than the one asked. You never need the full order, only "is the neighbour there?".

## Mistakes to avoid

- Loop over the set, not over the list. With many copies of one value, the list repeats the same walk again and again.
- Start with `best = 0`. Starting with 1 gives a wrong answer for the empty list.
- Values reach a billion in both directions, so an array indexed by value is out of the question. Here you really need hashing.

## Try next

The same set finds the smallest positive number missing from a list. Can you do it with no extra memory, by using positions of the list itself as the table?
