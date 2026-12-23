---
id: ADH-02.06
title: "Speed targets"
level: L2
hard: false
prereqs: [ADH-02.05]
cues: ["speed targets", "implementation speed", "split times", "time per problem", "how long should an easy problem take", "step budget", "count the steps first", "simplest method that fits", "template", "rehearse a routine", "practice log", "time limit estimate", "do not over optimise"]
---

### Fast where it counts

"Speed" means two different things in competitive programming, and an implementation problem tests both. There is **your speed**: how many minutes pass from opening the statement to an accepted submission. And there is **the program's speed**: whether the code runs within the time limit on the largest input. Beginners often work on neither in a useful way. They type faster, hoping to gain minutes, or they optimise code that was already fast enough.

This section gives you a way to improve both on purpose. For your own speed, the method is to **measure the parts of your routine and rehearse the slow part**. For the program's speed, the method is to **count the steps before writing the code**, and to choose the simplest method whose count fits the limit. Neither needs talent. Both need a stopwatch and a pencil.

> [!picture]
> **Everyday picture: the pit crew with a stopwatch.** A racing crew changes four wheels in a few seconds. Nobody got there by working faster at everything. They filmed the stop, timed each movement, found the slowest one (usually the loosening of a stubborn nut), and rehearsed that movement until it stopped being slow. The other movements were left alone. And they never practised in the middle of a race.
>
> | In the pit lane | In your practice |
> |---|---|
> | the stopwatch | a timer you start when you open the statement |
> | the split times of each movement | minutes for **read, plan, code, samples, edge cases, fix-ups** |
> | the slowest movement | the part of your routine that eats the most minutes |
> | rehearsing that movement | solving a known task again, from scratch, against the clock |
> | the tools laid out in order | a **skeleton** with fast input and 64-bit totals, ready to type |
> | the rule "never practise during the race" | try new habits in training, not in a contest |

![A timeline of an example target for an easy problem: read 3 minutes, plan 2, code 8, samples 2, edge cases 3, 18 minutes in all.](img/pitcrew.svg)

### The idea in plain words

**Part one: your speed.** Split every problem you solve into six parts and write the minutes next to each:

1. **Read** the statement (the three passes of [[ADH-02.01]]).
2. **Plan** the structure: the rule list, the order, the tables ([[ADH-02.02]], [[ADH-02.04]]).
3. **Code** it.
4. **Samples**: run them, compare by hand if a sample fails.
5. **Edge cases**: write and run two or three of your own ([[CON-03.06]]).
6. **Fix-ups**: everything after the first wrong answer.

The pattern in these numbers is usually a surprise. For most learners the *code* column is **not** the largest. Reading and fix-ups are. A learner who spends 5 minutes coding and 15 minutes fixing is not slow at typing. That learner is skipping the passes that prevent the fixing. The remedy is to spend a little more on reading and planning, and the total goes down.

**Part two: the program's speed.** Before you write any code, compute a rough count of the steps for your method on the largest input and compare it with the budget. The budget is about 10⁸ simple steps per second ([[CPX-01.03]]). If the count is far below the budget, write the simplest version, even if a cleverer one exists. If it is above, change the method before you type.

### The precise version

**A table of targets.** The numbers below are an *example* for a short implementation problem of the easiest kind. They are a starting point to compare with your own log, not a law, and they depend on you and on the problem.

| Part | Minutes | What it contains |
|---|---:|---|
| Read | 3 | three passes, rule list on paper |
| Plan | 2 | tables, functions, which types |
| Code | 8 | typing from the skeleton |
| Samples | 2 | run, compare, fix typos |
| Edges | 3 | two or three hand-made cases |
| **Total** | **18** | accepted on the first try |

The point of such a table is not the total. It is that **each part has a place and a limit**, so you notice which one is running over. If *read* passes 6 minutes, the statement is hard, and the plan may need a fresh start. If *code* passes 15, you may have chosen a structure that is too clever ([[ADH-02.04]]).

**A skeleton ready to type.** A good way to shave the *code* part is a skeleton that you can type without thinking: fast input, a `long long` alias, and one function per test case that takes its input and returns its answer:

{{code: ADH-02/snippets.cpp region=skeleton}}

The function takes the input stream as a parameter, so a test can hand it a string instead of the keyboard, which is how the program in the course checks it. Fast input settings (`ios::sync_with_stdio(false)` and `cin.tie(nullptr)`) go in `main`, as shown in [[LNG-03.06]]. Keep the skeleton **short**. Every extra line is something to remember, and a skeleton that you do not type from memory slows you down.

**A step budget before the code.** For the shell game of [[ADH-02.05]], the budget function counts moving everything against the marker method:

{{code: ADH-02/budget.cpp region=budget}}

The count for the naive method is the number of rotations times `n`, plus the swaps. The count for the marker is `n + q`. The program prints them for five sizes:

{{trace: ADH-02/budget.trace.md}}

Read the table as a decision. With `n = q = 1000`, the naive method does about half a million steps, which is nothing, so **write the naive method** and be done. With `n = q = 10000` it does 50 million, still under one second's worth. At `n = q = 100000` it does five *billion*, and from there the marker method is the only one that fits, with only 200,000 steps. The table also tells you how much to *worry*: a count a hundred times under the budget needs no thought, and a count a hundred times over means a different method, not a faster loop.

### Example 1 · Reading a split-time log

Suppose your last five easy problems gave these minutes:

| Problem | Read | Plan | Code | Samples | Edges | Fix-ups | Total |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1 | 1 | 0 | 7 | 1 | 0 | 12 | 21 |
| 2 | 2 | 0 | 9 | 2 | 0 | 9 | 22 |
| 3 | 1 | 1 | 6 | 1 | 1 | 14 | 24 |
| 4 | 2 | 0 | 8 | 3 | 0 | 6 | 19 |
| 5 | 1 | 0 | 7 | 1 | 0 | 11 | 20 |

(These numbers are made up for the example.) The *code* column is steady at about 7 minutes, which is fine. The *fix-ups* column is the largest, and the *read*, *plan* and *edges* columns are almost empty. The log says: **the code is not slow, the preparation is missing**. The experiment for the next five problems is to spend 3 minutes reading and 2 planning, and 3 on edges, and see whether the fix-ups fall. If the total drops from 21 to 17, that is a 4-minute gain without typing any faster.

A log like this is the best use of the practice pack: do the four problems with a timer, and fill one row per problem. After a week, the shape of the table shows where to work. Compare with the habit of [[CON-02.03]], the lessons log.

### Example 2 · Counting the steps for a simulation

A statement says: *there are up to 10⁵ lamps in a row and up to 10⁵ operations; each operation flips every lamp in a range*. The straightforward program loops over the range for each operation. Count:

- Each operation touches up to `n = 10⁵` lamps, and there are `q = 10⁵` operations. The count is `n · q = 10¹⁰`.
- The budget is about 10⁸ for one second.
- The count is a hundred times too big.

The method must change before you code. Not a faster loop: the *shape* of the work. For this particular problem a technique called a *difference array* handles each flip in one step and rebuilds the row once at the end, giving about 2·10⁵ steps. You will meet it in a later article. What matters here is the habit: you found the problem with a pencil in 30 seconds, not with a *Time limit exceeded* on the judge after 20 minutes.

Now the opposite case: *up to 1000 lamps and 1000 operations*. The count is `10⁶`, a hundred times **under** the budget. The loop over each range is correct, short and fast enough, and the clever method would only add a chance for a bug. **The simplest method that fits the budget is the right one.**

### Example 3 · What to rehearse

A pit crew rehearses the slow movement. What is the slow movement for you? Common answers, and the drill for each:

- *Reading takes too long or misses details.* Drill: take statements of old problems, do only passes one and two, and compare your rule list with a friend's or with the sample's answer.
- *Typing the skeleton.* Drill: type it from memory five times and time it. It should take under a minute.
- *Small tasks you meet again and again* (a robot on a grid, a door log, a tiered fine). Drill: write each of them from scratch, with a timer, once a week, until it takes a third of the first time. These are the building blocks of every implementation problem.
- *Edge cases.* Drill: for each solved problem, write three edge cases *before* looking at what the code does, and check the program against them.
- *Debugging.* Drill: print the state after each event on a small input ([[ADH-02.03]]) and compare it with the hand trace.

Rehearse one of these per week and keep the log. A drill that does not change the numbers in the log is a drill to replace.

> [!why]
> **Why rehearsing the slow part works.** A routine has a fixed number of parts, and the total is their sum. Speeding up a part that takes 1 minute out of 20 cannot gain more than 1 minute, even if it becomes instant. Speeding up the part that takes 12 minutes by a quarter gains 3. The log tells you which part is large. Rehearsal turns a conscious step into a habit, and habits do not consume attention, which is the thing you are short of in a contest. The same argument applies to the program: counting steps tells you which loop is the large part, so you do not spend an hour tuning a loop that costs 0.01 seconds.

### What it costs

The measuring costs about a minute per problem: you start a timer and write six numbers afterwards. The rehearsal costs a few hours across a month. The step counting costs less than a minute per problem and gets faster with practice. All of it is cheap compared with a single wrong submission on a problem you "knew how to do".

There are costs of a different kind: measuring too much can turn into worrying about the clock, which makes reading worse. Use the numbers after the problem, not during it. A timer that you glance at every minute is a distraction.

### Where the picture breaks

The pit crew is a fair picture of rehearsal and not of everything:

- **A pit stop is the same every time.** Problems differ, so you rehearse *components* (reading, a skeleton, a small simulation) and not whole solutions.
- **A pit crew works as a team.** In most contests you work alone, and the skills that a crew shares among its members all fall on you.
- **The stopwatch is exact.** Minutes in your log are rough, and the *shape* of the table matters more than any single number.
- **Speed is not the only target.** A solution accepted in 10 minutes with a lucky guess is worth less for learning than one in 25 minutes that you understand.

### Common mistakes

> [!watch]
> **Trying to type faster.** Symptom: hours spent on typing drills with little change in contest results. Cause: assuming typing is the slow part. Fix: log the six parts for a week. If *code* is under a third of the total, typing is not your problem.

> [!watch]
> **Skipping the read and plan to "save time".** Symptom: the code part is short and the fix-ups are long. Cause: reading once, as in [[ADH-02.01]]. Fix: spend the minutes on the front of the routine and watch the total fall.

> [!watch]
> **Optimising code that is already fast enough.** Symptom: a clever solution to a problem with `n = 1000`. Cause: the step count was never done. Fix: count steps first. If the count is under about 10⁷, write the plain method.

> [!watch]
> **Counting the wrong thing.** Symptom: the estimate says fast and the judge says *Time limit exceeded*. Cause: counting `n` but missing that the inner work is `n` as well. Fix: multiply the nested sizes, and include the operations that hide a loop, such as `erase` at the front of a vector ([[LNG-17.09]]).

> [!watch]
> **A skeleton that grows.** Symptom: a 60-line template with macros you half remember. Cause: adding extra lines for safety. Fix: keep only what you type from memory, and remove the rest.

> [!watch]
> **Trying a new habit in a contest.** Symptom: confusion in the middle of a round. Cause: using an unpractised technique when it counts. Fix: try new habits in training and bring them to a contest only when they feel routine.

> [!watch] **Judging progress by one good day.** Symptom: you think you are twice as fast, and the next round is as slow as before. Cause: a single easy problem says little. Fix: log at least ten problems of the same level, and compare the middle value of the times, not the best one.


### Check yourself

1. **Q1:** What are the six parts of the routine to time?

<details class="answer">
<summary>Show answer</summary>

Time reading, planning, coding, sample tests, edge cases and fixes separately. If you finish coding in eight minutes and then spend six correcting an indexing mistake, record the six under fixes. That distinction tells you which part of the routine needs practice.

</details>

2. **Q2:** A log shows 7 minutes of coding and 12 of fix-ups. What does it suggest, and what do you try?

<details class="answer">
<summary>Show answer</summary>

The code is not slow, and the preparation is missing. Try spending more time on reading, planning and edge cases for the next five problems and see whether the fix-ups fall.

</details>

3. **Q3:** With `n = q = 10⁵` and `q / 2` rotations of `n` cups each, roughly how many steps does the naive cup game take, and does it fit one second?

<details class="answer">
<summary>Show answer</summary>

About `5·10⁴ · 10⁵ = 5·10⁹` steps, fifty times the budget of 10⁸, so it does not fit. A marker method needs about `n + q = 2·10⁵` steps.

</details>

4. **Q4:** With `n = q = 1000` the naive method is about 5·10⁵ steps. What should you write?

<details class="answer">
<summary>Show answer</summary>

The naive method. It is far under the budget, and it is the shortest and safest code.

</details>

5. **Q5:** Why is a short skeleton better than a long one?

<details class="answer">
<summary>Show answer</summary>

A skeleton helps only if you can type it from memory without thought. Extra lines are extra things to forget, and a template that you have to look up costs time instead of saving it.

</details>

6. **Q6:** Your times for reading are 2, 3, 2, 14 and 3 minutes. Why is the middle value better than the average here, and what do you do with the 14?

<details class="answer">
<summary>Answer</summary>

The middle value is 3, the average 4.8, pulled up by a single outlier. The 14 still deserves a look: write down what happened there, because one long misreading costs more than all the others together.

</details>

### Variants and extensions

- **Time boxes.** Give each problem a limit and move on when it passes ([[CON-02.01]]).
- **Contest pacing.** In a contest the order of problems matters as much as the speed on each. Start with those whose statement you can finish reading first.
- **Upsolving.** After the contest, finish what you could not and add the rows to the log ([[CON-02.02]]).
- **Reading speed.** For long statements, the first pass can be done at a normal reading pace. The second must be slow.
- **Run-time checks.** When a program is near the budget, time it on a maximum input you generate yourself, before submitting.
- **Memory budgets.** The same counting habit applies to memory: an array of 10⁸ `int`s is 400 MB ([[CPX-01.05]]).

### What to practise next

- **Drill 1:** solve the four problems of the practice pack with a timer and fill in one log row for each. Find the largest column.
- **Drill 2:** type your skeleton from memory three times, and remove any line that you needed to look up.
- **Drill 3:** for five old problems, write the step count of the plain method and the budget, and decide whether a cleverer method was needed.

### Quick recap

- There are two speeds: yours and the program's. Improve each by measuring.
- Time six parts: read, plan, code, samples, edges, fix-ups. Rehearse the largest.
- Reading and fix-ups usually cost more than typing.
- Count the steps before coding and compare with about 10⁸ per second.
- Choose the simplest method that fits the budget. Change the method, not the loop, when it does not.
- Keep your skeleton short, and test new habits in training, not in a contest.
