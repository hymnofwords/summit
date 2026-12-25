---
id: DP-08.02
title: "Monotone CHT with a deque"
level: L6
hard: false
prereqs: [DP-08.01]
cues: ["monotone convex hull trick", "deque hull", "slopes sorted queries sorted", "lower envelope", "amortised O(1) hull"]
---

> [!story] The retiring shopkeepers
> Shops open in a street one after another, each with a lower price per item than the last but a higher entry fee. Customers arrive wanting more and more items.
>
> Once the big order makes a new shop cheaper than the old one, the old one is never cheapest again. It can be crossed off the list for good.

When slopes arrive in sorted order and queries in sorted order, a double-ended queue maintains the lower envelope in constant amortised time per operation.

### The picture: the lower envelope

> [!picture] Only the floor matters
> Draw all the lines; what a customer sees is the lowest one at each point.
>
> | In the street | In the structure |
> |---|---|
> | a new shop | a line added at the back |
> | a shop nobody ever chooses | a useless line, popped |
> | orders grow | queries increase |
> | closing the front shop | popping the front |

![Only the lowest line at each point matters.](img/monotone.svg)

### The idea in plain words

**Keep the lines that are lowest somewhere,** in order of slope. A new line may make the line at the back useless: pop it. Because queries only move right, a front line that has been overtaken is never needed again: pop it too.

### A tiny example by hand

Lines `y = 2x`, `y = 4`, `y = -x + 9`.

> [!pause] Before the table: predict
> For which `x` is the middle line lowest?

> [!pause] At x = 6, predict
> Which line is at the front after the pops?

<details class="answer">
<summary>Then check</summary>

`9 - x`, the only one still needed.

</details>

{{trace: DP-08/monotone.trace.md}}

`2x` is lowest up to `x = 2`, then `4` up to `x = 5`, then `9 - x`. The minimum at 0, 2, 4, 6 is 0, 4, 4, 3.

### The precise version

With slopes never increasing, for three lines `a`, `b`, `c` in order, `b` is useless if `c` overtakes `a` no later than `b` does. Cross-multiplying the intersection points avoids division:

`(c.b - a.b)·(a.m - b.m) ≤ (b.b - a.b)·(a.m - c.m)`.

Equal slopes are handled first: keep only the lower intercept. The products may exceed 64 bits, so use `__int128`.

{{code: DP-08/monotone.teach.cpp region=solve}}

Rules to remember:

1. **Slopes non-increasing** for a minimum hull as written.
2. **Queries non-decreasing.**
3. **Compare with** `<=` so that lines meeting at one point are removed.
4. **Check for an empty hull** before querying.

### Why it works

**In one breath.** A line that is popped from the back is never strictly below both neighbours, and a line popped from the front is already worse at every later query.

**In more detail.** **Back.** The intersection of `a` and `c` lies at or left of the intersection of `a` and `b`. Left of it, `a` is at most `b`; right of it, `c` is at most `b`. So `b` is nowhere strictly the smallest, and removing it changes no answer.

**Front.** If `q[1]` is at most `q[0]` at `x`, then, since `q[1]` has a smaller or equal slope, `q[1] - q[0]` does not increase as `x` grows, so it stays at most `q[0]` for all later queries.

**Check on the tiny example.** For the three lines, the middle one is lowest between 2 and 5, so it is kept. ✓

### What it costs

Each line is pushed once and popped at most once, so `n` insertions and `q` queries take `O(n + q)` in total.

### Example problem E1: lowest line at sorted points

> **Problem.** Given lines with non-increasing slopes and queries with non-decreasing `x`, print each minimum.
>
> Limits: `n, q ≤ 10` in the tests; values up to `10^12`.
>
> Example: one line `(3, 4)` at `x = 5` gives 19.

**Plan.** Add all lines, then answer in order.

**Testing.** The answers were compared with taking the minimum over every line, with repeated slopes, repeated query points and three lines through one point.

**Contest version.**

{{code: DP-08/monotone.contest.cpp region=snippet}}

### Queries in any order

If only the slopes are sorted, keep the whole hull and binary search for the query: find the first index `k` where `q[k].at(x) <= q[k+1].at(x)`. The pops at the front must then be removed, since a later query may be smaller. Each query costs `O(log n)`.

### Slopes increasing

If slopes arrive in increasing order, either insert at the front, or negate both `m` and `x`: `m x = (-m)(-x)`. The queries then run in decreasing order of `-x`, so think carefully about which end to pop, or use a Li Chao tree and avoid the question.

### Precision

Comparing intersection points as `double` is tempting and works for small values. With intercepts near `10^12` and slope differences near `10^6`, rounding can remove a line that should stay. The integer cross-multiplication is exact.

### Interleaving

In a dynamic program the order is: query with `x_i`, compute `dp[i]`, then add the line for `i`. Both monotonic conditions must hold for the whole sequence, not only at the start.

### Worked example: five lines and a binary search

Let us build a larger hull and then ask in any order. The lines arrive with falling slopes:

`5x + 0`, `3x + 2`, `x + 8`, `0x + 12`, `-2x + 30`.

Neighbouring lines meet where their values are equal. For the first two, `5x = 3x + 2` gives `x = 1`. The other meeting points are 3, 4 and 9. They rise from left to right, so every line is the lowest somewhere:

| line | lowest for |
|:---|:---|
| `5x` | `x ≤ 1` |
| `3x + 2` | `1 ≤ x ≤ 3` |
| `x + 8` | `3 ≤ x ≤ 4` |
| `12` | `4 ≤ x ≤ 9` |
| `-2x + 30` | `x ≥ 9` |

**Rising meeting points are the health check of a hull.** If two neighbouring meeting points were in the wrong order, the line between them would never be lowest and should have been popped.

Now the question `x = 6`, with binary search over five lines. Compare the middle line with its right neighbour: `6 + 8 = 14` against `12`. The right one is lower, so the answer lies further right. Among the last two, compare `12` with `-12 + 30 = 18`. The left one is lower, so the answer is 12. Two comparisons were enough for five lines. For 100,000 lines it takes about 17.

Why may you throw away half each time? Going along the hull at a fixed `x`, the values first fall and then rise. For `x = 6` they are 30, 20, 14, 12, 18. A comparison of two neighbours tells you on which side of the valley you stand.

### Worked example: a new line sweeps several away

Take the same five lines and add `-3x + 25`. Which lines survive?

- Against the last line, `-2x + 30`: the new line has a smaller slope **and** a smaller intercept. For every `x ≥ 0` it is lower. For the test, look at where the new line meets the line before, `12`: `-3x + 25 = 12` gives `x = 13/3`, about 4.33. The old meeting point of `12` and `-2x + 30` was 9. The new one lies further left, so `-2x + 30` is popped.
- Next, `12` is at the back. The new line meets `x + 8` at `4x = 17`, so at 4.25. The line `12` begins to be lowest at 4. Since 4.25 is larger than 4, the line `12` keeps the small stretch from 4 to 4.33. It stays.

The hull is now `5x`, `3x + 2`, `x + 8`, `12`, `-3x + 25`. If all queries are whole numbers, `12` is lowest only at `x = 4`, where `x + 8` also gives 12. It does no harm to keep it. That is why the test may use exact fractions even for whole-number queries: a line kept too long costs a little time, but a line removed too early gives a wrong answer.

One new line can pop many old ones, up to all but one. But each line can be popped only once in its life. So 100,000 insertions cause at most 100,000 pops in total, no matter how they are spread.

### Pointer or binary search?

| slopes | queries | method | per query |
|:---|:---|:---|:---|
| sorted | sorted the right way | move the front | constant on average |
| sorted | any order | binary search on the hull | `O(log n)` |
| any order | known beforehand | sort the lines first, then as above | `O(log n)` |
| any order | mixed with insertions | Li Chao tree | `O(log C)` |

If you are not completely sure that the queries are sorted, choose the binary search. For `n = 10^6` the difference is some tens of milliseconds. A wrong assumption costs the whole task.

Write the choice into a comment above the code, together with the reason: "slopes fall because the prefix sums rise". A month later you will be glad of it.

### Where the picture breaks

> [!picture] Where the street differs
> The deque depends on one-way order.
>
> | The picture says | What to remember |
> |---|---|
> | closed shops never reopen | false if a smaller query can come later |
> | new shops are always cheaper per item | slopes must be sorted |
> | a list is enough | arbitrary insertion needs a balanced tree or Li Chao |
> | ties do not matter | equal slopes need a special case |

### Mistakes and misconceptions

> [!watch] A comparison that points the wrong way
> With `2x`, `4` and `9 - x`, the middle line is lowest from 2 to 5. If the test is turned round, it is removed, and at `x = 3` you get 6 instead of 4. Test three lines by hand, one that stays and one that must go.

> [!watch] Dividing to find the crossing points
> Take `2x + 1`, `0` and `-2x + 1`. They cross at -0.5 and 0.5, and integer division makes both 0. The middle line seems to have no room and is removed. But at `x = 0` it is the lowest: 0 against 1. Multiply crosswise instead of dividing.

> [!watch] Overflow in the cross product
> Intercepts near 10^18 times slope differences near 10^6 give 10^24. In 64 bits the sign may flip, and a good line disappears. Use `__int128` for the two products.

> [!watch] Popping the front for unsorted queries
> Ask at 6 first: `2x` and `4` are popped, and `9 - x` stays. If the next query is 1, you get 8 instead of 2. There is no warning. Pop only when the queries never go left; otherwise use binary search on the hull.

> [!watch] Two lines with the same slope
> `2x + 5` and `2x + 1` never cross. The test with crossing points has nothing to compare, and the worse line may stay at the back, where it blocks better ones. Handle it first: keep only the smaller intercept.

> [!watch] Asking an empty deque
> For the first stone there is no line yet, and `front()` on an empty deque may return anything. Insert the line of the start before the loop, and begin the loop at the second element.

> [!watch] Removing lines in front before the question is known
> Line 1 is worse than line 2 at `x = 5`, but at `x = 3` it is still the best. If you remove it before you know the next `x`, the minimum is gone. Test at the front only with the **current** question.

### Check yourself

**1. Predict.** Minimum of `2x` and `4` at `x = 1`?

<details class="answer">
<summary>Compare</summary>

2: at `x = 1` the first line has the value 2, the second always 4. From `x = 2` on, the second one is better.

</details>

**2. True or false.** Each line can be popped many times.

<details class="answer">
<summary>Once</summary>

False. A popped line never comes back, so there are at most as many pops as insertions.

</details>

**3. Find the bug.** `while (q.size() >= 2 && q[0].at(x) <= q[1].at(x)) q.pop_front();`

<details class="answer">
<summary>Direction</summary>

At the front the **later** line is better or equal here, so the condition must be `>=`. As written, it discards the better line.

</details>

**4. What changes if....** queries are not sorted?

<details class="answer">
<summary>Search</summary>

Then a line in front may become useful again, so nothing may be removed there. Keep the whole hull, and find the right line by binary search over the crossing points.

</details>

**5. Compute by hand.** Where do `4` and `9 - x` meet?

<details class="answer">
<summary>Solve</summary>

`x = 5`.

</details>

**6. Explain it back.** Why is the amortised cost constant?

<details class="answer">
<summary>Count pops</summary>

Every line enters once and leaves at most once. So `n` lines cause at most `2n` steps in total.

</details>

### Worked example: the deque by hand

Insert `(2, 0)`, then `(0, 4)`, then `(-1, 9)`.

- The first two lines go straight in.
- For the third, test whether `(0, 4)` is useless between `(2, 0)` and `(-1, 9)`: `(9 - 0)·(2 - 0) = 18` against `(4 - 0)·(2 - (-1)) = 12`. Since 18 is more than 12, the middle line has its own interval and stays.

Now query `x = 0`: the front gives 0, the next gives 4, keep the front. Query `x = 4`: front 8, next 4, pop. Then front 4, next 5, keep: answer 4. Query `x = 6`: front 4, next 3, pop: answer 3.

Had the third line been `(-1, 5)`, the test would read `5·2 = 10 ≤ 12`, and `(0, 4)` would be removed: at no point is it strictly below both `2x` and `5 - x`.

### Debugging a hull

When answers differ from the brute force, print the deque after each insertion. A line with a larger slope after a smaller one means the order assumption is broken. A query result smaller than the brute force is impossible, so a too-large result means a useful line was popped: check the inequality direction and the overflow.

**7. True or false.** The back of the deque holds the smallest slope.

<details class="answer">
<summary>Order</summary>

True for a minimum and slopes that are added in falling order. New lines come at the back and are the best for large `x`.

</details>

### Change one thing

Ask for the maximum. Predict the change. Negate slopes and intercepts on insert and negate the answer; slopes then must be non-decreasing in the original data.

### Variants and extensions

- **Queries in any order.** Keep all lines of the hull and find the right one by binary search in `log n`.
- **Lines that move.** If the point of the query shifts for everybody as time goes on, a kinetic segment tree stores when the winner changes next ([[DS-17.07]]).
- **Geometric convex hull** as the same idea on points.
- **Hulls in a segment tree.** Each node stores the hull of its lines. A range query asks `log n` hulls.

### What to practise next

- Draw five lines and find the envelope by hand.
- Code the hull and test against brute force.
- Continue with the Li Chao tree.

### Quick recap

- Sorted slopes, sorted queries.
- Pop useless lines at the back.
- Pop beaten lines at the front.
- Amortised constant time.
