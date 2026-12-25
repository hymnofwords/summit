---
id: GEO-02.03
title: "Intersections by sweeping segments"
level: L6
hard: false
prereqs: [GEO-02.02]
cues: ["sweep line intersections", "count crossing segments", "horizontal and vertical segments", "Fenwick over y", "does any pair of segments intersect", "Shamos-Hoey"]
---

> [!story] The city cabling survey
> An engineer has drawings of thousands of cables, some running east to west and others north to south, and must report how many places they cross.
>
> Comparing every east-west cable with every north-south one takes days. Instead the engineer slides a ruler across the drawing from west to east. A list on the side records which east-west cables are currently under the ruler. Whenever the ruler reaches a north-south cable, the list tells how many of those cables it crosses.

A **sweep line** turns a two-dimensional question into a sequence of one-dimensional ones. A vertical line moves from left to right and stops only at **events**: places where something starts, ends or must be asked. Between events nothing changes, so nothing needs to be done.

### The picture: a ruler across the drawing

> [!picture] A list of what is under the ruler
> Open a height when a horizontal segment starts, close it when it ends, count at each vertical one.
>
> | On the drawing | In the program |
> |---|---|
> | the ruler | the sweep position x |
> | east-west cable | a horizontal segment |
> | north-south cable | a vertical segment |
> | the side list | a Fenwick tree over heights |
> | counting on the list | a range sum |

![Each vertical segment becomes one range query over the currently open heights.](img/cross.svg)

### The idea in plain words

List all events: a horizontal segment opens at its left end and closes at its right end; a vertical segment asks a question at its `x`. Sort the events by `x`. Keep, for every height, how many horizontal segments at that height are open. A question is then "how many open heights lie between `y1` and `y2`?", which a Fenwick tree answers in logarithmic time.

Segments include their end points, so at the same `x` the order must be **open, then ask, then close**. The kind numbers 0, 1, 2 give this order for free when the events are sorted as tuples.

### A tiny example by hand

Horizontal at `y = 2` from 1 to 5 and at `y = 4` from 3 to 7; vertical at `x = 4` from 0 to 5.

> [!pause] Before the table: predict
> How many crossings?

> [!pause] Predict the tie
> A horizontal segment ends at `x = 5` and a vertical one stands at `x = 5`. Do they touch?

<details class="answer">
<summary>Then check</summary>

Yes. The question at x = 5 must be processed before the close at x = 5, which the event kinds guarantee.

</details>

{{trace: GEO-02/cross.trace.md}}

Two: at the moment the ruler is at 4, both horizontal segments are open, and both heights lie between 0 and 5.

### The precise version

Collect the distinct heights of horizontal segments and sort them, so that each height gets a small index. For each horizontal segment `(y, x1, x2)` push events `(x1, 0, y)` and `(x2, 2, y)`; for each vertical `(x, y1, y2)` push `(x, 1, y1, y2)`. Sort. Process: kind 0 adds one at the index of `y`; kind 2 subtracts one; kind 1 adds to the answer the sum over indices from the first height not below `y1` up to the last height not above `y2`.

{{code: GEO-02/cross.teach.cpp region=solve}}

Rules to remember:

1. **Order ties as open, ask, close** for closed segments.
2. **Compress the heights,** they may be huge.
3. **Use lower_bound for y1 and upper_bound for y2.**
4. **The answer can be quadratic:** use 64 bits.

### Why it works

**In one breath.** At each vertical segment the structure holds exactly the horizontal segments whose x-range covers it.

**In more detail.** A horizontal and a vertical segment cross exactly when `x1 ≤ x ≤ x2` and `y1 ≤ y ≤ y2`. When the question at `x` is processed, every open with `x1 ≤ x` has happened, because opens at equal `x` sort first, and no close with `x2 ≥ x` has happened, because closes at equal `x` sort last. So the Fenwick tree counts exactly the horizontal segments satisfying the first condition. The range sum over heights then applies the second. Each crossing pair is counted once, by the single question of its vertical segment.

**Check on the tiny example.** At `x = 4` the open heights are 2 and 4, both inside 0 to 5: count 2. ✓

### What it costs

With `n` horizontal and `m` vertical segments there are `2n + m` events. Sorting and processing cost `O((n + m) log(n + m))`, memory `O(n + m)`. The count can reach `n·m`, about `10^10` for `10^5` of each, so it needs 64 bits.

### Example problem E1: counting crossings

> **Problem.** Given `n` horizontal and `m` vertical segments, print the number of pairs that share a point.
>
> Limits: `n, m ≤ 8` in the tests; `10^5` in contests.
>
> Example: one horizontal and one vertical segment touching at an end count as 1.

**Plan.** Events, sorted, with a Fenwick tree over compressed heights.

**Testing.** Compared with testing every pair, with many equal coordinates so that the tie order is exercised constantly.

**Contest version.**

{{code: GEO-02/cross.contest.cpp region=snippet}}

### Does any pair of general segments cross

The classic test for arbitrary slopes is due to Shamos and Hoey. Sweep from left to right and keep the open segments in a balanced set ordered by their height **at the current x**. The key fact: just before the leftmost crossing, the two crossing segments are neighbours in that order. So it suffices to test a segment against its neighbours when it is inserted, and to test the two neighbours of a segment against each other when it is removed. That is `O(n)` intersection tests and `O(n log n)` time.

The difficulty is in the details. The comparator evaluates heights at the sweep position, which changes, yet the set stays valid only because no two segments swap order before the first crossing is found, and the algorithm stops there. Vertical segments need a rule of their own, and several segments meeting at one point must be handled. The comparison itself should use the orientation test from [[GEO-01]] on integers, not computed heights. Use it only when the statement really has slanted segments.

### Reporting all crossings

The Bentley and Ottmann extension also treats crossings as events and swaps the two segments there, in `O((n + k) log n)` for `k` crossings. It is rarely needed in contests.

### The same sweep, other questions

**Points inside rectangles:** open and close the rectangle on its heights, and ask at each point, or the reverse: open points and ask over rectangles with signed queries. **Maximum number of intervals overlapping:** a one-dimensional sweep with a counter. **Nearest earlier point in Manhattan distance:** a sweep with a tree storing maxima after rotating coordinates.

### Worked example with ties

Horizontal `(y=0, 0..3)`, verticals at `x = 0` from 0 to 0 and at `x = 3` from -1 to 1. Events sorted: open at 0, ask at 0, ask at 3, close at 3. Both questions see one open height, so the answer is 2. If the close were ordered before the question, the second crossing would be lost, and a test with random coordinates in a tiny range finds that error at once.

### Turning a problem into a sweep

Ask three things. Which coordinate do I sweep over? What must the structure hold between events? What is asked, and at which events? If the answers are a coordinate, a set of numbers, and a range count or minimum, the code is a sort plus a Fenwick tree or a segment tree.

Two horizontal segments that overlap on the same line are not counted here, since only pairs of a horizontal and a vertical one are asked for. Read the statement on this point. If such pairs count as well, sort the segments of each height and handle them in a separate pass.

### Where the picture breaks

> [!picture] Where the ruler differs
> A real ruler moves continuously.
>
> | The picture says | What to remember |
> |---|---|
> | the ruler slides | the program jumps from event to event |
> | crossings are seen as they pass | they are counted by a range query |
> | cables have width | segments touch at single points |
> | two cables never overlap | collinear overlaps need their own rule |

### Mistakes and misconceptions

> [!watch] Closing before asking
> A horizontal segment ends at `x = 4`, a vertical one stands exactly there. If "end" comes before "ask" at the same `x`, the touch is not counted. The order at equal `x`: begin, ask, end.

> [!watch] `upper_bound` for the lower end
> A vertical segment starts at `y1 = 2`, and a horizontal one lies at height 2. They touch. `upper_bound(2)` skips the height 2, and the crossing is lost. Use `lower_bound` for the lower end and `upper_bound` for the upper one.

> [!watch] Using heights as indices without compressing
> Heights up to 10^9 would need a Fenwick tree with 10^9 places, 4 GB. Only the heights of the horizontal segments matter, at most 10^5. Sort them, remove repeats, and use the rank as the index.

> [!watch] Counting crossings in 32 bits
> 100,000 horizontal and 100,000 vertical segments can cross 10^10 times. An `int` holds about 2·10^9 and turns negative. The number grows with the product, so use `long long`.

> [!watch] Segment ends in the wrong order
> Input `x = 4` from `y = 5` down to 0 is allowed. The range from 5 to 0 is empty, or gives a negative count, and crossings vanish. Swap the ends when you read them. The same goes for left and right ends.

> [!watch] Testing against everything in the set
> For general segments it is enough to test the new one with its two neighbours: the first crossing always happens between neighbours. If you test all, 100,000 long parallel segments need 5·10^9 tests, although none of them cross.

> [!watch] Ordering segments by rounded heights
> Two segments that nearly touch at `x` may get the same rounded height, or the wrong order. The set then no longer finds its own elements, and `erase` removes nothing. Compare by the orientation test in whole numbers.

### Check yourself

**1. Predict.** Three horizontal segments all crossing three vertical ones.

<details class="answer">
<summary>Grid</summary>

9: each of the three horizontal ones meets each of the three vertical ones. The number of crossings can be as large as `n²/4`, so count them and do not list them.

</details>

**2. True or false.** The sweep visits every integer x.

<details class="answer">
<summary>Events</summary>

False. It jumps from event to event, however far they are apart.

</details>

**3. Find the bug.** Kinds are open = 0, close = 1, ask = 2.

<details class="answer">
<summary>Order</summary>

At the same `x`, segments that end there are removed before the question is asked. The touch at the right end is lost. "Ask" must come before "close".

</details>

**4. What changes if....** ends are not included?

<details class="answer">
<summary>Ties</summary>

Turn the order at the same `x` round: close, ask, open. Then a segment is no longer or not yet there at its ends. In `y`, count only values strictly between the ends.

</details>

**5. Compute by hand.** Events for 4 horizontal and 3 vertical segments.

<details class="answer">
<summary>Two per horizontal</summary>

11: a start and an end for each of the 4 horizontal ones, and one question for each of the 3 vertical ones.

</details>

**6. Explain it back.** Why a Fenwick tree?

<details class="answer">
<summary>Range count</summary>

It can change one height and sum a range of heights, both in logarithmic time. The sweep needs exactly these two operations.

</details>

**7. Cost.** Brute force for 10^5 and 10^5?

<details class="answer">
<summary>Product</summary>

10^10 tests: too slow.

</details>

### Choosing what to sweep over

Here the sweep goes along `x` and the structure is indexed by `y`. It could equally go along `y` with the roles of the two kinds of segment exchanged. The choice matters only when one direction has a much smaller range or when one kind of segment is far more numerous: the kind that is **queried** costs one range sum each, the kind that is **stored** costs two updates each, and both are logarithmic, so in practice either is fine.

### Offline thinking

Notice that the whole input was available before any work started, and the program answered the vertical segments in an order of its own choosing. This is the offline idea from [[DS-14]]: a two-sided condition on `x` became "what is currently in the structure", leaving only the condition on `y` for the data structure. If segments arrived one at a time and each needed an immediate answer, a two-dimensional structure would be required instead, with another logarithm in time and much more memory.

### Debugging a sweep

Print every event with the contents of the structure after it, for an input of three or four segments, and compare with a drawing. Almost every sweep bug is visible at once: a height missing at the moment of a question, or one that should have left. When only the random test fails, make the coordinate range smaller until the failing case is small enough to draw.

### Change one thing

Report, for each vertical segment, the lowest horizontal segment it crosses. Predict. Keep the open heights in an ordered multiset and use lower_bound of y1, then check that the result is at most y2.

### Variants and extensions

- **Only "is there a crossing?".** Shamos and Hoey compare neighbours in the sweep and stop at the first crossing. That takes `n log n`.
- **All crossings.** Bentley and Ottmann also put each found crossing into the event queue, where the two segments swap places. Cost `(n + k) log n` for `k` crossings.
- **Points in rectangles.** Write each rectangle as a difference of two half-strips. The sweep adds points, a Fenwick tree counts ([[DS-10.06]]).
- **One dimension less.** "How many intervals overlap?" is the same sweep on a line, with +1 and −1 ([[DS-02.03]]).

### What to practise next

- List the events of a small drawing by hand.
- Code the count and test with tiny coordinates.
- Continue with the union of rectangles.

### Quick recap

- Events sorted by x.
- Open, ask, close.
- Fenwick over heights.
- `O((n+m) log)`.
