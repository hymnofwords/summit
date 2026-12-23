---
id: CON-02.03
title: "The lessons log and the rating log"
level: L0
hard: false
prereqs: ["CON-02.02"]
cues: ["Lessons log and Rating log", "lessons log", "rating log", "mistake notebook", "how to keep notes on problems", "what to write after solving a problem", "how to track progress in competitive programming", "contest performance", "my rating dropped", "weekly reflection", "Obsidian notes for competitive programming", "error log"]
---
> [!story] The same Wrong answer, again
> Mei has been practising for two months. Today she gets Wrong answer on an easy problem, and after twenty minutes she finds the bug: the sum of the numbers did not fit in an `int`. She fixes it, gets Accepted, and feels relieved.
>
> It is the fourth time this has happened to her. She does not know that, because she never wrote the first three down. Each time felt like a new, unlucky accident.
>
> Her rating has been going down and up for weeks, and she is not sure whether she is improving. One terrible contest last Saturday makes her feel she has got worse. She has no record that would tell her otherwise.
>
> The Ladder's day 4 fixes both problems with two simple tables. The **Lessons log** records what you missed, so the same mistake cannot surprise you four times. The **Rating log** records your contests, so you can see the trend instead of the last result.

### The picture: a runner's training diary

> [!picture] A runner's training diary
> A runner training for a race keeps a diary with two parts. One part is a table of times: date, race or training run, distance, time. The other part is the coach's notes: "went out too fast in the first kilometre", "lost time on the hill again", "breathing better when relaxed". Once a week the runner reads the notes and plans the next week's training around the things that keep coming back.
>
> | The runner's diary | Your logs |
> |---|---|
> | The table of race times | The Rating log: one row per contest |
> | One slow race after a cold night | One bad contest; not a sign that you got worse |
> | The trend over several races | Your average performance over the last 5 contests |
> | The coach's notes on what went wrong | The Lessons log: one row per problem you did not solve alone |
> | "Lost time on the hill again" | The same kind of mistake appearing in many rows |
> | Planning the week around the hills | Practising the topic or mistake that appears most |
> | Running the hill again next week | Re-solving a logged problem without notes on review day |
> | Reading the diary on Sunday | The weekly reflection |
>
> Without the diary, every race feels like a separate event, and the last one feels like the whole story.

### The idea in plain words

You keep two simple tables, in a notebook, a spreadsheet or a notes app such as Obsidian. The Ladder gives the columns in its Appendix B.

The **Lessons log** gets one row for every problem you could not solve alone, and for every contest problem you upsolved. The row says what you missed, in one line, and the idea to remember. Over months it becomes a list of your personal weak points, written in your own words. The Ladder calls it your most valuable study material, because it is made of your own mistakes.

The **Rating log** gets one row for every contest you take, live or virtual. It records how many problems you solved, your rank, the rating change and your performance. Its job is to show the trend, so that one bad Saturday does not convince you that you are getting worse.

A third, smaller habit goes with them: on review day, write **three lines**: what went well this week, what went wrong, and what you will change next week.

### The Lessons log, column by column

| Date | Problem (link) | Rating | Solved alone? | What I missed (one line) | Idea to remember | Topic |
|---|---|---|---|---|---|---|

- **Date.** The day you worked on it. Review days use it to pick old rows.
- **Problem (link).** A link you can click, so you can re-solve it later on the judge.
- **Rating.** The problem's difficulty rating, if the site shows one.
- **Solved alone?** One of three answers: "no" (you needed the editorial), "with hint" (one hint was enough) or "yes" (you solved it alone, but only after the contest ended). Be honest: this column is how you measure yourself later.
- **What I missed.** The one thing that stood between you and the solution. Not the whole solution. Usually it is the key step of the problem. Climbers call the hardest single move of a route the **crux move**, and Zeitz borrows the word for problems [[book:ZTZ:19|(p. 3)]]. This column records your crux move.
- **Idea to remember.** Written so it will help on a **different** problem next month. A good way is: when you see this kind of thing, think of this idea. ADH-01 (How to attack a problem) calls the three parts of a good note the **trigger**, the **idea** and the **trap**.
- **Topic.** One or two words: greedy, prefix sums, implementation, math. This column lets you count later.

### Good rows and bad rows

The hard columns are "What I missed" and "Idea to remember". Compare these pairs:

| Bad line | Why it does not help | Better line |
|---|---|---|
| "Didn't get it." | Says nothing about what to do next time | "Missed: the answer only depends on how many numbers are odd." |
| "Use prefix sums." | A fact, with no sign of when to use it | "Many questions about the sum of a stretch of the array → prefix sums, then each question is one subtraction." |
| "Silly bug." | Hides a habit that will come back | "Sum of 2·10^5 numbers up to 10^9 overflowed `int`. Trap: check the size of every sum before choosing the type." |
| "Read the editorial, understood." | Records the reading, not the learning | "Missed: try the problem backwards, from the end state. Trigger: the end state is fixed and the start is free." |
| A whole paragraph copied from the editorial | Too long to re-read, and not in your words | Two short lines in your own words |

A useful test: cover the problem and read only your line. Would it make you think of the right idea on a new problem that looks different on the surface? If not, rewrite it.

> [!pause] Quick check
> Which is the better "Idea to remember": (a) "binary search", or (b) "when the question is 'the smallest x such that something works' and 'works' stays true for bigger x, binary search on x"?
>
> <details class="answer">
> <summary>Which one tells you when?</summary>
>
> (b). It names the trigger (the shape of the question) and the idea. Line (a) is a topic name, which belongs in the Topic column.
>
> </details>

### Using the Lessons log

A log nobody reads is a diary of regrets. The Ladder builds the reading into the week:

- **Every review day (Sunday):** re-solve 2 problems from your Lessons log with no notes.
- **Checkpoint weeks (Wednesday):** a whole day of re-solving from the log without notes.
- **Plateaus:** when your rating has been flat for a long time, read the whole log. Which topic or which kind of mistake appears most? Spend a week on that.

Re-solving means solving again from scratch, without your old code and without the editorial. If you can, the lesson has stuck. If you cannot, the row stays "open", and you re-solve it again on a later review day.

> [!why] Why your own mistakes are the best study material
> A book's exercises are chosen for the average reader. Your Lessons log is chosen for you: every row is something you could not do. Re-solving those rows trains exactly the gaps you have, and nothing you already know. It also catches repeated mistakes. Mei's overflow happened four times because each time felt new. In a log, the second time is visible on the same page as the first, and the third time does not happen.

### Example 1: reading a 12-row Lessons log

Here is a made-up Lessons log after four weeks of phase 2. Only some columns are shown.

| # | Topic | Solved alone? | What I missed |
|---|---|---|---|
| 1 | prefix sums | no | sum of a stretch = difference of two prefix sums |
| 2 | greedy | no | sorting by end time, not by start time |
| 3 | implementation | yes | misread "at most" as "exactly" |
| 4 | greedy | no | taking the biggest first is wrong; smallest first works |
| 5 | math | with hint | only the count of odd numbers matters |
| 6 | greedy | with hint | pair the smallest with the largest |
| 7 | implementation | no | off by one at the last element |
| 8 | binary search | no | "smallest x that works" → binary search on x |
| 9 | greedy | no | a swap argument shows sorted order is best |
| 10 | math | yes | forgot the case n = 1 |
| 11 | implementation | with hint | overflow: needed `long long` |
| 12 | greedy | no | sorting the pairs by the difference of the two values |

> [!pause] Read it before I do
> You are this learner. Count the topics, then read the last column once more. What would you practise next week, and which rows are not about a topic at all?

Count the Topic column. A short script counted it: greedy 5, implementation 3, math 2, prefix sums 1, binary search 1. In the "Solved alone?" column: no 7, with hint 3, yes 2.

What does this tell the learner?

- **Greedy is the weak spot**: 5 of 12 rows, and 4 of those 5 needed help. Next week should include extra greedy problems, and the review day should re-solve rows 2, 4 and 9.
- **The implementation rows are careless mistakes**, not missing ideas: a misread word, an off-by-one, an overflow. The fix is a habit, not a topic: read "at most / exactly" twice, test the first and last element, check the size of sums.
- **Only 2 of 12 were solved alone.** These are all problems the learner could not solve during practice or contests, so a low number here is expected. The more useful question is: on re-solving two weeks later, how many of these can they now do alone?

### The Rating log

| Date | Contest | Solved | Rank | Rating change | New rating | Performance | Note |
|---|---|---|---|---|---|---|---|

- **Solved** is the number of problems you solved during the contest. **Rank** is your place.
- **Rating change** and **new rating** come from the site after the contest.
- **Performance** is the rating your result in that one contest corresponds to. If you did as well as a typical 1200-rated contestant, your performance was about 1200, whatever your rating is. Codeforces does not show it directly. Some browser extensions estimate it, or you can judge it roughly from your rating change: a performance above your rating makes your rating go up.
- **Note** is one line: "first virtual contest", "panicked after WA on B", "slept badly", "solved C in the last minute".

The Ladder's rule for reading this log: **judge yourself over 5 contests, and by what you can now solve, never by a single result.** Its phase gates use the same idea: "rating ≥ 1100, or an average performance ≥ 1200 over your last 5 rated contests".

### Example 2: five contests, one bad day

Here is a made-up Rating log for a learner who starts at a rating of 760. A short script added up the changes and averaged the performances.

| Contest | Solved | Performance | Rating change | New rating |
|---|---|---|---|---|
| Div. 4 round | 3 | 812 | +18 | 778 |
| Educational round | 3 | 905 | +35 | 813 |
| Div. 3 round | 4 | 1010 | +55 | 868 |
| Div. 2 round | 1 | 640 | −40 | 828 |
| Div. 4 round | 4 | 930 | +30 | 858 |

![Five performances, 812, 905, 1010, 640 and 930, around an average of 859. The rating went from 760 to 858.](img/five-contests.svg)

The fourth contest feels like a disaster: one problem, −40. But look at the whole table. The average performance over the five contests is 859.4, and the rating went from 760 to 858, up 98 in total. The bad day was one Div. 2 round, which is harder than the others, and the Note column might say "first Div. 2, too hard for now". Without that one contest the average would be 914.25; with it, the trend is still up.

This is exactly the situation in Mei's story. With a Rating log, the "I got worse" feeling meets five rows of evidence.

### The weekly reflection

On every review day, write three lines under the week's date:

- What went well:
- What went wrong:
- What I'll change next week:

Keep each line short and concrete. "Practised more" is not a change; "do the review line first, before the new topic" is. Read last week's third line before writing this week's first: did you actually change it?

### Setting up, on day 4

Use whatever you will really open every day. A paper notebook works. A spreadsheet makes counting easy. A notes app such as Obsidian lets you link a log row to your notes page for the topic. The columns matter much more than the tool.

Make both tables today, with their header rows, and the weekly reflection heading. Add a first Lessons log row on the first day you need help with a problem. The Ladder's day 4 also names a Codeforces blog on self-deception as reading; [[CON-02.05]] covers the traps that a log helps you catch.

### Where the picture breaks

- **A runner's time is measured exactly; your performance is an estimate.** Rating changes depend on who else took part, and performance numbers from extensions are approximate. Read the trend, not the third digit.
- **A coach writes the notes; you write your own.** Nobody checks that your lines are honest. The "Solved alone?" column only helps if "with hint" really means one hint and "yes" means no help at all.
- **Running the same hill again is the same hill; re-solving a problem you remember is not the same test.** If you remember the code, re-solving checks your memory, not your understanding. That is why re-solving waits a week or two, and why you write from scratch without your old code.
- **A runner's diary covers races only; your Lessons log covers practice too.** Most rows will come from ordinary practice days, not contests. That is where most of your problems are.

### Mistakes and misconceptions

> [!watch] Notes that only today's you understands
> "Forgot the trick again." In three weeks nobody knows which one. Write it out: "minimum of a window: deque of indices; sign in the statement: fixed length `k`". A stranger should be able to use the line.

> [!watch] Logging only contests
> You have two contests a week, but ten practice problems. Most of what you did not know shows up in practice. Every problem that you did not solve alone gets a row, no matter on which day.

> [!watch] Never re-solving from the log
> Writing the row is half the work. Re-solving 2 rows on every review day is the other half, and it is the half that makes the lesson stick.

> [!watch] Calling a bug "silly" and moving on
> Overflow, off-by-one and misreading are not bad luck. If they appear twice in your log, they are a habit, and a habit can be trained with a checklist step.

> [!watch] Writing in the Rating log only after good contests
> A log with only good days lies to you in the other direction. Every contest gets a row, especially the bad ones, with a note on what happened.

> [!watch] Judging yourself by one contest
> One result tells you about one day. Average your last 5 performances before deciding anything, and remember that harder divisions give lower numbers for the same skill.

> [!watch] Stopping the logs after a few weeks
> The value grows with time: a three-month log shows patterns a two-week log cannot. Keep each entry short so the habit survives busy days.

### Check yourself

**1. In your own words, what goes into each of the two logs, and what is each one for?**

<details class="answer">
<summary>One log per question</summary>

The Lessons log gets a row for every problem you did not solve alone and every contest problem you upsolved: what you missed and the idea to remember. It shows your personal weak points and is what you re-solve from. The Rating log gets a row for every contest: solved, rank, rating change, performance, a note. It shows the trend over several contests, so one result does not mislead you.

</details>

**2. Rewrite this Lessons log line so it will help on a different problem next month: "Prefix sums, should have known."**

<details class="answer">
<summary>What would remind you next month?</summary>

Something like: "Missed: many questions asked for the sum of a stretch of the array, and I added each stretch again. Idea: precompute prefix sums, then each stretch sum is one subtraction. Trigger: many range-sum questions on an array that does not change." The topic name goes in the Topic column.

</details>

**3. Your last five performances were 1150, 1230, 980, 1260 and 1210. The gate asks for an average performance of at least 1200 over your last 5 rated contests. Do you pass?**

<details class="answer">
<summary>Add, then divide by 5</summary>

The five add up to 5830, so the average is 1166, below 1200: not yet. Notice that the single result of 980 pulls the average down a lot, but four of the five were close to or above 1200, so the trend is good. A couple more contests at that level would pass.

</details>

**4. True or false: a learner whose Lessons log says "yes" in the "Solved alone?" column for most rows is doing well. Give a reason.**

<details class="answer">
<summary>When does a row get written at all?</summary>

Not necessarily. Rows go into the log only when you did not solve the problem alone during practice or the contest, so "yes" there means "solved alone after the contest". If almost every row is "yes", either the problems are a bit too easy, or rows are missing for problems that needed help. Check the honesty of the column first.

</details>

**5. What changes if you re-solve a logged problem the day after you logged it, instead of a week or two later?**

<details class="answer">
<summary>Memory or understanding?</summary>

A next-day attempt checks whether you can reconstruct the steps while the solution is fresh. A week or two later, try again without the code. Explain what made you choose the method and predict an edge case before implementing it. Those checks help distinguish remembering the listing from understanding the idea.

</details>

**6. Explain it back: in three sentences, why does the Ladder call the Lessons log your most valuable study material?**

<details class="answer">
<summary>Who wrote this study list?</summary>

Every row is a problem you could not do, written in your own words, so it is a study list made exactly for your weak points. Counting the Topic and "What I missed" columns shows which topics and which habits keep failing you. Re-solving the rows on review days turns those failures into things you can now do, which no general problem list can match.

</details>

### Change one thing

Suppose the bad contest in Example 2 had been even worse: a performance of **540** instead of 640. How far does the average fall?

From 859.4 to **839.4**. The day was 100 points worse, and the average moved by 20, because each contest is one fifth of it.

That works in both directions. A wonderful contest, 100 points better than usual, also lifts the average by only 20. So if you feel terrible or brilliant tonight, divide the feeling by five before you change your plan.
