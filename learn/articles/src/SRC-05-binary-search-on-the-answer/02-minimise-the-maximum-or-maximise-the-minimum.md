---
id: SRC-05.02
title: "Minimise the maximum or maximise the minimum"
level: L3
hard: false
prereqs: [SRC-05.01]
cues: ["minimise the maximum", "maximise the minimum", "smallest possible largest", "largest possible smallest", "min max binary search", "max min binary search", "aggressive cows style placement", "spread tents as far apart as possible", "invert the question", "optimisation to decision", "first true or last true", "choose the search range", "greedy placement check", "largest minimum distance"]
---

> [!story] Tents on a river bank
> A scout leader has three tents and a river bank with six pegs at fixed places: 1, 2, 4, 8, 9 and 12 metres from the bridge. The tents must be pitched on pegs, and the leader wants them as far apart as possible, so that each tent has room for its guy ropes. To be exact, she wants the **smallest** gap between two neighbouring tents to be as **large** as she can make it.
>
> She could try every way to choose three pegs from six. There are 20 ways, which is fine. Then the camp site is rebuilt with 200,000 pegs and 50,000 tents, and the number of ways is beyond counting. She needs a better method. She takes a rope, holds it at some length `d`, and asks a simpler question: "Can I pitch all the tents so that no two are closer than this rope?"

Two phrases in a problem statement should wake up the idea from [[SRC-05.01]]: **"minimise the maximum"** and **"maximise the minimum"**. They look like difficult optimisation, but they hide a yes/no question. This article shows how to find it, which way the yes/no flips, and how to choose the range of the search.

### The picture: a rope of fixed length stepping along the pegs

> [!picture] The rope as a step
> The leader holds a rope of length `d`. She puts the first tent at the first peg. Then she walks along the bank, and each time she meets a peg at least one rope length away from the last tent, she pitches a tent there. If she runs out of pegs before she has pitched all tents, the rope was too long. A shorter rope always makes it easier.
>
> | On the river bank | In a program |
> |---|---|
> | a rope of length `d` | the guess `x = d` |
> | "can all the tents be pitched with gaps at least `d`?" | the check `ok(d)` |
> | the first tent at the first peg | start the greedy walk from the smallest position |
> | pitching a tent at the next peg that is far enough | take the next position with `pos - last >= d` |
> | a short rope: everything fits | `ok(d)` is true for small `d` |
> | a long rope: not enough pegs | `ok(d)` is false for large `d` |
> | the longest rope that still works | the answer: the **last** yes |

![A row of six pegs at 1, 2, 4, 8, 9 and 12. Tents stand on pegs 1, 8 and 12, with brackets showing gaps of 7 and 4, both at least the rope length 4.](img/tents.svg)

The check flips from yes to no (the opposite way from the oven). Short ropes work, long ropes do not, and the answer is the last rope that works.

### The idea in plain words

**Turn "best" into "good enough".** Suppose you want the largest possible smallest gap. Ask instead, for a number `d`: *is there a way to pitch the tents so that every gap is at least `d`?* This is a yes/no question. If the answer is yes for `d`, it is also yes for every smaller number, because a gap that is at least `d` is also at least `d - 1`. So the verdicts read yes, yes, yes, no, no, no, and the last yes is the answer.

PAPS puts the same thing in another way ([[book:PAPS:194|(PAPS §10.3.1)]]): replace the question "what is the maximum?" by the function "how well can we do at level `x`?", which is monotone, and search for the place where it crosses the target.

**The two shapes.**

| The statement says | The question to ask | The verdicts read | You want | Template |
|---|---|---|---|---|
| minimise the **maximum** | "can everything be at most `x`?" | no, no, yes, yes | the first yes | `firstTrue`, answer `hi` |
| maximise the **minimum** | "can everything be at least `x`?" | yes, yes, no, no | the last yes | `lastTrue`, answer `lo` |

Check the pair of words and pick the row. For "minimise the maximum": a bigger allowance makes it easier, so verdicts go from no to yes. For "maximise the minimum": a bigger demand makes it harder, so verdicts go from yes to no.

**The check is usually greedy.** Even when you know the target `d`, you still must find out whether an arrangement exists. In many problems a simple greedy walk does it. For the tents: pitch a tent at the leftmost peg, then at each next peg that is far enough from the last tent. [[SRC-05.03]] uses the same idea for cutting a line into pieces.

**Choosing the range.** A search needs two markers: one that is surely a yes and one that is surely a no. For "largest minimum gap with `k` tents":

- A gap of 0 is always possible, so `lo = 0` is a yes. (It is imaginary: no real check is done at 0.)
- With `k` tents there are `k - 1` gaps, and together they fit inside the span `max - min`. So the smallest gap is at most `(max - min) / (k - 1)`. One more than that, `hi = (max - min) / (k - 1) + 1`, is surely a no.

A loose bound such as `hi = max - min + 1` also works and costs only a few more checks. Prefer a bound that you can *explain*, and put the reason in a comment.

### A tiny example by hand

The pegs are 1, 2, 4, 8, 9 and 12, and there are three tents. The span is 11, so the gap is at most `11 / 2 = 5`, and `hi = 6` is a sure no. The markers start at `lo = 0` and `hi = 6`.

{{trace: SRC-05/tents.trace.md}}

At gap 3 the greedy walk pitches tents at 1, 4, 8 and 12: four tents, enough, so `lo = 3`. At gap 4 it pitches at 1, 8 and 12: three tents, enough, so `lo = 4`. At gap 5 it finds 1 and 8, and no peg is at least 13: two tents, not enough, so `hi = 5`. The markers are neighbours, and the largest gap that works is 4. Look again at the picture: the tents on 1, 8 and 12 have gaps 7 and 4, and the smallest is 4.

Notice that the walk at gap 3 pitched *four* tents although only three were needed. "At least `k`" is the right test, not "exactly `k`": if four tents fit with gap 3, three tents fit too (take any three of them), so the verdict is yes.

### The precise version

The loop is the mirror image from [[SRC-05.01]]: the markers are a yes (`lo`) and a no (`hi`), and the answer is `lo`.

{{code: SRC-05/snippets.cpp region=last-true}}

For the tents it becomes the following. The check `canPlace(d)` is the greedy walk, and the call to the template passes it as `ok`.

**Pitching the tents.**
1. Sort the positions (the walk needs the order along the bank).
2. Place a tent at the first position and remember its place as `last`.
3. For each further position `x`, if `x - last >= d`, place a tent there and set `last = x`.
4. The check is true if at least `k` tents were placed.

**The search.** `lo = 0`, `hi = (max - min) / (k - 1) + 1`. While `hi - lo > 1`: `mid = lo + (hi - lo) / 2`; if `canPlace(mid)` then `lo = mid` else `hi = mid`. Print `lo`.

You will see the complete program in the example problem below.

### Why it works

**The search.** The invariant is the mirror of the one in [[SRC-05.01]]: `lo` is a yes (or imaginary), `hi` is a no (or imaginary), and the last yes is in `[lo, hi)`. A yes at `mid` means every smaller gap is a yes too, so the last yes is at least `mid`: move `lo` there. A no at `mid` means every larger gap is a no, so the last yes is below `mid`: move `hi` there.

**Why the greedy check is right.** Suppose some set of `k` pegs has all gaps at least `d`. We must show that the greedy walk, which always takes the leftmost possible peg, also gets at least `k` tents. This is a "stays ahead" argument ([[GRD-02.01]]). Let the good set be `g_1 < g_2 < ... < g_k` and the greedy tents be `t_1 < t_2 < ...`.

- `t_1` is the very first peg, so `t_1 <= g_1`.
- If `t_i <= g_i`, then `g_{i+1} >= g_i + d >= t_i + d`. So `g_{i+1}` is a peg that is far enough from `t_i`, and the greedy, which takes the leftmost peg that is far enough, picks one at or before it: `t_{i+1} <= g_{i+1}`.

By induction the greedy has at least `k` tents. So if any arrangement works at `d`, the greedy finds one, and when no arrangement works the greedy cannot find one either, because it builds a valid arrangement by construction. The check is exact.

**Check on the tiny example.** At gap 4 the greedy tents are at 1, 8, 12. The good set `{1, 8, 12}` is the same. At gap 5 the greedy stops after 1 and 8. No set of three pegs has all gaps at least 5. With the first tent at peg 1, the second must be at 6 or later (so at 8, 9 or 12), and the third at least 5 beyond it, so at 13 or later. There is no such peg. Starting from a later peg only pushes the tents further right.

### What it costs

Sorting costs `O(n log n)`. Each check is one pass, `O(n)`. The search makes `O(log(span))` checks. The total is `O(n log n + n log span)`. For `n = 2·10^5` and positions up to 10^9 that is about 3.5 million steps for the sort plus 6 million for the search.

### Example problem E1: tents on a line

> **Problem.** There are `n` pegs at distinct integer positions, and `k` tents with `2 <= k <= n`. Pitch the tents on `k` different pegs so that the smallest gap between two neighbouring tents is as large as possible. Print that gap.
>
> Limits: `2 <= k <= n <= 2·10^5`, positions between 1 and 10^9.
>
> Sample input: `5 3` and `1 3 8 14 20`. Sample output: `7`.

**Plan.**
1. Sort the positions.
2. **Check.** `canPlace(d)`: the greedy walk above. It is one pass.
3. **Monotone?** If gap `d` works, gap `d - 1` works with the same tents. So the verdicts read yes, ..., yes, no, ..., no.
4. **Range.** `lo = 0` (yes, imaginary), `hi = (max - min) / (k - 1) + 1` (no).
5. **Search** for the last yes.

{{code: SRC-05/tents.teach.cpp region=solve}}

For the sample, the gap 7 works: tents at 1, 8 (gap 7) and 20 (gap 12). Gap 8 fails: after 1 comes 14 (gap 13), then 20 is only 6 away. The answer is 7.

The program was compared with a brute force that tries every choice of `k` pegs out of at most 12, and takes the best smallest gap. 1,000 random inputs agreed, and 8 hand-made ones. The random inputs have 2 to 12 pegs, a random `k`, and positions in 1 to 20, 1 to 1000 or 1 to 10^9, always distinct and in shuffled order. The hand-made ones cover `k = 2` on two pegs, `k = n`, pegs that must be sorted first, a span of 10^9 and a bank with consecutive pegs.

**Cost.** `O(n log n + n log span)`. The check uses differences of at most 10^9, which fit in `long long` with room to spare.

**Contest version.** The jump-halving form for "largest `x` with `ok(x)`" is short.

{{code: SRC-05/tents.contest.cpp region=snippet}}

The jump `b` starts at the whole span and halves; the inner loop walks while the landing spot is still a yes. It passed the same tests.

### Where the picture breaks

- **Tents are not points.** Real tents have width, and a gap measured between pegs does not leave room for them. A problem with sizes needs the sizes added to the check.
- **The rope walks one way.** The greedy walk from left to right works because positions are on a line. On a plane or a graph, "far enough" has no left-most choice, and the greedy check is different or does not exist.
- **Any** `k` **of the pegs will do.** If the problem forces specific pegs to be used, the leftmost-first argument fails.
- **The answer is a gap, not a peg.** The search returns a distance. If you need the actual positions, run the greedy walk once more at the final `d`.

### Mistakes and misconceptions

> [!watch] Mixing up the two directions
> "Minimise the maximum" wants the first yes (`hi`); "maximise the minimum" wants the last yes (`lo`). Write which one you need in a comment before the loop, and check the verdicts' direction on a tiny case.

> [!watch] Strict instead of non-strict comparison in the check
> The rule is "at least `d` apart", so `x - last >= d`. With `>` the check answers a different question, and the final answer is one too small. In the sample it would print 6.

> [!watch] Forgetting to sort
> Stalls at 1, 8, 2: the walk places a cow at 1, then at 8, and skips 2. For the distance 1 it counts 2 cows, but 3 fit. The walk goes along the line, so the positions must be in order.

> [!watch] A range that is too small
> The largest-true loop excludes its upper marker from the candidates. With pegs at 1 and 8 and two tents, gap 7 works. Starting at `hi = 7` can only return a value up to 6. Use `hi = 8` here, one more than the full span.

> [!watch] Dividing by `k - 1` when `k = 1`
> This problem requires at least two tents. With one tent there is no neighbouring pair, so the minimum gap has no defined value. If a variant allows `k = 1`, follow its rule for that case before searching. Changing the upper bound alone cannot define the missing gap.

> [!watch] Testing for exactly `k` tents
> The check is "at least `k` tents fit". If more fit, fewer fit as well. Writing `== k` makes the verdicts non-monotone.

> [!watch] Thinking the greedy walk needs the best peg
> The walk always takes the first peg that is far enough, and that is right. Trying to pick "better" pegs (for example the ones in the middle) is slower and does not help.

### Check yourself

**1. Predict.**
The pegs are 1, 5, 6, 10 and there are three tents. What is the largest possible smallest gap?

<details class="answer">
<summary>Show answer</summary>

4. At gap 4 the greedy walk pitches tents at 1, 5 and 10 (the peg 6 is only 1 from 5, and 10 is 5 from 5). At gap 5 it pitches at 1, 6 and then needs a peg at 11 or more: only two tents. So the answer is 4.

</details>

**2. Find the bug.**
A student writes the check as `if (x - last > d) { ++placed; last = x; }`. On pegs 1, 2, 4, 8, 9, 12 with three tents, what does the search print?

<details class="answer">
<summary>Show answer</summary>

3. The strict comparison means "more than `d`", so a gap of exactly 4 does not count and the check at `d = 4` fails: the walk picks 1, 8 and then 12 is only 4 away. So the last yes is 3, which is one too small.

</details>

**3. Choose the range.**
With `k` tents on `n` pegs between positions 5 and 905, what are safe `lo` and `hi` for `k = 4`?

<details class="answer">
<summary>Show answer</summary>

`lo = 0`. The span is 900, there are 3 gaps, and the smallest gap is at most `900 / 3 = 300`. So `hi = 301` is a sure no. (`hi = 901` also works, with a few more checks.)

</details>

**4. Which template?**
"Minimise the largest bucket" or "maximise the smallest gap": which statement uses `firstTrue` and which `lastTrue`?

<details class="answer">
<summary>Show answer</summary>

"Minimise the largest" uses `firstTrue`: the question is "can everything be at most `x`?", and the verdicts read no, ..., no, yes, ..., yes. "Maximise the smallest" uses `lastTrue`: the question is "can everything be at least `x`?", and the verdicts read yes, ..., yes, no, ..., no.

</details>

**5. Count the checks.**
For the sample bank with positions up to 10^9 and `n = 2·10^5`, about how many steps does the search make, not counting the sort?

<details class="answer">
<summary>Show answer</summary>

About 30 checks (the range is about 10^9 for `k = 2`), each a pass over 2·10^5 pegs: six million steps.

</details>

**6. Why does greedy work?**
In one sentence, why is it enough to take the leftmost peg that is far enough?

<details class="answer">
<summary>Show answer</summary>

Any valid arrangement can be shifted so that each tent sits on the leftmost possible peg without breaking the gaps; the greedy tents are never to the right of the matching tents of any valid arrangement, so the greedy never runs out before the other one does.

</details>

### Variants and extensions

- **Minimise the maximum on the tents' own problem.** Place `k` tents to minimise the largest distance from any peg to its nearest tent. The check changes (cover all pegs within `d`), and the search is a first-true.
- **Real positions.** The same search on a real range with a fixed number of rounds ([[SRC-05.04]]).
- **Circular banks.** Cut the circle at a peg and handle the wrap-around gap.
- **Several kinds of items.** If tents of different sizes need different gaps, add the sizes inside the check.
- **A check that is not greedy.** Sometimes the check needs a more careful algorithm (a matching, a flow, a shortest path). The search stays the same ([[SRC-05.05]]).

### What to practise next

- **Drill 1:** write `canPlace` for tents of width `w` (a tent occupies the interval `[x, x + w)` and two tents may not overlap) and use it to find the largest `w` that lets `k` tents fit on the pegs.
- **Drill 2:** change the story to "minimise the largest distance from a peg to the nearest tent" for `k` tents on the pegs. Which template do you need, and what is the check?
- **Drill 3:** run the tents program on pegs 1 to 12 with `k` from 2 to 12 and print the answers. Do they fall as `k` grows? Why must they?

### Quick recap

- "Minimise the maximum" and "maximise the minimum" are signs of binary search on the answer.
- Ask the *decision* version: can everything be at most `x` (first yes), or at least `x` (last yes)?
- Pick the template from the pair of words. Write the direction in a comment.
- The check is often a greedy walk. Prove it with a stays-ahead argument.
- Choose the range with a reason: a sure yes for one marker and a sure no for the other (they may be imaginary).
- The cost is the cost of the check times the number of rounds, about 30 to 60.
