---
id: SRC-05.01
title: "A yes/no function that changes once"
level: L3
hard: false
prereqs: [ADH-01]
cues: ["binary search on the answer", "monotone yes/no check", "a check that flips once", "decision version of an optimisation problem", "smallest x that works", "largest x that works", "first true", "monotonic predicate", "guess the answer then verify", "can the answer be x", "turn minimise into yes or no", "binary search without a sorted array", "feasibility check", "search over the answer range"]
---

> [!story] The lowest oven temperature
> Rosa has a cake that must be ready within 40 minutes. She does not know the lowest oven temperature that does the job. The recipe card gives no answer, and the oven has a dial from 100 to 250 degrees. She could bake a cake at every setting, but that would take weeks.
>
> Then she notices something. At 140 degrees the cake is not ready in 40 minutes, and neither at 150. At 160 it is ready, and she is sure that 170, 180 and every hotter setting will be ready too. The answer to "is it ready in time?" is a row of no, no, no, and then yes, yes, yes. It never goes back to no. So she tests one setting in the middle, throws away half of the dial, and repeats.

Rosa has found the main trick of this article. **You can often find the best answer to a problem without ever computing it.** You only need a way to *check* a guess, and the check must have the shape of her oven: no, no, no, yes, yes, yes. The earlier articles searched sorted arrays and found boundaries in them ([[SRC-03.01]], [[SRC-03.03]]). Here there is no array at all. The thing we search is the **range of possible answers**, and the "array" is made of yes/no verdicts that we calculate only when we need them.

### The picture: an oven dial

> [!picture] A dial where the answer flips once
> Imagine the oven dial laid out as a row of settings from cold to hot. Above each setting stands a verdict: **no** if the cake is not ready in time, **yes** if it is. The row reads no, no, then yes from 160 degrees onwards. The place where it changes is the answer: the lowest setting that works.
>
> | On the dial | In a program |
> |---|---|
> | a setting of the dial | a candidate answer `x` |
> | "is the cake ready within 40 minutes?" | a check function `ok(x)` that returns `true` or `false` |
> | the row of verdicts | the values `ok(lo), ok(lo + 1), ..., ok(hi)` that we never write down in full |
> | the flip from no to yes | the boundary: the smallest `x` with `ok(x)` true |
> | testing one setting in the middle | one call to `ok(mid)` |
> | throwing away the colder half after a yes | `hi = mid`; the answer cannot be above `mid` |
> | "hotter never hurts" | the check is **monotone**: yes at `x` means yes at every larger `x` |

![An oven dial with nine temperatures. The two coldest are marked no and the rest are marked yes. A dashed line marks the flip between 150 and 160 degrees.](img/cake.svg)

Here is the row of verdicts that the picture shows, produced by a small program.

{{trace: SRC-05/cake.trace.md}}

The "minutes the cake needs" column falls as the temperature rises. That is the reason behind the shape: a hotter oven never needs more time. We did not have to prove anything fancy. We only had to ask: *if a setting works, does a bigger one still work?* For the oven the answer is yes, and that single fact lets us skip almost every test.

### The idea in plain words

**The recipe has four parts.**

1. **Name the thing you are looking for.** Call it `x`. It might be a speed, a length, a number of days, a capacity. It must be a number (or something that maps to one), and you must know a range `[lo, hi]` that surely contains the answer.
2. **Write the check.** `ok(x)` answers one yes/no question: "is `x` good enough?" For the oven: "is the cake ready in time at `x` degrees?" The check is often a small loop or a simulation, and it is usually much easier to write than a formula for the best `x`.
3. **Make sure the check flips once.** If `ok(x)` is true then `ok(x')` must be true for every `x'` on the "easier" side (larger `x` for "smallest that works", smaller `x` for "largest that works"). Without this, the halving argument falls apart.
4. **Binary search the boundary.** Keep two markers: `lo` on a "no" and `hi` on a "yes". Test the middle. A "yes" moves `hi`, a "no" moves `lo`. When the markers are neighbours, `hi` is the answer.

**Why this is a big deal.** A direct search tries every value of `x`. If `x` can be up to 10^9, that is a billion checks. Binary search needs about 30. Each check may be expensive, say one pass over the input, and thirty passes are still nothing. This is the standard way to turn "find the best value" into a handful of simple questions.

**Two directions.** Some problems want the *smallest* `x` that works (the check goes no, no, yes, yes). Others want the *largest* `x` that works (yes, yes, no, no). The second kind is the first one in a mirror: the code changes in two places. [[SRC-05.02]] looks at both closely.

**How to spot the problem.** Look for these signs in a statement:

- "Find the minimum possible value of the maximum of ..." or "the maximum possible value of the minimum of ...".
- "Find the smallest time, speed, size or capacity such that ... can be done".
- A range of answers up to 10^9 or 10^18, with a way to test one answer in about one pass over the input.
- A fact that a bigger allowance never hurts (more time, more speed, more space).

### A tiny example by hand

A courier has four piles of parcels, with 5, 8, 3 and 10 parcels. At speed `s` parcels an hour, a pile of `p` parcels takes `ceil(p / s)` whole hours, because the courier never mixes two piles in the same hour. The whole job must finish within 7 hours. What is the smallest speed?

Speed 10 surely works: every pile takes one hour, which is 4 hours. Speed 0 surely does not. So the answer is in `(0, 10]`. Let the markers be `lo = 0` (a no) and `hi = 10` (a yes), and halve.

{{trace: SRC-05/speed.trace.md}}

Read the table row by row. At speed 5 the piles take 1, 2, 1 and 2 hours, which is 6 hours: yes, so `hi = 5`. At speed 2 the total is 14: no, so `lo = 2`. Speed 3 gives 10: no. Speed 4 gives 8, which is more than 7: no, so `lo = 4`. Now the markers are neighbours, and speed 5 is the smallest speed that works. We made four checks. A scan from speed 1 would have made five, and with a range of a billion the gap would be enormous.

### The precise version

Here is the loop in its general form. It does not know anything about couriers or ovens. It only knows that `ok` flips once.

{{code: SRC-05/snippets.cpp region=first-true}}

**The contract.** Three things must hold before the loop starts:

- `ok` is false...false true...true on `(lo, hi]`.
- `lo` is a "no" and `hi` is a "yes". Either may be *imaginary*: the loop never calls `ok(lo)` or `ok(hi)`. That is how we can start with `lo = 0` for speeds, although speed 0 is not a real option.
- The answer is the first "yes", so it lies in `(lo, hi]`.

**The loop.** First check that `hi - lo` fits in the chosen type. While that gap exceeds 1, `mid = lo + (hi - lo) / 2` lies strictly between the markers. A yes moves `hi` to `mid`, and a no moves `lo` to `mid`. This formula avoids adding two large bounds. If even their difference could overflow, widen the subtraction in both the loop condition and the midpoint calculation.

**The mirror image.** When the check is true...true false...false, and you want the last "yes", change two lines.

{{code: SRC-05/snippets.cpp region=last-true}}

Now `lo` is the "yes" marker and `hi` is the "no" marker, and the answer is `lo`. Pick one template per problem and keep it. [[SRC-03.03]] shows other loop shapes and why the two-marker form is the safest.

### Why it works

**The invariant.** At the start of every round: `lo` is a "no" (or imaginary), `hi` is a "yes" (or imaginary), and the first "yes" is in `(lo, hi]`.

- *Before the first round* this is the contract.
- *A round keeps it.* If `ok(mid)` is true, then `mid` is a "yes", and because the verdicts never go back to no, every value above `mid` is also a yes. So the first yes is at most `mid`. Moving `hi` to `mid` keeps `hi` a yes and keeps the first yes inside `(lo, hi]`. If `ok(mid)` is false, `mid` is a "no", and by the same rule every value below `mid` is a no too. So the first yes is above `mid`, and moving `lo` there keeps the invariant.
- *At the end* `hi - lo = 1`, so `(lo, hi]` holds only the number `hi`. The first yes is `hi`.

**Termination.** `mid` is strictly between `lo` and `hi`, so each round makes the gap `hi - lo` smaller, and the loop stops after about `log2(hi - lo)` rounds.

**Where the monotone rule is used.** Only in the step "every value above `mid` is also a yes". If the verdicts could flip back, a yes at `mid` would tell us nothing about the values above it, and cutting the range would lose answers. That is why step 3 of the recipe matters most.

**How to prove that a check is monotone.** Take any value that works and show that a "better" value works too, usually by reusing the same solution.

- *Courier:* if speed `s` finishes in `H` hours, then speed `s + 1` takes no more hours for each pile, so the total is no larger.
- *Oven:* a hotter oven cooks the same cake at least as fast.
- *Capacity:* if a box of size `c` holds all the things, a box of size `c + 1` holds them too (same arrangement).

If you cannot find such an argument in a minute, try small cases by computer. The program below does that for the courier problem. It counts how many times the verdict changes as `s` grows, for 3000 random instances. As a comparison, it does the same for two checks that look similar but are not monotone.

{{code: SRC-05/flips.run.md}}

The honest check flips exactly once in every instance where speed 1 is too slow. A check like "takes exactly `H` hours" flips 0.4 times per instance on average. That is low only because it is usually never true at all, or true on a short stretch in the middle, so it cannot guide halving. A check like "the hours are an even number" flips about twelve times per instance. Halving on these would give nonsense. The lesson is to **test the check, not only the loop**.

### What it costs

One call to `ok` costs whatever the check costs, say `C`. The loop calls it about `log2(hi - lo)` times. So the total is `O(C · log(range))`.

{{code: SRC-05/checks.run.md}}

The first table shows how fast the number of calls grows. A range of a billion needs 30 calls, a range of 10^18 needs 60. A scan would need as many calls as there are numbers. So even if the check costs a full pass over 2·10^5 numbers, thirty passes are six million steps.

### A sorted thing that is not an array

The verdicts do not have to come from a simulation. Sometimes they come from a **sorted sequence hidden in a data structure**. CP4 gives this example ([[book:CP4-1:178|(CP4 §3.3.1, "My Ancestor")]]). A family tree has a weight on every vertex, and the weights grow as you go from the root down to the leaves. For a vertex `v` and a value `P`, find the ancestor closest to the root with weight at least `P`.

Climbing from `v` to the root for every query is slow in a tall tree. But the weights along the path from the root to `v` are sorted, so the question "first weight at least `P`" is a `lower_bound` on that path. A depth-first walk can keep the current path in an array.

{{code: SRC-05/snippets.cpp region=ancestor-path}}

Here is what `lower_bound` returns on a path with weights 3, 5, 7, 9, 12.

{{trace: SRC-05/ancestor.trace.md}}

The same idea works whenever a "sorted" sequence exists even though no array holds it: a path in a tree, the prefix sums of non-negative numbers, the values of a monotone function. Ask: *what is the sequence, and is it sorted?*

### Example problem E1: courier speed

> **Problem.** A courier has `n` piles of parcels, with `p_1, ..., p_n` parcels. At speed `s` the courier delivers `s` parcels an hour, one pile at a time. A pile of `p` parcels takes `ceil(p / s)` whole hours, and the courier never starts a new pile in the middle of an hour. The courier has `H` hours, and `H >= n`. Print the smallest integer speed `s` that finishes all piles within `H` hours.
>
> Limits: `1 <= n <= 10^5`, `1 <= p_i <= 10^9`, `n <= H <= 10^9`.
>
> Sample input: `5 9` and `30 11 23 4 20`. Sample output: `12`.

**Plan.**
1. **Check.** `hoursAt(s)` adds up `ceil(p / s)` over the piles. It is one pass, `O(n)`.
2. **Monotone?** A faster courier never needs more hours for any pile, so "hours at most `H`" is no, ..., no, yes, ..., yes as `s` grows.
3. **Range.** Speed `max p` finishes every pile in one hour, which is `n <= H` hours: a yes. Speed 0 is an imaginary no.
4. **Search** for the first yes.

{{code: SRC-05/speed.teach.cpp region=solve}}

The sample: at speed 12 the piles take 3, 1, 2, 1 and 2 hours, which is 9: yes. At speed 11 they take 3, 1, 3, 1 and 2, which is 10: no. So the answer is 12.

The program was compared with a brute-force program that tries every speed from 1 upwards and stops at the first that works. 1,000 random inputs agreed, plus 8 hand-made ones. The random inputs have 1 to 9 piles with sizes up to 8, 30 or 60, and `H` anywhere from `n` (every pile must take one hour) up to the total of all piles (speed 1 is enough). The hand-made ones cover a single parcel, a single pile of 900, three equal piles, an `H` far above the total, and a case with a tiny pile next to a huge one. Very large values (piles of 10^9) are checked separately with closed forms in the snippet file: one pile of 10^9 parcels with `H = 1` needs speed 10^9, and with `H = 10^9` speed 1 is enough.

**Cost.** `O(n log(max p))`: about 30 passes over `10^5` numbers, which is three million steps. The hours total can reach `n · 10^9 = 10^14`, so `hoursAt` returns a `long long`.

**Contest version.** The jump-halving loop from CPH ([[book:CPH:43|(CPH §3.3)]]) is a different way to write the same search. Instead of two markers it keeps one position `x` that always sits on a "no" and makes jumps of decreasing size.

{{code: SRC-05/speed.contest.cpp region=snippet}}

The jump `b` starts at the largest speed that could matter and halves each time. The inner `while` walks right while the next landing spot is still a no. It passed the same tests.

### Where the picture breaks

- **A dial has a natural order; a problem may not.** For the oven, "hotter" is a natural order. For a check on, say, a prime number or a divisor, the verdict has no reason to flip once. Always ask what "bigger" means for your `x` and whether bigger is easier.
- **A real oven is not exact.** A cake that needs 39.9 minutes at 160 degrees is "ready", and the one that needs 40.1 is not. Real dials have noise; a program's check must be exactly repeatable, or the flip may appear twice.
- **A dial has a lowest setting.** In a program the range must be chosen. A range that is too small misses the answer, and one that is far too large wastes only a few extra checks (30 instead of 20) but may cause overflow inside the check.
- **Rosa tests the cake; a program may not be able to.** Some checks are as hard as the original problem. Binary search on the answer helps only when the yes/no question is easier than the optimisation.

### Mistakes and misconceptions

> [!watch] Searching a check that does not flip once
> If the verdicts are no, yes, no, yes, the loop will return something, and it will be wrong with no warning. Prove monotonicity first, or test it on small inputs as in the run above.

> [!watch] A range that does not contain the answer
> If `hi` is not a real "yes", the loop returns `hi` anyway. Choose `hi` with a reason (the largest pile, the sum of everything) and write the reason in a comment.

> [!watch] Overflow inside the check
> The check often multiplies or adds large numbers. With `x` up to 10^9 and `n` up to 10^5, a sum reaches 10^14, so use `long long`. Overflow in the check is more common than overflow in the search itself.

> [!watch] Confusing "smallest that works" with "largest that fails"
> The first-yes loop returns `hi`; the last-yes loop returns `lo`. Returning the wrong marker gives an answer that is off by one.

> [!watch] Mixing midpoint rules from different loops
> C++ rounds integer division towards zero. For bounds `-3` and `0`, the average `(-3 + 0) / 2` gives `-1`, while the gap formula gives `-2`. Both are interior points here. The danger arises in a loop that still runs on adjacent bounds. With `lo = -3` and `hi = -2`, the average equals `hi`, so `hi = mid` makes no progress. This template stops when the gap reaches 1.

> [!watch] Trying to make the check do the search
> The check answers one question about one `x`. If your check starts looping over many values of `x` itself, the problem probably needs a different method, or the check is too slow.

> [!watch] Forgetting the imaginary markers
> `ok(lo)` and `ok(hi)` are never called when the markers are imaginary. If your check cannot handle `x = 0` (division by zero), that is fine as long as the loop never calls it there. Calling it by accident is a bug.

### Check yourself

**Guess the direction before searching** Split [4, 2, 3] into at most two nonempty consecutive groups. Each group must have sum at most C. Write down the answers for C equal to 4, 5 and 6.

<details class="answer">
<summary>Show the reasoning</summary>

At 4 every item fits alone, but neither adjacent pair fits. At 5 use [4] and [2, 3]. At 6 the very same split still works. That reused split is the proof. Any feasible cap stays feasible when raised, so search for the first yes. Testing only the largest item misses the limit on group count.

</details>

**1. Predict.**
In the courier tiny example, what does the check return at speed 6, and which marker would move?

<details class="answer">
<summary>Show answer</summary>

At speed 6 the piles take 1, 2, 1 and 2 hours, which is 6, and 6 is at most 7: yes. A yes moves `hi` down to 6. (The search in the trace never tests 6, but it would be a yes.)

</details>

**2. Find the bug.**
A student writes: `while (lo < hi) { int mid = (lo + hi) / 2; if (ok(mid)) hi = mid; else lo = mid; }`. For `lo = 4`, `hi = 5`, what happens?

<details class="answer">
<summary>Show answer</summary>

`mid` is `(4 + 5) / 2 = 4`. If `ok(4)` is false, then `lo = mid` leaves `lo` at 4, and nothing changes: an infinite loop. The fix is to move to `lo = mid + 1` (and keep `hi = mid`), or to use the two-marker form that stops when the markers are neighbours.

</details>

**3. Is it monotone?**
The check is "can the piles be delivered in exactly `H` hours at speed `s`?". Is it a good check for binary search?

<details class="answer">
<summary>Show answer</summary>

No. Hours fall as speed rises, and the total jumps over `H` at some speeds, so "exactly `H`" can be false, true, false as `s` grows (or never true). The usable check is "at most `H` hours".

</details>

**4. Choose the range.**
For the courier problem, give a safe `lo` and `hi`, and say why each is safe.

<details class="answer">
<summary>Show answer</summary>

`lo = 0`: speed 0 delivers nothing, so it is a "no" (it is never tested, so dividing by zero cannot happen). `hi = max p`: at this speed every pile takes one hour, which is `n` hours, and `H >= n`, so it is a "yes".

</details>

**5. Count the checks.**
The answer lies in a range of 10^9 values and the check takes one pass over 10^5 numbers. About how many steps does the whole search take?

<details class="answer">
<summary>Show answer</summary>

About 30 checks, each 10^5 steps: three million steps. A scan over all values would need 10^9 checks.

</details>

**6. Mirror image.**
Which of the two templates finds the largest whole number `x` with `x * x <= n`, and which marker is the answer?

<details class="answer">
<summary>Show answer</summary>

The last-yes template. The check `x * x <= n` is yes, yes, ..., yes, no, no as `x` grows. The answer is the last yes, which is the `lo` marker. Start with `lo = 0` (a yes, since `0 <= n`) and `hi` a number whose square is surely above `n`, for example `min(n, 2 * 10^9) + 1`.

</details>

### Variants and extensions

- **Largest** `x` **that works.** The mirror image; [[SRC-05.02]] covers both with examples.
- **Counting the answer instead of finding it.** When the check returns a count (how many parcels at this length) the search finds the `x` where the count reaches a target. That is the form used for pieces cut from ribbons ([[SRC-05.04]]).
- **Real-valued answers.** The same loop with halving on a real range and a fixed number of rounds ([[SRC-05.04]], [[SRC-03.04]]).
- **A check that is itself an algorithm.** Greedy, graph search, flow ([[SRC-05.03]], [[SRC-05.05]]).
- **Binary search over a sorted structure that is not an array.** Paths, prefix sums, a function table.
- **A bigger toolbox of loop shapes.** Interval forms, jumps and `partition_point` are in [[SRC-03.03]].
- Two special shapes have their own sections: the `k`-th smallest pair ([[SRC-05.06]]) and the best average or median ([[SRC-05.07]]).

### What to practise next

- **Drill 1:** write `smallestSpeed` for a variant where piles take `floor(p / s) + 1` hours (a courier who always needs a final hour), and check it against a scan on small inputs.
- **Drill 2:** for the oven example, change the rule to "ready within 40 minutes and not burnt at 200 degrees or more". Is the new check monotone? Where is the answer?
- **Drill 3:** write a function `countFlips` of your own and use it to check that "can the piles be delivered at speed `s` in at most `H` hours" flips once on 20 random small instances.

### Quick recap

- Binary search on the answer searches the **range of possible answers**, not an array.
- You need a check `ok(x)` that returns yes or no, and the verdicts must change **only once** as `x` grows.
- Keep a "no" marker and a "yes" marker, test the middle, and move the marker that agrees. When the markers are neighbours, the yes marker is the answer.
- It takes about `log2(range)` checks, so the total is the cost of one check times a number around 30 to 60.
- Prove the check is monotone: any `x` that works must have a "better" `x'` that works with the same solution.
- Test the check on small cases; a non-monotone check gives wrong answers with no warning.
- Sorted structures hide in places other than arrays: a path from the root, a prefix sum, a table of values of a monotone function.
