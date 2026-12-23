---
id: CON-05.01
title: "Speed drills"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["speed drill", "three problems in 45 minutes", "how to get faster at easy problems", "type code faster", "800 rated problems", "read plan code test submit", "re-solve day", "stopwatch practice", "interval training for programming", "why am I slow on easy problems", "median solve time", "drill log", "code template", "typing speed", "warm up before a contest", "timed practice"]
---

> [!story] The 40-minute easy problem
> Rina can solve most 800-rated problems. She is proud of that, until she enters her first Div. 4 round and solves two problems in two hours. She knew how to solve the third one. She ran out of time.
>
> The next day she reads her own submissions with the times next to them. Problem A: 6 minutes. Problem B: 31 minutes. Why 31? She had understood B in five minutes. She then spent ten minutes finding where she had misread the output format, five minutes finding a typing slip, and eleven minutes writing a loop she had written a hundred times, because she was not sure of the syntax for reading a whole row.
>
> Her trouble is not ideas. It is **fluency**: the speed between "I know what to do" and "it is accepted". Fluency can be trained, and the training has a name: a speed drill.

Most of this tutorial is about finding ideas. This section is about the other half: turning an idea you already have into a correct program quickly. Contests reward both. In a Div. 4 round, the first problems are not hard, so the winner is often the person who writes them fastest and with the fewest rejected tries.

### The picture: interval training

> [!picture] A runner's intervals
> A runner who wants to run a faster mile does not only run long, slow miles. Once or twice a week, the coach sets **intervals**: four times 400 metres, each in a fixed time, with a rest between. The distance is shorter than a race. The speed is fixed. The runner is not exploring the route, because the route is known. The only thing being trained is the pace.
>
> | On the track | In practice |
> |---|---|
> | the 400 m interval | one easy problem with a time cap |
> | a known, flat route | problems below your level, whose idea you already know |
> | the stopwatch and the target time | 15 minutes a problem |
> | the rest between intervals | a minute to write the log line |
> | pace | the time from "I see the idea" to "accepted" |
> | a long, slow run | your normal practice on harder problems |

![A bar of 45 minutes divided into three intervals of 15 minutes. One interval is split into read and plan 4 minutes, code 7 minutes, test 3 minutes and submit 1 minute.](img/intervals.svg)

### The idea in plain words

A **speed drill** is a short, timed set of problems that are easier than your normal level. The aim is not to learn a new idea. The aim is to make the *known* steps automatic: reading a statement, writing a loop, reading input, printing output, testing a sample.

The ladder describes the first drill for day 184: **three problems rated 800, in 45 minutes**. That is 15 minutes each. A problem rated 800 is the easiest rating on Codeforces. Of the 11,244 rated Codeforces problems in the Learn catalogue, 1,119 (10.0%) are rated exactly 800 and 2,341 (20.8%) are rated from 800 to 1,100, so you will not run out.

Why does speed matter? Halim and co-authors write the first tip of their book in three words: *type code faster*. They point out that two teams can solve the same number of problems, and then it is coding skill and typing speed that decides the ranking. Their example is two teams that each solve 8 problems, where one gets its first problem accepted 5 minutes earlier and then runs at the same pace. That team ends 8 × 5 = 40 minutes ahead on penalty [[book:CP4-1:36|(p. 6)]]. They also note that the average typing speed in the world is about 40 words a minute, while the authors themselves type at 55 to 95 [[book:CP4-1:36|(p. 6)]].

### What a drill trains, and what it does not

A drill trains four things.

1. **Reading.** Finding the output, the data and the limits in a minute ([[CON-04.01]]).
2. **Coding.** Your template, your loops, reading a row and a grid, printing in the right format.
3. **Testing.** Running the samples and one edge case of your own before you submit.
4. **Calm.** Working with a clock running, without panic.

A drill does **not** train finding a new idea. If a problem needs an idea you do not have, it is not a drill problem. Stop at the cap, log it, and move it to your Lessons log ([[CON-02.03]]). A drill with unknown ideas turns into a bad hour of practice, and you learn nothing about speed.

### The fifteen minutes, split

Here is what a 15-minute problem looks like when it goes well.

| Step | Minutes | What happens |
|---|---:|---|
| read and plan | 4 | read the statement twice, write the three signals, say the plan in one line |
| code | 7 | write the solution from your template |
| test | 3 | run the samples, then one small case you made yourself |
| submit and record | 1 | submit, write the time on your drill log |
| total | 15 | |

These numbers are a guide, not a law. A simulation problem may need more coding and less planning. What matters is that you know where your minutes go. If the first step takes 8 minutes, your reading is the weak point. If the third takes 10, you are making mistakes, and the drill is telling you so.

### How to run a drill

1. **Pick the problems before you start.** Three problems rated at or below 800, whose ideas you know. Hide their tags. Write down the order.
2. **Clear the desk.** Template open, nothing else. No notes, no editorial, no phone.
3. **Start a timer for each problem**, 15 minutes. Say aloud when you start.
4. **At 15 minutes, stop.** If the problem is accepted before that, write the time. If not, write "over", stop, and go to the next. The cap is the point: the drill measures speed, and a problem that runs over has a lesson, not a time.
5. **Log three numbers** for each problem: the time, the number of rejected tries, and one word for where the time went (reading, coding, testing, typing).
6. **Afterwards**, use the over-the-cap problems as upsolving ([[CON-05.03]]).

The ladder also sets a **re-solve day**: two problems from your Lessons log, solved again without notes, then one new problem rated 800 to 1,100. The re-solve part is a drill in disguise. You know the idea, you must now write it from memory and quickly. It fits the same cap.

### The drill log

Keep one line per problem.

| Day | Problem | Minutes | Rejected tries | Where the time went |
|---|---|---:|---:|---|
| 184 | first | 14 | 0 | coding |
| 184 | second | over (15 + 7 later) | 1 | reading the output format |
| 184 | third | 9 | 0 | - |

Keep drill time and later work separate. For the second problem, the timer stopped at 15 minutes. It took seven more minutes during upsolving. The drill log says **over**. The total time to solve was 22 minutes.

### Example 1: reading a drill log

A student logs nine problems. Including upsolving, her times in minutes are `14, 22, 9, 18, 15, 11, 25, 13, 16`. Their mean is about `15.9`. To see what a typical problem cost, sort them and look at the fifth value.

- **The median is 15.** Five of the nine problems were solved within the cap. Four needed more time.
- **Four problems went over: 22, 18, 25 and 16.** She looks at the "where the time went" column. The 22 and the 25 say *reading*: she misread an output format and a condition. The 18 says *testing* (a loop that was off by one). The 16 says *typing*.
- **The fix is specific.** For reading, she adds a step: before coding, write the output line she expects for the first sample. For off-by-one, she runs one more small case. For typing, she copies the template from a file and does not retype it.

Three drills a week for four weeks give 36 attempts and at most `36 × 15 = 540` minutes of timed practice. Log upsolving separately. If the median falls from 15 to 12 and stays under the cap for two weeks, try a drill at 900.

### Example 2: when the clock runs out

A drill problem is at minute 15 and the program is half-written. What to do?

1. **Stop.** Do not give yourself "five more minutes". The cap is the rule, and a rule you bend on the first day is not a rule.
2. Write a row: "over, reading the output spec took 9 minutes".
3. Move to the next problem. Start its timer.
4. At the end of the drill, finish the half-written problem **without a timer**, to learn from it. This is upsolving, and it belongs after the drill.

The cap gives you honest data. A drill where you "finish anyway" measures how long you take when there is no limit, which is not what contests give you.

> [!why] Why train speed at a lower difficulty
> Two skills compete in a contest: finding the idea and executing it. If you train both on hard problems, the idea eats all your attention, and execution stays slow. By training on problems whose idea you know, you give execution all your attention. The runner who trains 400 m intervals does it so that the mile pace feels easy on race day. In the same way, a program you can write in seven minutes leaves you time for the problems where you must think.

### What it costs

| Item | Time |
|---|---|
| one drill (three problems) | 45 minutes plus 5 for the log |
| the plan | 3 drills a week, about 2.5 hours |
| choosing the problems | 5 minutes, once a week |
| a monthly look at the median | 10 minutes |

### Where the picture breaks

- **A runner's body is the same each day.** Your mind is not. A problem can be hard today because you slept badly. Compare medians over weeks, not single days.
- **A runner's track is flat and known.** A problem always has a surprise, such as a misread output. Part of a drill is to meet it calmly.
- **Intervals only train the legs.** A drill trains typing and structure, but if you drill only 800 problems you do not grow. Move the level up when the median is below the cap for two weeks.
- **A stopwatch is exact.** Your split of 4, 7, 3 and 1 minutes is rough. Treat it as a guide to find your slow step.

### Common mistakes

> [!watch] Drilling problems with ideas you do not know
> A drill is for known ideas. If you cannot start, stop at the cap and log it. Do not turn the drill into a struggle.

> [!watch] Letting the cap slide
> "Only five minutes more" turns 15 minutes into 40. You solve the problem in the end, but you no longer train speed, and the other two problems of the day are not done. Stop at 15, write down where you were stuck, and take the next one.

> [!watch] Looking only at the mean
> The times 10, 11, 12, 13 and 60 have the mean 21.2. It sounds like a bad week, but four of five problems were fast. The median is 12. Use the median for the trend, and look at the 60 separately: what happened there?

> [!watch] Writing down the time without a reason
> "25 minutes" tells you nothing next week. "25 minutes, 12 of them for reading the input" tells you what to practise. Add two or three words for each slow problem: reading, idea, typing or bug.

> [!watch] Retyping the template every time
> Typing the same 30 lines takes two minutes in every drill, and in five drills that is ten. The clock then measures your typing and not your solving. Keep the template in a file, and copy it before the clock starts. Type it from memory once a month, in case a contest forbids files.

> [!watch] Drilling the same level for months
> When the median is under 15 for two weeks in a row, raise the rating of the problems by 100.

> [!watch] Saving time on the sample
> You skip the test with the sample, submit after 11 minutes, and get "Wrong answer" for a missing line break. Finding it costs 6 minutes and a penalty. Running the sample takes 30 seconds. The clock ends with "Accepted" and not with the last typed line.

### Check yourself

1. **Q1:** What is a speed drill, and how long is the cap per problem in the ladder's first drill?

<details class="answer">
<summary>Show answer</summary>

A timed set of problems below your level, whose ideas you already know, to make reading, coding and testing automatic. The first drill is three problems rated 800 in 45 minutes: 15 minutes each.

</details>

2. **Q2:** A problem takes 22 minutes, and you spent 9 of them on reading. What is the likely weak point?

<details class="answer">
<summary>Show answer</summary>

Reading the statement. A fix is to write the output you expect for the first sample before you code.

</details>

3. **Q3:** Including upsolving, nine problems took 14, 22, 9, 18, 15, 11, 25, 13 and 16 minutes. Find the median.

<details class="answer">
<summary>Show answer</summary>

Sort the nine times to get `9, 11, 13, 14, 15, 16, 18, 22, 25`. With an odd count the median occupies position `(9 + 1) / 2 = 5` counting from one. That gives 15 minutes, with four times on either side.

</details>

4. **Q4:** The cap is up and your program is half-written. What do you do?

<details class="answer">
<summary>Show answer</summary>

Stop, write the row ("over" and the reason), start the next problem. Finish the half-written one after the drill, without a timer, as upsolving.

</details>

5. **Q5:** Two teams solve the same eight problems at the same pace, but one gets the first accepted 5 minutes earlier. How much lower is that team's penalty?

<details class="answer">
<summary>Show answer</summary>

8 × 5 = 40 minutes less penalty, because the 5-minute gain is carried by every one of the eight problems.

</details>

6. **Q6:** Your three times are 12, 14 and 40 minutes. What do you do with the 40?

<details class="answer">
<summary>Answer</summary>

It does not change the median, 14, so your speed is fine. But it needs a reason in the log. If the idea was missing, the problem belongs to normal practice. If it was typing or a bug, repeat exactly this kind of step.

</details>

### Variants and extensions

- **A typing check.** Time yourself typing your template once a month. If it takes more than a minute, practise it.
- **A reading drill.** Read ten statements and write only the three signals for each, with no coding. Aim for one minute each.
- **A debugging drill.** Take three solutions with a planted bug and find it within 5 minutes each ([[CON-03]]).
- **A raised bar.** When the median is under 12 for two weeks, change the cap to 12.

### What to practise next

- **Drill 1:** run one drill of three 800 problems with a 15-minute cap, and write the log.
- **Drill 2:** on the re-solve day, take two rows from your Lessons log and solve each in 10 minutes without notes.
- **Drill 3:** after two drills, find your slowest step and write one rule to fix it ([[CON-05.04]]).

### Quick recap

- A speed drill trains fluency, not ideas: the time from "I know what to do" to "accepted".
- The first drill is three 800 problems in 45 minutes, 15 each, with a stopwatch and a hard cap.
- A 15-minute problem is about 4 to read and plan, 7 to code, 3 to test and 1 to submit.
- Log the time, the rejected tries and where the time went. Use the median.
- A problem over the cap is a lesson, not a failure: log it and upsolve it later.
- Raise the difficulty when the median stays under the cap for two weeks.
