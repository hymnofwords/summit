---
id: SRT-02.06
title: "Scheduling events"
level: L3
hard: false
prereqs: [SRT-02.05]
cues: ["scheduling events", "interval scheduling", "activity selection", "choose as many events as possible", "earliest end first", "greedy by end time", "shortest event first fails", "earliest start first fails", "minimum points to stab all intervals", "exchange argument for intervals", "greedy stays ahead", "touching events allowed", "one stage many acts", "sort by right end"]
---

> [!story] One stage at the village fair
> The village fair has a single stage and a list of acts. Each act has a start time and an end time, and the stage can host only one act at a time. The organiser wants **as many acts as possible** on the programme. She tries three rules in her head.
>
> *Take the shortest acts first.* A short act in the middle of the afternoon can block two long acts that would have fitted on either side of it. *Take the act that starts earliest.* An all-day act that begins at nine in the morning blocks everything else. *Take the act that finishes earliest.* That one never blocks anything that another choice would have allowed. The third rule works, and it is worth seeing why the other two do not.

This section is about problems where you choose among intervals ("events", "jobs", "meetings") and the order of sorting decides whether a simple greedy is correct. The books treat it as a standard case of "sort, then take what fits" ([[book:GCP:66|(GCP §4.2.2)]]). You will see the three sort orders fail or succeed on the same data, a proof for the winner, and a second problem with the same trick: pinning every interval with the fewest points.

### The picture: one stage, one clock

> [!picture] Acts on a timeline, taken in order of ending time
> Each act is a bar on a timeline. Read the acts in the order they **end**. Take the first. Then look at the next act: if it starts at or after the end of the act you took last, take it too. Otherwise skip it. After every choice, the stage is free from the end time of the last act you took. A chosen act is one that ends early, so the stage is free again as soon as possible.
>
> | At the fair | In C++ |
> |---|---|
> | an act | a pair `(start, end)` |
> | the order of the programme | the acts sorted by `end` |
> | "the stage is busy until ..." | `lastEnd`, the end of the last chosen act |
> | an act that fits | `start >= lastEnd` |
> | taking it | `++count; lastEnd = end;` |
> | skipping an act that overlaps | no change |
> | two acts that touch (one ends when the next starts) | allowed here, because `>=` is used |

![Eight acts shown as bars on a timeline from 0 to 11. The acts ending at 4, 7 and 11 are taken. The other five start before the last taken act ends and are skipped.](img/stage.svg)

### The idea in plain words

**The problem.** Given `n` events with start and end times, choose as many as possible so that no two of the chosen events overlap. (Two events that touch, where one ends when the other starts, are fine; the statement says so, and you check it.)

**The rule.** Sort by **end time**. Take an event whenever its start is not before the end of the last chosen event.

**Why the other rules fail.** Try these two inputs with positive-duration half-open events `[s, e)`.

- *Shortest first* fails on `[0,4)`, `[3,5)`, `[4,8)`. The shortest is `[3,5)`. Taking it blocks both others. The best is `[0,4)` and `[4,8)`, two events.
- *Earliest start first* fails on `[0,10)`, `[1,2)`, `[3,4)`. The earliest start is `[0,10)`, which blocks the rest. The best is `[1,2)` and `[3,4)`.
- *Earliest end first* gets the best answer on both.

A test on 5000 random sets of 3 to 7 events made the point.

{{code: SRT-02/sched-strategies.run.md}}

Earliest end first matched the optimum on all 5,000 sets. Earliest start first matched on 4,281. Sorting by duration and accepting only events that start after or at the last chosen end matched on 2,409. That last test cannot insert an earlier event into a gap. The counts describe these particular loops on these samples. The counterexamples above establish failure, and the proof below establishes correctness.

**A second problem with the same trick: stab every interval.** Given closed intervals `[l, r]`, choose the **fewest points** so that every interval contains at least one chosen point. Sort by right end. Take the interval with the smallest right end that is not yet stabbed. Put a point at its **right end**. Repeat.

The two problems are close relatives. The first chooses a set of events that do not overlap. The second chooses points so that every event is hit. In both, the event with the earliest end is the one that is most urgent, and its end is the best place to act.

### A tiny example by hand

Eight acts, `(start, end)`: `(1,4) (3,5) (0,6) (5,7) (3,9) (5,9) (6,10) (8,11)`. Sort by end and apply the rule. Touching is allowed.

{{trace: SRT-02/sched.trace.md}}

The first act `(1,4)` is taken, and the stage is busy until 4. `(3,5)` starts at 3, before 4, so it is skipped. `(0,6)` too. `(5,7)` starts at 5, after 4, so it is taken, and the stage is busy until 7. The next three, `(3,9)`, `(5,9)` and `(6,10)`, all start before 7 and are skipped. `(8,11)` starts at 8, after 7, and is taken. Three acts in all.

Now the stab-all problem on closed intervals `[1,4] [2,3] [3,8] [6,9] [7,12] [10,11]`.

{{trace: SRT-02/pins.trace.md}}

Sorted by right end the intervals are `[2,3] [1,4] [3,8] [6,9] [10,11] [7,12]`. The first is not stabbed, so pin at its right end, 3. That pin also stabs `[1,4]` and `[3,8]`. The next unstabbed one is `[6,9]`: pin at 9. Then `[10,11]`: pin at 11, which also stabs `[7,12]`. Three pins.

### The precise version

**Most non-overlapping events.**

{{code: SRT-02/snippets.cpp region=sched-earliest-end}}

The comparator sorts by end. With touching allowed, `s >= lastEnd` admits the first event even at `INT_MIN`. For strict separation, accept the first event explicitly, then require `s > lastEnd`. Otherwise a first start of `INT_MIN` would fail the strict test. The eight acts above give a count of 3.

**The two failing orders, for comparison.**

{{code: SRT-02/snippets.cpp region=sched-other-orders}}

The loop is the same. Only the sort key differs. The snippet's checks show `greedyByLength` giving 1 on `(0,4) (3,5) (4,8)` where the best is 2, and `greedyByStart` giving 1 on `(0,10) (1,2) (3,4)` where the best is 2.

**Fewest pins.** The sorted loop is the same shape. The test is "is this interval already stabbed by the latest pin?", which for closed intervals is `l <= lastPin`.

{{code: SRT-02/pins.teach.cpp region=solve}}

### Why it works

**Earliest end is safe (greedy stays ahead).** Let `g` be the event with the earliest end. Take any best solution `O`, and let `f` be its first event (the one that ends first among its events). Since `g` has the earliest end of all events, `end(g) ≤ end(f)`. Every other event in `O` starts at or after `end(f)`, so at or after `end(g)`. Replace `f` by `g`: the new set has the same number of events and no overlap. So there is a best solution that contains `g`. After taking `g`, the problem is the same problem on the events that start at or after `end(g)`, and the argument repeats. So the greedy choice is part of a best solution at every step.

**Why shortest first is not safe.** The argument above needs the chosen event to end no later than the one it replaces. A short event can end later than a long one that began earlier. The counter-example `(3,5)` against `(0,4)` shows it: the short event ends at 5 and the long one at 4.

**Why pins go at the right end.** Take the interval `I` with the smallest right end `r`. Any pin must lie in `I`, at some point `p ≤ r`. Move the pin to `r`. Every other interval that contained `p` has right end at least `r` (since `r` is the smallest) and left end at most `p ≤ r`, so it contains `r` too. The moved pin stabs everything the old one did. So some best solution has a pin at `r`. Remove all intervals that contain `r` and repeat.

**The sort by end makes both loops correct in one pass.** In the first problem, `lastEnd` is the end of the last chosen event, and an event fits exactly when it starts at or after it. In the second, `lastPin` is the latest pin, and an interval is already stabbed exactly when its left end is at most `lastPin` (its right end is at least `lastPin` because the intervals come in order of right end).

**Check on the tiny example.** The first trace picked `(1,4)`, `(5,7)`, `(8,11)`. No skipped act could be added: `(3,5)` starts before 4, and `(6,10)` starts before 7. That three is the best follows from the proof above.

### What it costs

| Step | Cost |
|---|---|
| sort by end | `O(n log n)` |
| one pass | `O(n)` |
| memory | `O(1)` extra beyond the array |
| total | `O(n log n)` |

If the events are given already sorted by end, the pass alone is `O(n)`.

### Example problem E1: the fewest pins

> **Problem.** You get `n` closed intervals `[l, r]` on a line. Print the smallest number of points you can mark so that every interval contains at least one marked point.
>
> Limits: n up to 2·10^5, 0 ≤ l ≤ r ≤ 10^9.

**Plan.**
1. Sort the intervals by right end.
2. Keep the position of the latest pin, `lastPin` (none at the start).
3. For each interval in order: if `l > lastPin`, no pin touches it. Pin at `r`, and count it. Otherwise it is already stabbed.

{{code: SRT-02/pins.teach.cpp region=solve}}

`minPins` takes the intervals by value, sorts by the second number, and runs the loop. The test `l > lastPin` is the negation of "stabbed by the latest pin".

The program was checked against a brute-force program that tries every subset of the end points of the intervals as pins and takes the smallest subset that stabs everything. The random inputs have 1 to 8 intervals, in three kinds: coordinates 0 to 6, coordinates 0 to 12, and coordinates up to 10^9. 1,000 random inputs and 6 hand-made inputs agreed. The hand-made ones cover a single point interval, three staircase intervals sharing one point, three disjoint intervals, a chain of touching intervals, the extreme values 0 and 10^9, and a long interval containing two short ones.

**Cost.** `O(n log n)` time, `O(1)` extra memory.

**Contest version.** Store `(r, l)` so that the default sort orders by the right end.

{{code: SRT-02/pins.contest.cpp region=snippet}}

The structured binding `auto& [r, l]` reads the pair as `(right, left)` on input. The default order of `pair` sorts by `r` first. It passed the same tests.

### Where the picture breaks

- **A stage has no weights.** If each act has a profit and you want the **most profit**, the greedy is wrong. Take `(0,10)` worth 100 and `(0,5)`, `(5,10)` worth 1 each: earliest end first takes the two small ones. Weighted selection is a dynamic programming problem.
- **One stage only.** With `k` stages, or if you must find the **fewest** stages that hold all acts, the question changes. The fewest stages equals the largest number of acts at once, which is the sweep of [[SRT-02.05]]. The assignment of acts to stages uses a heap of end times.
- **Acts may be moved.** If the start times can be chosen (jobs with durations and deadlines), the intervals are not fixed, and the greedy changes. [[SRT-02.07]] treats the simplest such case.
- **The ends are known exactly.** Here every start and end is an exact number. If durations are uncertain, the greedy has no guarantee.

### Mistakes and misconceptions

> [!watch] Choosing the shortest event first
> It feels right, and it is wrong. The counter-example `(0,4)`, `(3,5)`, `(4,8)` is small enough to keep in your head.

> [!watch] Choosing the earliest start
> One event runs from 1 to 100, five others lie between 2 and 50 without overlap. The earliest start costs you all five. What matters is when you are **free** again: choose the earliest end.

> [!watch] Using > when touching events are allowed (or >= when they are not)
> `s >= lastEnd` allows an event to start at the moment the last one ends. Read the statement. The wrong sign changes the answer on inputs with touching events.

> [!watch] Forgetting to sort
> The loop takes every event that starts after the last end. In the order of the input the long one comes first, and you get 1 instead of 5. The loop still prints a number that looks plausible. Sort by the end before it.

> [!watch] Pinning at the left end
> For the stab-all problem, a pin at the left end of the first interval stabs fewer of the later ones. The right end of the interval with the smallest right end is the best place.

> [!watch] Using the greedy with values
> Two short events are worth 1 each, a long one 10. The greedy takes the two short ones: 2 instead of 10. Its proof uses that each event counts the same. With values you need a DP over the sorted events.

> [!watch] Mixing closed and half-open intervals in the stab test
> For closed intervals processed by increasing right end, the previous pin is already at most `r`, so testing `l <= lastPin` suffices. For a nonempty half-open interval `[l, r)` with integer endpoints and integer pins, place a new pin at `r − 1`. A pin at `r` misses the interval.

### Check yourself

**1. Predict.**
Acts `(0,3) (2,5) (4,7) (6,9) (8,11)`, touching allowed. How many does earliest-end-first take, and which?

<details class="answer">
<summary>Show answer</summary>

Three: `(0,3)`, then `(4,7)` (2 < 3 skipped `(2,5)`), then `(8,11)` (6 < 7 skipped `(6,9)`).

</details>

**2. Find the bug.**
A program sorts the events by start time and applies the loop `if (s >= lastEnd) take`. It fails on `(0,10) (1,2) (3,4)`. Why?

<details class="answer">
<summary>Show answer</summary>

It takes `(0,10)` first and then skips both short events, giving 1. The best is 2. The sort must be by end time.

</details>

**3. Pins.**
Closed intervals `[1,5] [2,3] [4,8] [9,10]`. What is the smallest number of pins, and where?

<details class="answer">
<summary>Show answer</summary>

Three. Sorted by right end: `[2,3] [1,5] [4,8] [9,10]`. Pin at 3 (stabs `[2,3]` and `[1,5]`), pin at 8 (stabs `[4,8]`), pin at 10 (stabs `[9,10]`).

</details>

**4. Touching.**
Events `(1,3)` and `(3,5)`. Are both taken when touching is allowed, and when it is not?

<details class="answer">
<summary>Show answer</summary>

Allowed: yes (`3 >= 3`). Not allowed: no, the loop must use `s > lastEnd`, and the second is skipped.

</details>

**5. Where does it fail?**
Give a tiny input with weights where earliest end first is not optimal.

<details class="answer">
<summary>Show answer</summary>

`(0,10)` with weight 100 and `(0,5)`, `(5,10)` with weight 1 each. The greedy takes the two small ones for a total of 2, but the best is 100.

</details>

**6. Proof step.**
In the proof that earliest end is safe, why can the first event of the optimal solution be replaced by the greedy one?

<details class="answer">
<summary>Show answer</summary>

The greedy event ends no later than the optimal solution's first event. All other events of the optimal solution start at or after that first event's end, so they also start at or after the greedy event's end. The swapped set is still free of overlaps and has the same size.

</details>

### Variants and extensions

- **Weighted selection** uses dynamic programming over events sorted by end, with a binary search for the last compatible event.
- **The fewest stages for all acts** equals the peak overlap and is found by the sweep of [[SRT-02.05]], and the assignment uses a min-heap of end times ([[LNG-18.05]]).
- **Remove the fewest events so that none overlap** has the same answer as `n` minus the most non-overlapping events.
- **Cover a line with the fewest intervals.** Sort by start and, from the current covered end, take the interval that reaches farthest. It is the mirror greedy.
- **Maximum number of points covered by one point.** Again the sweep of [[SRT-02.05]].

### What to practise next

- **Drill 1:** write the three greedy orders and a brute force over subsets, and count on 2,000 random inputs how often each matches.
- **Drill 2:** for the stab-all problem, check the greedy against the brute force on small closed intervals with coordinates 0 to 8.
- **Drill 3:** solve "remove the fewest intervals so that the rest do not overlap" by reducing it to the first problem.

### Quick recap

- To choose the most non-overlapping events, sort by **end** and take every event that starts at or after the last chosen end.
- Shortest first and earliest start first are wrong. Small counter-examples show it.
- The proof: the event with the earliest end can replace the first event of any best solution.
- To stab all intervals with the fewest points, sort by right end and pin at the right end of the first interval not stabbed yet.
- Decide whether touching is allowed, and write `>=` or `>` to match.
- The greedy fails with weights. Use dynamic programming then.
