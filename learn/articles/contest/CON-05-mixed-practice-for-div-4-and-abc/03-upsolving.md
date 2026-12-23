---
id: CON-05.03
title: "Upsolving"
level: L2
hard: false
prereqs: [CON-05.02]
cues: ["upsolving after a virtual contest", "why did I miss this problem", "never read the problem", "idea but a bug", "idea but too slow", "compare with a faster solution", "post contest analysis", "first hour after the contest", "which problem to upsolve first", "rewrite the solution from a blank page", "contest replay", "after the buzzer", "upsolve queue", "analysis of solved problems", "learn from a rejected try", "timeline review"]
---

> [!story] Two Saturdays after the same contest
> Mira and Jonas sit the same virtual ABC. Both solve A, B and C. Neither solves D.
>
> Jonas closes the laptop, feels a bit tired, and reads the editorial of D that evening. "Ah, a prefix sum," he says. He nods, and he feels that he has learnt it.
>
> Mira does it differently. She writes the timeline of her contest, with minutes. She finds out that she never wrote a line for D: she read it for 25 minutes and had no idea. She puts a mark beside D: "read, no idea". She tries D again for 20 minutes the next morning, reads the first hint only, tries again, and gets the idea. She closes the editorial and writes the solution from a blank page. Then she writes one row in her log.
>
> Two weeks later, the same kind of problem appears. Jonas remembers that he read about it. Mira solves it in 14 minutes.

The previous articles have set the stage: drills train speed, and virtual contests give you a rehearsal. Without upsolving, both are wasted. This section is about the hour after the buzzer: what to look at, in which order, and what to write down. The rule itself, "after every contest, upsolve the first problem you did not solve", is explained in [[CON-02.02]]. Here you will learn to apply it to the two virtual contests of the ladder.

### The picture: replaying a lost chess game

> [!picture] Replaying a chess game
> A chess player who loses a game does not delete the record. Later that evening, the player replays it move by move, looking for the **turning point**: the move where the game was still equal and then went wrong. The player does not look only at the end. Sometimes the mistake was ten moves earlier, and the last moves were the result of it. Then the player tries the position again, with a better move, and plays it out.
>
> | In chess | In upsolving |
> |---|---|
> | the record of the game | your timeline and your submissions |
> | the turning point | the minute where the contest went wrong |
> | a mistake ten moves earlier | a misread statement that caused three rejected tries |
> | trying the better move | solving the problem again with the idea |
> | replaying a won game too | upsolving problems you solved but with rejected tries |
> | the opening notebook | your Lessons log ([[CON-02.03]]) |

![Five boxes joined by arrows: stuck at the end of the contest, think again inside a box, one hint, the editorial, rewrite from a blank page. A dashed arrow leads from the row to a final box: log the row and return in 3 and 10 days.](img/replay.svg)

### The idea in plain words

Upsolving is **studying a contest after it ends**. The core is simple: for each problem you did not solve, find out *why*, and then fix the cause. The reason differs, and so does the fix. If you treat every miss in the same way, by reading the editorial, you fix only one of the four reasons.

### Four reasons to miss a problem

After a contest, look at each problem you did not solve (or solved late) and place it in one of four groups.

| Group | What happened | What to do next |
|---|---|---|
| **N. Never read** | you ran out of time before you opened it | solve it as a normal problem, with a box |
| **R. Read, no idea** | you read it and had no way in | think again once (box), then one hint, then the editorial ([[CON-02.04]]) |
| **B. Idea, but a bug** | you had the right plan and the program was wrong | find the bug without help, log the kind of bug ([[CON-03]]) |
| **S. Idea, but too slow** | the plan was right but took too long to write, or the method was too slow for the limits | drill the coding ([[CON-05.01]]) or check the limits ([[CON-04.02]]) |

The group tells you where to spend your time. A problem in group N needs a clean hour, not an editorial. A problem in group R needs a new idea, which is the main learning. B and S are not about ideas: they are about fluency, and a drill is the cure.

Note that the four groups are not about difficulty. A hard problem can be in B (you had the idea and made a slip). An easy problem can be in R (you panicked).

### The first hour after the contest

Here is a plan for the hour, which comes from the ladder's rule and from the groups above.

| Step | Minutes | What |
|---|---:|---|
| 1 | 10 | write the timeline: minute, what happened ([[CON-05.02]]) |
| 2 | 5 | place each unsolved problem in N, R, B or S |
| 3 | 30 | upsolve the **first** unsolved problem in the contest order |
| 4 | 10 | write the Lessons rows ([[CON-02.03]]) and the Rating row |
| 5 | 5 | set the return days (3 and 10 days later) |

That adds up to 60 minutes. The upsolve itself follows the steps of [[CON-02.02]]: a fresh box, one hint at a time, close the editorial, rewrite from a blank page, submit until the judge says Accepted.

If you did not finish in the 30 minutes, **leave it open and come back the next day**. The unfinished problem sits in the queue. A rested mind often finds the idea.

### The solved problems also need a look

Upsolving is not only for problems you missed. Open the problems you *did* solve and check three things.

1. **How many rejected tries?** Each one is a lesson. Find the cause: a misread, a missing edge case, a type problem.
2. **How long did it take compared to the ceiling?** If a problem took twice its ceiling, find the slow step.
3. **Could it be shorter or faster?** After you have an accepted solution, read one other accepted solution, preferably a short one from a strong participant. Compare. Often you will see a trick for reading the input or an idea for skipping a loop.

Compare after you have your own solution, never before. A solution read before you try teaches you less, because you did not feel the problem.

### The upsolve queue

Two virtual contests in a week will leave you with several unsolved problems. Handle them with a **queue**, not a pile.

1. Put the first unsolved problem of each contest at the front.
2. Next, put the problems from groups B and S: they are quick and teach fluency.
3. Then the group R problems that are within about 300 rating points of your level.
4. Leave out the far-too-hard ones. Read their editorial for interest if there is time, and do not log them as study.

Do one at a time. A queue longer than five is a sign that you are sitting too many contests and upsolving too few. Stop sitting new ones until the queue is below three.

### Writing the Lessons row

The row is the product of the hour, so write it with care. It has four parts: the problem and its group (N, R, B or S), what you missed, the idea to remember, and the return days. A good row names the *signal*: the word or the limit in the statement that should have woken the idea. "Many range sums, values do not change" is a signal. "Hard problem" is not. If you cannot write the signal, you have not yet understood the problem, and that is worth knowing before you close the page. Keep each row to two lines. A row you can read in ten seconds is a row you will read on the return day.

### A Saturday, in minutes

Take a Saturday that holds one ABC virtual contest and its upsolve.

| Part | Minutes |
|---|---:|
| virtual contest (100 minutes) | 100 |
| upsolve the first miss | 60 |
| write the Lessons rows | 15 |
| a break between | 15 |
| total | 190 (3.2 hours) |

The working time is 100 + 60 + 15 = 175 minutes. The part after the buzzer is 60 + 15 = 75 minutes, which is **43%** of it. Many learners spend 100% on the contest and 0% on what comes after. Learning happens mostly in the 43%.

### Example 1: an ABC where D was missed

The contest: A, B and C accepted; D not solved. Mira writes the timeline and finds that D was opened at minute 55, read for 25 minutes, and left with no code. She places D in group **R**.

- **Next morning, 20-minute box.** She tries again. She is still stuck. She writes what she knows: "n up to 2·10^5, I need the sum of many ranges".
- **One hint.** The editorial's first line says: "can you compute any range sum in O(1)?" She thinks about prefix sums and now sees the idea ([[DS-02]]).
- **Close the editorial.** She writes the solution in 12 minutes and submits. Accepted.
- **Log.** "D, ABC, R. Missed: did not link 'many range sums' to prefix sums. Idea: when a question asks for the sum of a range many times, precompute prefix sums." Return days: 3 and 10.

The 60 minutes were well spent: one new idea, rewritten from memory, with a trigger sentence for the next time.

### Example 2: a solved problem with two rejected tries

In a Div. 4 virtual, Mira solved C at minute 66, after two rejected tries. The contest says "solved", but the timeline says something else: 35 minutes, 20 of them in penalty. She checks the two rejected submissions. The first failed on a case with *n* = 1. The second failed on a value that did not fit in an `int`.

She puts C in group **B** (idea right, bugs). Her Lessons rows: "C, B. Missed: the case *n* = 1. Idea: test the smallest input before submitting." and "C, B. Missed: the sum can reach 10^10. Idea: use long long for any sum." Both cause **penalty**, which is lost time in the rank. After this review, she adds a test of *n* = 1 and a check of the largest value to her pre-submit checklist.

> [!why] Why four groups and not only "read the editorial"
> The editorial answers one question: "what is the idea?" That is the question for group R. For a bug, an editorial teaches nothing, because your idea was right. For a slow program, it may even mislead you, because the editorial's method is not the issue. By asking *why* you missed a problem, you choose the right medicine. It also keeps you from the most common waste of upsolving: reading three editorials and learning nothing you can use.

### What it costs

| Item | Time |
|---|---|
| the timeline | 10 minutes |
| placing in N, R, B, S | 5 minutes |
| the first upsolve | 30 to 60 minutes |
| the Lessons and Rating rows | 10 to 15 minutes |
| the return visits | 10 minutes each, twice |

### Where the picture breaks

- **A chess game has a record of every move.** A contest does not. Your timeline and your submissions are the only record, and they must be written while you remember.
- **A chess game ends with one result.** A contest has many problems, each with its own story.
- **A chess player studies a single position.** Upsolving a contest often shows a *pattern* across problems, such as always misreading "at most".
- **A better move exists and is found by an engine.** For a problem, the editorial is not the only way. Your own solution may be fine.

### Common mistakes

> [!watch] Reading the editorial first
> You open the editorial directly after the contest. The idea looks natural, and you believe you would have found it. But you trained reading, not finding. Try again for 20 to 30 minutes without the clock. Then read only the first hint, close the page, and go on alone.

> [!watch] Studying only the problems you missed
> Problem A was accepted, but at the third try. That cost 20 minutes of penalty, more than many ranks. In the list of missed problems it does not appear. Look at each rejected try and write down its cause, such as "`int` overflow". These lessons are cheap, and they return in every contest.

> [!watch] Upsolving a problem far above your level
> Your rating is 1300, and you spend a whole evening on a problem of 2400. You can follow each line of the solution, but you will not use this idea for a year. Two problems of 1500 would have helped more. Stay within about 300 points above your rating.

> [!watch] Not writing a timeline
> On the next day you still know "3 of 6". You no longer know that you lost 25 minutes on a wrong reading of B. Without the timeline you train the wrong thing. Write one line per problem directly after the contest: opened, idea, first try, accepted.

> [!watch] A waiting list that only grows
> Each contest adds two or three problems. If you do only one a week, thirty are waiting after three months, and you stop looking at the list. With more than five on it, sit no new contest until it is shorter. Studying old misses teaches more than collecting new ones.

> [!watch] Skipping the rewrite from a blank page
> You read the solution, nod, and close the page. Two days later you cannot get past the second line. Nodding tests whether you can follow, not whether you can write. Close everything, take an empty file, and write the program until it is accepted. If you look again, start again.

> [!watch] Giving every miss the same reason
> "I did not know the topic" sounds right for every unsolved problem. But for C you had the idea and missed `n = 1`. Another article about the topic does not help there; testing small inputs does. Look at the timeline and choose one of the four reasons for each problem.

### Check yourself

**Was it speed or recognition?** You solved a task in 24 minutes. Your notes show 18 minutes before the first useful idea, four minutes writing code and two testing it. What would you practise tomorrow?

<details class="answer">
<summary>Show the reasoning</summary>

Try two unfamiliar statements and spend five minutes on each naming a useful observation and an input that tests it. Record when the idea arrives. If the next attempt instead spends 18 minutes debugging after a quick insight, practise a small implementation with hand-checked boundary cases. The same finish time can hide different problems.

</details>

1. **Q1:** Name the four reasons for missing a problem.

<details class="answer">
<summary>Show answer</summary>

N: never read. R: read, no idea. B: idea, but a bug. S: idea, but too slow to write or too slow for the limits.

</details>

2. **Q2:** You had the right plan, and the program failed on the case *n* = 1. Which group is it, and is the editorial the right cure?

<details class="answer">
<summary>Show answer</summary>

Group B. The editorial is not the cure: the idea was right. Find the bug yourself, log the kind of bug, and add a smallest-case test to your checklist.

</details>

3. **Q3:** In a contest you solved A, C and D, but not B. Which problem do you upsolve first?

<details class="answer">
<summary>Show answer</summary>

B. It is the first unsolved problem in the contest order, and missing an easier problem is the most useful lesson.

</details>

4. **Q4:** A Saturday has 100 minutes of contest, 60 of upsolving, 15 of notes and a 15-minute break. What share of the working time (excluding the break) comes after the contest?

<details class="answer">
<summary>Show answer</summary>

Working time is 100 + 60 + 15 = 175. After the buzzer is 60 + 15 = 75. 75 ÷ 175 ≈ 43%.

</details>

5. **Q5:** When should you compare your accepted solution with someone else's?

<details class="answer">
<summary>Show answer</summary>

After you have your own accepted solution, never before. If you read first, you do not feel the problem, and you learn less.

</details>

### Variants and extensions

- **A replay with a friend.** Swap timelines and place each other's misses in the four groups.
- **A speed review.** For a problem in group S, write the solution again with a 10-minute timer.
- **A trend count.** After four contests, count how many misses fall in each group.
- **A shorter solution.** After an accepted solution, try to shorten it by a third.

### What to practise next

- **Drill 1:** after your next virtual contest, write the timeline and the four-group table before reading any editorial.
- **Drill 2:** upsolve the first miss with a fresh box, a single hint, and a rewrite from a blank page.
- **Drill 3:** write the return days for each row, and keep them in your log ([[CON-05.04]]).

### Quick recap

- Upsolving is studying a contest after it ends: find why you missed each problem, then fix the cause.
- Four reasons: never read, read with no idea, idea with a bug, idea but too slow. Each has its own cure.
- The first hour: timeline, groups, upsolve the first miss, log rows, return days.
- Look at solved problems too: rejected tries and slow ceilings hold cheap lessons.
- Keep a queue of at most five, in the order first miss, B and S, then R.
- Rewrite from a blank page and log a trigger sentence for the next time.
