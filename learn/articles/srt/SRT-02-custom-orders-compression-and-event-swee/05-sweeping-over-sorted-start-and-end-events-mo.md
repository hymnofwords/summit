---
id: SRT-02.05
title: "Sweeping over sorted start and end events (most overlaps at once)"
level: L3
hard: false
prereqs: [SRT-02.04]
cues: ["sweep line", "event sweep", "start and end events", "most overlaps at once", "maximum number of intervals at the same time", "counter over sorted events", "tie order of events", "half-open versus closed intervals", "queries as events", "how many intervals contain a point", "union length of intervals", "line sweep O(n log n)", "events sorted by time"]
---

> [!story] The doorman with a clicker
> A small theatre has one door and a doorman with a hand clicker. When a guest walks in, he presses the button and the number goes up by one. When a guest leaves, he presses the other button and the number goes down. At any moment the display shows how many guests are inside. The manager wants one fact for the safety report: **the most guests that were ever inside at the same time.** She does not need to know who the guests were. She asks the doorman for his log of arrivals and departures, in time order, and reads the largest number the clicker ever showed.
>
> That is the whole technique. Each stay turns into two events, an arrival and a departure. The events go in time order. A counter runs along them. The answer is read from the counter.

The pattern is called a **sweep line**, or an **event sweep**: imagine a vertical line that moves from left to right across the time axis, stopping at every interesting moment. The books use exactly this example ([[book:GCP:65|(GCP §4.2.1)]], [[book:CPH:285|(CPH ch. 30)]], [[book:EPI:57|(EPI §10.2)]]). This section shows the details that decide whether your answer is right: the order of events at the same time, and how to mix questions into the events.

### The picture: the doorman's log

> [!picture] A counter running along sorted events
> Five guests stay for different stretches of the evening. Each stay becomes two ticks on the time axis. Read the ticks from left to right. At each tick the clicker moves by one, and you note the value. The highest value is the answer. In between the ticks nothing happens, so you only need to look at the ticks.
>
> | At the theatre | In C++ |
> |---|---|
> | a guest's stay | an interval `[l, r)` |
> | arrival tick | an event `(l, +1)` |
> | departure tick | an event `(r, −1)` |
> | the doorman's log in time order | the sorted events |
> | the clicker display | the counter `cur` |
> | the most guests ever inside | `best = max(best, cur)` after each event |
> | a guest leaving at the exact minute another arrives | a tie: the order of the two events must be decided |

![Five stays on a timeline from 1 to 10 with the clicker value after each event: 1, 2, 1, 2, 3, 2, 1, 2, 1, 0. The highest value, 3, is marked at time 6.](img/clicker.svg)

### The idea in plain words

1. **Turn every object into events.** For an interval `[l, r)`, make an event at `l` that changes the state by `+1` and an event at `r` that changes it by `−1`. The state can be a count, a sum of weights, or a set.
2. **Sort the events** by time. At equal times, order them by a rule that you choose for the problem.
3. **Walk through the sorted list** and update the state. After each event, use the state: record a maximum, add up a length, answer a question.

Since only the events change anything, a sweep costs `O(n log n)` for sorting plus `O(n)` for the walk, whatever the size of the coordinates. It is the natural partner of compression ([[SRT-02.04]]): compression says only the ends matter, and the sweep visits exactly the ends.

**The rule for ties.** Two events at the same time: which goes first? It depends on whether the intervals include their ends.

- **Half-open** `[l, r)`. The guest is inside from `l` up to but not including `r`. A guest who leaves at time 5 is gone when another arrives at time 5, so they are **not** together. Process the departure first, the arrival second.
- **Closed** `[l, r]`. The guest is inside at `r` too. A guest who leaves at time 5 and one who arrives at time 5 **are** together at that moment. Process the arrival first, the departure second.

If you pick the wrong order, the counter shows a peak that never happened, or misses one that did. The tie order is the most common bug in sweeps, and the statement of the problem tells you which one you need ("at the same moment", "overlap", "touch").

**Mixing queries into the sweep.** A query "how many intervals contain the point `x`?" is also an event, at time `x`. It does not change the counter; it **reads** it. Where the query goes among equal times decides whether the ends are counted. For closed intervals the order at one coordinate is: starts, queries, ends.

**Other states.** The counter can carry any state that events update in `O(log n)` or better: a sum of weights (`+w` and `−w`), a multiset of active values (insert and erase), or the length of covered time (add the gap between events whenever the counter is positive). [[book:CPH:286|CPH ch. 30]] extends the idea to segments in the plane, with a range-query structure holding the active ones.

### A tiny example by hand

Five guests, half-open stays: `A [2, 7)`, `B [4, 9)`, `C [6, 8)`, `D [1, 3)`, `E [8, 10)`. Ten events, sorted by time, with departures before arrivals at the same time.

{{trace: SRT-02/sweep.trace.md}}

Read down the counter column: 1, 2, 1, 2, 3, 2, 1, 2, 1, 0. The peak is 3, after `C` arrives at time 6, when `A`, `B` and `C` are all inside. At time 8 the table shows `C` leaving (counter 1) **before** `E` arrives (counter 2). Under the half-open rule, `C` is gone at 8, so `C` and `E` never meet.

The tie order is not a detail. A second test makes it plain: three guests with stays `[1, 3)`, `[3, 5)` and `[5, 7)`, who never meet.

{{code: SRT-02/tie-order.run.md}}

With departures first, the counter peaks at 1: nobody ever shares the room. With arrivals first, the counter peaks at 2, which is wrong for half-open stays.

### The precise version

**Events and their order.**

{{code: SRT-02/snippets.cpp region=sweep-events}}

The type is `−1` for leaving and `+1` for arriving, so sorting by `(time, type)` puts leaving first at equal times. This is neat: the sign **is** the sort key. For closed intervals, swap the signs of the types in the sort (or sort by `(time, −type)`).

**The counter.**

{{code: SRT-02/snippets.cpp region=sweep-counter}}

The function builds the events, walks them, adds `type` to `cur` and keeps the largest value. With stays `[10,15)`, `[6,12)`, `[14,16)`, `[5,13)` the peak is 3. With the touching stays `[1,3)`, `[3,5)` it is 1.

**Union length.** The same sweep idea works without events: sort by start and keep one growing block.

{{code: SRT-02/snippets.cpp region=sweep-union}}

For stays `[10,15)`, `[6,12)`, `[14,16)`, `[5,13)`, the blocks merge into one, `[5, 16)`, of length 11. Each interval either starts a new block (a gap) or extends the current one (`blockEnd = max(blockEnd, r)`). The `max` matters: a later interval may end before the block does.

**Queries as events.** For the stabbing problem below, each query becomes an event with its own kind, and the sort key is `(coordinate, kind)`.

### Why it works

**The counter is the state at the line.** Let the sweep line stand right after the event with index `t` in the sorted list. The counter then equals the number of intervals that have started (events `+1` with index ≤ `t`) minus the number that have ended (events `−1` with index ≤ `t`). An interval that has started and not ended is exactly an interval that contains the moments between the event `t` and the event `t + 1`. So the counter counts the intervals alive on that stretch.

**The maximum is at an event.** The counter changes only at events, so between two events it is constant. The largest value of the counter over all moments is the largest value after some event. Reading it after each event is enough.

**The tie order is the problem's definition of "together".** If the problem treats `[1, 3)` and `[3, 5)` as disjoint, the counter must drop before it rises at time 3. If it treats closed intervals `[1, 3]` and `[3, 5]` as sharing the point 3, the counter must rise before it drops. The sort key encodes the definition.

**Union length.** Sort by start. While the next interval starts no later than the current block's end, it overlaps or touches the block, so the block grows to the larger end. Otherwise there is a gap, the block is finished, and a new one starts. Every point of the union lies in exactly one block, and each block is a maximal piece, so the sum of the block lengths is the union length.

**Check on the tiny example.** The trace's peak is 3 after the sixth event. At that moment `A [2,7)`, `B [4,9)`, `C [6,8)` are inside, and `D [1,3)` has left. The counter after each event agrees with counting the open intervals by hand.

### What it costs

| Step | Cost |
|---|---|
| build `2n` events | `O(n)` |
| sort the events | `O(n log n)` |
| walk with a counter | `O(n)` |
| walk with a state that needs a structure (set, multiset) | `O(n log n)` |
| memory | `O(n)` |
| queries as extra events | `n + q` events, `O((n + q) log (n + q))` |

An alternative with two sorted arrays and no event structure: sort all starts, sort all ends, and merge them with two pointers, taking the next smaller time. It does the same walk without the `Event` type.

### Example problem E1: how many intervals contain each point

> **Problem.** You get `n` closed intervals `[l, r]` and then `q` query points. For each point, print how many intervals contain it.
>
> Limits: n and q up to 2·10^5, coordinates between −10^9 and 10^9.

The direct way checks every interval for every query: `O(n q)`, which is 4·10^10. The sweep answers all queries in one pass.

**Plan.**
1. Make an event for each start (`kind 0`), each end (`kind 2`) and each query (`kind 1`, remembering its number).
2. Sort by `(coordinate, kind)`: at the same coordinate, starts first, then queries, then ends. The intervals are closed, so an interval that starts at `x` or ends at `x` contains `x`.
3. Walk the events. A start adds one to `open`. An end subtracts one. A query writes the current `open` into its answer.
4. Print the answers in the original query order.

{{trace: SRT-02/stabbing.trace.md}}

The table shows four intervals `A [1,4]`, `B [3,6]`, `C [6,6]`, `D [2,9]` and five queries. At coordinate 6 the order is `C starts`, `query 4`, `B ends`, `C ends`, so the query sees `B`, `C` and `D`, three in all. At coordinate 4 the query comes before `A ends`, so `A` still counts.

{{code: SRT-02/stabbing.teach.cpp region=solve}}

The code stores each event with its coordinate, kind and query number. The sort uses only the coordinate and the kind. The answers go to `answer[e.id]` so the output order is the input order.

The program was checked against a brute-force program that tests every interval for every query. The random inputs have 1 to 7 intervals and 1 to 7 queries, in three kinds: coordinates 0 to 8, coordinates 0 to 3 (many ties at ends), and coordinates in the whole range ±10^9. 1,000 random inputs and 6 hand-made inputs agreed. The hand-made ones cover a point interval with a query on it, an interval with queries before, at both ends of it, two intervals sharing the point 4, the extreme values ±10^9, two identical zero-length intervals with a query on them and right after them, and a nested interval with queries at 0, 3, 4 and 11.

**Cost.** `O((n + q) log (n + q))` time, `O(n + q)` memory.

**Contest version.** Because the intervals are closed, the number that contain `x` is *the number that start at or before `x`* minus *the number that ended before `x`*. Two sorted arrays and two binary searches give it.

{{code: SRT-02/stabbing.contest.cpp region=snippet}}

`upper_bound(starts, x)` counts the starts with `l ≤ x`. `lower_bound(ends, x)` counts the ends with `r < x`. Every interval with `r < x` also has `l ≤ x`, so the difference counts those with `l ≤ x ≤ r`. It passed the same tests, in `O((n + q) log n)`, and it is shorter. The event version is the one that extends: if each interval carries a weight, or you need the largest active value, the events are what you add to.

### Where the picture breaks

- **A doorman sees guests arrive in order.** A sweep needs all the events sorted before it starts. It is an offline method. For a live stream you need a structure that accepts events in any order.
- **A clicker counts bodies.** It cannot say who is inside. If a problem needs the identity of the active interval (the one that ends soonest, the longest one), keep the active intervals in a `set` or `priority_queue` and erase them at their end events ([[LNG-18.05]]).
- **One door, one dimension.** The sweep works on one axis. In the plane, the sweep line moves along one coordinate and a data structure holds the other, which is how the rectangle and segment problems are solved ([[book:CPH:286|CPH ch. 30]]).
- **Time is continuous in the story.** In code, the times are integers and the **definition** of overlap must be fixed: half-open, closed, or "open on both sides". The story does not say which.

### Mistakes and misconceptions

> [!watch] Putting the wrong event first at equal times
> A guest who leaves at time 5 and a guest who arrives at time 5 are together only if the intervals are closed. Decide from the statement, and encode it in the sort key.

> [!watch] Sorting only by time
> If you sort pairs `(time, type)` with the default order and the types are `−1` and `+1`, leaving comes first. If your types are `0` and `1` for arrive and leave, arrival comes first. Check which one you wrote.

> [!watch] Forgetting the ends
> Three meetings follow one another, and your counter rises to 3. Nobody ever leaves, because only the starts are events. Each interval needs two: +1 at the start, −1 at the end.

> [!watch] Reading the answer before applying the event
> The maximum must be taken **after** the counter changes on an arrival, and the value right before a departure is the one that counts if departures are processed first. Update, then record.

> [!watch] Treating a question as an interval
> "How many are there at time 7?" is put in as an event and raises the counter by 1. From then on all numbers are too large. Give questions their own kind: read the counter, do not change it.

> [!watch] Computing the union on unsorted intervals
> [5, 8] comes first, then [1, 3]. The block ends at 8, and since 1 lies before 8, the second one counts as contained. Its length 2 is missing. Sort by the start first.

> [!watch] Sorting events with a comparator that is not a strict weak order
> If the comparator uses `<=` on the time or the type, the sort can fail on many equal events ([[SRT-02.01]]).

### Check yourself

**Two events at noon** A room is booked from 10 to 12 and from 12 to 14. Does a sweep need one room or two? Decide before choosing how to break ties.

<details class="answer">
<summary>Show the reasoning</summary>

For half-open bookings [10, 12) and [12, 14), release the first room before admitting the next guest. The count goes 1, 0, 1. With both endpoints included, process arrivals first and the count reaches 2. The input times did not change. The meaning of an endpoint did.

</details>

**1. Predict.**
Half-open stays `[1, 4)`, `[2, 6)`, `[4, 8)`, `[5, 7)`. What is the largest number inside at once?

<details class="answer">
<summary>Show answer</summary>

3. At time 5 the guests `[2,6)`, `[4,8)` and `[5,7)` are all inside (`[1,4)` left at 4).

</details>

**2. Find the bug.**
A program counts the busiest moment for closed intervals but sorts events with departures first at equal times. What does it get wrong?

<details class="answer">
<summary>Show answer</summary>

It misses the overlap of intervals that touch at one point: one leaves at 5 and another arrives at 5, and with closed intervals they are together at 5. Arrivals must come first.

</details>

**3. Closed or half-open?**
You must find when two meetings "overlap", and a meeting that ends at 10:00 and one that starts at 10:00 do not overlap. Which tie order?

<details class="answer">
<summary>Show answer</summary>

First the ends, then the starts. For half-open meetings `[start, end)`, the room is free again at 10:00. With the other order the counter would show 2 for a moment.

</details>

**4. Union.**
Intervals `[1, 4]`, `[2, 3]`, `[6, 8]`, `[8, 9]` are given in this order. What is the union length, and which line of the union code makes the nested interval harmless?

<details class="answer">
<summary>Show answer</summary>

The blocks are `[1, 4]` (length 3) and `[6, 9]` (length 3), so the union length is 6. The nested `[2, 3]` is harmless because of `blockEnd = max(blockEnd, r)`: 3 is less than 4, so the block end stays 4. The intervals `[6, 8]` and `[8, 9]` touch, and `l > blockEnd` is false for the second, so they merge.

</details>

**5. Queries.**
For closed intervals, a query at `x` and an interval ending at `x`: which comes first in the sort?

<details class="answer">
<summary>Show answer</summary>

The query. The interval contains `x`, so it must still be counted when the query reads the counter. The order at one coordinate is starts, queries, ends.

</details>

**6. Cost.**
There are `n = 10^5` intervals and `q = 10^5` queries. How many events are sorted, and what is the time?

<details class="answer">
<summary>Show answer</summary>

`2n + q = 3·10^5` events, sorted in `O(3·10^5 · log(3·10^5))`, about 5.5·10^6 comparisons. The walk is linear.

</details>

### Variants and extensions

- **The time or the place of the peak.** Record the time when the best value was first reached, or the whole stretch where the counter equals the maximum.
- **Weighted events.** Use `+w` and `−w` to find the busiest period by total weight, or "the maximum total load".
- **A multiset of active items.** Insert at the start event, erase at the end event, and read `*s.rbegin()` for the largest active value ([[LNG-18.02]]).
- **Rectangles and segments.** Sweep over `x`, keep a structure over `y` ([[DS-07]], [[DS-08]]).
- **Differences instead of events.** When the coordinates are small, a difference array does the same job without sorting ([[DS-02]]). When they are large, compress them first ([[SRT-02.04]]).

### What to practise next

- **Drill 1:** write the sweep for half-open and for closed intervals as one function with a flag, and test both against a brute force over a small range of integers.
- **Drill 2:** for intervals with weights, print the largest total weight at one moment.
- **Drill 3:** print the first time at which the counter reaches its maximum, and the length of the time that it stays at the maximum.

### Quick recap

- A sweep turns each interval into two events, sorts them, and walks a counter along them.
- Only events change the state, so the cost is `O(n log n)` for the sort and `O(n)` for the walk.
- The order of events at the same time encodes whether ends count: departures first for half-open intervals, arrivals first for closed ones.
- Queries can be events too. At a coordinate, starts come first, then queries, then ends (closed intervals).
- Union length: sort by start and grow one block with `max` of the ends.
- It is an offline method. All events must be known and sorted first.
