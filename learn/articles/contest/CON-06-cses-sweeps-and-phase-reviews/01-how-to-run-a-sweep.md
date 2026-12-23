---
id: CON-06.01
title: "How to run a sweep"
level: L3
hard: false
prereqs: [ADH-01]
cues: ["how to run a sweep", "CSES sweep", "finish the section you have not solved", "what does redo mean", "what does stretch mean", "skip if stuck and it returns later", "unsolved list", "how many problems per day", "sweep day routine", "contest day and review day inside a sweep", "when does a problem count as done", "parked problems", "CSES problem set order", "time box on a sweep day", "sweep summary"]
---

> [!story] Two learners, one section, six days
> Day 176 of the Ladder. Mira and Jonas both open the CSES Introductory Problems page. Both have solved some of the problems already; the page shows a tick next to each one.
>
> Jonas looks for the ones that sound fun. On day one he takes a problem about a grid that sounds clever, and fights it for three hours. He solves it, feels great, and has no time left for anything else. On day two he chooses another one by title. After six days he has solved five problems, three of them in the same style, and he has never looked at the rest of the page.
>
> Mira does it differently. On day one she counts the problems without a tick: fourteen. She writes the numbers one to fourteen in a notebook, in the order of the page. She sets a timer of 25 minutes for each, and she writes one line for every problem, solved or not. At the end of the sixth day all fourteen have a line. Seven she solved alone. Three needed a hint. Two needed the editorial. Two she parked, because they use a topic she has not met yet, and she wrote down where to read about it.
>
> Both worked about the same number of hours. Mira has attempted the whole section, a list of seven problems to come back to, and a clear picture of her gaps. Jonas has five ticks and a feeling.

A **sweep** is Mira's way. This section teaches it: what a sweep day is on the Ladder, how to run one from the first minute to the last, and what counts as done.

### The picture: a street sweeper's round

> [!picture] A street sweeper's round
> A street sweeper is given one street for the day. The job is not to find the most interesting rubbish. The job is to **cover the whole street once**, from the first house to the last, so that nothing is left behind. The sweeper walks in order and does not skip a stretch because it looks boring. Where a parked car blocks the gutter, the sweeper does not wait for the owner. A chalk mark goes on the road, and the round continues. The car is dealt with when it has moved. At the end of the day the supervisor counts: stretches swept, stretches marked.
>
> | On the street | In a sweep |
> |---|---|
> | the street | one section of the CSES problem set |
> | one stretch of pavement | one problem |
> | the first house to the last | the order of the problems on the page |
> | rubbish already cleared | problems with a tick: solved before |
> | rubbish left | the problems without a tick: the unsolved list |
> | sweeping a stretch | solving a problem inside its time box |
> | a parked car | a problem that needs a topic you have not met yet |
> | the chalk mark | a log row with the article to read and a return day |
> | the end-of-day count | the sweep summary |
> | going back for the marked stretches | the return list, later in the Ladder |

![Fourteen attempts grouped by sweep day. Seven were accepted independently, three after a hint, two after an editorial and rewrite, and two are still open.](img/sweeper.svg)

### What the Ladder asks on a sweep day

Open any sweep day on the Ladder and you find two short lines. For day 176 they say, in plain words:

- *Learn:* finish the Introductory Problems you have not solved yet; re-solve any you needed help with; read the problem set page.
- *Practice:* a list of four problems. Some carry a note in brackets.

The notes below are common in the Ladder’s sweep instructions:

| Note | Meaning | What you do |
|---|---|---|
| (redo) | you have met this problem before | solve it again from nothing, inside the time box, with no notes. If you cannot, it goes into the log again |
| (stretch) | a little above your level | give it the box; stopping at the end of the box is fine, and a log row is the result |
| (needs a later topic: skip if stuck, it returns in Phase N) | the problem uses a topic taught later | try it for the box; if you cannot see a route, park it with a note of the article and the day it returns |

Three sweeps come early in the plan, and they have the same shape:

| Sweep | Days | Phase | Time box | Study days | Contest day | Review day |
|---|---|---|---|---:|---:|---:|
| Introductory | 176 to 183 | 2 | 20 to 30 min | 6 | 181 | 182 |
| Sorting and Searching, part 1 | 323 to 330 | 3 | 30 to 40 min | 6 | 328 | 329 |
| Sorting and Searching, part 2 + Sliding Window | 530 to 537 | 4 | 40 to 45 min | 6 | 531 | 532 |

Each block is eight days: six sweep days, one contest day and one review day. The contest and review days stay as they are. A sweep does not eat them. The third sweep finishes Sorting and Searching and begins Sliding Window Problems. Keep a distinct attempt list for each section so the summary shows which skills remain weak. Four longer sweeps come later: graphs, trees and range queries (806–821, twelve study days), advanced techniques, strings and maths (1107–1125, fifteen study days), advanced graph problems (1356–1376, ten study days plus checkpoints), and additional problems (1377–1397, fifteen study days). Their time boxes grow from 45–60 minutes to 60–75 minutes. The same attempt and return method applies, with the later phase articles [[CON-09]], [[CON-10]] and [[CON-11]] for details.

**Why sweeps exist.** The Ladder does not teach a CSES section in one go. It scatters the problems across the plan, each one placed next to the topic that solves it. Of the 24 Introductory problems, 21 are named on days before 176. The sweep exists to close the gaps: the problems you skipped, the ones you needed help with, and the few that no earlier day named. That is why the first line says *finish*.

> [!booknote] Why work through harder problems
> Laaksonen explains that CSES is arranged by difficulty and warns against choosing only attractive, familiar problems. Repeated coding practice also makes implementation quicker and more reliable. The fixed sweep order is a useful application of those ideas, paired with a time budget rather than a promise to solve everything immediately. See [[book:GCP:20|printed p. 3]] and [[book:GCP:22|printed p. 5]].

### The idea in plain words

A sweep has four moves.

1. **Count.** Before you solve anything, write down the attempt list: unticked problems, required redos, and any old Accepted solutions you cannot yet rebuild, in page order. Its length is the size of the job.
2. **Spread.** Divide the list over the sweep days. A rule of thumb: divide by the number of study days available, rounded up. If you reserve one day for overruns, divide by the remaining five days. For fourteen problems, both plans suggest three a day. Five days at that rate cover fifteen attempts; the last day can absorb the spillover.
3. **Work in order, one box each.** Take the next problem, set the timer for the phase time box, and follow the stuck ladder from the Ladder (read the statement, small examples, a brute force, which topic; then only the first hint; then the editorial). Do not jump ahead to a more interesting problem.
4. **Close with a count.** At the end write the summary: how many were solved alone, with a hint, with the editorial, and parked. The parked ones go on the return list.

The rest of this section fills in the details of each move.

### Move 1: count the attempt list

On the CSES problem set page every section lists its problems in a fixed order. When you are logged in, a solved problem shows a tick. The published list is arranged roughly by difficulty, so working down the page means the early problems warm you up.

Write the list in your notebook. For each problem write only its **number** (the digits at the end of its address) and a blank for the outcome. Do not copy the title into your plan if you do not need it: the number is what you will compare later.

Two details matter.

- **A tick is not a verdict on you.** A problem solved a year ago and forgotten is ticked. If the Ladder marks it (redo), do it again anyway. If the Ladder does not, and you cannot explain your old solution, add it to the list.
- **An Accepted submission made with the editorial open still needs an independent attempt.** The tick appears for any Accepted submission. Be honest. If the editorial wrote it for you, include it on your attempt list.

### Move 2: spread the list over the days

The Ladder gives sweep days practice lines with a varying number of tasks. Those are *suggestions* from the plan, picked so that the section is covered across all six days. Your own list may be shorter or longer.

Use this arithmetic. Let *u* be the length of your unsolved list.

- If *u* is at most about 3 per study day (18 or fewer for six days), follow the Ladder's lines and add the leftovers on day six.
- If *u* is larger, keep the Ladder's lines for the (redo) items and spread the others. Park early. A problem well above your level gets one box, not three.

How long can a day take? The phase gives you about two hours of study per day at this point, of which the practice part is often 60 to 120 minutes. Take a time box of 25 minutes. Budget 25 minutes for a problem solved inside the box, including its brief log entry. A problem you fight to the end costs more: the box, then the first hint and 18 more minutes, then the editorial, a rewrite from memory and the log row. That is 25 + 18 + 20 + 5 = 68 minutes. So a 120-minute practice period holds one fully fought problem and two more boxes. Plan for that: **three attempts is a useful planning target for this budget**, and only when some of them fall inside the box.

### Move 3: the routine for one problem

Use the same steps for every problem. Write the time you start and stop.

1. **Read** the statement twice, then close the page and say it in two sentences ([[CON-01.02]]).
2. **Check the limits** and name the kind of solution they allow ([[CON-01.04]]).
3. **Try small examples** by hand and write the answers.
4. **Write the plan** in one or two lines before the first line of code.
5. **Code it**, test the sample, then test one small case of your own, and compare with a brute force if you wrote one ([[CON-03.07]]).
6. **Submit.** Read the verdict with care ([[CON-03.01]]).
7. **If Accepted inside the box:** write a one-line log row (solved alone) and move on.
8. **If the box ends first:** apply the stuck ladder: only the first hint or tag, then 15 to 20 minutes more, then the editorial ([[ADH-01.07]]). Close the editorial and write the solution from memory.
9. **Write the log row** with the outcome code (A alone, H hint, E editorial, S deferred) and the thing you missed ([[CON-06.03]]).

If you suspect the problem needs an unfamiliar topic, use the remaining box to check that suspicion with small cases and limits. Park it when the box or your daily budget ends. Parking is a decision with a written reason, not an escape. The map in [[CON-06.02]] tells you which article teaches it and on which day it comes.

> [!booknote] Use the verdict as a clue
> CSES reports test results after a submission. Even a short program that passes the sample can fail on a larger input. Laaksonen’s worked example shows that a number exceeding its type’s range can trigger wrong output and apparently endless execution. If the judge makes the failing input available, reproduce it locally. Check intermediate ranges before trying to make the algorithm faster. See [[book:GCP:23|printed p. 6]] and [[book:GCP:24|printed p. 7]].

### What counts as done

An attempt is logged with one of four outcomes. Coverage means you have logged an attempt, including a deferred one. Mastery requires solving independently.

| Outcome | Code | Counts as | Comes back? |
|---|---|---|---|
| Accepted independently, no help | A | done | only as (redo) if the plan says so |
| Accepted after the first hint and more thinking | H | done, but weak | yes, after about 3 and 10 days |
| Accepted after the editorial (rewritten from memory) | E | done, but not yours yet | yes, after about 3 and 10 days, from scratch |
| No independent working submission yet | S | open | yes, on the missing-topic day or a scheduled retry |

Never count a problem as done because you *read* the solution and nodded. The test is: can you close everything and write the solution again? If you have not rebuilt a working solution, record S with the editorial consulted in the note. Reading alone earns no E.

### The contest day and the review day inside a sweep

A sweep block is eight days, and two of them are not sweep days. Treat them as the Ladder does.

- **Contest day:** a real or virtual contest, as on any contest day. Do not use it to catch up on the sweep ([[CON-02.02]]).
- **Review day:** the planned reviews, the re-solve of two problems from the Lessons log with no notes, and the short reflection ([[CON-02.03]]). The sweep log is part of that log, so a sweep gives the review day good material.

On the first sweep the review lines name the recursion and backtracking block ([[SRC-04]]), the routine for attacking a problem ([[ADH-01]]), stacks and queues ([[DS-03]]) and binary search ([[SRC-03]]). They are short recalls. Do them first, as always.

### Example problem E1: Mira's six days

Mira's unsolved list has fourteen problems. The plan and the outcome, from her log:

| Day | Planned | Attempted | Outcomes |
|---:|---:|---:|---|
| 1 | 3 | 4 | A, A, H, S |
| 2 | 3 | 3 | A, E, A |
| 3 | 3 | 3 | H, A, E |
| 4 | 3 | 2 | A, H |
| 5 | 2 | 1 | A |
| 6 | 0 | 1 | S |

Look at the first row. She planned three and attempted four, because two of them fell inside the box and one was parked early. The planned column is the plan, and the attempted column is what happened. The totals are 7 A, 3 H, 2 E and 2 S: fourteen rows, 292 minutes in all, 20.9 minutes on average. Seven rows (the H, E and S ones) went to the return list. Notice that the 112 minutes spent on the seven A rows were quick and cheap, and the 180 minutes on the other seven are where the learning is.

### Example 2: one parked problem, minute by minute

Mira meets a made-up problem about the shortest way through a maze drawn on a grid. The time box is 25 minutes.

- **Minute 0 to 4:** she reads it twice and says it in two sentences: *find the fewest steps from a start to a goal; walls block steps*.
- **Minute 4 to 8:** she checks the limits (a grid of a thousand by a thousand) and sees that trying every path is far too slow.
- **Minute 8 to 14:** she tries a small grid by hand and finds the answer by counting layers outwards from the start. She feels that this is a known idea, but she does not have the code for it, and the Ladder line for the problem says to skip it if stuck, because the topic returns in a later phase.
- **Minute 14 to 25:** she tries to write a loop that walks the layers. It becomes tangled. At minute 25 the timer rings.

Her decision: park it. She writes the row: *outcome S, minutes 25, missed: layer-by-layer search on a grid, read DFS and BFS (GR-02), return on the day that article is taught*. She does not open the editorial today, because the topic article will make the editorial understandable in a way that today it would not be. That is a decision, not a surrender: the problem keeps a place on the return list with a day next to it.

> [!why] Why cover the whole section in order
> The plan is to find the **gaps**, not to collect ticks. A gap you never look at stays a gap. When you choose problems by title you pick the ones you suspect you can solve, so the gaps stay hidden, and the order of the page keeps you honest: you meet each kind of problem the section holds, including the kinds you would avoid. A fixed time box keeps any one problem from swallowing the week, and a written summary turns a week of work into a short list that the rest of the plan can use. The total effort is the same. What changes is that you end the week knowing what you know.

### What it costs

| Item | Amount |
|---|---|
| a sweep block | 8 days: 6 sweep days, 1 contest day, 1 review day |
| practice per sweep day | 60 to 120 minutes, about 3 attempts as a planning target |
| one problem fought to the end | about 68 minutes (25 + 18 + 20 + 5) |
| the unsolved list | measure your own list; earlier solved problems reduce it |
| log writing | about 5 minutes per problem |
| the summary | 15 minutes on the last day |

The cost is mostly attention: a sweep asks you to stay with a boring ordered list and to be honest in the log.

### Where the picture breaks

- **A street does not change while you sweep it.** A section does: a hint you read yesterday changes how you see today's problem, and a topic learned in week three would turn a parked problem into an easy one. The return list handles this.
- **A sweeper cannot choose which rubbish is hard.** You can, and the temptation is to choose the easy rubbish. The page order and the unsolved list take that choice away.
- **Sweeping is finished once.** A sweep is not: the same section comes back in later phases with a bigger time box.
- **The sweeper's supervisor counts in the evening.** Nobody counts for you. The summary is your own job, and it is the part most easily skipped.

### Common mistakes

> [!watch] Choosing problems by their title
> "Playlist" sounds nice, "Traffic Lights" does not. After ten days all the pleasant ones are done, and the gaps are still gaps. Go through the page from top to bottom. A problem you avoid is often the one you need.

> [!watch] Spending a day on one problem
> One problem is allowed one box and one ladder. If it needs more, record S and a retry date. You can take another box later. The budget for the sweep is the six days, not the single problem.

> [!watch] Ticking a problem after reading the solution
> You have read it, understood it and copied it. Three weeks later you cannot write it. Close the text and write the program from an empty file. If that fails, the outcome is S, and the problem returns.

> [!watch] Skipping the log row when the problem went well
> An A row costs one minute and tells you what is *not* a gap. A log of only failures hides your real level.

> [!watch] Using the contest day or review day to catch up
> They have jobs of their own ([[CON-02.02]], [[CON-02.03]]). Catch-up goes into the sixth sweep day and the slack in your plan, never into two days at once.

> [!watch] Parking everything that looks hard
> For a topic gap, name the missing technique and its article. For a budget overrun or a stuck attempt, name the obstacle and the next retry. A vague "looks hard" gives you no next step.

> [!watch] No summary at the end
> Without counts and a return list the sweep is only a pile of submissions. Write the summary on the last day, even if it is five lines.

### Check yourself

1. **Q1:** A section has 20 problems and 8 have a tick. How long is the unsolved list, and how many a day does it suggest over six days?

<details class="answer">
<summary>Show answer</summary>

12 problems, assuming no redos. Two a day fills all six days. To leave the sixth day free, plan five days of up to three attempts each.

</details>

2. **Q2:** You solved a problem inside the box, but only after reading the first hint. Which code does it get?

<details class="answer">
<summary>Show answer</summary>

H. The code A requires an independent Accepted solution. Record how long it took. An H row goes on the return list.

</details>

3. **Q3:** Why does a 120-minute practice period hold only one fully fought problem and two more boxes?

<details class="answer">
<summary>Show answer</summary>

A fully fought problem costs 25 + 18 + 20 + 5 = 68 minutes (box, hint time, editorial and rewrite, log row). That leaves 52 minutes, which is two boxes of 25 minutes.

</details>

4. **Q4:** A Ladder note says the problem needs a topic taught later and that you should skip it if stuck. What exactly do you do?

<details class="answer">
<summary>Show answer</summary>

Try the problem for the full time box. If you cannot see a route that fits the limits, park it: write a log row with outcome S, the missing topic, the article to read, and the day it returns. Do not open the editorial yet.

</details>

5. **Q5:** There is a contest day inside your sweep and you are two problems behind. What do you do?

<details class="answer">
<summary>Show answer</summary>

Take the contest day as planned. Put the two problems on the sixth sweep day if capacity allows. Otherwise add them to the next retry day, or defer until the relevant topic is taught. Never merge two days.

</details>

6. **Q6:** After five days the log shows 14 attempts: 7 alone, 3 with a hint, 2 with the editorial, 2 parked. What do you do with the 7 that were not solved alone?

<details class="answer">
<summary>Answer</summary>

The 3 and the 2 get a return day, on which they are solved again from an empty file. The 2 parked ones stay on the attempt list, with the missing topic written beside them. Only what works without help counts as finished.

</details>

### Variants and extensions

- **A short unsolved list.** If the list is under six problems, do them in the first two days and use the remaining days to redo problems you needed help with, then take the review days seriously.
- **A section you have never opened.** Do the first five problems in page order before you decide how to spread the rest.
- **The later, longer sweeps.** The sweep of graphs, trees and range queries runs twelve study days with a bigger time box; the steps are the same, and the map in [[CON-06.02]] matters more.
- **Sweeping with a friend.** Compare the logs after each box, not the code during it ([[CON-02.04]]).

### What to practise next

- **Drill 1:** open the Introductory Problems page and write your unsolved list with numbers and blanks.
- **Drill 2:** time yourself on one problem with the stuck ladder and fill in a full log row ([[CON-06.03]]).
- **Drill 3:** decide, for each problem on your list, whether it is likely an A, a parked topic, or a problem to fight, and compare with the outcome at the end of the week.

### Quick recap

- A sweep covers a whole section once, in page order, with one time box per problem.
- Count the attempt list first, including redos, then spread it, then work through it one box at a time.
- A submitted and accepted solution earns A, H or E according to the help used. An unfinished attempt earns S and a retry date.
- Defer an open problem with its obstacle and a return day. Add an article if a technique is missing.
- Contest and review days inside the block keep their own jobs.
- End the sweep with a summary and a return list.
