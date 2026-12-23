---
id: CON-05.04
title: "Phase review notes"
level: L2
hard: false
prereqs: [CON-05.03]
cues: ["phase review", "five ideas I used most", "add to my notes", "count the Lessons log", "trap codes", "what to carry into the next phase", "one rule for the next phase", "review day", "weak spot day", "write a notes page", "end of a phase", "idea notebook", "stocktake", "what did I learn this month", "notes that I will actually read", "weak topic"]
---

> [!story] The notebook nobody read
> Jonas writes a lot. After every problem, he writes a page: the statement, a long explanation, even a drawing. By the end of the first phase, he has 60 pages.
>
> Then he wants to find how he solved a problem about counting stretches. He turns the pages for 15 minutes and gives up. The notes were written, and never organised. They were a diary, not a tool.
>
> His friend Mira keeps one page per phase. At the end, she counts her Lessons log, finds the five ideas she used most, and writes each in three lines: the idea, the signal in the statement that points to it, and a tiny example. Her whole first phase fits on one page. She reads it before every contest.
>
> Mira's page is short because it is **selected**. Jonas's notebook is long because it is **collected**. Only the first helps in a contest.

The last day of the mixed-practice block, day 187, has a short task in the ladder: *Phase review: list the 5 ideas you used most and add them to your notes.* This section shows how to do that well. It is a stocktake: count what you have, decide what to keep, and write it so that you can use it.

### The picture: a shop's stocktake

> [!picture] The shop's stocktake
> At the end of the season, a shopkeeper does not look at every sale from the year. The shopkeeper **counts the shelves**: what sold most, what did not sell, what is running out, what is dusty. Then the shopkeeper makes decisions: order more of the five best sellers, clear out the dusty stock, and put a note on the till to remind the staff. The decisions fit on one sheet. The year of receipts goes in a box.
>
> | In the shop | In a phase review |
> |---|---|
> | the year of receipts | your Lessons log, drill log and timelines |
> | counting the shelves | counting rows by trap, outcome, article |
> | the five best sellers | the five ideas you used most |
> | the dusty stock | topics you have not touched, or a code that never appears |
> | the note on the till | the one rule for the next phase |
> | the sheet of decisions | one page of notes you will read before a contest |

![A bar chart of eighteen log rows counted by trap: overflow five, idea not found four, off by one three, too slow three, wrong answer two, missing topic one. Next to it, a list of five ideas: sort first, prefix sums, two pointers, count by value, simulate carefully.](img/stocktake.svg)

### The idea in plain words

A **phase review** is a short session at the end of a block of practice. It does three things.

1. **Count.** Go through your logs and count rows by outcome, by trap and by article.
2. **Select.** Pick the **five ideas** you used most, and the **one trap** that cost you most.
3. **Write.** Put them on a single page of notes, in a form you can read in two minutes.

The review is not a new learning task. It is how you turn a month of scattered work into something you carry forward. Without it, each phase starts from nothing. With it, each phase starts from the last page of the one before.

### What you count

You need three sources. All come from habits you started earlier in the plan.

- **The Lessons log** ([[CON-02.03]]): one row for each problem you did not solve alone.
- **The drill log** ([[CON-05.01]]): times, rejected tries, where the time went.
- **The timelines** of your virtual contests ([[CON-05.02]]).

From them, make four counts.

| Count | What it answers |
|---|---|
| rows by **outcome** (A, H, E, S) | how often you needed help, and how much |
| rows by **trap** code | which mistake repeats |
| rows by **article** | which topics you keep returning to |
| drill **median** time | whether your fluency has improved |

The trap codes are the ones used in [[CON-06.03]]: M (missing topic), I (idea not found), S (too slow), W (wrong on some test), O (overflow or type), B (off by one), R (misread statement), C (slip in the code).

### Choosing the five ideas

The ideas are the techniques you actually used, not the ones you read about. How to find them:

1. List the problems you solved in the phase, with a few words about the method for each.
2. Group the same methods under one name: "sort first", "prefix sums", "two pointers", "count by value", "simulate carefully".
3. Count each group.
4. Keep the **five most frequent**. If there is a tie, keep the one that cost you most time.

Five is a good number for two reasons. It fits on a page with room for the signal and an example. And it forces a choice: if you keep twenty ideas, you have kept none.

### What goes on the page

For each of the five ideas, write **three lines**.

1. **The idea** in one sentence, in your own words.
2. **The signal**: the words or limits in a statement that should make you think of it. This is the line that you use in a contest.
3. **A tiny example**: a few numbers, or a link to a solved problem, that shows the idea working.

For example:

> **Prefix sums.** Keep a running total so that the sum of any range is one subtraction.
> *Signal:* many questions "sum from a to b", values do not change, n and q up to 2·10^5.
> *Example:* a = 3 1 4 1 5; prefix = 0 3 4 8 9 14; sum of positions 2 to 4 = 9 − 3 = 6 ([[DS-02]]).

Below the five ideas, add **one line for the trap**: the code that appeared most in your log, with a rule that stops it. For example: "O: before submitting, check whether any sum or product can pass 2·10^9; if so, use long long."

Finally, add **one line for the plan**: the topic you want to push in the next phase, chosen from the articles your log named most.

### A review session, in order

A good session takes about 60 to 90 minutes.

| Step | Minutes | What |
|---|---:|---|
| 1 | 10 | count the Lessons log by outcome, trap and article |
| 2 | 10 | read the drill log: median now compared with the first week |
| 3 | 15 | list the methods you used; choose the five ideas |
| 4 | 25 | write the page: three lines for each idea |
| 5 | 5 | write the trap rule and the plan line |
| 6 | 10 | update your A1, A2, B, C table ([[CON-04.01]]) |
| 7 | 5 | read the page aloud once |

The ladder places the review on the last day of the block (day 187), a **weak-spot day** as well: find the topic that appears most in your Lessons log, and solve four problems with that tag, rated 800 to 1,100. The count of step 1 tells you which topic that is.

The next day (188) is a contest day, and day 189 is the weekly review. Your new page is the first thing you read before the contest.

### Example 1: counting an eighteen-row log

Here is a made-up log with 18 rows, counted by trap.

| Trap | Rows |
|---|---:|
| O (overflow or type) | 5 |
| I (idea not found) | 4 |
| B (off by one) | 3 |
| S (too slow) | 3 |
| W (wrong on some test) | 2 |
| M (missing topic) | 1 |
| total | 18 |

The top two codes, O and I, cover 9 of 18 rows: **50%**. Half of the log is explained by two causes. The rest of the table is thin.

The reading: *O* is the cheapest one to fix, because it is about habit, not about knowledge. The rule is: "before submitting, ask whether any sum or product can pass 2·10^9". *I* is about ideas, and its rows name the articles to read. She lists the articles from the *I* rows: two point to sorting, one to prefix sums and one to counting by value. These match three of her five ideas.

The plan line for the next phase: "Read the article on two pointers and do four problems with that tag".

### Example 2: the page, complete

Here is the whole page of one learner, after her first phase.

> **Five ideas, phase 1**
>
> 1. **Sort first.** If the order does not matter for the answer, sort and look at neighbours. *Signal:* "pairs", "closest", "smallest difference". *Example:* 8 1 5 → sorted 1 5 8, closest pair 5 and 8.
> 2. **Prefix sums.** Range sums in O(1) after one pass. *Signal:* many sum questions on a fixed row.
> 3. **Two pointers.** Move two ends so that each moves once. *Signal:* a stretch with a property, positive numbers.
> 4. **Count by value.** An array indexed by value instead of comparing pairs. *Signal:* values up to 100 or letters.
> 5. **Simulate carefully.** Write the rules as code, step by step, check the first sample by hand. *Signal:* a long list of rules and small limits.
>
> **Trap:** O. Before submitting, check any sum or product against 2·10^9.
> **Plan:** two pointers article, then four problems.

The page is 150 words. She can read it in two minutes before a contest, and she can add one line to it each phase.

> [!why] Why one page and not a notebook
> A note is useful in proportion to how often you read it. A page read before every contest is read twenty times a year. A notebook of 60 pages is read twice. Selecting is the hard part, and it is also where the learning happens: to choose five ideas, you must decide which ones you really used. That decision is a small act of understanding, and the notebook-keeper never makes it.

### How to know the review worked

Check the review against two simple tests in the next phase. First, **use**: in your next contest, did you open the page, and did one line help you start a problem? If not, the page is too long or the signals are weak. Second, **trend**: count the Lessons log again at the end of the next phase. The top trap should have fewer rows, and the drill median should be the same or lower. Not every number will improve, and one phase is a short time. What you want to see is that the counts move in the direction of the rules you wrote. If a trap still tops the list after two phases, the rule is not strong enough, and it needs a check you can run in ten seconds.

### What it costs

| Item | Time |
|---|---|
| the review session | 60 to 90 minutes, once a phase |
| reading the page before a contest | 2 minutes |
| adding one line each phase | 10 minutes |
| the weekly review (day 189 and each week) | 90 minutes |

### Where the picture breaks

- **A shop counts money.** You count mistakes, which are harder to put on a number. Treat the counts as pointers, not as scores.
- **A shopkeeper has a till receipt for every sale.** You have logs only for problems you did not solve alone. The ones you solved easily leave no trace, and they hide ideas you use without noticing. Add a line for them too, when you remember.
- **A shop's best sellers change slowly.** Your five ideas change fast in the early phases. Next phase's page will differ, and that is progress.
- **A shopkeeper clears the dusty stock.** You should not drop a topic only because it is rare in your log. A rare topic may be rare because you avoid it.

### Common mistakes

> [!watch] A page that grows every time
> After five reviews you have five pages, and nobody reads five pages before a contest. The page works because it is short. If a new line comes in, an old one must go: take the one that you now do without thinking.

> [!watch] Choosing the ideas by what you read about
> You read a fine article on suffix arrays, and it goes onto the page. But the log shows that you never used them in this phase, while prefix sums solved seven problems. The page is for tools you can really use. Count the log, and write down the three ideas with the most entries.

> [!watch] An idea without its signal
> "Prefix sums" is a fact that you know anyway. In the contest the question is **when** to think of it. Write "many sums of ranges, nothing changes: prefix sums". The first half is what you will see in a statement.

> [!watch] Leaving out the trap
> Five of 18 rows say "overflow". You write down five fine ideas and nothing about it, and the next phase brings five more. The most frequent trap is the cheapest progress. Turn it into a rule: "before every sum: how large can it get?"

> [!watch] Not reading the page again
> The page is well written and lies in a folder. Before the next contest you do not think of it, and you make the same overflow mistake again. A list helps only if you see it at the right time. Put it next to your template, and read it in the five minutes before the start.

> [!watch] Counting without a plan
> "32 problems solved, 9 with hints, 4 not solved." The numbers are right, and the next phase looks like the last one. A count shows where you stand, not where to go. End the review with one line: "Next: binary search on the answer, five problems, until the 20th."

> [!watch] Reading a pattern into three rows
> In four rows, two have the same trap, and you call it "50 percent". With so few rows that may be chance. Wait until the log has 15 or more rows, or take the rows of the last phase as well. Then the largest group means something.

### Check yourself

1. **Q1:** What are the three steps of a phase review?

<details class="answer">
<summary>Show answer</summary>

Count the logs (by outcome, trap and article), select the five ideas used most and the one costly trap, and write them on a single page.

</details>

2. **Q2:** A log of 18 rows has 5 rows of trap O and 4 of trap I. What share do the two codes cover?

<details class="answer">
<summary>Show answer</summary>

With one trap code per row, the two codes account for `5 + 4 = 9` distinct rows. Divide by all 18 logged rows to get `9 / 18 = 50%`.

</details>

3. **Q3:** What three lines do you write for each of the five ideas?

<details class="answer">
<summary>Show answer</summary>

The idea in one sentence, the signal in the statement that should make you think of it, and a tiny example.

</details>

4. **Q4:** Why keep only five ideas?

<details class="answer">
<summary>Show answer</summary>

Five fit on one page with their signals and examples, and the limit forces a choice. A list of twenty ideas will not be read, so it is the same as keeping none.

</details>

5. **Q5:** Which day of the mixed-practice block holds the phase review, and what is the next day?

<details class="answer">
<summary>Show answer</summary>

Day 187, the fourth and last day of the block. Day 188 is a contest day, and day 189 is the weekly review.

</details>

6. **Q6:** In the table above, the trap O has 5 of 18 rows. If a rule removes 4 of them in the next phase, how large is the effect?

<details class="answer">
<summary>Answer</summary>

About 22 percent of all rows, `4 / 18`. No single idea on the page would save as much, and the rule is one line long.

</details>

### Variants and extensions

- **A page for each topic family.** After several phases, keep one page for each family from [[CON-04.01]].
- **A trap rule card.** Write one rule for each trap code that has appeared three times.
- **A signal index.** Make a list of signals (words and limits) with the idea each points to.
- **A friend's review.** Swap pages with a friend and see which ideas the other keeps.

### What to practise next

- **Drill 1:** count your Lessons log by trap, and find the top two codes.
- **Drill 2:** write the five-idea page, with three lines for each idea.
- **Drill 3:** read the page before your next contest and note what you used.

### Quick recap

- A phase review is a stocktake: count the logs, select five ideas and one trap, write one page.
- Count rows by outcome, trap and article, and compare the drill median with the first week.
- Choose ideas by what you used, not by what you read.
- Write three lines for each idea: the idea, the signal, a tiny example.
- Add a trap rule and a plan line for the next phase.
- Keep it to one page and read it before every contest.
