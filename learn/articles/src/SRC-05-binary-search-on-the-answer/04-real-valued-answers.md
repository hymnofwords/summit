---
id: SRC-05.04
title: "Real-valued answers"
level: L3
hard: false
prereqs: [SRC-05.03]
cues: ["real-valued answers", "binary search on real numbers", "bisection with a check", "fixed number of rounds", "absolute and relative error", "floating point check", "longest equal pieces", "cut ribbons into equal pieces", "simulation check", "smallest capacity as a real number", "scale to integers", "how many rounds are enough", "epsilon loop", "print with enough digits"]
---

> [!story] Equal pieces of ribbon
> Mia is making bows for a party. She has three ribbons, 4.5, 7.2 and 3.1 metres long, and she needs five pieces of exactly the same length. Leftovers go in the bin, and a piece may not be glued together from two ribbons. She wants the pieces as **long** as possible.
>
> The answer is not a whole number. She cannot try every length, because between 2 and 3 metres there are endless lengths. But she notices the oven-dial pattern again: if pieces of length 2.4 metres work, then pieces of 2 metres work too, since shorter pieces fit more often. A length that is too long gives too few pieces, and a length that is short enough gives enough. So she starts with a wide range of lengths and keeps halving it.

The idea of [[SRC-05.01]] does not need whole numbers. It needs a range, a check, and a verdict that flips once. This article moves the search from integers to real numbers, and then deals with the two things that go wrong there: how long to keep halving, and what to do when the check is a computer simulation that is only accurate up to rounding.

### The picture: folding a strip of paper

> [!picture] A strip that gets folded in half, again and again
> Draw the range of possible lengths as a long strip of paper, from 0 to 8.2 metres. Fold it in the middle and test the fold line: is a piece of that length long enough to give five pieces? If yes, the answer is at that length or longer, so the shorter half is of no further use for the maximum, and you keep the upper half. If no, you keep the lower half. After each fold the strip is half as wide, and the answer stays inside.
>
> | With the strip | In a program |
> |---|---|
> | the whole strip | the range `[lo, hi]` of possible answers |
> | the fold line | `mid = (lo + hi) / 2` |
> | "do pieces of this length give at least five?" | the check `pieces(mid) >= M` |
> | keeping the upper half | `lo = mid`: the answer is at least `mid` |
> | keeping the lower half | `hi = mid`: the answer is below `mid` |
> | a strip thinner than a hair | `hi - lo` smaller than the accuracy you need |
> | the answer inside the strip | the invariant: `lo` is feasible, `hi` is not |

![Five bars show the range of lengths shrinking: from 0 to 8.2, then 0 to 4.1, then 2.05 to 4.1, then 2.05 to 3.075, then 2.05 to 2.5625. A dashed line at 2.4 stays inside the highlighted part every time.](img/fold.svg)

With integers the strip had a smallest unit, and the search ended when the markers were neighbours. With reals there is no neighbour, so the search ends when the strip is thin enough.

### The idea in plain words

**Invert the question.** The problem asks for the largest length. Asking "how many pieces of length `L` can we cut?" is easy: ribbon `r` gives `floor(r / L)` pieces, and the total is the sum over ribbons. This count never goes up when `L` goes up, so "the count is at least `M`" reads yes, yes, ..., no, no. We want the last yes. This inversion is how [[book:PAPS:195|(PAPS §10.3.1)]] solves the same kind of problem.

**Halve a real range.** Keep `lo` where the check is yes and `hi` where it is no. Try `mid`. Move the right marker. The strip has width `hi - lo`, and it halves each round.

**How many rounds?** After `t` rounds the width is the start width divided by `2^t`. To get below an accuracy `eps` you need `t >= log2(width / eps)`. Here is how that looks.

{{code: SRC-05/checks.run.md}}

The second table shows that a width of 10^9 and an accuracy of 10^-9 need 60 rounds. Because a `double` carries about 16 significant digits, rounds beyond 60 or so change nothing: the markers are already neighbouring doubles. A **fixed number of rounds** (60 to 100) is the safest rule. CP4 mentions both styles ([[book:CP4-1:181|(CP4 §3.3.1)]]): loop while the width is above some `eps`, or loop a fixed number of times. The first can run forever by accident, as shown in [[SRC-03.04]] where the width never falls below an `eps` that is smaller than the gap between doubles. The second always stops.

**What accuracy does the statement ask for?** If either absolute or relative error up to `10^-6` is accepted, absolute error is easier to satisfy near zero. For a true answer of `10^-6`, an error of `10^-9` passes the absolute test even though the relative error is `10^-3`. For an answer of `10^9`, an error of 1 passes the relative test. Read the exact condition before choosing the number of rounds and output digits.

**Or avoid reals altogether.** If all the input numbers are multiples of 0.01 and the answer is wanted to two decimals, search over **whole hundredths** with an exact integer check. There is no floating-point noise at all. The brute-force program used to test the ribbons example below does this.

**A check that is a simulation.** Often the check is a small simulation, and the unknown is a real number. CP4's example is a jeep crossing a desert ([[book:CP4-1:180|(CP4 §3.3.1, "Binary Search the Answer")]]): the events are driving, leaks, gas stations and a mechanic, and the unknown is the smallest tank. If the tank size is known, the trip is a plain simulation. Bigger tanks never do worse, so the verdict flips once. Here is a version with the events written as data.

{{code: SRC-05/snippets.cpp region=tank-check}}

The search over the tank size is the real-valued first-yes loop.

{{code: SRC-05/snippets.cpp region=tank-search}}

### A tiny example by hand

Ribbons 4.5, 7.2 and 3.1 metres, five pieces wanted. The longest ribbon is 7.2, so no piece can be longer; `hi = 8.2` is a sure no (`floor(r / 8.2) = 0` for every ribbon), and `lo = 0` is a yes (arbitrarily short pieces give arbitrarily many). The first ten rounds:

{{trace: SRC-05/ribbons.trace.md}}

In round 1 the middle is 4.1: the ribbons give 1, 1 and 0 pieces, which is two. That is below five, so `hi = 4.1`. In round 2 the middle is 2.05, which gives 2, 3 and 1: six pieces, yes, so `lo = 2.05`. Rounds 3 and 4 give 4 pieces (no). Round 5 gives 5 pieces (yes) at 2.3062. Round 6 at 2.4344 gives four (no). The strip keeps shrinking around 2.4. The true answer is exactly 2.4: cut the 7.2 metre ribbon into three pieces of 2.4, the 4.5 metre ribbon into one, and the 3.1 metre ribbon into one.

**Why 2.4?** The best length is always one ribbon divided into a whole number of pieces: `r / c`. Any longer, and some ribbon would give one piece fewer. This fact is used by the brute-force check in the stress test.

Here is the tank example as a trace. The trip has a drive of 10 kilometres at 1 litre per kilometre, a leak starts (it adds 0.5 litre per kilometre), a drive of 8 kilometres, a fill-up, a drive of 12 kilometres, a mechanic who fixes the leak, and a final drive of 6 kilometres.

{{trace: SRC-05/tank.trace.md}}

With a tank of 20 litres the car is empty in the second drive. With 23 it reaches the fill-up but is empty before the end. With 24 it arrives with exactly 0.0 litres left. The smallest tank is 24, the longest stretch between fills (22 before the fill-up and 24 after it, so the maximum is 24). The bisection finds the 24 to within 10^-9 using the same check.

### The precise version

For ribbons the whole program is short. The check returns the number of pieces as a `double`.

**Why a** `double` **for the count?** The count can be huge. With very short pieces `floor(r / L)` can be 10^12 per ribbon, and converting it to `long long` is safe, but adding many of them could overflow. We only compare the count with `M`, so a `double` (which keeps 15 digits exactly) is enough.

**The loop.**

1. `lo = 0`, `hi = max ribbon + 1`.
2. Repeat 100 times: `mid = (lo + hi) / 2`; if `pieces(mid) >= M` then `lo = mid` else `hi = mid`.
3. Print `lo`.

The loop invariant is that `lo` gives at least `M` pieces (or is the imaginary 0) and `hi` gives fewer.

### Why it works

**Real-valued invariant.** At the start of each round, `lo` is feasible (or 0), `hi` is infeasible, and the answer `A` (the largest feasible length) satisfies `lo <= A < hi`. If `mid` is feasible then, by monotonicity, `A >= mid`: set `lo = mid`. If not, `A < mid`: set `hi = mid`. The width halves every round, and `lo` is within `hi - lo` of `A` at all times.

**What if the check is a little wrong?** In floating point the check can be wrong right next to the boundary: `0.3 / 0.1` is `2.9999999999999996` in `double`, so `floor` gives 2 although the exact answer is 3. Such a mistake can only happen when `mid` is within a few units of the last digit from a place where the count changes, which is the boundary itself or a point right next to it. A wrong verdict there moves a marker by a wrong amount of at most that distance. So the final answer is still within a few units of the last digit of the true answer. The errors do not accumulate, and they never throw the search into the wrong half: the verdicts far from the boundary are right.

**Check on the tiny example.** The count at 2.4 is exact 5 in theory, and floating point may report 4 or 5 there. Either way the search ends at 2.4 within 10^-15, and the printed answer `2.400000000` agrees with the exact one.

**Where the rounds come from.** In exact arithmetic a starting width `G` shrinks to `G / 2^t` after `t` rounds. For `G = 10^6` and 100 rounds that is about `7.9 · 10^-25`. A `double` can represent a number that small, but near 1 the gap to the next larger value is about `2.22 · 10^-16`. Once the endpoints are neighbours, rounding the midpoint back to an endpoint prevents further progress.

### What it costs

`O(C · rounds)` where `C` is the cost of the check. With 100 rounds and a check of `n` steps: `100 n`. For `n = 10^4` ribbons, that is a million steps. If time matters, 60 rounds is enough for absolute error 10^-9 on a width of 10^9.

### Example problem E1: ribbon pieces

> **Problem.** There are `n` ribbons with real lengths `r_1, ..., r_n`. Cut `M` pieces of the same length `L` from them, taking at most `floor(r_i / L)` pieces from ribbon `i`. Print the largest possible `L`. An answer with absolute or relative error at most 10^-6 is accepted.
>
> Limits: `1 <= n <= 10^4`, `1 <= M <= 10^9`, `0 < r_i <= 10^6` (given with two decimals).
>
> Sample input: `3 4` and `2.5 4.0 6.2`. Sample output: `2.5`.

**Plan.**
1. **Check.** `piecesAt(L)`: the sum of `floor(r / L)`.
2. **Monotone?** A longer piece never gives more pieces, so "at least `M` pieces" reads yes, ..., yes, no, ..., no. We want the last yes.
3. **Range.** `lo = 0`, `hi = max r + 1`.
4. **Search** with 100 fixed rounds.

{{code: SRC-05/ribbons.teach.cpp region=solve}}

For the sample, length 2.5 gives `1 + 1 + 2 = 4` pieces. A little more than 2.5, such as 2.51, gives `0 + 1 + 2 = 3`. So 2.5 is the largest length that gives four pieces.

The program was compared with an exact brute force. It reads the lengths as whole hundredths, tries every candidate `r_i / c` for `c` up to `M`, and counts the pieces with integer arithmetic only. 1,000 random inputs agreed within 10^-6 (they agreed far more closely), and 8 hand-made ones too. The random inputs have 1 to 6 ribbons, `M` up to 12 or 40, and lengths up to 5, 30 or 10^6 metres. The hand-made ones cover one ribbon with `M = 1` and `M = 7`, two equal ribbons, tiny lengths of 0.01, a huge ribbon next to a tiny one, and `M = 1` with several ribbons (the answer is the longest ribbon).

**Cost.** `O(n · 100)`, a million steps.

**Contest version.** A reusable function for a real-valued last-yes search with 60 rounds.

{{code: SRC-05/ribbons.contest.cpp region=snippet}}

The function takes `lo`, `hi` and the check. The line `(ok(mid) ? lo : hi) = mid;` assigns to whichever marker agrees with the verdict. It passed the same tests.

### Where the picture breaks

- **Paper folds only so far.** After about 7 folds a real strip is thick, and a `double` has the same kind of limit: about 53 halvings from any starting width. More rounds do nothing.
- **A fold line has no width.** In a program the check at `mid` is evaluated with rounding, so a verdict at a point very close to the boundary may be wrong.
- **Not every real-valued problem is monotone.** A check with a bump (yes, no, yes) has no halving rule. Make sure the check is monotone over the range, not only at the answer.
- **Pieces are whole.** The answer is a length, but the count is an integer; the staircase shape of the count is why the best length is of the form `r / c`.

### Mistakes and misconceptions

> [!watch] A loop that runs until the width is below `eps`
> With `eps` smaller than the gap between neighbouring doubles at the markers, `hi - lo` never gets below `eps` and the loop never ends. Use a fixed number of rounds.

> [!watch] Too few rounds
> 30 rounds on a width of 10^9 leave a width of about 1. An answer that is correct only to the nearest whole number is wrong when the statement asks for six decimals.

> [!watch] Comparing doubles with `==`
> Never test whether the count is exactly `M` or whether a double equals a target. Test `>=` or `<=`. The verdict in the check must be an inequality.

> [!watch] A start range that does not contain the answer
> If `hi` is a feasible length, the search can never move past it, and it returns a value slightly under `hi`. In the ribbon problem `hi = max r` is feasible when `M = 1`, since the longest ribbon itself gives a piece. Use `max r + 1`.

> [!watch] Overflow when converting a huge count
> With `L` tiny, `floor(r / L)` can exceed what `long long` holds. Accumulate in a `double`, or stop adding when the sum already reaches `M`.

> [!watch] Printing too few digits
> `cout` prints 6 significant digits by default. Use `printf("%.9f")` or `setprecision(9)`, so that the printed number is accurate to the degree that the search was.

> [!watch] Using `float`
> `float` carries only 7 digits. Use `double` (or `long double`) throughout, including in `scanf`: the format `%lf` reads a double, `%f` reads a float.

### Check yourself

**1. Predict.**
For ribbons 4.5, 7.2 and 3.1, how many pieces do you get at length 2.4, and at length 2.5?

<details class="answer">
<summary>Show answer</summary>

At 2.4: `floor(4.5 / 2.4) = 1`, `floor(7.2 / 2.4) = 3`, `floor(3.1 / 2.4) = 1`: five pieces. At 2.5: `1 + 2 + 1 = 4` pieces. So 2.4 works and 2.5 does not for five pieces.

</details>

**2. Count the rounds.**
The range has width 10^6 and you want an absolute error of 10^-6. How many rounds do you need?

<details class="answer">
<summary>Show answer</summary>

40. `10^6 / 2^40` is about `10^6 / (1.1 · 10^12)`, about `0.9 · 10^-6`, which is below 10^-6. (The table above shows the same row.) With a margin, 50 or 100 rounds are normal.

</details>

**3. Find the bug.**
A solution loops `while (hi - lo > 1e-18)`. What can happen?

<details class="answer">
<summary>Show answer</summary>

Near an answer of about 1, neighbouring doubles are about `2 · 10^-16` apart. Once the markers are neighbours, `hi - lo` is `2 · 10^-16`, which is still above `10^-18`, so the loop continues. But `(lo + hi) / 2` now rounds to `lo` or to `hi`, so no marker moves, and the loop runs forever. A fixed number of rounds always stops.

</details>

**4. Scale to integers.**
All ribbons are given in whole centimetres and you want the longest whole number of centimetres that gives `M` pieces. Do you need reals?

<details class="answer">
<summary>Show answer</summary>

No. Search over integers from 0 to `max r + 1` with the exact check `sum of r / L (integer division) >= M`. This is the integer search of [[SRC-05.01]] with no floating-point noise at all.

</details>

**5. Why** `max r + 1`**?**
What goes wrong with `hi = max r` when `M = 1`?

<details class="answer">
<summary>Show answer</summary>

For `M = 1`, the longest ribbon already gives a piece of length `max r`. That makes `hi = max r` feasible, breaking the promised infeasible upper bound. In exact arithmetic the lower marker approaches the optimum from below. Floating-point rounding might even land on it. To preserve the proof, start with a strictly larger upper bound such as `2 * max r` for positive lengths.

</details>

**6. A simulation check.**
For the tank with leaks, why does the verdict flip only once as the tank size grows?

<details class="answer">
<summary>Show answer</summary>

With a bigger tank the simulation has at least as much fuel at every moment (each fill-up gives more, and the starting fuel is more), so any trip that works with a smaller tank works with a bigger one. The verdicts read no, ..., no, yes, ..., yes.

</details>

### Variants and extensions

- **Integer scaling.** Multiply by 100 or 1000, search over integers, divide at the end. Exact and fast.
- **Relative error.** Search over the logarithm of the answer when the range spans many orders of magnitude (for example from 10^-9 to 10^9), or use enough rounds.
- **A root of a monotone function.** The bisection method: find `x` with `f(x) = 0` when `f` only goes up or only goes down. [[SRC-03.04]] solves the monthly payment problem this way ([[book:CP4-1:179|(CP4 §3.3.1, "Bisection Method")]]).
- **Geometry in the check.** CP4 uses the same search with trigonometry inside the check, for the length of a running track ([[book:CP4-2:202|(CP4 Book 2, §8.7.1)]]).
- **Real answers with a graph check.** The search is the same; the check is a graph search ([[SRC-05.05]]).

### What to practise next

- **Drill 1:** write the ribbons program with integer hundredths: read the lengths as `llround(x * 100)`, search over integers, print `L / 100.0`. Compare with the real-valued program.
- **Drill 2:** find the largest `x` with `x * x * x <= n` for real `n` up to 10^18, with relative error 10^-9. How many rounds do you need?
- **Drill 3:** in the tank snippet, change the check so that a mechanic also removes half the leak instead of all of it. Is the verdict still monotone in the tank size? Where does the answer move?

### Quick recap

- Real-valued answers use the same search: keep a yes marker and a no marker, test the middle, move the marker that agrees.
- There is no "neighbour" among reals, so use a **fixed number of rounds** (60 to 100), not an `eps` loop.
- Rounds needed: `log2(width / accuracy)`. A `double` cannot use more than about 55 to 60.
- Invert the question: instead of "the longest piece", ask "how many pieces of length `L`?" and search for the place where the count crosses `M`.
- The check may be a simulation (tank, trip, schedule). If a bigger allowance never hurts, the verdict flips once.
- When inputs have a fixed number of decimals, scaling to integers removes floating-point noise.
- Keep `hi` truly infeasible, use `double` and `%lf`, and print with 9 decimals.
