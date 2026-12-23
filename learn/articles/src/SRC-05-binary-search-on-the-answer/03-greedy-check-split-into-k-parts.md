---
id: SRC-05.03
title: "Greedy check: split into k parts"
level: L3
hard: false
prereqs: [SRC-05.02]
cues: ["greedy check", "split into k parts", "split a sequence into at most k consecutive parts", "minimise the largest part", "cut as late as possible", "count the parts needed", "binary search plus greedy", "hereditary limit", "partition into consecutive groups", "at most k groups", "walk once and cut when the limit breaks", "check by counting groups", "answer is a limit on each part"]
---

> [!story] The choir on the risers
> A choir director has seven singers standing in a fixed line, in the order they enter the hall. They must be shared among at most three rows on the risers, and each row takes singers who are **next to each other** in the line. A row looks tidy when its singers are of similar height, so the director measures the *spread* of a row: tallest minus shortest. She wants the worst row to be as tidy as possible.
>
> She does not try all the ways to cut the line. She picks a limit, say 5, and walks along the line once: "Can this singer join the row, or would the row get too uneven? If it would, start a new row." If she ends with three rows or fewer, the limit 5 is good enough. Then she tries a stricter or looser limit.

This is the pattern of the whole article: **a binary search on a limit, with a greedy walk that counts the parts.** The search is the one from [[SRC-05.02]]. The new part is the check, and the reason why such a simple walk is allowed to give an exact answer.

### The picture: a ruler slid along the line

> [!picture] A ruler of fixed length against the row
> The director has a ruler of length `d` (the spread limit). She stands at the start of the line and keeps one row open. For each singer in turn she asks whether the row, with this singer added, still fits against the ruler. If it does, the singer joins. If not, the row is closed and a new row starts with this singer. At the end she counts the rows.
>
> | In the hall | In a program |
> |---|---|
> | the line of singers in a fixed order | the array `h[0..n-1]`; parts must be consecutive |
> | the ruler of length `d` | the guess `x = d` |
> | the row being filled | the current part, tracked by its smallest and largest value so far |
> | "would the row still fit the ruler?" | `max(high, x) - min(low, x) <= d` |
> | closing the row and starting a new one | `++groups; low = high = x` |
> | at most three rows | `groups <= k` |
> | a longer ruler | a larger `d`: it never needs more rows |

![Seven bars of heights 4, 9, 5, 12, 11, 3 and 8. They are cut into three rows: 4 9 5 with spread 5, then 12 11 with spread 1, then 3 8 with spread 5.](img/groups.svg)

With the limit 5 the line breaks into three rows, with spreads 5, 1 and 5. A longer ruler can only reduce the number of rows, and a shorter ruler can only increase it. So "at most `k` rows" reads no, no, no, yes, yes, yes as the limit grows, and we want the first yes.

### The idea in plain words

**The problem family.** You have a sequence in a fixed order. You must cut it into at most `k` consecutive parts. Each part has a *cost* (here its spread), and the cost of the whole cut is the **largest** cost of its parts. Find the cut with the smallest possible largest cost. This is "minimise the maximum" in the form of [[SRC-05.02]]: the question for a limit `d` is "can every part cost at most `d`?"

**The check, as a walk.** To answer for a given `d`:

1. Start with one open part holding the first element.
2. For each further element, test whether the open part, with the element added, still costs at most `d`. If yes, add it. If no, close the part, count it, and open a new part holding only this element.
3. At the end, the number of parts used is the fewest needed with this limit. The verdict is yes if that number is at most `k`.

**Cut as late as possible.** The walk never closes a part until it has to. That is the greedy idea, and it is correct because of a property of the limit that you must check each time:

> **A sub-part of a valid part is valid.** If a part has cost at most `d`, then removing elements from either end leaves a part with cost at most `d`.

For the spread this is true: removing singers cannot raise the tallest or lower the shortest. The same holds for the total of a part when every number is non-negative, and for the number of elements in a part. It would **not** hold for a rule like "the total of a part must be at least `d`".

**Monotone in the limit.** If a cut works for `d`, it works for any larger `d`. So the fewest parts needed never grows as `d` grows, and "at most `k` parts" flips only once.

**The parts do not have to be the same size, and the cost can be many things.** In this article the cost of a part is its spread. The book version of this idea ([[book:CP4-2:201|(CP4 Book 2, §8.7.1)]]) shares a row of items among workers, where the cost of a part is a total. The only line that changes in the check is the one that updates and tests the running cost of the open part. The loop around it, the counting and the search stay as they are.

**The range.** The spread cannot be negative, but it can be 0 (all singers equal). So the smallest limit that might work is 0, and `lo = -1` is an imaginary no. One part always suffices when `d = max - min`, so `hi = max - min` is a yes. If `k >= n`, every singer can have a row alone and the answer is 0. The search finds that without a special rule.

### A tiny example by hand

Seven singers with heights 4, 9, 5, 12, 11, 3, 8, at most three rows. The tallest minus the shortest is 9, so `hi = 9`, and `lo = -1`.

{{trace: SRC-05/groups.trace.md}}

At limit 4 the walk makes five rows: the 9 cannot join the 4 (spread 5), the 12 cannot join the 9 and 5 (spread 7), the 3 cannot join 12 and 11, and the 8 cannot join the 3 (spread 5). Five is more than three, so no. At limit 6 the rows are `[4 9 5]`, `[12 11]`, `[3 8]`: three rows, yes. At limit 5 they are the same three rows, so yes again. The markers meet at `lo = 4`, `hi = 5`: the answer is 5, and the three rows are the ones in the picture.

Note how the count changes: 5 rows at limit 4, then 3 rows at limit 5. The count can drop by more than one when the limit grows by one, because one extra unit of spread can pull several singers back into the open row. It never goes up.

### The precise version

Here is the check as a function. It returns the number of rows the walk needs. The search then compares it with `k`.

{{code: SRC-05/groups.teach.cpp region=solve}}

**Reading the loop.** `low` and `high` describe the open row. For each singer `x`, `newLow` and `newHigh` are the row's extremes if `x` joined. If `newHigh - newLow > d`, the row is closed: the counter goes up and the open row is reset to the single singer `x` (so `low = high = x`). Otherwise `x` joins and the extremes are updated. The counter starts at 1 because the first row is already open before the loop.

**The search** is the first-yes template from [[SRC-05.01]]: `lo = -1`, `hi = max - min`.

### Why it works

**The check is exact.** Claim: the walk finds the fewest consecutive parts such that each part costs at most `d`. We show that any valid cut has at least as many parts as the walk. This is a stays-ahead argument ([[GRD-02.01]]).

Let a valid cut have parts that end at positions `e_1 < e_2 < ... < e_m = n` (so the first part is `1..e_1`, the second `e_1+1..e_2`, and so on). Let the walk close its parts at `g_1 < g_2 < ... < g_r = n`.

- The walk's first part is the longest prefix with cost at most `d`. The other cut's first part is a valid prefix as well, so `g_1 >= e_1`.
- Suppose `g_i >= e_i`. The other cut's next part is `e_i+1 .. e_{i+1}`. Its sub-part `g_i+1 .. e_{i+1}` (if `g_i < e_{i+1}`) is also valid, because a sub-part of a valid part is valid. The walk's next part is the longest valid part starting at `g_i + 1`, so it reaches at least as far: `g_{i+1} >= e_{i+1}`.

So the walk's `i`-th cut is never before the other cut's `i`-th cut. When the other cut has finished the sequence (`e_m = n`), the walk has finished too, so `r <= m`. No valid cut uses fewer parts than the walk.

**Where "sub-part valid" was used.** In the second bullet. Without it, cutting late could leave a stretch that no valid part can start from, even though an earlier cut would have worked.

**The search is exact** for the reason in [[SRC-05.01]]: the verdicts are monotone, and the markers keep a no and a yes around the first yes.

**Check on the tiny example.** At limit 5 the walk's rows end after positions 3, 5 and 7. A first row that included the fourth singer (12) would have a spread of at least 12 - 4 = 8, so no valid first row reaches past position 3: the walk's first row is as long as any valid first row. The same argument applies to the later rows, and the walk needs three rows. No valid cut needs two.

### What it costs

One check is one pass, `O(n)`. The search needs `O(log(max - min))` checks. Total `O(n log(max - min))`. For `n = 2·10^5` and values up to 10^9, that is about six million steps.

The brute force DP over cuts costs `O(k n^2)` and would be hopeless at that size, yet it is useful for testing the search on tiny inputs.

### Example problem E1: rows for the choir

> **Problem.** `n` singers stand in a line with heights `h_1, ..., h_n`. Cut the line into at most `k` rows of consecutive singers. The spread of a row is its tallest height minus its shortest. Print the smallest possible value of the largest spread.
>
> Limits: `1 <= k <= n <= 2·10^5`, `0 <= h_i <= 10^9`.
>
> Sample input: `8 3` and `6 2 9 4 7 14 8 15`. Sample output: `7`.

**Plan.**
1. **Check.** `groupsNeeded(d)`: the walk above. One pass.
2. **Monotone?** Larger `d` never needs more rows, so "at most `k` rows" reads no, ..., no, yes, ..., yes.
3. **Range.** `lo = -1`, `hi = max - min`.
4. **Search** for the first yes.

{{code: SRC-05/groups.teach.cpp region=solve}}

For the sample the limit 6 needs four rows: `[6 2]`, `[9 4 7]`, `[14 8]`, `[15]`, which is too many. The limit 7 needs only two rows: `[6 2 9 4 7]` (spread 7) and `[14 8 15]` (spread 7). So the answer is 7. Notice that at the answer the walk used two rows, which is fewer than `k = 3`.

The program was compared with a brute-force dynamic program over all ways to cut the line into at most `k` parts, `O(k n^2)`. 1,000 random inputs agreed, plus 8 hand-made ones. The random inputs have 1 to 10 singers, a random `k` from 1 to `n`, and heights in 0 to 6, 0 to 50 or 0 to 10^9. The hand-made ones cover one singer, `k = n`, `k = 1`, heights with a huge jump, equal heights, and alternating tall and short singers.

**Cost.** `O(n log(max - min))`.

**Contest version.** The same loop with the reusable `firstTrue` function and the check as a lambda.

{{code: SRC-05/groups.contest.cpp region=snippet}}

It passed the same tests.

### Where the picture breaks

- **A choir can rearrange itself; the line cannot.** The parts here must be consecutive. If the elements may be placed into rows in any order, the problem is a different, much harder one.
- **A ruler measures one row.** If the cost of the whole cut were a total over rows (not the largest), the binary search would not apply, and a table would be the tool.
- **The walk needs the sub-part rule.** A row with a minimum requirement (for example "every row must have at least 10 singers") is not covered; the greedy must close rows early instead of late.
- **A hall can have more rows than singers.** With `k >= n` every singer can have a row of their own, and the answer is 0. The search finds that without a special case.

### Mistakes and misconceptions

> [!watch] Starting the row count at 0
> The first row is already open before the loop starts, so the counter starts at 1. Starting at 0 makes the check say yes one limit too early. On the sample it prints 6 instead of 7.

> [!watch] Not resetting the open row
> When a row is closed, `low` and `high` must become the new singer `x`, not stay at the old values. Keeping the old extremes makes every later singer start a new row.

> [!watch] Using `lo = 0` when 0 is a possible answer
> If all heights are equal the answer is 0. With `lo = 0` as an imaginary no, the search could never return 0. Use `lo = -1`.

> [!watch] Using the greedy for a limit that is not hereditary
> The walk is correct only if a sub-part of a valid part is valid. Before you copy the loop to a new problem, test that property in words.

> [!watch] Asking for exactly `k` rows
> The check is "at most `k`". If the cut can be done with fewer rows, it can be done with `k` rows too, as long as `k <= n`, by splitting a row without raising any cost.

> [!watch] Overflow in the check
> If the cost is a total of up to `2·10^5` numbers of size `10^9`, the total reaches `2·10^14`. Use `long long` for the running cost and for the search limits.

> [!watch] Mixing up first-yes and last-yes
> This is a "minimise the maximum": the first yes. The answer is `hi`. Returning `lo` prints a value that does not work.

### Check yourself

**1. Predict.**
Heights `6 2 9 4 7 14 8 15` with limit 5. How many rows does the walk make?

<details class="answer">
<summary>Show answer</summary>

Five rows: `[6 2]` (spread 4), then 9 would make the spread 7, so `[9 4 7]` (spread 5), then `[14]` (adding 8 would make 6), `[8]` (adding 15 would make 7), and `[15]`. Five is more than three, so the limit 5 fails.

</details>

**2. Find the bug.**
A student starts with `int groups = 0;` in `groupsNeeded`. What does the program print for the sample?

<details class="answer">
<summary>Show answer</summary>

6. The check reports one row fewer than the truth, so a limit whose true count is `k + 1` is accepted. At limit 6 the true count is 4, the buggy count is 3, so the check says yes. At limit 5 the true count is 5, the buggy count is 4: no. So the search stops at 6 instead of 7.

</details>

**3. Is the walk allowed?**
Each row must have a total of at least 20, and you want to minimise the number of rows. Why is "extend the row as far as you can" the wrong rule here?

<details class="answer">
<summary>Show answer</summary>

A sub-part of a valid row need not be valid (a total of 20 can lose its last element and fall below 20), so "as late as possible" has no reason to be best. For this requirement the walk should close each row as soon as its total reaches 20: that is a different greedy, with its own argument.

</details>

**4. Choose the range.**
For heights between 3 and 100 (the smallest is 3 and the largest is 100), what are `lo` and `hi`?

<details class="answer">
<summary>Show answer</summary>

`lo = -1` (imaginary no), `hi = 100 - 3 = 97` (a single row has spread 97, so this is a yes for any `k >= 1`).

</details>

**5. Count the work.**
How many steps does the search take for `n = 2·10^5` singers and heights up to 10^9?

<details class="answer">
<summary>Show answer</summary>

The initial gap between `−1` and `max − min` is at most `10^9 + 1`. Since `2^30` exceeds that gap, at most 30 checks suffice. Each check visits at most 200,000 singers, giving at most six million singer visits. A visit can involve several operations.

</details>

**6. Fewer rows than allowed.**
At the answer of the sample, the walk uses 2 rows while `k = 3`. Does that mean the answer could be smaller?

<details class="answer">
<summary>Show answer</summary>

No. The answer is the smallest limit whose walk uses at most 3 rows. At limit 6 the walk uses 4 rows, so 6 is not allowed. The count can jump from 4 to 2 when the limit rises from 6 to 7; "at most `k`" is satisfied by 2.

</details>

### Variants and extensions

- **A different cost for a part.** Running total, number of elements, number of distinct values, sum of squares: any cost where a sub-part costs no more than the whole part. Only the update line changes.
- **Minimise the number of parts for a given limit.** That is the walk itself, with no search at all.
- **Binary search plus other algorithms.** CP4 lists many checks that are not a greedy walk: a connectivity test, a shortest path, a flow or a matching ([[book:CP4-2:201|(CP4 Book 2, §8.7.1)]]). The question for each is the same: "if we guess the answer, does the problem turn into yes or no?" [[SRC-05.05]] gives one example with a graph.
- **Dynamic programming as the alternative.** A table over (position, parts used) solves the same problem in `O(k n^2)` or better, and is the tool when the walk is not valid.
- **Splitting a circle.** Try each starting cut or use a doubled array.

### What to practise next

- **Drill 1:** change the cost of a part to "the number of distinct values in it" and write the check. Is a sub-part of a valid part valid? What is the answer for heights `1 2 1 3 3 2 1` with `k = 2`?
- **Drill 2:** write a stress test that compares `smallestSpread` with the dynamic program for 500 random tiny inputs.
- **Drill 3:** for the sample, list the number of rows the walk uses at every limit from 0 to 9. At which limits does the count change?

### Quick recap

- Cutting a sequence into at most `k` consecutive parts to minimise the worst part is binary search on the limit plus a greedy walk.
- The walk keeps one open part, adds the next element if the part still fits the limit, and otherwise opens a new part. It counts the parts.
- The walk is exact when a sub-part of a valid part is valid. The proof is a stays-ahead argument: the walk's `i`-th cut is never earlier than any other cut's `i`-th cut.
- The count never grows as the limit grows, so "at most `k` parts" flips once. Search for the first yes.
- Start the counter at 1, reset the open part on every cut, and use `lo = -1` when 0 can be the answer.
- The cost is one pass times about 30 to 60 rounds.
