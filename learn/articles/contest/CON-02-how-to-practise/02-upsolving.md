---
id: CON-02.02
title: "Upsolving"
level: L0
hard: false
prereqs: ["CON-02.01"]
cues: ["upsolving", "what to do after a contest", "should I solve problems after the contest", "virtual contest", "how to do a virtual contest", "contest went badly what now", "which problems to upsolve", "practice after codeforces round", "learning from contests", "past contests at home"]
---
> [!story] Two solved, tab closed
> Saturday evening, a Codeforces round. Ravi solves problems A and B in the first half hour. He spends the next ninety minutes on C, tries three ideas, and the contest ends. He is disappointed, closes the tab and goes to bed.
>
> Two weeks later, in another round, a problem needs the same idea as that C. He does not see it. He spends another ninety minutes stuck, and the result is the same.
>
> The idea he needed was one paragraph in the editorial of the first contest, published an hour after it ended. He had already spent ninety minutes thinking about exactly that problem. He was closer to learning it than he would ever be again, and he walked away.
>
> Solving that problem after the contest is called **upsolving**. The Ladder calls it the habit that is "worth more than many extra problems".

### The picture: watching the match video

> [!picture] A football team watching the match video
> A football team plays a match on Saturday. On Monday morning, the players and the coach sit down and watch the video of the match. They do not watch the whole thing again. They stop at the moments that went wrong: the goal they let in, the chance they missed. They ask what should have happened instead, and then they practise exactly that move on the training ground.
>
> | The team | You |
> |---|---|
> | Saturday's match | The contest |
> | The goals you scored | The problems you solved |
> | The goal you let in, or the chance you missed | The first problem you did not solve |
> | Watching the video of that moment | Reading the first hint, then the editorial |
> | Asking what should have happened | Finding the idea you missed |
> | Practising that move on the training ground | Writing and submitting the solution yourself |
> | The coach's notebook | Your Lessons log and Rating log ([[CON-02.03]]) |
> | Watching the video on Monday, while the match is fresh | Upsolving the same day or the next |
>
> A team that never watches its videos keeps making the same mistakes. A team that watches all ninety minutes every week wastes its training time. The useful part is the few moments where you almost had it.

### The idea in plain words

To **upsolve** means to solve, after a contest, a problem you could not solve during it.

Why is this so valuable? Three things come together at that moment, and they rarely come together otherwise:

- **The problem is at exactly the right difficulty.** It is the first one you could not solve, so it sits a little above what you can do now. That is the level where practice helps most.
- **You have already done the thinking.** You spent real time on it in the contest. You know the statement, the samples and the ideas that did not work. All of that would be wasted if you stopped now.
- **Help is available.** After the contest there is usually an editorial: an explanation of the solutions written by the problem setters. There are comments, other people's solutions and sometimes videos.

So upsolving gives you a problem at the perfect level, with your own failed attempts as the starting point, and with help ready when you need it. Solving fresh easy problems gives you none of these.

### The rule

The Ladder's rule is short: **after every contest, upsolve at least the first problem you did not solve.**

"First" means in the contest's order, which is usually the order of difficulty. If you solved A and B and not C, the first unsolved problem is C. If you solved A and C but not B, it is B: you missed an easier problem, and that is the most important one to understand.

After the first one, upsolve more only if they are within reach. A simple guide: problems rated up to about 300 above your rating are worth upsolving, if you have time. Problems far above that are worth reading about for interest, but not worth hours of work yet. They will be within reach later, and the Ladder brings back every topic many times.

Codeforces shows problem ratings some time after the round. Until they appear, use the number of people who solved each problem: fewer solvers usually means harder.

> [!pause] Quick check
> In a contest with problems A to F, you solved A, B and D. Which problem must you upsolve?
>
> <details class="answer">
> <summary>Go through the letters in order</summary>
>
> C. It is the first problem in the contest order that you did not solve. Solving D does not change that: C was probably easier than D for most people, so it is the idea you most need.
>
> </details>

### The precise version: upsolving one problem

1. **Do it the same day, or the next.** The problem is still fresh in your head. After a week you have forgotten your own attempts, and you start again from nothing.
2. **Start with a fresh time box** ([[CON-02.01]]), shorter than in the contest, for example 20 minutes. Rest often helps: an idea that would not come during the contest sometimes comes the next morning. Try once more alone before reading anything.
3. **Read one hint at a time.** If the editorial has hints, read only the first, then try again. If it has none, read only the first line or paragraph. How to do this well is [[CON-02.04]].
4. **When you understand the idea, close the editorial.** Write the solution yourself, from memory, without looking.
5. **Submit it** to the judge. Most contest sites let you submit to a finished contest; the result does not change your rating. An upsolve is finished only when the judge says Accepted.
6. **Write one row in your Lessons log** ([[CON-02.03]]): what you missed, and the idea to remember.
7. **Write the contest in your Rating log**: how many you solved, your rank and the rating change.

> [!why] Why the first unsolved problem, and not all of them?
> The first unsolved problem is the closest one to your current level. Its idea is usually one step beyond what you know, which is the step you can learn now. A problem several steps beyond needs ideas you do not have yet, so reading its editorial gives you a solution you cannot reuse. And upsolving takes time: one problem done properly (attempt, hint, idea, own code, Accepted, log) is often an hour. Doing that for the one problem that matters most is worth more than skimming five editorials.

### Example 1: a Saturday contest and its upsolve list

A learner rated about 1000 takes a round with six problems. The ratings below are the ones shown on the site after the round.

| Problem | Rating | During the contest | After the contest |
|---|---|---|---|
| A | 800 | Solved | — |
| B | 1000 | Solved | — |
| C | 1200 | Tried for 70 minutes, no idea | **Upsolve: the first unsolved problem** |
| D | 1300 | Read the statement only | Upsolve if there is time (up to about 1000 + 300) |
| E | 1700 | Not read | Read the editorial for interest only |
| F | 2100 | Not read | Read the editorial for interest only |

![A and B are solved. C at 1200 is the first unsolved problem. D at 1300 lies on the line of rating plus 300. E and F are far above it.](img/upsolve.svg)

On Sunday morning, the learner gives C a fresh 20-minute box. Still nothing. The editorial has two hints. The first hint says something like "what happens if you sort the array first?" That is enough: after 10 more minutes the learner has the idea, closes the editorial, writes the program and gets Accepted on the second try (the first try forgot the case n = 1).

The Lessons log row: "C, 1200, solved with hint. Missed: did not think of sorting because the output asks about the original positions. Idea: if the order does not matter for the answer, sort first and keep the original index next to each value." The Rating log row: the date, the contest, 2 solved, the rank and the rating change.

D gets one 20-minute box on Sunday afternoon. If it is not solved, it waits for the next review day. E and F: the learner reads the first paragraph of each editorial out of curiosity, then stops.

A week later, at another contest, the same learner solves A and C but not B. Now the first unsolved problem is B, at 1000. Missing an easier problem usually means a misread statement, a small bug or a missed case. Those are exactly the mistakes worth one log row each.

### Example 2: a virtual contest at home

Some weeks there is no contest at a time you can make. The Ladder's answer is a **virtual contest**: a past contest done at home, under the same conditions as the real one. Codeforces supports this directly: it runs the clock and shows you the scoreboard as it was at the same minute of the original contest. For AtCoder contests, the AtCoder Problems site (kenkoooo.com/atcoder), listed in the Ladder's resources, lets you set up a virtual contest. [[CON-01.06]] describes how contests and scoring work.

Run it like this:

1. **Pick a past contest you have not seen**, at your level: for a beginner, a recent Codeforces Div. 4 or Div. 3 round, or an AtCoder Beginner Contest.
2. **Block the full length** in your calendar, for example two hours plus 15 minutes, and start the virtual contest on the site.
3. **No breaks, no looking things up**: no editorials, no searching, no notes except your own template and snippets. Treat it like the real thing.
4. **When the clock ends**, look at your result on the virtual scoreboard. Write it in your Rating log with a note that it was virtual.
5. **Upsolve exactly as after a live contest**: at least the first unsolved problem, the same day or the next.

A virtual contest is not a lesser contest. It trains the same things: reading under time pressure, choosing which problem to try next, staying calm after a wrong answer. Sannemo recommends it to teams that get stressed in contests: practise under time pressure, using a site that lets you take part in an old contest with its original length [[book:PAPS:332|(p. 320)]].

### Your first contest days

The Ladder's first Saturday (day 6) is a "watch-and-read" day. You open a recent Div. 4 or ABC problem set, read problems A to C, work out the samples by hand and try to describe a solution to A in words. There is no coding pressure.

That day already has an upsolve habit in it. Whatever you could not describe in words, look at the editorial's first paragraph on Sunday and write one line about what you missed. From the second Saturday on, the full routine applies: contest, then upsolve.

### After Accepted: one more look

Once your upsolve is accepted, spend five more minutes. Read the editorial's full solution and compare it with yours. Was there a simpler way? A case you handled by luck? Then look at one or two accepted solutions by strong contestants. You often learn a shorter way to write the same thing.

This is the looking-back step that Pólya says even good students skip. They write the answer neatly, shut the book and move on, and so they miss the part where the solution becomes something they can reuse [[book:POLYA:OPS/xhtml/part1.html|(Part I, §13)]].

### Where the picture breaks

- **A match video shows what happened; an editorial shows what should have happened.** You cannot see your own thinking replayed. That is why you need your sheet of notes from the contest: it is the only record of the ideas you tried.
- **A team watches the video together; you upsolve alone.** No coach points at the moment that matters. You choose it yourself, with the rule "first unsolved problem".
- **Watching a video is passive; upsolving must be active.** If you only read the editorial and nod, you have watched the video but not practised the move. The upsolve counts only when you have written the code yourself and the judge accepts it.
- **A team watches every match; you may skip a problem far above your level.** Some moments in the video are beyond what the team can train this week. For you, those are the problems more than about 300 above your rating.

### Mistakes and misconceptions

> [!watch] Upsolving by reading only
> Reading the editorial and thinking "I see" is not upsolving. Close it, write the solution, submit it. Many people find, at the keyboard, that they understood less than they thought.

> [!watch] Upsolving everything
> Trying to upsolve all six problems of a round turns one contest into a week of editorials far above your level. Do the first unsolved problem properly, the next one if it is within reach, and stop.

> [!watch] Leaving it for a week
> A week later you have forgotten your attempts and the problem feels new. You also have a new contest to upsolve. Do it the same day or the next.

> [!watch] Skipping the upsolve after a good contest
> After a great result it feels like there is nothing to learn. But there is always a first unsolved problem, and it is the next step up.

> [!watch] Reading the editorial for the problem you solved, but not the one you missed
> It feels nicer to read about your success. Your solved problems are worth a short comparison after Accepted. The missed one is worth the hour.

> [!watch] A virtual contest with breaks and lookups
> A virtual contest with a lunch break in the middle and a quick search "just for the syntax" trains nothing that a normal practice session does not. Keep it strict, or call it practice.

> [!watch] Forgetting to log it
> An upsolve without a Lessons log row is lost within weeks. One line of what you missed is what you will re-solve from on review days.

### Check yourself

**Could you recognise the same mistake tomorrow?** You fixed a wrong answer by changing “less than” to “at most” after reading the editorial. What would you put in your notes so you can solve a different version later?

<details class="answer">
<summary>Show the reasoning</summary>

Record the smallest input where equality decides the answer. For a lift rated for 100 kg, one passenger weighing exactly 100 kg must fit. Close the editorial and write tests for 99, 100 and 101. Tomorrow change the rule to “strictly below 100” and explain which expected answer changes before you write code.

</details>

**1. In your own words, what is upsolving, and what three things make it so useful?**

<details class="answer">
<summary>Level, effort, help</summary>

Upsolving is solving, after a contest, a problem you could not solve during it. It is useful because the problem is a little above your current level, you have already done much of the thinking during the contest, and help (the editorial, comments, other solutions) is now available.

</details>

**2. A contest has problems A to G. You solved A, B, C and E, and your rating is about 1200. The problems you did not solve are rated D 1400, F 1900 and G 2400. Which do you upsolve, and in what order?**

<details class="answer">
<summary>First one first, then the +300 line</summary>

D first: it is the first unsolved problem. It is also within about 300 of your rating. F at 1900 and G at 2400 are far above 1200 + 300, so read their editorials for interest at most, and do not spend hours on them now.

</details>

**3. True or false: if you understood the editorial completely, you do not need to write and submit the code. Give a reason.**

<details class="answer">
<summary>Reading or producing?</summary>

False. Understanding while reading is much easier than producing the solution alone. Writing it from memory shows whether you really have it, and the judge checks the details you might have missed (a special case, an overflow). The upsolve is finished only with Accepted.

</details>

**4. What changes if you do your upsolving a week after the contest instead of the next day?**

<details class="answer">
<summary>What have you forgotten by then?</summary>

You lose most of the value of your contest attempts: you no longer remember what you tried and why it failed, so you start almost from zero. You also have a new contest by then, so the old upsolve tends to be skipped. Do it the same day or the next.

</details>

**5. There is no contest at a time you can make this week. What do you do instead, and what rules keep it useful?**

<details class="answer">
<summary>A contest without a date</summary>

Take a virtual contest: a past contest you have not seen, done at home with the site's clock. Keep the full length with no breaks, look nothing up, write the result in the Rating log marked as virtual, and upsolve the first unsolved problem the same day or the next.

</details>

**6. Explain it back: in three sentences, why does the Ladder call upsolving "worth more than many extra problems"?**

<details class="answer">
<summary>One step beyond</summary>

An extra easy problem mostly repeats what you can already do. The first problem you missed in a contest is one step beyond your level, you have already thought hard about it, and an editorial is there to give you the missing step. Solving it yourself and logging the idea turns one contest into one new thing you can do next time.

</details>

### Change one thing

Take the same contest and the same result, A and B solved. But this time the learner is rated **1400**, not 1000. What changes in the list?

C stays at the top, because it is still the first unsolved problem. That part of the rule never looks at the rating. The line at +300 moves up to 1700, so D **and** E are now worth a box if there is time. F at 2100 is still only for interest.

There is a second message in that result. For a learner at 1400, missing a 1200 problem is a surprise. It was probably a misread statement or a small bug, so the Lessons log row matters more than the new idea.
