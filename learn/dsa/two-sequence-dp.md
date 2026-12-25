# Two-Sequence DP
icon: sequences
tier: 3
order: 5
needs: linear-dp
line: Compare two strings by solving the problem for every pair of beginnings.
---
When two strings or lists are compared, one position is not enough. You need two: how much of the first one has been used, and how much of the second. So `dp[i][j]` is the answer for the first `i` characters of `a` and the first `j` characters of `b`. All answers together form a table.

For one entry look only at the **last** two characters. Either they are matched with each other, or at least one of them is dropped. This leads to three neighbours:

| Neighbour | What happened last |
| --- | --- |
| `dp[i-1][j-1]` | both last characters are used |
| `dp[i-1][j]` | the last character of `a` is dropped |
| `dp[i][j-1]` | the last character of `b` is dropped |

| Task | If the last characters are equal | If not |
| --- | --- | --- |
| Longest common subsequence | diagonal plus 1 | the larger of the two others |
| Edit distance | diagonal | 1 plus the smallest of the three |
| Count occurrences of `b` in `a` | diagonal **plus** above | above |

Row 0 and column 0 stand for an empty string. Fill them first and with care, because everything else is built on them.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Try all possibilities | grows exponentially | $O(m + n)$ |
| Full table | $O(mn)$ | $O(mn)$ |
| Only one row | $O(mn)$ | $O(n)$ |

With one row you get the value, but you can no longer see **how** it came about. If you need the way, keep the whole table and walk back from the end.

Think of this topic when two strings are to be made equal, compared or matched, and both have at most a few thousand characters.

First you count the steps that turn one word into another. Then you count how often one word is hidden in the other.

=== edit-distance | silver | core
You get two words `a` and `b` in capital letters. In one step you may insert a letter, delete a letter or replace a letter by another. Return the smallest number of steps that turn `a` into `b`.
@sig int stepsToTurn(string a, string b)
@ex a = "SUNDAY", b = "MONDAY" => 2 :: Replace S by M and U by O.
@ex a = "PLAN", b = "PLANT" => 1
@ex a = "AB", b = "BA" => 2
@lim
- Both words have 1 to 1,000 letters
@lesson
## Idea

Let `dp[i][j]` be the number of steps from the first `i` letters of `a` to the first `j` letters of `b`. Look at the last letters.

- Are they equal? Then they cost nothing: `dp[i-1][j-1]`.
- If not, one step is due. Replace the letter (`dp[i-1][j-1]`), delete the last one of `a` (`dp[i-1][j]`) or insert the last one of `b` (`dp[i][j-1]`). Take the cheapest and add 1.

```cpp
int stepsToTurn(string a, string b) {
    int m = a.size(), n = b.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1));
    for (int i = 0; i <= m; i++) dp[i][0] = i;     // delete everything
    for (int j = 0; j <= n; j++) dp[0][j] = j;     // insert everything
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1]
                                            : 1 + min({dp[i - 1][j - 1], dp[i - 1][j], dp[i][j - 1]});
    return dp[m][n];
}
```

Time and memory $O(mn)$.

## Why the beginnings are enough

It makes no difference in which order you carry out the steps. So imagine them from left to right. Then the last step concerns the last letters, and everything before it is a smaller task of the same kind.

## Why equal letters may be matched at once

Could it be better not to match two equal last letters? No. Any other way has to do something with them, and matching them costs nothing and disturbs nobody.

## Saving memory

Each row needs only the row above. So one row is enough, plus one variable for the old diagonal value.

## Try next

You also want to know **which** steps. Walk back from the lower right corner. At each entry, which neighbour could it have come from?

=== distinct-subsequence-count | gold
You get two strings. Delete any letters from `text`, but keep the order of the rest. In how many ways can `target` be left over? Two ways are different if different **positions** remain. The answer fits into a 32-bit integer.
@sig int hiddenCount(string text, string target)
@ex text = "aabb", target = "ab" => 4 :: Each a with each b.
@ex text = "xyx", target = "yy" => 0
@lim
- Both strings have 1 to 1,000 letters
@lesson
## Idea

Let `dp[i][j]` be the number of ways to find the first `j` letters of `target` in the first `i` letters of `text`. What happens to the last letter of `text`?

- It is not used: `dp[i-1][j]` ways. This is always possible.
- It is used for the last letter of the target: `dp[i-1][j-1]` ways, if the two are equal.

Both cases exclude each other, so add them up. One row is enough if you go from right to left.

```cpp
int hiddenCount(string text, string target) {
    int n = target.size();
    vector<unsigned> dp(n + 1, 0);
    dp[0] = 1;                                     // the empty target: use nothing
    for (char c : text)
        for (int j = n; j >= 1; j--)
            if (target[j - 1] == c) dp[j] += dp[j - 1];
    return dp[n];
}
```

Time $O(mn)$, memory $O(n)$.

## Why from right to left

`dp[j - 1]` must be the value from before the current letter. If you went from left to right, the same letter could be used for two places of the target. This is the rule of the 0/1 knapsack, where each item counts once as well.

## Why there is no third case

In [[edit-distance]] you could also drop a letter of the second word. Here that is forbidden: **every** letter of the target must be found.

## Mistakes to avoid

Only the final answer is guaranteed to fit into 32 bits. Numbers on the way may be larger. An `unsigned` type may overflow without harm, because adding stays right modulo $2^{32}$, and so the final result is right too. With a signed `int` an overflow is an error.

## Looking back at this topic

| Problem | Combined by | What may be dropped |
| --- | --- | --- |
| [[edit-distance]] | minimum | letters on both sides, for a price |
| this one | sum | only letters of `text` |

The most famous relative is [[longest-common-subsequence-length]], where you may drop letters on both sides for free.

## Try next

Count only the **different strings** that can be left over, not the positions. What must happen when a letter appears again?
