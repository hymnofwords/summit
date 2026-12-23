---
id: DS-02.04
title: "The best stretch (Kadane's scan)"
level: L2
hard: false
prereqs: [DS-02.01]
cues: ["maximum subarray", "best stretch", "Kadane", "largest sum of consecutive elements", "contiguous subarray", "best ending here", "drop a negative prefix", "all negative array", "non-empty subarray", "P[r] - min P[l]", "delete one element", "at most one removal", "prefix and suffix best", "maximum subarray with one deletion", "positions of the best stretch"]
---

### The best run of days

A shop has a profit (or loss) for each day. The owner wants the **best run of consecutive days**: the stretch whose total is the largest. Trying every start and every end is `O(n²)` stretches, and each costs another `O(n)` to add, `O(n³)` in all. With prefix sums you can bring that to `O(n²)`. For `n = 2 · 10⁵` even that is too slow.

A one-pass idea does it in `O(n)`. Walk through the days and keep one number: the best total of a stretch that **ends today**. When a new day arrives, you have two choices: extend yesterday's best stretch with today, or start a new stretch that contains only today. Extending is better exactly when yesterday's best total is positive. So the rule is: **if what you carry is negative, throw it away**. The answer is the largest value that number ever had.

This is Kadane's scan. It is a first taste of dynamic programming on a line: later topics build on the same idea of "best answer ending at `i`". It also has a second view through prefix sums, which helps you extend it to variants.

> [!picture]
> **Everyday picture: a snowball rolled along the road.** You roll a snowball along a road, one day at a time. Some days add snow (a positive value), and some days melt it (a negative value). If the ball ever shrinks below zero, it is worse than no ball, so you throw it away and start a new one on the next day. The biggest the ball ever got is the best stretch.
>
> | On the road | In the program |
> |---|---|
> | day `i` brings snow `a[i]` | the value `a[i]` |
> | the size of the ball after day `i` | `ending`, the best stretch ending at `i` |
> | a negative ball is thrown away | `max(a[i], ending + a[i])` starts fresh |
> | the largest size ever seen | `best` |
> | where you threw the ball away | the start of the best stretch |

![Eight days with values +2, −4, +3, +5, −1, +4, −7 and +1 and the snowball size after each day: 2, −2, 3, 8, 7, 11, 4 and 5. The ball is dropped after day 1 and restarted at day 2. The best stretch is days 2 to 5 with sum 11.](img/snowball.svg)

### The idea in plain words

**Best ending here.** For each position `i`, let `end[i]` be the largest sum of a non-empty stretch that **ends** at `i`. Any such stretch is either the single value `a[i]`, or a stretch that ends at `i − 1` plus `a[i]`. The best choice is

`end[i] = max(a[i], end[i − 1] + a[i])`.

This is the same as `a[i] + max(0, end[i − 1])`: add the carried total only if it helps.

**The answer.** The best stretch overall ends somewhere, so it is the maximum of `end[i]` over all `i`. One pass, `O(n)`, and `O(1)` memory because only the last `end` is needed.

**All values negative.** Then every `end[i]` equals `a[i]`, and the answer is the largest single value (the one nearest zero). This matters because many statements require a **non-empty** stretch. If an empty stretch is allowed (so that the answer is at least 0), start `best` at 0 instead of `a[0]`. Read the statement carefully for this detail.

**Where the stretch lies.** Keep `start`, the index where the current ball began. When `end` goes negative, the next day starts a new ball, so set `start = i`. When `end` beats `best`, record `(start, i)`. Updating only on strict improvement gives the leftmost best stretch.

**The prefix-sum view.** With `P` as in [[DS-02.01]], a stretch `[l, r]` has sum `P[r + 1] − P[l]`. For a fixed right end, the best choice is the **smallest earlier prefix**. So

`answer = max over r of (P[r + 1] − min(P[0], …, P[r]))`.

The scan keeps the running minimum of `P` in one variable. This view is useful because it generalises: add a rule on how long the stretch must be, and the minimum becomes a minimum over a window ([[SRC-02]]); count stretches with a given sum, and the minimum becomes a table of earlier prefixes ([[DS-01.03]]).

**Allowing one deletion.** A harder question: choose a non-empty stretch and you may delete **at most one** value from inside it (at least one value must remain). Keep two numbers at each position: `keep`, the best stretch ending here with nothing deleted, and `skip`, the best stretch ending here with one value deleted. Then

- `keep = max(a[i], keep + a[i])` as before;
- `skip = max(keep_prev, skip + a[i])`: either delete `a[i]` (so the stretch before it is unchanged and must be non-empty), or take `a[i]` into a stretch that already had a deletion.

The answer is the maximum of all `keep` and `skip` values. An equivalent way is to compute `f[i]`, the best stretch ending at `i`, and `g[i]`, the best stretch starting at `i`, and try deleting each interior position: `f[i − 1] + g[i + 1]`.

### The precise version

The scan:

{{code: DS-02/kadane.cpp region=best-stretch}}

The same scan, remembering where the best stretch lies:

{{code: DS-02/kadane.cpp region=with-positions}}

The prefix-sum view of the same answer:

{{code: DS-02/kadane.cpp region=prefix-view}}

And the version that allows one deletion:

{{code: DS-02/kadane.cpp region=one-removal}}

{{trace: DS-02/kadane.trace.md}}

The first table is the snowball for `2 −4 3 5 −1 4 −7 1`. The ball is `2`, then `−2` after the bad day, restarts at 3, reaches 8, 7, 11, and the best is 11 on positions 2 to 5. The program checked the scan, the prefix view and the one-removal version against slow loops on 2,000 random arrays. The last table lists a few arrays with their best plain stretch and best stretch with one deletion: for `5 −100 5` the deletion lifts the answer from 5 to 10, and for an all-negative array the answer is the largest single value, −1.

### Example 1 · Eight days of profit

The profits are `2 −4 3 5 −1 4 −7 1`. Roll the ball:

| day | value | ball after the day | best so far |
|---|---|---|---|
| 0 | 2 | 2 | 2 |
| 1 | −4 | −2 | 2 |
| 2 | 3 | 3 | 3 |
| 3 | 5 | 8 | 8 |
| 4 | −1 | 7 | 8 |
| 5 | 4 | 11 | 11 |
| 6 | −7 | 4 | 11 |
| 7 | 1 | 5 | 11 |

On day 2 the ball from day 1 was −2, which is worse than nothing, so the new ball is 3 and not `−2 + 3 = 1`. The best stretch is days 2 to 5: `3 + 5 − 1 + 4 = 11` ✓.

Check with the prefix view. `P = 0 2 −2 1 6 5 9 2 3`. The right end after day 5 gives `P[6] = 9`, and the smallest earlier prefix is `P[2] = −2`, so the sum is `9 − (−2) = 11` ✓. Same answer, same stretch: the stretch starts at day 2, the index of that smallest prefix.

### Example 2 · When everything is a loss

The values are `−3 −1 −2`. The ball after each day is `−3`, `−1`, `−2`, each time a fresh start (because every carried ball would be negative). The best is −1, the single least bad day.

An empty stretch would score 0 and beat all of these, but the statement says "non-empty", so we must take a day. The code initialises `best` with `a[0]`, not 0, for this reason. If the statement says "possibly empty, report 0 for a loss", then initialise `best = 0` and treat `ending = max(0, ending + a[i])`.

Why `a[0]` and not `LLONG_MIN` or `−∞`? Either works if used with care, but `LLONG_MIN + a[i]` overflows. Starting from the first element avoids any danger.

Note what the answer's type must be: a day's value of 10⁹ over 2 · 10⁵ days gives 2 · 10¹⁴, which needs `long long`.

### Example 3 · Delete one value

The array is `5 −100 5`. Without a deletion the best stretch is a single 5. With one deletion allowed, take the whole array and delete −100: the remaining values are `5, 5`, sum 10.

Trace the two numbers. Day 0: `keep = 5`, `skip` is not available. Day 1 (−100): `keep = max(−100, 5 − 100) = −95`, and `skip = keep_prev = 5` (delete the −100). Day 2 (5): `keep = max(5, −95 + 5) = 5`, and `skip = max(keep_prev, skip + 5) = max(−95, 5 + 5) = 10`. The best seen is 10 ✓.

The rule "a deletion needs a non-empty stretch before it" is why `skip` on day 1 uses `keep_prev` and not 0: the stretch after deletion must still hold at least one value. For `−3 −1 −2` the answer stays −1, because deleting a value from a stretch of length one would leave it empty, which is not allowed.

Two checks catch most bugs. First, with every value positive the answer should be the whole array's sum: a deletion would only lose snow. Second, with a single value the answer is that value, whatever its sign.

> [!why]
> **Why dropping a negative ball is safe.** Suppose the best stretch ending at `i − 1` has a negative total. Any stretch ending at `i` that includes it is beaten by the same stretch without that part, since removing a negative part raises the sum. So no optimal stretch ever **starts** by carrying a negative prefix. That is why a fresh start loses nothing. The prefix view says the same: for the right end `r`, the best start is the smallest earlier prefix, and the running minimum of `P` is what the dropped balls track.

### What it costs

| Task | Time | Memory |
|---|---|---|
| best stretch, non-empty | `O(n)` | `O(1)` |
| plus start and end positions | `O(n)` | `O(1)` |
| the prefix-minimum view | `O(n)` | `O(1)` |
| at most one deletion | `O(n)` | `O(1)` |
| the slow way, all pairs with prefix sums | `O(n²)` | `O(n)` |
| the slowest way, add each stretch | `O(n³)` | `O(1)` |

For `n = 2 · 10⁵` the one-pass scan makes about `2 · 10⁵` steps, while the pair method makes about `2 · 10¹⁰`.

A note for contests: the stretch values can reach `n · max|a|`. With `|a| ≤ 10⁹` and `n = 2 · 10⁵`, use `long long`.

### Where the picture breaks

- **A snowball has no length limit.** If the stretch must have at least `k` values, or at most `k`, the throw-away rule changes. The prefix view with a sliding minimum handles it ([[SRC-02]]).
- **A ball is one thing.** Asking for the best **two** stretches, or `k` stretches that do not overlap, needs more state: a table `dp[i][j]`.
- **Roads are straight.** On a circle, the best stretch may wrap around. Try the best plain stretch, and the total minus the worst plain stretch, and take the larger (with a special case when all values are negative).
- **A ball rolls forward.** The scan reads once, left to right. Questions about **many** ranges (the best stretch inside `[l, r]`) need a segment tree ([[DS-07]]).
- **Snow is added, not multiplied.** The best product of a stretch has two states, the maximum and the minimum, because a negative times a negative becomes positive.

### Common mistakes

> [!watch]
> **Starting** `best` **at 0 when the stretch must be non-empty.** Symptom: wrong answer 0 on an all-negative array. Cause: pretending an empty stretch exists. Fix: start from `a[0]`, and test `−3 −1 −2`.

> [!watch]
> **Resetting to 0 instead of to** `a[i]`. Symptom: `ending` is 0 on a day when the value is negative, which hides the true best. Cause: `ending = max(0, ending + a[i])` allows an empty stretch. Fix: `max(a[i], ending + a[i])` when non-empty is required.

> [!watch]
> **Using** `int`. Symptom: wrong answers on big inputs. Cause: the stretch sum can reach 2 · 10¹⁴. Fix: `long long` for `ending`, `best` and every sum.

> [!watch]
> **Adding to a sentinel.** If both operands are `int`, even `INT_MIN + (-1)` overflows and has undefined behaviour. For a nonempty array, start the running sum and the best sum at `a[0]` and process the rest from index 1. Choose a type wide enough for the sums.

> [!watch]
> **Allowing a deletion that empties the stretch.** Symptom: an answer too large on short arrays. Cause: deleting the only value of a stretch of length one. Fix: take `skip` only from a stretch that already has at least one value.

> [!watch]
> **Recording positions on every tie.** Symptom: a different stretch than expected, though the sum is right. Cause: updating on `>=` instead of `>`. Fix: pick one rule (strict means leftmost), and keep it.

> [!watch]
> **Updating** `best` **only when a stretch ends.** Symptom: for `1 2 3` the answer is 1 or 0. Cause: the stretch never restarts, so the last and best sum is never recorded. Fix: compare `best` with `ending` after **every** element.

### Check yourself

1. **Q1:** For `4 −5 6 −1 2 −8 3`, find the ball sizes and the best stretch.

<details class="answer">
<summary>Show answer</summary>

The ball after each day is `4, −1, 6, 5, 7, −1, 3` (day 1: `max(−5, 4 − 5) = −1`, then day 2 starts fresh at 6). The best is 7, from days 2 to 4: `6 − 1 + 2 = 7`.

</details>

2. **Q2:** What is the answer for `−8 −3 −6`, if the stretch must be non-empty? And if it may be empty?

<details class="answer">
<summary>Show answer</summary>

Non-empty: −3, the largest single value. Possibly empty: 0, by taking nothing.

</details>

3. **Q3:** Why is `max(a[i], ending + a[i])` the same as `a[i] + max(0, ending)`?

<details class="answer">
<summary>Show answer</summary>

Subtract `a[i]` from both. The first becomes `max(0, ending)`, because `max(a[i], ending + a[i]) − a[i] = max(0, ending)`. The second is `max(0, ending)` too. Both rules keep the carried total only when it is positive.

</details>

4. **Q4:** For `3 −10 4 −10 5`, what is the best stretch, and the best with one deletion?

<details class="answer">
<summary>Show answer</summary>

The best stretch is a single value, 5. With one deletion, take `4 −10 5` and delete −10 to get 9, or take `3 −10 4` and delete −10 to get 7. The best is 9.

</details>

5. **Q5:** How does the prefix view find the best stretch ending at `r`?

<details class="answer">
<summary>Show answer</summary>

The stretch `[l, r]` has sum `P[r + 1] − P[l]`. For a fixed `r` the sum is largest when `P[l]` is smallest among `P[0], …, P[r]`. The scan keeps that minimum as a running value.

</details>

6. **Q6:** What are the values of `ending` for `2 −1 3`, and what is the best sum?

<details class="answer">
<summary>Answer</summary>

`2, 1, 4`. The best sum is 4, from the whole array. The −1 is worth taking, because the 2 in front of it is larger.

</details>

### Variants and extensions

- **Length limits.** At least `k` values: use the prefix view and keep the minimum of `P[0 … r + 1 − k]`. At most `k` values: a sliding minimum with a deque ([[SRC-02]]).
- **Circular arrays.** Compare the plain best with the total minus the worst stretch.
- **Best product.** Track both the largest and the smallest product ending here.
- **Counting stretches with a given sum.** Store earlier prefix values in a map and count matches ([[DS-01.03]]).
- **Best rectangle.** Fix the top and bottom rows, add each column's values into one array, and run the scan on it: `O(n³)` for an `n × n` grid ([[DS-05]]).
- **Two stretches.** Compute best-ending and best-starting arrays, and combine them at a split point.

### What to practise next

- **Drill 1:** by hand, roll the ball on `6 −7 2 3 −1 −4 5 1` and name the best stretch.
- **Drill 2:** write the scan and test it against an `O(n²)` double loop on 2,000 random arrays with values from −10 to 10 ([[CON-03.07]]).
- **Drill 3:** write the one-deletion version and a brute force that tries every stretch and every deleted value.

### Quick recap

- `ending = max(a[i], ending + a[i])` and `best = max(best, ending)`: one pass, `O(1)` memory.
- Drop the ball when it is negative: a negative part never helps.
- Non-empty stretch: start from `a[0]`. Possibly empty: start from 0.
- The same answer is `max over r of P[r + 1] − (smallest earlier prefix)`.
- Positions: remember the day the ball started.
- One deletion: keep two numbers, `keep` and `skip`.
- Use `long long`, and test `−3 −1 −2`.
