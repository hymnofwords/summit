---
id: CON-02.05
title: "Self-deception traps"
level: L0
hard: false
prereqs: ["CON-02.04"]
cues: ["self-deception traps", "why am I still grey", "practising every day but rating not going up", "solved hundreds of problems no improvement", "am I practising wrong", "too easy problems", "problem count", "streak", "understood the editorial but can't solve", "illusion of progress", "weak tests excuse", "silly mistakes", "comfort zone"]
---
> [!story] Four hundred problems, same rating
> Arjun has a profile he is proud of: four hundred solved problems and a streak of ninety days in a row. Every evening he opens the problem list, sorts by "most solved", and picks problems he can finish in ten minutes. On harder days, he reads the editorial after a few minutes, because "it's late and I want to keep the streak".
>
> His rating has not moved in four months. He cannot understand it. He works more than anyone he knows.
>
> Arjun is not lazy. He is fooling himself, without meaning to. Each habit feels like progress: the counter goes up, the streak continues, the editorial makes sense. None of them trains the thing his rating measures: solving problems he could not solve before, under time pressure, without help.
>
> The Ladder's day 4 asks you to read a Codeforces blog about this, called "Self-deception: maybe why you're still grey after practicing every day". This section collects the common traps, and gives each one an honest test you can run on yourself.

### The picture: a step counter

> [!picture] A step counter
> Many people wear a step counter to get fitter. It counts every step and shows a big number at the end of the day. But a slow walk around the house counts the same as a hard run up a hill. Someone who wants a big number can get it without ever getting out of breath. Their number goes up every day; their fitness does not.
>
> | The step counter | Your practice |
> |---|---|
> | The number of steps | The number of problems solved, or the streak |
> | A slow walk around the house | A problem far below your level |
> | A hard run up a hill | A problem above your level, fought for the full time box |
> | Getting out of breath | Being stuck, trying ideas, failing, and then finding one |
> | Walking extra steps at night to reach the target | Easy problems at midnight to keep the streak |
> | Fitness | What you can now solve alone, under time pressure |
> | A fitness test: a timed run | A contest, or an unseen problem at your target rating |
>
> The counter is not lying. It counts exactly what it says. The trap is believing it counts the thing you want.

### The idea in plain words

**Self-deception** in practice means habits that make you feel you are improving, while you are not. They are comfortable, and that is why they are traps: they replace the uncomfortable part of practice, the part that changes you.

What changes you is simple to say. Problems a little above your level. Time spent thinking alone before any help. Honest checks: can you now solve, alone, something you could not solve before? Every trap below avoids one of these.

Laaksonen puts it plainly: the number of problems you solve matters less than their quality. It is tempting to pick problems that look nice and easy and skip the ones that look hard and tedious, but the hard ones are what improve you [[book:GCP:20|(p. 3)]]. The Ladder's rule 8 says the same with numbers: 500 easy problems solved quickly teach less than 150 problems you truly fought with.

### The traps and their tests

| Trap | What it feels like | The honest test |
|---|---|---|
| **Counting problems and streaks** | "I solved 5 today, 400 in total." | How many of this week's problems were rated above your rating? |
| **Practising too easy** | Every problem is solved in 10 minutes. | Did any problem this week use the full time box? |
| **The editorial too early** | "It's late, I'll just read how." | Did every editorial you read come after a full time box? |
| **"I understood it"** | The editorial made complete sense. | Can you write the solution tomorrow, from memory, and get Accepted? |
| **Copying code you can't explain** | The template works, why worry. | Could you write every line of it from memory, and say what each does? |
| **"Five more minutes and I'd have had it"** | You were so close in the contest. | Did you solve it in the upsolve, alone, in those five minutes? |
| **Judging by one contest** | "I got worse." / "I'm ready for the next level." | What is your average performance over the last 5 contests? |
| **Tags always visible** | Topic practice goes well. | Can you solve a random problem at your level with tags hidden? |
| **Skipping upsolving** | The contest is over; on to new problems. | Did you upsolve the first unsolved problem of your last contest? |
| **Rereading notes instead of recalling** | The notes look familiar. | Close the notes. Can you write the key idea and the code skeleton? |
| **"The tests are weak / the judge is wrong"** | Your solution is surely correct. | Did you find the input your program fails on? There almost always is one. |
| **"Just a silly bug"** | Bad luck, not a real mistake. | Has the same kind of bug appeared in your Lessons log before? |
| **Skipping reviews** | You know that topic already. | Can you re-solve one of its problems without notes today? |
| **Jumping ahead** | Advanced topics feel like real progress. | Did you pass the gate of the phase you are skipping? |

Each test has a yes or no answer that does not depend on how you feel. That is the point: feelings are what the traps fool.

> [!pause] Quick check
> A learner rated 1100 solved 30 problems this week, all rated 800 to 1000. Which trap is this, and what is the test?
>
> <details class="answer">
> <summary>Compare the ratings with 1100</summary>
>
> Practising too easy, and counting problems. The test: how many problems were above their rating? None of the 30. The Ladder asks for most problems 100 to 300 above your rating, so for this learner about 1200 to 1400.
>
> </details>

### The traps that matter most

**Counting.** Problem counts and streaks are the most visible numbers on a profile, so they are the easiest to chase. Halim and his co-authors point out that a rating system like Codeforces rewards solving problems under the pressure of a contest, not solving many easier problems over a long time with help from editorials [[book:CP4-1:52|(p. 22)]]. Kattis, another judge, rates its users by the difficulty of the problems they solve, so a strong solver moves up faster by solving harder problems than by solving many easy ones [[book:CP4-1:51|(p. 21)]]. Both judges are telling you the same thing: what counts is the level, not the number.

**"I understood it."** Understanding a solution while reading it is much easier than producing it. The editorial gives you every step in the right order; in a contest, you must find the steps yourself, and in the right order. The only reliable test is to write the solution from memory the next day ([[CON-02.04]]).

**Judging by one contest.** A single contest depends on the problem set, your sleep, a misread statement. One bad result does not mean you got worse, and one great result does not mean you are ready to skip ahead. The Ladder's rule 9 says it directly: performance is not skill. Average your last 5 performances ([[CON-02.03]]), and judge by what you can now solve.

**"The judge is wrong."** It is very rare for a judge's tests to be wrong in a well-known contest. When your solution fails, assume there is an input it fails on, and look for it: the smallest cases, the largest values, the edge cases of the statement. Finding that input is itself practice.

**Copying code you cannot explain.** A template or snippet from someone else can make a solution pass today. But in a contest you will need to change it, fix it or write it under pressure, and you cannot do that with code you do not understand. The Ladder's rule 6 is strict: templates are fine, but only ones you have written and tested yourself. [[LNG-02.05]] shows how to build your own, one tested snippet at a time.

**"Five more minutes."** After a contest it is easy to believe you were nearly there. Sometimes you were. The honest test is the upsolve: give the problem a short fresh box the next day, alone. If the solution comes in those minutes, you were close. If you need two hints and the full idea, you were not, and that is fine to know. It tells you what to log.

**Rereading instead of recalling.** Reading your notes again feels like studying, because everything looks familiar. Familiar is not the same as able to produce. The Ladder's reviews start with recall for this reason: write the key idea and the code skeleton from memory, then compare with your notes. The gaps you find are the review.

**"Just a silly bug."** Overflow, an off-by-one, a misread "at most": calling them silly makes them sound random. They are not random; they are habits, and habits repeat. The test is your Lessons log. If the same kind of bug is already there, it is a pattern, and it gets a fix: a check you do every time, such as "what is the largest value this sum can reach?".

**Skipping reviews and jumping ahead.** Both feel like saving time. A review of a topic you "know" takes ten minutes and either confirms it or finds a gap before a contest does. Jumping to advanced topics early leaves the simple ones half learned, and simple ideas are what most contest problems are built from. Laaksonen notes that most contest problems are solved with short, simple algorithms; the hard part is inventing them [[book:GCP:20|(p. 3)]].

> [!why] Why the traps are so hard to see from the inside
> Each trap gives a real reward right away. The counter goes up today. The editorial makes sense now. The streak survives tonight. The cost comes weeks later, as a rating that does not move, and by then it is not connected to any single evening. That is why the tests are written as questions about the last week or the last contest. They connect the slow result to the daily habit, which feelings alone never do.

### Example 1: two learners, one week

Two learners are both rated about 1000. Here is one week of practice for each, made up to show the trap. A short script counted the numbers.

| | Learner A | Learner B |
|---|---|---|
| Problems solved this week | 35 | 12 |
| Their ratings | all 800 | 1100 to 1300 |
| Problems above own rating | 0 | 12 |
| Average problem rating | 800 | about 1192 |
| Time per problem | about 10 minutes | a full box, often a hint |

![Learner A solved 35 problems, all at 800, below the rating of 1000. Learner B solved 12, all above it.](img/two-weeks.svg)

Learner A's profile looks much better: almost three times as many problems. But every one of A's problems was below A's own level. Nothing in that week asked A to do something new. Learner B solved fewer problems, often with a hint, and logged several Lessons log rows. Every one of B's problems was above B's level.

After a month of weeks like these, which learner do you expect to solve an unseen 1200 problem in a contest? B has practised exactly that, twelve times a week. A has practised something else 35 times a week.

### Example 2: auditing your own month

Run the tests on your own logs once a month. Here is what that might look like for a learner with the 12-row Lessons log of [[CON-02.03]] and four weeks of practice.

1. **Level.** Count this month's problems rated above your rating. If it is less than about half, raise the ratings of your fill problems.
2. **Help.** In the Lessons log, how many rows say "no" (needed the editorial)? In that log, 7 of 12. A high share is normal for hard problems. But check that every one came after a full box: if the "What I missed" lines are vague, the box was probably cut short.
3. **Re-solving.** Pick three rows from two weeks ago and re-solve them now without notes. Count how many you can do. This is the most honest number you have: problems you could not do then, and can do now.
4. **Repeats.** Read the "What I missed" column. Does any kind of mistake appear twice? In that log, three implementation rows were careless mistakes: a misread word, an off-by-one, an overflow. That is a habit to fix, not bad luck.
5. **Contests.** Average the last 5 performances in the Rating log, and compare with the 5 before.

Five questions, ten minutes, once a month. They replace "I feel like I'm improving" with numbers you can trust.

### Where the picture breaks

- **Steps are all the same; problems are not.** A step counter cannot tell a walk from a run. You can tell an easy problem from a hard one, by its rating and by whether you needed the full box. Use that.
- **Walking is never harmful; easy problems can be useful.** Easy problems have a place: warming up, learning a new language feature, a light week when you are ill. The trap is making them the whole of your practice.
- **A fitness test is objective; contests are noisy.** One timed run tells you a lot about a runner. One contest tells you less, because the problem set changes every time. That is why the honest test for contests uses 5 of them.
- **The counter is on your wrist; the traps are in your head.** You can take off a step counter. You cannot stop wanting the comfortable feeling of progress. The tests work because they move the judgement from feeling to counting.

### Mistakes and misconceptions

> [!watch] Choosing problems by "most solved"
> Sorting the problem list by number of solvers puts the easiest problems first. Filter by rating instead: most problems 100 to 300 above your rating.

> [!watch] Keeping a streak at any cost
> A streak kept with a two-minute problem at midnight trains nothing. Better a skipped day than a fake one. The Ladder counts days, not dates.

> [!watch] Treating every failure as bad luck
> "Silly bug", "weak tests", "the statement was unclear": each one excuses a real gap. Log it like any other mistake, and look for repeats.

> [!watch] Reading notes instead of testing yourself
> Notes that look familiar give the feeling of knowing. Close them and write the key idea and the code skeleton from memory. That is the Ladder's first review step.

> [!watch] Topic practice only
> Solving ten greedy problems in a row, after reading about greedy, tells you the method in advance. Mix in random problems with tags hidden, as the Ladder does with "+1 random".

> [!watch] Jumping to advanced topics early
> A segment tree at rating 1000 feels like progress, but the Ladder places segment trees in phase 4. Skipping ahead without passing the gate leaves gaps that show up later as unsolvable "easy" problems.

> [!watch] Changing the plan after one contest
> One bad evening, and you throw everything over. A good one, and you skip the next phase. One result says as much about the problems and your sleep as about you. Wait for five contests, and compare the middle value.

### Check yourself

**1. In your own words, what is self-deception in practice, and why is it hard to notice?**

<details class="answer">
<summary>Which reward comes first?</summary>

It is a set of habits that make you feel you are improving while you are not, such as chasing counts or reading editorials early. It is hard to notice because each habit gives a reward right away (the counter goes up, the editorial makes sense), while the cost, a rating that does not move, shows up weeks later and is not connected to any one evening.

</details>

**2. Name the trap, and give the honest test: "I read the editorial and understood every line, so I've learned that problem."**

<details class="answer">
<summary>What could you do tomorrow?</summary>

The trap is mistaking recognition for independent problem solving. Tomorrow, close the editorial, state the key observation, explain why it works and submit your own solution. If you remember the code but cannot justify a step, record that step for a later attempt.

</details>

**3. True or false: solving many easy problems is always a waste of time. Give a reason.**

<details class="answer">
<summary>Always, or most of the time?</summary>

False. Easy problems are useful for warming up, practising a new language feature, or a light week when you are ill or busy. The trap is making them most of your practice, because problems below your level do not train anything new.

</details>

**4. A learner's solution fails on test 14. They say the tests must be wrong, because their program passes the samples and their own tests. What should they do instead?**

<details class="answer">
<summary>Who has to find the input?</summary>

Assume there is an input their program fails on, and look for it: the smallest cases, the largest values, edge cases from the statement, and many test cases in one file. Writing a slow but simple program and comparing the two on many small inputs often finds it. Then log the mistake.

</details>

**5. What changes in your practice if you hide tags and add one random problem a day?**

<details class="answer">
<summary>Who tells you the method in a contest?</summary>

You start practising recognition: deciding which method a problem needs, without being told. Topic practice with visible tags only trains applying a method you already know is the right one, which is not what a contest asks.

</details>

**6. Explain it back: in three sentences, why do the honest tests work better than asking yourself "am I improving?"**

<details class="answer">
<summary>A feeling or a count?</summary>

"Am I improving?" is answered by feelings, and the traps are exactly the habits that produce good feelings. The honest tests are counts with yes or no answers: problems above your rating, re-solves that work, the average of 5 performances. Counts connect the slow result to your daily habits in a way your feelings cannot fake.

</details>

### Change one thing

Learner A's 35 easy problems took about 10 minutes each, so about 350 minutes. Learner B's 12 boxes of 30 minutes took 360. The two weeks cost **the same time**.

So let A change one thing. Drop 15 of the easy problems and use those 150 minutes for five full boxes at 1200. The counter for the week falls from 35 to 25, and the number of problems above A's own rating goes from 0 to 5.

The profile looks worse, and the week is better. If that trade feels wrong to you, you have met the trap in person. Try it for one week and look at the Lessons log, not at the counter.
