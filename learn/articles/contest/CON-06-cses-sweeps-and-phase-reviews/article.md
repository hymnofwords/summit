## The 60-second version

A sweep covers a whole CSES section once, so that no gap is left unseen. It needs a method and a log. Three ideas cover it.

- **How to run a sweep** ([[CON-06.01]]). Count the attempt list first: unticked problems, required redos and old assisted solutions you cannot rebuild. Spread it over six study days using your actual time budget. Give each problem one time box and the stuck ladder. An Accepted solution earns A, H or E according to the help used. Record S for an unfinished attempt. The three notes on a Ladder line mean: (redo) solve it again from nothing, (stretch) try it and stop at the end of the box, and a "needs a later topic" note means park it if stuck. The contest day and the review day inside the block keep their own jobs.
- **A map from every CSES section to Learn articles** ([[CON-06.02]]). Summit’s local CSES snapshot has 18 sections and 400 problems. Find the section, read its row (first named day, articles to read first, articles to go deeper), pick the article by the symptom, and compare with today's day. Open the map after the time box, never before. If an unfamiliar prerequisite blocks progress, defer the problem with the article and a return day.
- **Logging what you missed** ([[CON-06.03]]). Record every attempt, using a short tally for independent successes. For others, write: day, section, number, minutes, outcome (A, H, E or S), what you missed in one line, a trap code, the article and the return days. H and E rows return after 3 and 10 days, S rows on the missing-topic day or their scheduled retry, and a return day never falls on a contest day. At the end, count by outcome, trap, section and article, and write one sentence.

## Use this when

**You are on Ladder days 176 to 183, 323 to 330 or 530 to 537.** These are the first three sweeps. The third also starts Sliding Window Problems. Use the four tasks below once, before or during your first sweep, and keep the log for all of them.

**You are about to open a CSES section and do not know where to start.** Count the unsolved list and follow the page order ([[CON-06.01]]).

**A problem defeats you and you do not know what to read.** Use the map ([[CON-06.02]]), after the box.

**You keep making the same mistake.** Count your log rows by trap code ([[CON-06.03]]).

**Not this article:**
- How to attack a single problem and the stuck ladder: [[ADH-01]].
- Time boxes, upsolving and the Lessons log in general: [[CON-02]].
- Classifying a statement by its limits and tags: [[CON-04]].
- Testing and debugging a solution: [[CON-03]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that explains the problem.

1. **Did you count the unsolved list on the first day?** Without it, you cannot spread the work ([[CON-06.01]]).
2. **Are you working in page order?** Picking by title hides your gaps ([[CON-06.01]]).
3. **Did the time box run out, and did you follow the ladder?** Only the first hint, then 15 to 20 more minutes, then the editorial ([[CON-06.01]]).
4. **Can you write the solution again with everything closed?** If you have consulted an explanation but cannot rebuild a working solution, the outcome is S ([[CON-06.01]]).
5. **Is the missing topic taught later than today?** Check the days in the map and park with a return day ([[CON-06.02]]).
6. **Does each unresolved row have a diagnosis and a next step?** A row without them cannot be counted or fixed ([[CON-06.03]]).
7. **Does any return day fall on a contest day?** Move it to the next day ([[CON-06.03]]).
8. **Did you write the summary at the end?** Counts and one sentence, on the last day ([[CON-06.03]]).

## Cheat card

**The outcome codes.**

| Code | Meaning | Returns |
|---|---|---|
| A | Accepted independently | only assigned or needed redos |
| H | solved after the first hint | after 3 and 10 days |
| E | solved after the editorial, rewritten from memory | after 3 and 10 days, from a blank page |
| S | deferred: still open | missing-topic day or scheduled retry |

**The trap codes.** M missing topic, I idea not found, S too slow, W wrong on some test, O overflow or type, B off by one, R misread statement, C slip in the code.

**The sweep shape.** Eight days: six sweep days, one contest day, one review day. Time box by phase: 20 to 30 minutes at day 176, 30 to 40 at day 323, 40 to 45 at day 530.

**One fully fought problem.** 25 minutes (box) + 18 (hint) + 20 (editorial and rewrite) + 5 (log row) = 68 minutes. A 120-minute practice period holds one of these and two more boxes.

**The local catalog sections.** Introductory 24, Sorting and Searching 35, Dynamic Programming 23, Graph Algorithms 36, Range Queries 25, Tree Algorithms 16, Mathematics 37, String Algorithms 21, Geometry 16, Advanced Techniques 25, Sliding Window 11, Interactive 6, Bitwise Operations 11, Construction 8, Advanced Graph 28, Counting 18, Additional I 30 and Additional II 30 problems: 400 in all.

**The three most common mistakes.** Choosing problems by title. Counting a problem done after reading the editorial. Writing rows without a return day.

### Practice assignment · Four tasks

You do not need a computer for these, only paper and the log you made in [[CON-02.03]]. The tasks use made-up numbers, so that the answers can be checked. Plan about an hour. Write your answer down before you open a check.

#### 01 · Plan a sweep

A CSES section has 27 problems, and your page shows a tick on 11 of them. You have six sweep days, a time box of 25 minutes, and a practice period of 120 minutes a day.

1. How long is your unsolved list?
2. How many problems a day does that suggest over six days, rounded up? Does that fit a target of three attempts a day?
3. A fully fought problem costs the box, then 18 minutes with the first hint, then 20 minutes for the editorial and the rewrite, then 5 minutes for the log row. How many minutes is that?
4. Suppose half of the unsolved list (8 problems) is solved inside the box and the other half needs a full fight. How many minutes does the sweep need in all, and how many a day? Does it fit into 120 minutes a day?

<details class="spoiler">
<summary>Hint for 01</summary>

Subtract the ticks from the total first. For question 4 add two products: the problems solved inside the box times 25, and the problems fought to the end times the answer to question 3.

</details>

<details class="spoiler">
<summary>Check 01</summary>

1. 27 − 11 = **16** problems.
2. 16 ÷ 6 rounded up is **3** a day. Six days at three attempts a day can cover 18, so 16 fits that count. The time budget is a separate test.
3. 25 + 18 + 20 + 5 = **68 minutes**.
4. 8 × 25 + 8 × 68 = 200 + 544 = **744 minutes**, which is **124 minutes a day**. That is above 120, so it does **not** fit. The six days together hold 720 minutes. This plan needs 24 more minutes even before any extra overhead. Defer at least one unfinished attempt to the next available study day. If a specific missing topic blocks it, schedule that topic’s teaching day. Do not hide the shortfall by borrowing the contest day.

</details>

#### 02 · Read a log

This log comes from a sweep on days 323 to 330. Each row is *day, minutes, outcome, trap, article*.

| # | Day | Min | Out | Trap | Article |
|---:|---:|---:|---|---|---|
| 1 | 323 | 14 | A | | |
| 2 | 323 | 35 | H | I | SRC-03 |
| 3 | 323 | 40 | E | S | CPX-01 |
| 4 | 324 | 22 | A | | |
| 5 | 324 | 40 | S | M | DS-15 |
| 6 | 324 | 31 | A | | |
| 7 | 325 | 38 | H | B | SRC-03 |
| 8 | 325 | 12 | A | | |
| 9 | 326 | 40 | E | W | CON-03 |
| 10 | 326 | 28 | A | | |
| 11 | 327 | 40 | H | S | CPX-01 |
| 12 | 330 | 40 | S | M | DP-02 |

1. How many rows are A, H, E and S, and what share was solved alone?
2. How many minutes in all, how many on the A rows, and how many on the rest?
3. Which trap codes appear twice, and which article appears twice?
4. Days 328 and 329 are a contest day and a review day. For each H and E row, write its two return days (3 and 10 days later), moving a return that falls on a contest day to the next day.

<details class="spoiler">
<summary>Hint for 02</summary>

Count by tally, then add the minutes in two groups. For the return days, add 3 and 10 to the day of each H and E row, and check each result against the contest day, 328, and the later contest day, 335.

</details>

<details class="spoiler">
<summary>Check 02</summary>

1. **A 5, H 3, E 2, S 2**, twelve rows. The share solved alone is 5 ÷ 12 = **41.7%**.
2. **380 minutes** in all (average 31.7), **107** on the A rows and **273** on the rest.
3. Trap codes **M** (missing topic) and **S** (too slow) each appear twice. The articles **SRC-03** and **CPX-01** each appear twice.
4. Row 2 (day 323, H): 326 and 333. Row 3 (day 323, E): 326 and 333. Row 7 (day 325, H): 328 is a contest day, so **329**, and 335 is a contest day, so **336**. Row 9 (day 326, E): 329 and 336. Row 11 (day 327, H): 330 and 337. The S rows return on the days their articles are taught: DS-15 on day 1010 and DP-02 on day 407.

</details>

#### 03 · Use the map

Three made-up statements. For each, name the CSES section, the first article you would read, and say whether you would read it now or park the problem if you are on day 300.

- **A.** A map of *n* towns and roads with nonnegative lengths, up to 100,000 towns. Find the cheapest way from the first town to the last.
- **B.** A row of *n* shelves and *q* questions "how many boxes are on shelves a to b?", with updates that change the count on one shelf.
- **C.** A string of lowercase letters and many questions about whether a short word occurs inside it.

<details class="spoiler">
<summary>Hint for 03</summary>

Find the section first, from the kind of data. Then look at the days of the articles in the map and compare them with day 300.

</details>

<details class="spoiler">
<summary>Check 03</summary>

- **A.** Graph Algorithms. The article for weighted roads is GR-04, taught on days 361 to 373. On day 300 it is ahead, so **park** it with a return day of 361. GR-02, taught on days 295 to 304, is worth reading now.
- **B.** Range Queries. Prefix sums (DS-02) solve the version without updates. With updates you need DS-07 (days 472 to 480) or DS-08 (days 481 to 492), both ahead of day 300, so **park** the version with updates.
- **C.** String Algorithms. STR-02 is taught on days 493 to 502, ahead of day 300, so **park** it too. If the word is short and the string is short, a simple loop may still pass the limits: check the box first.

</details>

#### 04 · Plan the checkpoint

The second sweep ends on day 330, and the gate of phase 3 is on day 350.

1. How many days are there from day 331 to the gate, counting both ends?
2. Which days are checkpoint days, which is the rest day, and which are the contest and review days?
3. Write a plan for the checkpoint days: which four ways do you read the log, and what do you produce at the end?

<details class="spoiler">
<summary>Hint for 04</summary>

Subtract to count the days. The Ladder gives each day a kind; days 331 to 350 hold study days, contests, reviews, checkpoint days, a rest day and the gate.

</details>

<details class="spoiler">
<summary>Check 04</summary>

1. 350 − 331 + 1 = **20 days**.
2. **Checkpoint days: 344, 345, 346, 347.** The rest day is **348**. Contest days are 335, 342 and 349. Review days are 336 and 343. The gate is day 350. The other nine days (331 to 334, 337 to 341) are study days.
3. Read the log by **outcome** (re-solve the E rows from a blank page), by **trap** (a code three times becomes a one-line rule), by **section** (a section with under half solved alone gets its first-read articles again), and by **article** (an article in two rows or more is read next). At the end, write **one sentence** naming the single change for the next phase.

</details>
