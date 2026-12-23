---
id: CON-02.06
title: "Deliberate practice"
level: L0
hard: false
prereqs: ["CON-02.05"]
cues: ["deliberate practice", "how to practise competitive programming", "what difficulty should I practise", "how to plan my practice week", "spaced repetition for algorithms", "how to stop forgetting topics", "plateau", "stuck at the same rating", "burnout", "light week", "weak areas", "practice routine", "random problems with tags hidden"]
---
> [!story] Playing the favourite song again
> Two people are learning the same piece on the piano. The first one sits down every evening and plays it from the start. The opening is lovely and he plays it well. In the middle there are four hard bars, and every evening he stumbles through them, then carries on to the easy ending. After a month, the opening is beautiful and the four bars are still a mess.
>
> The second one plays the piece through once. Then she spends twenty minutes on the four hard bars alone: slowly, then a little faster, hands separately, then together. She records herself and listens. The next day she starts with those bars again. After a month, she plays the whole piece.
>
> Both practised for the same time. Only the second one practised **deliberately**: on the part she could not do yet, with feedback, and with a plan for the next day. This section puts the habits of the earlier sections together into that kind of practice.

### The picture: the hard bars

> [!picture] A musician practising the hard bars
> A musician who wants to get better does not spend practice time on what she can already play. She finds the bars that go wrong, works on exactly those, slowly enough to get them right, and checks the result by listening. Each week she picks the next weak spot. Every few weeks she plays the whole piece for someone, to test it under pressure.
>
> | The musician | You |
> |---|---|
> | Bars she can already play | Problems below your level |
> | The hard bars | Problems 100 to 300 above your rating, and the topics in your Lessons log |
> | Playing them slowly until they are right | One problem at a time, with the full time box |
> | Recording and listening back | The judge's verdict, a brute force to compare with, the editorial after the box |
> | The teacher's notes in the score | Your Lessons log ([[CON-02.03]]) |
> | Starting tomorrow's practice with the same bars | Review days: re-solving logged problems without notes |
> | Playing the whole piece for someone | A contest or a virtual contest ([[CON-02.02]]) |
> | Playing the favourite song again and again | Easy problems and streaks ([[CON-02.05]]) |
>
> Practice time is limited. The only question is which bars you spend it on.

### The idea in plain words

**Deliberate practice** is practice designed to make you better, not to feel good. It has four parts:

1. **The right difficulty.** Hard enough that you must think, easy enough that you usually finish. The Ladder's rule 3: most problems 100 to 300 above your current rating.
2. **A focus on a weakness.** You practise what you cannot do yet: the topics and mistakes that keep appearing in your Lessons log.
3. **Fast, honest feedback.** The judge says right or wrong at once. A brute force on small inputs shows where an idea fails. The editorial, after your box, shows what you missed.
4. **Reflection.** You write down what went wrong and change something: the Lessons log row, the three weekly lines, the plan for next week.

Pólya compares solving problems to swimming. It is a practical skill, and you learn it by watching how others do it and by doing it yourself, again and again [[book:POLYA:OPS/xhtml/part1.html|(Part I)]]. Deliberate practice is "doing it yourself" organised so that every session counts.

### Problems, not exercises

Zeitz makes a distinction that matters here. An **exercise** is a question you know how to do at once: you only need to do it carefully. A **problem** needs real thought before you even find the approach [[book:ZTZ:17|(p. 1)]].

Something that is a problem for one person is an exercise for another. A problem you solved last month may be an exercise today, and that is exactly what progress looks like. Halim and his co-authors describe the same progress with a small table [[book:CP4-1:38|(pp. 8–9)]]:

| Type | Meaning |
|---|---|
| A1 | I have solved this type before, and I can solve it again, fast |
| A2 | I have solved this type before, and I can solve it again, but slowly |
| B | I have seen this type before, but I could not solve it then |
| C | I have not seen this type before |

Deliberate practice moves problems up this table. B problems become A2 through upsolving and the Lessons log. A2 become A1 through reviews and re-solving. C problems are where new ideas come from, and they are what your time box is for. A day spent only on A1 problems moves nothing.

### The week

The Ladder builds these parts into an ordinary week:

| Day | What happens |
|---|---|
| Monday to Friday | Study days: one small piece of a topic, then problems on it, each in its time box |
| Saturday | Contest day: a live or virtual contest, then upsolving |
| Sunday | Review day: the scheduled reviews, 2 problems re-solved from the Lessons log, 3 lines of reflection, the Rating log |

Every few months there is a **checkpoint week**: two catch-up days, a day of re-solving from the Lessons log, a mixed test of 5 unseen problems from the last 5 topics in 2 hours, a rest day with no problems, a full virtual contest and a checkpoint review. Over the whole plan, the Ladder's data has 1256 study days, 283 contest days, 253 review days, 97 checkpoint days, 21 rest days and 8 gate days.

Within the study days, two habits keep practice honest:

- **"+1 random, tags hidden."** Most days add one extra problem at your level, from any topic, with tags hidden. Topic practice teaches a method; the random problem teaches you to **recognise** when a method applies, which is what contests test.
- **"(redo)" and "(stretch)".** A redo means solving an old problem again from scratch, without your old code. A stretch problem is above your level: give it one full box, read the hints if you are stuck, and come back to it later.

### Spaced reviews: so you do not forget

People forget most of what they learn within weeks, unless they bring it back at growing intervals. So the Ladder reviews every topic block six times after you finish it:

| Review | When | What you do |
|---|---|---|
| 1 | 3 days later | Quick recall: write the key idea and the code skeleton from memory (10 minutes) |
| 2 | 10 days later | Re-solve one problem from the block without notes |
| 3 | 1 month later | Re-write the template from memory, then solve one new problem on the topic |
| 4 | 3 months later | Solve one new problem on the topic at your current rating |
| 5 | 6 months later | Solve one new problem on the topic, about 100 above your rating |
| 6 | 1 year later | Solve one hard new problem on the topic and update your notes page |

![Reviews come after 3 days, 10 days, 1 month, 3 months, 6 months and 1 year. Each one asks you to produce something from memory.](img/reviews.svg)

In the Ladder's data, these become 724 review items, placed in 629 day lines, for the 121 topic blocks that have reviews. The gaps are 3, 10, 30, 90, 180 and 365 days after the block's last day, sometimes moved by a day to fit the week.

Notice what every review does: it asks you to **produce** something from memory, never to reread. That is the "rereading instead of recalling" trap of [[CON-02.05]], turned around into a rule.

The reviews test you against your **notes page**: one page per topic block, written on the block's first practice day, with the key idea, when to use it, and the code template. Keep all of them in one folder.

> [!pause] Quick check
> You finish a topic block on day 100. On which days do its six reviews fall, using the gaps 3, 10, 30, 90, 180 and 365?
>
> <details class="answer">
> <summary>Six additions</summary>
>
> Days 103, 110, 130, 190, 280 and 465. In the Ladder itself, one of them may move by a day so that it lands on a suitable day of the week.
>
> </details>

> [!why] Why spacing and recall work
> Each time you pull something back from memory just as it is fading, it comes back stronger and fades more slowly. So the gaps can grow: 3 days, then 10, then a month, and so on. Rereading does not have this effect, because nothing is pulled back: the page does the remembering for you. A review that asks you to write the idea from memory, or to solve a problem without notes, is the pull. It also shows you, in ten minutes, whether the topic is still there before a contest finds out for you.

### Example 1: planning next week from the Lessons log

Take the 12-row Lessons log from [[CON-02.03]]. The count was: greedy 5 rows, implementation 3, math 2, prefix sums 1, binary search 1. Four of the five greedy rows needed help. The three implementation rows were careless mistakes.

A deliberate plan for next week, inside the Ladder's days:

- **Study days:** do the Ladder's planned topic as usual. For the fill problems, pick two greedy problems rated 100 to 300 above your rating instead of random ones.
- **Every problem:** add one habit for the implementation mistakes. Before submitting, read the statement's limits once more and check the first and last element and the size of every sum.
- **Sunday:** re-solve greedy rows 2, 4 and 9 without notes. Write three lines: did the greedy problems feel easier? Did the checklist catch a bug?
- **Next month:** read the log again and count. If greedy has dropped and something else has risen, that is the next focus.

This is the musician's "find the hard bars, work on those". The Lessons log is how you find them without guessing.

### Example 2: the reviews of one block

The Ladder's first C++ block is "Output and input", on days 8 and 9. Its reviews fall on days 12, 19, 39, 99, 189 and 374. Those are 3, 10, 30, 90, 180 and 365 days after day 9.

What happens on those days:

- **Day 12:** ten minutes, write from memory how to read numbers and print them, and the fast input/output lines. Compare with your notes page.
- **Day 19:** re-solve one problem from days 8–9 without notes.
- **Day 39:** write your contest template from memory ([[LNG-02.01]]), then one new input/output problem.
- **Day 99, day 189, day 374:** one new problem on input and output, at your current rating, then a bit above, then a hard one. By day 374 you may be reading tricky input formats you could not have read on day 8.

The Ladder places these lines in the plan for you. Your job is to do them first on their day, while you are fresh, as [[CON-02.01]] describes.

### More ingredients

**Implementation is a skill you can train.** Laaksonen notes that the hard part of most problems is inventing a short, simple algorithm, and that writing it quickly and correctly is a skill you can practise [[book:GCP:20|(p. 3)]]. Halim's first tip is even to type faster, because two contestants with the same problems solved are separated by minutes [[book:CP4-1:36|(p. 6)]]. If your Lessons log shows many bugs and few missed ideas, practise writing: re-solve old problems quickly, from scratch.

**Weak areas and time pressure.** Sannemo's advice for teams applies to everyone: focus your practice on your weak areas. If you write buggy code, write more complete solutions. If you get stressed in contests, practise under time pressure with virtual contests [[book:PAPS:332|(p. 320)]].

**Practising with friends.** Explaining a solution to a friend shows quickly whether you understand it. Making tricky test cases for each other's code trains both of you. Halim's tips for teams include writing code on paper while someone else uses the computer and preparing hard test cases for a teammate [[book:CP4-1:52|(p. 22)]].

**Olympiad students** have extra sources. Sannemo recommends knowing the IOI syllabus, practising on national and regional olympiads that publish solutions, and on old IOI problems [[book:PAPS:328|(p. 316)]].

### When things go wrong

The Ladder plans for bad weeks too. Deliberate practice includes adjusting the plan:

- **Plateaus** (long flat periods, common around 1400, 1600 and 1900). Read your Lessons log: which topic or mistake appears most? Do a week of that. Check your time box: too short or too long? Do more virtual contests, because contest skill is a separate skill. Re-read the rules of practice: most plateaus come from practising too easy or reading editorials too fast.
- **Exams, illness, travel.** Make it a light week: only the review lines and one problem a day. Then continue where you left off. Do not skip forward to "keep up".
- **Burnout.** If you dread opening the plan for more than a week, take a full week off, then restart with light weeks. A long plan only works if you are still doing it years later.
- **A missed gate.** Within about 150 of the gate, move on and keep the gate as a target. More than 150 below, add a 2–4 week repeat block, then take the gate again. Never repeat the same phase more than twice.
- **Going faster than the plan.** Keep the order of topics, but raise the ratings of the fill and random problems to match your level. Do not skip topic blocks; move through their easy problems quickly.

### Where the picture breaks

- **A piece of music is fixed; contest problems are always new.** The musician can master the exact four bars. You will never see the exact same problem in a contest. What you practise is the idea behind it, which is why the Lessons log stores ideas and triggers, not answers.
- **A musician hears her mistakes at once; some of yours stay hidden.** A wrong note is obvious. A wrong solution can pass the samples. The feedback you get depends on testing honestly: the judge, a brute force, the edge cases.
- **A teacher picks the hard bars; you pick your own.** Without a teacher, it is tempting to pick bars that are hard but fun. The Lessons log keeps the choice honest, because it records what actually went wrong.
- **A piece is finished one day; practice never is.** There is always a next block, a next weak spot, a next review. That is why the system matters more than any single week.

### Mistakes and misconceptions

> [!watch] Practising only what you are good at
> It feels productive and changes nothing. Look at your Lessons log, find the topic that appears most, and give it part of every week.

> [!watch] Repeating by rereading
> You read your notes and think "yes, I know that". Recognising is easier than producing. Take an empty sheet: write the idea and the skeleton of the code from memory, and only then compare.

> [!watch] Skipping the Sunday review because the week was busy
> The review day is what keeps the week's work. If time is short, drop extra fill problems, never the reviews or the two re-solves.

> [!watch] Practising by topic only
> After the lesson on binary search you solve five problems with binary search. You practise the use, but not the question "which method is it?". Keep one random problem without tags every day.

> [!watch] Grinding through a plateau with the same routine
> More of the same rarely breaks a plateau. Change something specific: the topic mix, the time box, more virtual contests, a week on your most common mistake.

> [!watch] Going on although every session hurts
> For weeks you have been sitting down with dread, and you force yourself. Most plans end just there, for good. Plan a free week, then two light ones. The plan lasts years; one week does not matter.

> [!watch] Skipping blocks when you feel strong
> Two weeks go well, and you leave out "strings". Months later a phase needs hashing. If the problems are too easy, raise their **rating** within the same block, but leave no block out.

### Check yourself

**1. In your own words, what are the four parts of deliberate practice?**

<details class="answer">
<summary>Difficulty, focus, feedback, and …</summary>

The right difficulty (most problems 100 to 300 above your rating), a focus on your weak points (from the Lessons log), fast honest feedback (the judge, a brute force, the editorial after the box), and reflection (log rows, three weekly lines, a changed plan).

</details>

**2. You finish a topic block on day 250. When are its six reviews, with gaps of 3, 10, 30, 90, 180 and 365 days, and what do the first two ask you to do?**

<details class="answer">
<summary>Add each gap to 250</summary>

Days 253, 260, 280, 340, 430 and 615 (the Ladder may move one by a day). The first is a 10-minute recall: write the key idea and the code skeleton from memory. The second is re-solving one problem from the block without notes.

</details>

**3. True or false: if you can solve a problem type fast and reliably, you should keep practising it so you do not forget. Give a reason.**

<details class="answer">
<summary>A1 or B?</summary>

Keep an occasional spaced review of an A1 problem type. If you already solve it quickly and reliably, shift most new practice to B and C problems or recurring mistakes in your Lessons log. A useful reason to bring the familiar type back sooner is a recent error under time pressure.

</details>

**4. Your rating has been flat for two months. Name three specific changes the Ladder suggests.**

<details class="answer">
<summary>What would you change, exactly?</summary>

Read your Lessons log and spend a week on the most common topic or mistake. Check your time box: are you giving up too early, or staying stuck too long? Do more virtual contests to train contest skill. Also re-read the rules of practice, because practising too easy and reading editorials too fast cause most plateaus.

</details>

**5. What changes if you drop the daily random problem with tags hidden and do only the day's topic problems?**

<details class="answer">
<summary>Who chooses the method?</summary>

Every problem you solve comes with its method known in advance, so you stop practising recognition: deciding which method a new problem needs. Contests do not tell you the method, so your topic skills may not show up in contests.

</details>

**6. Explain it back: in three sentences, how do time boxes, upsolving, the logs and reviews fit together into deliberate practice?**

<details class="answer">
<summary>What does each habit hand to the next?</summary>

Time boxes make sure you do the thinking on problems at the right difficulty, and upsolving adds the contest problems just above your level. The Lessons log and Rating log record what went wrong and how you are doing, which tells you where to focus next. Spaced reviews and re-solving from the log bring the hard parts back until they stick, so each week builds on the last.

</details>

### Change one thing

You finish a block on day 100 and do the first review on day 103. After day 105 you are ill, and you don't practise for ten days. Do you now have to move all the other reviews?

No. The Ladder counts days, not dates. When you come back, you continue with day 106, and the second review is still on day 110. Measured on the calendar it comes **20** days after the block instead of 10, and the third one 40 days after instead of 30.

So you may remember less than planned on day 110. That is fine. The review will show you exactly what is gone, and it takes one old problem to repair it. What would hurt is skipping the review "because it is too late now".
