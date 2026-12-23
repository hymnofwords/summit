---
id: GRD-02.01
title: "Activity selection and \"greedy stays ahead\""
level: L3
hard: false
prereqs: [GRD-01.06]
cues: ["activity selection", "earliest finish first", "greedy stays ahead", "stays ahead proof", "induction on the number of choices", "compare greedy with an optimal solution", "k-th finish time", "cover a segment with the fewest intervals", "farthest reach", "interval scheduling proof", "measure of progress", "greedy never falls behind", "interval partitioning depth", "touching events"]
---

> [!story] The relay coach with a stopwatch
> A coach has two relay teams and one rule for judging them: **at every handover, her team must be at least as early as the other team**. She does not care how the other team trained or who its runners are. She only checks the stopwatch at the first handover, then at the second, then at the third. If her team is never later at any of them, then it can fit at least as many runners into the same race.
>
> This is the whole idea of a **stays-ahead proof**. You do not need to know what an optimal solution looks like. You only need a number that measures progress after `k` steps, and you show that the greedy method is never behind on that number.

[[SRT-02.06]] gave the rule for choosing the most events that do not overlap: sort by end time and take whatever fits. It also gave a short argument. This section turns that argument into a proof that you can write down in four lines, and then uses the same proof pattern on a new problem. The pattern is in all the major textbooks ([[book:KT:142|(KT §4.1)]], [[book:CLRS:553|(CLRS §15.1)]], [[book:CPH:68|(CPH ch. 6)]]), and it is the tool that you reach for first when a greedy method must be justified.

### The picture: handovers on a stopwatch

> [!picture] Two teams, one stopwatch
> Each chosen event is one runner's leg. The handover time is the finishing time of the event. Our team is the greedy list. The other team is any other list of events that do not overlap. We compare the first handovers, the second handovers, and so on. Our team is never later. So when the other team has `m` runners, ours has at least `m`: if it stopped earlier, there would be a leg left that the other team ran, and that leg starts after the other team's last handover, which is after ours.
>
> | At the relay | In the proof |
> |---|---|
> | a team | a list of events that do not overlap, in time order |
> | our team | the greedy list `g_1, g_2, ...` |
> | the other team | any other list `o_1, o_2, ...`, for example an optimal one |
> | handover `k` | the finishing time `f(g_k)` or `f(o_k)` of the `k`-th event |
> | "never later at any handover" | `f(g_k) <= f(o_k)` for every `k` the other team reaches |
> | the coach checks one handover after the other | induction on `k` |
> | running out of runners | the greedy list ends when no event is left that starts in time |

![Two relay teams on a time axis from 0 to 11. Our team hands over at 4, 7 and 11. The other team hands over at 5, 7 and 11. At every handover our team is at the same time or earlier.](img/relay.svg)

### The idea in plain words

A greedy method builds a list `g_1, g_2, ..., g_m` one choice at a time. To show that it is optimal, take **any** other valid list `o_1, o_2, ..., o_p` and compare the two. The stays-ahead proof has four steps.

1. **Name the two solutions as ordered lists.** The order must be the one in which both lists are built, here time order.
2. **Choose a measure of progress.** It is a number you can read after `k` steps from either list. For events that do not overlap it is the finishing time of the `k`-th event: smaller is better, because it leaves more room.
3. **Prove by induction that greedy is ahead at every step.** Base case: after one step, the greedy choice is the best possible by its own rule. Step: if greedy is ahead after `k` steps, then whatever the other list does as its step `k + 1` was also available to greedy, so greedy's rule gives a result at least as good.
4. **Turn "ahead at every step" into "at least as many steps".** Suppose the other list had more steps than greedy. Then at the step where greedy stopped, the other list still had a move. Because greedy was ahead, that move was also available to greedy. But greedy only stops when no move is left. This is a contradiction.

For activity selection, the measure is `f(g_k) <= f(o_k)`. Here is the whole proof in short form.

- **Base.** `g_1` is the event that ends first among all events, so `f(g_1) <= f(o_1)`.
- **Step.** Assume `f(g_k) <= f(o_k)`. The event `o_{k+1}` starts at or after `f(o_k)`, and that is at or after `f(g_k)`. So `o_{k+1}` starts after greedy's `k`-th event ended, which means it was one of the events greedy could choose as `g_{k+1}`. Greedy takes the one with the earliest end, so `f(g_{k+1}) <= f(o_{k+1})`.
- **Finish.** If `p > m`, then `o_{m+1}` exists. By the step, it starts at or after `f(o_m) >= f(g_m)`. So after `g_m` greedy still had an event it could take, but it stopped. That cannot happen, so `p <= m`.

Compare this with a proof by exchange ([[GRD-02.02]]): there you start from an optimal solution and change it step by step into the greedy one. Here you never change anything; you only compare. Stays-ahead works well when the solution is a sequence, built in one direction, with a natural "how far did we get" number. Exchange works well when the solution is a set or an order that you can rearrange.

**A second problem, with the same proof.** Given a road from `0` to `L` and a pile of intervals `[l, r]`, find the fewest intervals that cover every point of the road. The greedy rule: keep a **reach** (everything up to there is covered). Among the intervals that start at or before the reach, take the one that ends farthest. The measure of progress is the reach after `k` choices. Greedy's reach after `k` picks is at least as large as the reach of any other `k` intervals, and the proof has the same shape ([[book:KT:142|(KT §4.1)]]).

### A tiny example by hand

The eight events from [[SRT-02.06]], `(start, end)`: `(1,4) (3,5) (0,6) (5,7) (3,9) (5,9) (6,10) (8,11)`. Greedy takes `(1,4)`, then `(5,7)`, then `(8,11)`. Here is how that list compares with two other lists of non-overlapping events: list A, `(3,5) (5,7) (8,11)`, which is also optimal, and list B, `(0,6) (6,10)`, which is not.

{{trace: GRD-02/stays-ahead.trace.md}}

Read down the columns. At the first handover greedy is at 4 and the others are at 5 and 6. At the second, greedy is at 7, and the others are at 7 and 10. The third handover exists only for list A, and both are at 11. Greedy is ahead or level every time, and it has as many events as the best list. List B stops after two events, and the proof says why: when list B is on its second event `(6,10)` ending at 10, greedy is already at 7 and has room for `(8,11)`.

### The precise version

**Choosing the events.** The code is the same loop as in [[SRT-02.06]], but it returns the chosen events so that they can be compared.

{{code: GRD-02/snippets.cpp region=select-earliest-end}}

Ties in the end time are broken by the start time, so the order is fully fixed. The call for the eight events above returns `(1,4) (5,7) (8,11)`.

**Checking the claim.** The proof says: for any list of events that do not overlap, greedy's `k`-th finish is no later than that list's `k`-th finish, and greedy's list is never shorter. This function checks exactly that, on two lists in time order.

{{code: GRD-02/snippets.cpp region=stays-ahead-check}}

A proof is not code, but a check like this is a good habit: for 300 random sets of up to eight events, every non-overlapping subset of every set was compared with the greedy list, and the inequality held for all of them.

**The road and the intervals.** Each round looks at all intervals that start at or before the current reach, and keeps the one with the farthest end. The code is in the example problem below.

### Why it works

**Why the induction step is valid.** The step uses two facts. First, `o_{k+1}` starts after `f(o_k)`, because the other list has no overlaps. Second, `f(o_k) >= f(g_k)` is the induction hypothesis. Chaining them, `o_{k+1}` starts after greedy's last event ended. At that moment greedy picks the event with the earliest end among the ones that start late enough, and `o_{k+1}` is one of those, so greedy's pick ends no later.

**Why "ahead at every step" gives "at least as many".** Greedy stops only when it has no event left that starts at or after its last end. If the other list had another event after greedy stopped, that event would be a witness that greedy was not finished.

**Why the other two rules do not stay ahead.** Take the rule "shortest first" on `(3,5)`, `(0,4)`, `(4,8)`. Its first pick ends at 5. The other list, `(0,4) (4,8)`, has its first handover at 4. The shortest-first list is already behind at step one, and it never recovers: it ends with one event while the other has two. The rule "earliest start first" fails the same test: on `(0,10) (1,2) (3,4)` it picks `(0,10)`, finishing at 10 against 2.

**The road problem.** Let `R_k` be the reach after `k` greedy picks. Take any other cover, order its intervals by left end, and let `Q_k` be the farthest right end among its first `k` intervals. Claim: `R_k >= Q_k`. For `k = 1`, the first interval of the other cover contains the point 0, and greedy picks the farthest-ending interval among those that contain 0. For the step, the interval `q_{k+1}` must start at or before `Q_k` (otherwise a gap would be left, since every later interval starts even later), and `Q_k <= R_k`, so greedy could have picked it. Greedy takes the farthest end available, so `R_{k+1} >= q_{k+1}.r`, and also `R_{k+1} >= R_k >= Q_k`. Together `R_{k+1} >= Q_{k+1}`. Greedy reaches `L` at the latest when any other cover does, so it uses the fewest intervals.

**Check on the tiny example.** In every row of the table, the greedy finishing time is less than or equal to each of the others. That is the claim, row by row.

### What it costs

| Step | Cost |
|---|---|
| sort the events by end (or the intervals by start) | `O(n log n)` |
| one pass with a running "last end" or "reach" | `O(n)` |
| the proof | none at run time: a proof has no cost in the program |
| memory | `O(1)` beyond the sorted array, `O(m)` if you return the chosen list |

A stays-ahead proof also tells you something about running time: because each choice never needs to be revisited, one pass after sorting is enough.

### Example problem E1: the fewest intervals on a road

> **Problem.** A road runs from point `0` to point `L`. You are given `n` closed intervals `[l, r]`. A point of the road is covered if it lies in a chosen interval. Print the fewest intervals whose union covers every point of `[0, L]`, or `-1` if no choice does. Touching intervals, where one ends exactly where the next begins, leave no gap.
>
> Limits: n up to 2·10^5, 0 ≤ L ≤ 10^9, 0 ≤ l ≤ r ≤ 10^9.

**Plan.**
1. Sort the intervals by their left end.
2. Keep the `reach`: the farthest point so far such that everything from 0 up to there is covered. Before the first pick, nothing is covered, and the first interval must contain the point 0.
3. In each round, scan forward over all intervals whose left end is at or before the reach and remember the largest right end. If it does not move the reach forward (or for the first pick, does not contain 0), there is a gap and the answer is `-1`. Otherwise count one pick, move the reach to that end, and stop if the reach is at least `L`.

{{code: GRD-02/cover.teach.cpp region=solve}}

The scan pointer `i` moves only forward, so every interval is looked at once. The variable `best` is a `long long` only to hold the starting value `-1` next to values up to 10^9 without trouble.

The program was checked against a brute-force program that tries every subset of the intervals and tests the coverage at the end points and at the places right next to them (it doubles all coordinates, so that the point right after an end can be written as a whole number). The random inputs have 1 to 9 intervals, in three kinds: roads of length 0 to 8 with coordinates up to 10, roads of length 0 to 20 with coordinates up to 24, and roads near 10^9 with intervals up to a third of the length. 1,000 random inputs and 6 hand-made inputs agreed. The hand-made ones cover a road of length 0 with a single point interval, one interval over the whole road, two intervals with a gap of one between them, three intervals chained end to end, a point interval at 0 that leaves the stretch next to it uncovered, and two intervals that touch at the middle of a road of length 10^9.

{{trace: GRD-02/cover.trace.md}}

The trace shows a road of length 10 with six intervals. Round 1 sees only `[0,3]`. Round 2 sees `[1,4]` and `[2,5]` and keeps `[2,5]`, because 5 is the farthest end. Round 3 sees `[4,8]`. Round 4 sees `[6,7]` and `[7,10]` and keeps `[7,10]`. Four intervals cover the road, and no three can: after three picks greedy's reach is 8, which is the best that any three intervals can do.

**Cost.** `O(n log n)` time for the sort, `O(n)` for the scan, `O(n)` memory.

**Contest version.** The same loop in one block, with a `first` flag instead of a counter test.

{{code: GRD-02/cover.contest.cpp region=snippet}}

It passed the same tests.

### Where the picture breaks

- **A stopwatch has only one number.** Stays-ahead needs a single measure of progress that can be compared. If a solution has two things that matter (for example, time used **and** money spent), there is no single stopwatch, and the method does not apply.
- **The race has no cost for a runner.** If the legs have different values, so that taking more runners is not always better, the greedy list can be ahead in time and behind in value. Weighted selection needs dynamic programming.
- **Both teams run in the same direction.** The proof compares the `k`-th event of each list, so the two lists must be built in the same order. If an optimal solution could use events out of time order in a way the greedy one cannot, the comparison breaks.
- **The coach assumes the other team is valid.** The induction step uses the fact that the other list has no overlaps. If the problem allows some overlap (for example, two events may run at the same time on two stages), the step fails.

### Mistakes and misconceptions

> [!watch] Proving only that greedy gives a valid list
> A proof must also say why no list is longer. Showing that the greedy list has no overlaps proves nothing about optimality.

> [!watch] Comparing sizes before comparing steps
> "Greedy has at least as many events as the optimum" is the conclusion, not the induction hypothesis. The hypothesis is the statement about the `k`-th finishing time, which is what you can carry from step to step.

> [!watch] Using the wrong measure
> For activity selection, the start time and the length do not work as measures: a list can be ahead on length and behind on end time. The measure must be the quantity that decides what is still possible, which is the end time.

> [!watch] Breaking ties before checking compatibility
> Suppose the previous event ends at 4. Of `(2, 7)` and `(5, 7)`, only the second fits. Scan both candidates. Among compatible events with equal end times, any choice leaves the same time for later events. Add a tie-break if the task specifies one or you want reproducible output.

> [!watch] Treating touching as overlapping, or the other way round
> In the road problem, intervals that touch leave no gap. With the check `l <= reach` they chain; with `l < reach` they would not. Read the statement.

> [!watch] Missing the first pick of the road
> At the start nothing is covered, not even the point 0. The first interval must contain 0, not only start somewhere near it. The first pick is tested with `best >= 0`, the later ones with `best > reach`.

> [!watch] Scanning back
> The scan pointer in the road problem only moves forward. An interval that started before the reach and was passed over has its end already counted in `best`, so there is no reason to look at it again.

### Check yourself

**Does the shortest meeting win?** Two meetings run from 0 to 4 and from 4 to 8. A third runs from 3 to 5. You may start as soon as another meeting ends. Which meeting would a shortest-duration rule pick?

<details class="answer">
<summary>Show the reasoning</summary>

It takes the two-hour meeting and loses both four-hour meetings. Choosing the earliest finish leaves time for the second meeting. More generally, replace the first meeting in an optimal schedule with one finishing earliest. All later starts still fit. Duration alone gives no such guarantee.

</details>

**1. Predict.**
Cover the road `[0, 10]` with `[0,4]`, `[3,6]`, `[5,10]`, `[4,9]`. What does greedy pick, and how many?

<details class="answer">
<summary>Show answer</summary>

Round 1: only `[0,4]` starts at or before the reach 0, so it picks `[0,4]` (reach 4). Round 2 sees `[3,6]` and `[4,9]`, and the farthest end is 9: pick `[4,9]` (reach 9). Round 3 sees `[5,10]` and picks it (reach 10). Three intervals. (Two cannot do it: `[0,4]` and `[5,10]` leave a gap between 4 and 5.)

</details>

**2. Find the bug.**
A solution to the road problem picks, in each round, the interval with the **earliest** start among those not yet used. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

It may take many small intervals starting early instead of one long interval. On the road `[0, 10]` with `[0,1]`, `[0,10]` it picks `[0,1]` first. The measure of progress is the reach, so the rule must take the farthest end.

</details>

**3. What is the measure?**
For "most events that do not overlap", the greedy list has handovers at times 4, 7 and 11. A rival list has 5, 8. What does stays-ahead say, and does the rival lose?

<details class="answer">
<summary>Show answer</summary>

The claim is `f(g_k) <= f(o_k)` for the rival's steps: `4 <= 5` and `7 <= 8`. It holds. The rival has 2 events and greedy has 3, so the rival is not better.

</details>

**4. Where does the contradiction come from?**
In the last step of the proof, why can the other list not have an event `o_{m+1}`?

<details class="answer">
<summary>Show answer</summary>

Because `o_{m+1}` starts at or after `f(o_m)`, which is at least `f(g_m)`. So after `g_m` greedy still had an event it could take. Greedy only stops when no such event exists, so there is no such `o_{m+1}`.

</details>

**5. Touching.**
The road `[0, 4]` has the intervals `[0,2]` and `[2,4]`. How many does greedy pick with the test `l <= reach`, and what changes if the test is `l < reach`?

<details class="answer">
<summary>Show answer</summary>

With `l <= reach` it picks both (2 intervals): `[2,4]` starts at the reach 2. With `l < reach` the second interval is not considered, there is a gap at the point 2, and the answer is `-1`. The statement decides.

</details>

**6. A different problem.**
You may use each event on **two** parallel stages. Does the stays-ahead proof for one stage carry over directly?

<details class="answer">
<summary>Show answer</summary>

No. The proof compares two single sequences. With two stages a solution is two sequences that interact, and the measure of progress is no longer one number. A different argument is needed (for example, comparing the greedy with a lower bound such as the largest number of events that overlap).

</details>

### When the road is a circle

Now the intervals are arcs on a circle of length `L`, and together they must cover the whole circle. Use as few as possible. On a road there was a clear left end. On a circle there is none, and the start matters.

Take a clock with the arcs 10–3, 2–8, 5–9 and 8–11. Start with 5–9 and go on greedily: 8–11, 10–3, 2–8. That makes four arcs. But 10–3, 2–8 and 8–11 do it with three.

1. Write every arc twice, once as `[s, e]` and once as `[s + L, e + L]`. Sort by the start.
2. For each arc, find its best successor: among the arcs that start at or before its end, the one that reaches furthest. One pointer does this for all arcs.
3. From each arc you now need to know how many jumps lead to `s + L` or beyond. Store the arc after `1, 2, 4, 8, …` jumps ([[TR-03.01]]) and jump with the largest powers first.

The smallest count over all starts is the answer, and the cost is `O(n log n)`. An arc of full length covers the circle alone, so test that first. If a jump makes no progress, there is a gap and the circle cannot be covered. We compared this method with trying all sets on 6,000 random circles.

### Variants and extensions

- **Rooms for all events (interval partitioning).** Give every event a room, with the fewest rooms. The answer equals the largest number of events that overlap at one time, which the sweep of [[SRT-02.05]] finds. The proof in [[book:KT:149|(KT §4.1)]] does not compare with an optimal list: it compares with this lower bound.
- **Cover with points instead of intervals.** The fewest points that touch every interval is the same greedy as in [[SRT-02.06]], with the same stays-ahead proof.
- **Fewest jumps over an array.** Each cell says how far you may jump from it. The farthest cell you can reach after `k` jumps is the measure of progress, and the proof is the road proof again (this is the shape of the first practice task below).
- **Choose the most events with a break between them.** Add the break to every end time before the comparison; the proof is unchanged.
- **Weighted events.** Not greedy. The weights break step 4 of the proof, since "more events" no longer means "better".

### What to practise next

- **Drill 1:** write the stays-ahead statement for the road problem in your own words, with the measure, the base case and the step, in five lines.
- **Drill 2:** solve the road problem with a stress test against a brute force over subsets, as in E1, and then break the code on purpose: change `best > reach` to `best >= reach` and find the smallest input that exposes it.
- **Drill 3:** points lie on a line, and every segment you place has length 5. Find the fewest segments that cover all the points, and write the measure of progress and the induction step.

### Quick recap

- A stays-ahead proof compares the greedy list with any other valid list, step by step, on one number that measures progress.
- Four steps: name the lists, choose the measure, prove "greedy is ahead after `k` steps" by induction, then show that being ahead forces at least as many steps.
- For activity selection the measure is the finishing time of the `k`-th event. For covering a road it is the reach after `k` intervals.
- Shortest first and earliest start first fail already at the first step of the comparison.
- The method needs one comparable number and two sequences built in the same direction. It does not cover weighted problems.
