---
id: CON-09.01
title: "Mixed practice: CSES graphs, trees and range queries"
level: L5
hard: false
prereqs: [GR-03]
cues: ["CSES graph sweep", "CSES tree algorithms", "CSES range queries", "mixed practice 1700 to 1900", "weak-spot day", "re-solve day", "tags hidden", "virtual contest then upsolve"]
---

> [!story] The inspector's second round
> A building inspector has visited most of a district over two years. Now the plan says: go back through three streets and knock on the doors that were missed or that gave trouble. After that, stop walking by street. Take whatever call comes in, without being told in advance what is wrong.
>
> The first half finds gaps. The second half finds out whether the inspector can diagnose without the street name.

Ladder days 806 to 845 are blocks 98 and 99. Block 98 sweeps CSES graphs, trees and range queries. Block 99 is mixed practice at Codeforces ratings 1700 to 1900. This lesson is the routine for both. How a sweep works in general is in [[CON-06.01]]; this page covers what is different here.

### The picture: a round, then the switchboard

> [!picture] Known streets, then unknown calls
> While sweeping, you know the topic of every problem. In mixed practice, finding the topic is most of the work.
>
> | On the round | In your practice |
> |---|---|
> | a street on the list | a CSES section |
> | a door that did not open last time | a redo |
> | a call with no address | a problem with tags hidden |
> | the notebook of past visits | your Lessons log |
> | a fire drill | a virtual contest |

![Days 806 to 821 sweep three CSES areas; days 822 to 845 rotate four kinds of mixed practice.](img/plan.svg)

### What the two blocks contain

The numbers here come from the local Ladder and problem catalog.

**Block 98, days 806 to 821:** 12 study days, 2 contests and 2 review days. Seven study days name CSES problems, 20 in all, of which 9 are redos. The other five give two Codeforces problems rated 1700 to 1900 with tags hidden.

**Block 99, days 822 to 845:** 18 study days, 3 contests and 3 review days.

**Where the 20 named problems live** may surprise you. Only 3 are in the Graph Algorithms section, 3 in Range Queries and 2 in Tree Algorithms. The other 12 are in Advanced Graph Problems. By day 806 the plan has already named 29 of the 36 graph problems, 12 of the 16 tree problems and 23 of the 25 range query problems. So this sweep is mostly **forward into harder graph work**, with a few returns.

The plan gives the study day about 2.5 hours and a time box of 45 to 60 minutes per problem.

### Before day 806: take stock

Open your log and the CSES list for the three basic sections. Mark every problem you have never solved independently. Count them. That number, plus the 20 named ones, is the honest size of the block.

If it is more than the days can hold, do not squeeze. Give the named problems priority, then the unsolved basic ones in the order the sections list them, and leave the rest written down with a later day beside each.

### The routine for one sweep problem

1. **Read the statement and limits.** Say what `n` and `q` allow.
2. **Name the structure before the algorithm:** directed or not, tree or general graph, static or updated.
3. **Work inside the box** with the stuck ladder from [[ADH-01]].
4. **Record the outcome** with the codes A, H, E or S from [[CON-06.03]].
5. **Write one line** about the idea you needed.

**For a redo,** do not open the old code. Write from a blank file. If you cannot, the outcome is not A, however familiar the problem felt.

### A symptom table for the three areas

| What the statement says | First thing to try | Article |
|:---|:---|:---|
| shortest route, extra rule | graph with states | [[GR-04]] |
| every road or every edge once | degrees, then an Euler walk | [[GR-08]] |
| groups that all reach each other | strongly connected components | [[GR-07]] |
| exactly `k` moves, small graph | matrix power | [[ALG-01]] |
| questions about two nodes of a tree | lifting or an Euler tour | [[DS-08]] |
| range questions with updates | segment tree | [[DS-07]] |
| range questions, no updates, odd quantity | offline order or square roots | [[DS-11]] |

The table gives a first guess, not an answer. If the guess does not fit the limits, say why, and move down the list of causes.

### Block 99: four kinds of day

The 18 study days rotate through four kinds.

| Kind | Days | What you solve | What it trains |
|:---|:---:|:---|:---|
| Weak spot | 4 | 3 problems of your worst tag | repairing one gap |
| Mixed set, tags hidden | 7 | 3 problems | recognising the type |
| Re-solve | 4 | 2 from the log, 1 new | keeping what you learnt |
| Virtual contest | 3 | a full round, then 1 upsolve | time and order |

**Three problems with a 45 to 60 minute box is up to three hours,** more than the 2.5 the plan allows. So decide in advance: the third problem gets the time that is left, and if it is not solved it goes into the log as unfinished. Do not stretch the day; the plan has 18 study days and a tired evening is a poor teacher.

**On a weak-spot day,** find the tag from the log, not from memory. Count rows. The topic you dislike most is not always the one that costs you most.

**On a mixed day,** hide the tags before you open the problems. Write your guess of the technique and the reason before coding, then check it afterwards. The gap between guess and truth is the thing to study.

**On a re-solve day,** choose the two oldest rows still marked H, E or S.

**On a virtual day,** take a round you have not seen, at full length, with no pause. Upsolve the first problem you failed.

### Choosing 1700 to 1900 problems without spoilers

Filter by rating and hide tags, which the problem site lets you do. Take the problems in a fixed order, for example newest first, so that you cannot pick the ones that look friendly. Skip a problem only if you have already read its solution, and note that you skipped it.

### Why it works

**In one breath.** Knowing which ideas you miss requires trying problems both with and without the topic revealed, and returning to the failures after a delay.

**In more detail.** A sweep section names its topic, so success there shows that you can carry out a method once you know which one to use. It does not show that you would have chosen it. A contest problem arrives without that hint, so hidden-tag days measure the missing step, which is recognising the method from the limits and the wording.

The return days matter for a second reason. Reading an explanation feels like understanding, and the feeling fades within days. Solving the same problem again from a blank file after 3 and 10 days shows whether the idea is stored or was only borrowed. Finally, choosing the weak tag by counting rows protects you from a common error: practising what is pleasant. The count is crude, but it is not influenced by mood.

This is a study routine, not a theorem. Judge it by your own log: if the same trap code keeps returning after three weeks, change something.

**Check on the tiny example.** Priya's 9 tree rows out of the unsolved ones made trees the weak spot, not her liking or disliking of them.

### Example problem E1: Priya plans block 98

Priya has 6 unsolved problems in the three basic sections, plus the 20 named ones.

**Count:** 26 problems. **Days with CSES named:** 7. That is nearly four a day, more than the box allows.

**Plan:** the named 20 keep their days. Her 6 go on the five Codeforces days only if the two Codeforces problems finish early; otherwise they get dates in block 99's re-solve days. **Nothing is dropped,** each has a date.

At the end of day 821 she has 15 marked A, 4 marked H, 3 marked E and 4 marked S, a total of 26. The seven rows marked H or E get returns after 3 and 10 days, and the four S rows get dates.

### Example E2: one mixed day

The log after block 98 shows that 5 of 9 unsolved rows are about trees. Day 822 is a weak-spot day, so she solves three tree problems rated 1700 to 1900. Day 823 is mixed: the tags are hidden, she guesses "binary search on the answer" for the first problem, finds it is right, guesses "greedy" for the second and finds it needed dynamic programming. She writes that down: **small limits and a choice at each step were the signal she missed.**

### Example 3: a re-solve day

Day 824 is a re-solve day. The two oldest rows marked E are a shortest-route problem with a used-coupon state and a tree query answered with an Euler tour.

**First problem, from a blank file.** She remembers that the state has two layers, one for "coupon unused" and one for "used", and writes Dijkstra over twice as many nodes. It passes on the second attempt: the first forgot to allow the coupon on the first edge. Outcome A, but with a note about the slip, trap code C.

**Second problem.** She cannot recall how a subtree becomes a range. After the box and the first hint, the entry and exit times come back and the rest follows. Outcome H, so it returns again after 3 and 10 days.

**The new problem** is taken in the fixed order with tags hidden. She guesses a monotonic stack, is right, and finishes in 30 minutes.

The day used about two hours, and the log now says something precise: the coupon idea is kept, the Euler tour is not yet.

### How to know the two blocks worked

At day 845, count three things from the log: the share of rows marked A on mixed days in the first fortnight and in the last, the number of guesses of technique that were right, and the rows still marked S. Do not expect smooth progress; problem sets vary in difficulty. A rise in correct guesses with a flat solve rate usually means implementation is now the bottleneck, and the next weeks should include more writing from memory.

### Where the picture breaks

> [!picture] Where an inspector is unlike a learner
> A missed house stays missed. A missed idea can be learnt.
>
> | The picture says | What to remember |
> |---|---|
> | visit every door | some doors can wait, with a date |
> | the street name is a hint | mixed days take it away on purpose |
> | one visit is enough | ideas fade, so return after a few days |
> | the round measures the district | counts measure effort more than skill |

### Mistakes and misconceptions

> [!watch] Looking at the tags on a mixed day
> The tag says "segment tree", and you begin to code at once. The most difficult step, finding the tool yourself, is gone, and in a contest nobody shows you the tag. Hide them. Look only after "Accepted", or after you have given up and written down your guess.

> [!watch] Counting a remembered solution as solved
> You open last month's code, submit it again, and mark the row. That trained nothing. Close the old file and write the solution from an empty one. If you get stuck after ten minutes, you have learned something true about your memory.

> [!watch] Stretching the day to finish three
> The third problem is still open at 11 at night, and you go on until one. The next day is lost as well. Write down how far you came and what was missing, and stop. The log shows later which kind of problem takes you too long.

> [!watch] Choosing weak spots by mood
> You remember one painful tree problem and practise trees for a week. The log says something else: seven of ten misses were range queries. Feelings keep the last bad evening. Count the rows, and take the largest group.

> [!watch] Dropping review and contest days
> Twenty problems more look like progress. But without review you repeat the same mistakes, and without contests you never practise choosing under time pressure. These days are part of the plan. Shorten the sweep before you shorten them.

> [!watch] Reading the table of symptoms as a proof
> "Sums on a range and changes: Fenwick tree" is a good first try. But if the change is "set the whole range to x", it does not work. The table gives you a **candidate**. Check it with the limits and with a small example before you code.

> [!watch] Taking the largest tool for a small question
> The statement says "tree" and "sum on a path", and you write 120 lines of heavy-light decomposition. Nothing ever changes in this problem, so sums from the root and one LCA are enough. Before you begin, underline what changes and what is asked.

### Check yourself

**1. Predict.** How many CSES problems does block 98 name?

<details class="answer">
<summary>Seven days</summary>

20. They are spread over seven days, about three on each.

</details>

**2. True or false.** Most of them are from the basic Graph Algorithms section.

<details class="answer">
<summary>Sections</summary>

False: 12 are from Advanced Graph Problems and 3 from Graph Algorithms.

</details>

**3. Find the fault.** "I solved it before, so I opened my old code and resubmitted."

<details class="answer">
<summary>Redo</summary>

A redo begins with an empty file. Submitting old code again tests only the judge.

</details>

**4. What changes if...** a mixed problem is one you have already seen?

<details class="answer">
<summary>Recognition</summary>

Write that down in the log, leave it out, and take the next one in the list.

</details>

**5. Compute.** Problems on the seven mixed days, at three a day.

<details class="answer">
<summary>Multiply</summary>

21: seven days with three problems each, one more than the 20 named ones.

</details>

**6. Explain it back.** Why hide tags?

<details class="answer">
<summary>Contests</summary>

A contest does not tell you the technique, so finding it is part of the skill.

</details>

### Change one thing

You have only one hour on study days. Predict the adjustment. One problem a day with a 45 minute box and 15 minutes to log; keep the order of priorities and move the rest to dated rows.

### Variants and extensions

- **Pairs practice:** swap one mixed problem with a partner and explain it.
- **Narrower band:** 1600 to 1800 first if 1900 is consistently out of reach.
- **Theme week:** replace one weak-spot day with a second re-solve day when the log is long.
- **Speed set:** three easier problems against the clock, once.

### What to practise next

- Take stock before day 806 and write the count.
- Start the Lessons log page for block 99 with the four kinds.
- Then do the three small tasks on the article page.

### Quick recap

- Block 98: 12 study days; 20 named CSES problems, 9 of them redos.
- Block 99: weak spot, mixed, re-solve, virtual.
- Hide tags; log the guess and the truth.
- Every unfinished problem gets a date.
