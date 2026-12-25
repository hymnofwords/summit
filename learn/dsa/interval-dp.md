# Interval DP
icon: brackets
tier: 4
order: 1
needs: linear-dp
line: Solve every piece of a list, from the short pieces to the long ones.
---
So far a state was a beginning of a list. That is not enough if things are taken away on **both** sides, or if a piece in the middle is what counts. Then the state is an interval: `dp[i][j]` is the answer for the piece from position `i` to position `j`.

A long piece is built from shorter ones. There are two typical rules:

| Rule | Built from | Example |
| --- | --- | --- |
| Take something off the ends | `dp[i+1][j]`, `dp[i][j-1]`, `dp[i+1][j-1]` | games at both ends, palindromes |
| Cut the piece at `k` | `dp[i][k]` and `dp[k+1][j]` for all `k` | multiplying matrices, merging piles |

What matters most is the **order** in which you fill the table. Shorter pieces must be ready before longer ones. There are two ways to write that:

- by length: first all pieces of length 1, then of length 2, and so on
- `i` from the back to the front and `j` from `i` to the end

Both are right. The usual loop with `i` from the front is not: `dp[i + 1][j]` would still be empty.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Try everything | grows exponentially | $O(n)$ |
| Take off the ends | $O(n^2)$ | $O(n^2)$, often $O(n)$ |
| Try every cut | $O(n^3)$ | $O(n^2)$ |

Look at the limits. With 1,000 or 2,000 elements, $O(n^2)$ is meant. With a few hundred, it may be $O(n^3)$.

Think of this topic when you play from both ends, when a string is read from the outside to the inside, or when neighbours are merged step by step.

First comes a game for two in which each takes from the ends. Then you find all palindromes in a string and cut it with their help.

=== optimal-end-picking-score | silver
A row of numbers lies on the table. Some may be negative. Two players take turns. Whoever has the move takes the first or the last number of the row. When the row is empty, each adds up their own numbers. Both play as well as possible for themselves. Return the total of the player who begins.
@sig long long starterTotal(vector<int>& values)
@ex values = [1,6,2,4] => 10 :: First the 4, then the 6 in any case.
@ex values = [3,9,2] => 5 :: The other one always gets the 9.
@ex values = [-5] => -5
@lim
- 1 to 1,000 numbers between -1,000,000,000 and 1,000,000,000
@lesson
## Idea

What is left on the table is always one connected piece. Let `lead[i][j]` be the **lead** that the player to move can achieve on the piece from `i` to `j`: own total minus the total of the other one.

Whoever takes the left number gets it. After that the other one is to move and achieves `lead[i+1][j]`, which counts against you. The same holds on the right:

$$\text{lead}[i][j] = \max(v_i - \text{lead}[i+1][j],\ v_j - \text{lead}[i][j-1])$$

At the end you know the sum and the difference of both totals, and so the total of the first player.

```cpp
long long starterTotal(vector<int>& values) {
    int n = values.size();
    long long sum = accumulate(values.begin(), values.end(), 0LL);
    vector<long long> lead(n, 0);                  // lead[j] for the piece from i to j
    for (int i = n - 1; i >= 0; i--) {
        lead[i] = values[i];
        for (int j = i + 1; j < n; j++)
            lead[j] = max(values[i] - lead[j], values[j] - lead[j - 1]);
    }
    return (sum + lead[n - 1]) / 2;
}
```

Time $O(n^2)$, memory $O(n)$.

## Why the difference

You could store both totals separately. But both players want the same thing with opposite signs: what one gains in lead, the other loses. So one number is enough, and the change of turns is just a minus.

## Why the larger number is not always right

In `[8, 15, 3, 7]` taking the 8 gives the other one the 15. Take the 7 first: then only 8 or 3 is on offer, and afterwards the 15 is yours. A greedy move does not see what it opens up.

## How one row is enough

Before the change `lead[j]` is still the value for `i + 1`. `lead[j - 1]` has already been computed for `i`. These are exactly the two you need.

## Try next

A player may now take one or two numbers from an end. How many cases does the maximum have then?

=== split-into-three-palindromes | gold
A palindrome reads the same forwards and backwards. You get a string. Return `true` if it can be cut into three pieces, none of them empty, so that each piece is a palindrome.
@sig bool threeMirrors(string s)
@ex s = "noonaxx" => true :: noon, a, xx.
@ex s = "abcd" => false
@ex s = "abc" => true :: Single letters are palindromes.
@lim
- `s` has 3 to 2,000 lowercase letters
@lesson
## Idea

There are about two million ways to place the two cuts. So the question "is this piece a palindrome?" must be answered at once. Prepare a table for all pieces. A piece is a palindrome if its outer letters are equal and what lies between them is a palindrome too.

```cpp
bool threeMirrors(string s) {
    int n = s.size();
    vector<vector<char>> mirror(n, vector<char>(n, 0));
    for (int i = n - 1; i >= 0; i--)
        for (int j = i; j < n; j++)
            mirror[i][j] = s[i] == s[j] && (j - i < 2 || mirror[i + 1][j - 1]);
    for (int i = 0; i + 2 < n; i++) {
        if (!mirror[0][i]) continue;               // the first piece
        for (int j = i + 1; j + 1 < n; j++)
            if (mirror[i + 1][j] && mirror[j + 1][n - 1]) return true;
    }
    return false;
}
```

Table and cuts both take $O(n^2)$.

## Why `i` runs backwards

`mirror[i][j]` needs `mirror[i + 1][j - 1]`, a value from the next row. So row `i + 1` must be finished before row `i`.

## The small cases

- One letter: always a palindrome.
- Two letters: if they are equal. Between them there is nothing left to check.

`j - i < 2` covers both.

## Saving time and memory

The first and the third piece always touch the edge of the string. Only the middle piece can lie anywhere. The table has 4 million entries of one byte. That is no problem.

You can also find palindromes from their middle: start at each place and grow as long as both sides are equal. That needs no table if you only want to count them or find the longest.

## Try next

Cut into as few palindromes as possible: [[fewest-palindromic-pieces]]. The table stays the same, and a second, one-dimensional DP is added.
