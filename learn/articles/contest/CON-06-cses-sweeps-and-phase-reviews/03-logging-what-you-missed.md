---
id: CON-06.03
title: "Logging what you missed"
level: L3
hard: false
prereqs: [CON-06.02]
cues: ["logging what you missed", "sweep log", "outcome codes A H E S", "trap codes", "what I missed", "return day", "return list", "phase review", "checkpoint week review", "count by trap", "count by section", "which problems come back", "lessons log for a sweep", "same mistake twice", "re-solve from the log", "log row for a parked problem"]
---

> [!story] Three weeks later
> Three weeks after the first sweep, Jonas meets a problem that asks for the number of ways to do something, with an answer "modulo a big number". He remembers seeing something like it during the sweep. He remembers that it was hard and that he "read an explanation". That is all he remembers. He cannot say which of the fourteen problems it was, or what the trick was, or where he read about it. He spends an hour rediscovering it.
>
> Mira has the same problem in front of her. She opens her log and searches for the word *modulo*. One row says: *day 177, outcome E, missed: keep intermediate products within bounds; reduce after multiplication when the product fits, or use a safe multiplication method; trap O; article NT-03 (modular arithmetic); return +3 done, +10 done*. She reads it, smiles, and writes the solution in nine minutes.
>
> The difference is not memory or talent. It is one line, written on the day.

The sweep produces two things: a section covered, and a **log**. The covering is done in a week. The log is what makes the week count for the rest of the plan. This section shows how to write it, how to turn it into a return list, and how to read it at the end of a phase.

### The picture: a car's service book

> [!picture] A car's service book
> A good garage stamps a line in the service book at every visit. The line holds the date, the mileage, the **symptom** you described, the **part** that was replaced, and the date for the **next check**. When a warning light comes on a year later, the mechanic does not guess. They open the book, see that the same sensor was replaced twice, and know where to look. A car without a book is repaired from scratch every time.
>
> | In the service book | In the sweep log |
> |---|---|
> | the date and mileage | the Ladder day |
> | the symptom described | what you missed, in one line |
> | the part replaced | the article that fills the gap |
> | the type of fault | the trap code (overflow, off by one, and so on) |
> | next check due | the return day |
> | the stamp | the outcome code A, H, E or S |
> | a repeated fault in the book | the same trap code three times: write a rule |
> | the yearly inspection | the phase review at the end of the phase |

![A service book page with five rows. Each row has a day, an outcome code, a trap code, an article and a return day. Two rows share the same trap code and are highlighted.](img/servicebook.svg)

### The idea in plain words

Every problem that was not solved alone gets **one row**. A problem solved alone gets a short row too, or a tally mark, so that you know your real level. The row answers four questions:

1. **What happened?** The outcome code: A (alone), H (hint), E (editorial), S (deferred, still open).
2. **What did I miss?** One line in your own words. Not "hard graph problem" but "I did not see that every road has length 1, so layers work".
3. **What kind of mistake was it?** A trap code, so that mistakes can be counted.
4. **When do I meet it again?** The article to read and the return day.

The log you started in [[CON-02.03]] already has seven columns for a Lessons log. The sweep log keeps that idea and adds what sweeps need: the section, the problem number, the minutes, the outcome code, the trap code and the return day.

### The columns

| Column | What to write | Example |
|---|---|---|
| Day | the Ladder day | 177 |
| Section | the CSES section | Introductory |
| No. | the number at the end of the problem's address | the digits only |
| Minutes | time on the problem | 30 |
| Outcome | A, H, E or S | E |
| Missed | one line in your own words | took the remainder only at the end |
| Trap | one letter from the list below | O |
| Article | the article and section, from the map | NT-03 |
| Return | the day or days you will meet it again | 180, 187 |

Keep the **Missed** line short and concrete. A good line names a trigger (the words in the statement or the limits that should have woken the idea), the idea, and the trap. A bad line says "careless" or "hard".

### Writing the Missed line well

The line is written for a person who has forgotten the problem: you, in three weeks. Compare these pairs.

- *Bad:* "hard problem about sums". *Good:* "needed the sum of the first k numbers for many k; I looped each time instead of keeping prefix sums".
- *Bad:* "careless". *Good:* "the answer can reach 10^10 and I stored it in an int".
- *Bad:* "did not get it". *Good:* "I read 'at most' as 'exactly', so I counted the wrong things".

A good line has three parts: **what in the statement should have woken the idea** (many queries, a limit of 10^5, "at most"), **the idea or the mistake**, and **what to do next time**. It takes under a minute. If you cannot write it, record which step you still cannot explain. Keep the attempt open as S until you can rebuild a working solution.

### The trap codes

Sorting mistakes into a few kinds is what lets you count them later. Eight are enough.

| Code | Kind | Typical sign | Where to read |
|---|---|---|---|
| M | missing topic | you cannot name a method that fits the limits | the map, [[CON-06.02]] |
| I | idea not found | you know the topic but not how to use it here | [[ADH-01.03]], [[ADH-01.04]] |
| S | too slow | the idea is right, the verdict is Time Limit Exceeded | [[CPX-01]], [[CON-01.04]] |
| W | wrong on some test | edge case or a case you did not think of | [[CON-03.06]], [[CON-03.07]] |
| O | overflow or type | numbers past what the type holds | [[LNG-04]] |
| B | off by one | a loop bound or an index is one too far | [[CON-03.04]], [[CON-03.05]] |
| R | misread statement | you solved a different problem | [[CON-01.02]] |
| C | slip in the code | a typo, a wrong variable, an uninitialised value | [[CON-03.02]], [[CON-03.03]] |

One row gets one code, the **main** one. If two apply, pick the one that would have saved you if you had known it.

### Which rows come back, and when

The regular return list holds H, E and S attempts. A attempts also return if assigned as redos.

| Outcome | Return days |
|---|---|
| H (hint) | 3 days and 10 days after the day you logged it |
| E (editorial) | 3 days and 10 days, and each time from a blank page |
| S (deferred) | the missing topic’s teaching day or a scheduled retry |
| A (alone) | none, unless the Ladder lists it as (redo) |

For H, use a quick recall (about 10 minutes) on the first return. For E, reconstruct the key argument and code with notes closed: say the idea aloud and write the key lines. On the second return, re-solve the problem. If it fails again, it gets a new row and starts the cycle again.

**Contest days are not return days.** If a return day falls on a contest day, move it to the next day. If it falls on a review day, keep it, because a review day is made for this ([[CON-02.03]]).

### Counting the log by hand in five minutes

You do not need a program. Use a sheet of paper with the eight trap codes in a column. Go down the log once and make a tally mark next to the code of each row. Then do the same with the outcome codes and the articles. Three passes over fourteen rows take about five minutes, and the result is a short list of numbers you can read at a glance. If you keep the log in a spreadsheet, a filter on the trap column does the same.

When the log grows past about fifty rows, count only the last twenty. Keep unresolved rows on the return list even when they fall outside that window. Use recent rows to measure current habits.

> [!booknote] Looking back after an Accepted solution
> Pólya’s *How to Solve It*, Part I §13, asks you to revisit a completed solution, check its reasoning, and see whether its method transfers. Bentley applies the same habit to programming in *Programming Pearls*, column 12. On a return day, try explaining why the method worked and what assumption would make it fail. Then attempt a small variation without your notes. This tests understanding beyond recall of code. See [[book:PEARLS:143|printed p. 130]].

### What to do on a return day

The three kinds of return ask for three different efforts, and mixing them up wastes the day.

- **A quick recall** (the first return of an H or E row, about 10 minutes). Do not open the problem page at first. Say the idea aloud, write the key lines on paper, and only then check the log row. If you can do it, tick the return and go on.
- **A re-solve** (the second return). Open the problem and solve it from nothing inside the time box. An independent pass marks that return complete. A fail adds a new row with a new outcome code, and the cycle begins again.
- **An article read** (the return of an S row). Read the article section named in the row before you touch the problem. Then try the problem inside a fresh box. Keep the original outcome in your log and add the new attempt with its own outcome. Record A for independent success, H for a hint, E for an editorial followed by a working rewrite, or S if still open.

On a day with several returns, do the quick recalls first, because they are short and they warm you up.

### The sweep summary

On the last sweep day, spend about 15 minutes on a summary. Count:

- the rows by outcome: how many A, H, E and S;
- the rows by trap code;
- the minutes: total and per outcome;
- the parked rows with their articles and return days.

Write one sentence: *the thing I most need to fix is …*. That sentence decides what you do in the checkpoint days before the gate.

### Example problem E1: reading Mira's log

Mira's fourteen rows give these counts, all computed from the log:

| Measure | Value |
|---|---|
| rows | 14 |
| A (alone) | 7 (50.0%) |
| H (hint) | 3 |
| E (editorial) | 2 |
| S (deferred) | 2 |
| total minutes | 292 |
| average per problem | 20.9 min |
| minutes on the seven A rows | 112 |
| minutes on the other seven | 180 |

The seven rows that are not A, in her own words:

| Day | Outcome | Trap | Missed | Article | Return |
|---:|---|---|---|---|---|
| 176 | H | O | the sum passed the 32-bit limit | LNG-04 | 179, 186 |
| 176 | S | M | needs a graph search | GR-02 | 295 |
| 177 | E | I | did not look for the pattern in small cases | ADH-01.03 | 180, 187 |
| 178 | H | B | loop ran one step too far | LNG-07 | 182, 189 |
| 178 | E | I | did not look for the pattern in small cases | ADH-01.03 | 182, 189 |
| 179 | H | O | multiplied before converting to 64 bits | LNG-04 | 182, 189 |
| 183 | S | M | needs dynamic programming | DP-01 | 311 |

Read it by trap: **O twice, I twice, M twice, B once.** Two rows share the same trap and the same article: overflow, and the pattern in small cases. Those are the two rules to write on the notes page. By section there is only one section here, so the counts by article are the useful ones: LNG-04 and ADH-01.03 each appear twice.

What the log says about Mira: half the attempted problems were solved alone, and four of the fourteen rows are about two small habits (check the type, try small cases). That is cheap to fix. It also says that the parked rows are not failures: they are on the calendar for days 295 and 311.

### Example 2: setting the return days

The rows logged on day 178 are H and E, so each gets a quick recall after 3 days and a re-solve after 10. The numbers:

- Day 178 plus 3 is day 181. That is a contest day, so the recall moves to day 182, the review day.
- Day 178 plus 10 is day 188. That is also a contest day, so the re-solve moves to day 189, the review day.
- The row logged on day 179 returns on day 182 (a review day) and day 189 (a review day).

Day 182 has three recalls and day 189 has three re-solves. Count those re-solves towards the two Lessons-log slots rather than adding all three on top. Move an overflow attempt to the next study day and record the changed date.

For these two S rows, the missing article gives the return date. For an attempt deferred because of time, pick the next study day with capacity. Day 176's S row returns on day 295 (graphs), and day 183's S row returns on day 311 (dynamic programming).

### The phase review

A phase ends with a **checkpoint**: several days to catch up, re-solve from the log, take a mixed test and a virtual contest, and meet the gate. After the first sweep the days look like this: study days 184 to 187, a contest on 188, a review on 189, then **checkpoint days 190 to 193**, a rest day on 194, a contest on 195 and the gate on day 196. That leaves 13 days from the end of the sweep to the gate.

Use the checkpoint days to read the sweep log in four ways.

1. **By outcome.** How many rows are E or S? Re-solve the E rows from a blank page now, one a day.
2. **By trap.** Any code three times or more becomes a one-line rule on your notes page: *"Before I multiply, I check whether the product fits in 32 bits."*
3. **By section.** A section with fewer than half the rows solved alone needs its first-read articles again, from the map.
4. **By article.** An article that appears in two rows or more is the next thing to read.

Then plan: one change for the next phase, written in one sentence. The point of the review is to **change what you do**, not to produce a report.

> [!why] Why a one-line row beats a good memory
> Memory keeps what felt important, not what was useful. A problem that cost you an hour feels important, but what you remember is the hour, not the idea. A row written within minutes of the fight keeps the idea, the trap and the trigger in words you will understand later. Counting rows by trap turns your own mistakes into data, and that is the one data set that is only about you. A habit of writing a brief note after each problem changes a plan from guessing to steering.

### What it costs

| Item | Amount |
|---|---|
| a row | 1 to 3 minutes, written straight after the fight |
| the sweep summary | 15 minutes once per sweep |
| a quick recall on a return day | about 10 minutes |
| a re-solve | one time box |
| the phase review | 30 to 45 minutes in the checkpoint days |

For fourteen attempts, budgeting two minutes per row plus a fifteen-minute summary gives 43 minutes. The return sessions need their own separate time.

### Where the picture breaks

- **A garage does the work for you.** A service book is filled by the mechanic, but your log is filled by you, and the unwillingness to write it is the real enemy.
- **A car part is replaced and done.** A gap in your skills is repaired slowly, and the same row may need three visits.
- **A service book is read once a year.** A sweep log is read on specific days, from the return column.
- **A warning light can have several causes, and so can a missed problem.** A missed problem often has two (you missed the pattern and you overflowed). Choose the main code.

### Common mistakes

> [!watch] Writing the row days later
> On Sunday you remember "that was hard". The moment at which it clicked is gone. Write the row within minutes, before you open the next problem. Two lines are enough.

> [!watch] A row that says only "careless"
> Twenty rows say "careless", and nothing follows from it. Better: "loop to `n` instead of `n − 1`, found by the sample with `n = 1`". Name what in the statement should have warned you, the idea, and the trap.

> [!watch] Writing down only failures
> The log has 12 rows with help, and you think that you are getting worse. But 40 problems were solved alone, and nobody noted them. Without these you cannot compute a share. A tally mark is enough.

> [!watch] No day of return
> "Must look at this again" stands in 15 rows. No row has a date, so none comes back. Fix the days while you write: one after about a week, one after about a month.

> [!watch] Repeating on a contest day
> The return falls on Saturday, and on Saturday there is a contest. Either the repetition is dropped, or you start tired. Move it to the next study day at once, and correct the date in the log.

> [!watch] Reading the log without changing anything
> You see "overflow" five times, nod and go on. A review ends with **one** sentence that you can check: "Before each submission I read all types". Next time, look whether it helped.

> [!watch] Too many codes for traps
> With 25 codes nearly every one occurs once, and no pattern is visible. "Off by one", "wrong limit" and "loop too long" are the same thing. Merge them until about eight are left and each has several rows.

### Check yourself

1. **Q1:** A problem took 30 minutes and you solved it after reading the editorial and rewriting it from memory. What outcome code does it get, and when does it return?

<details class="answer">
<summary>Show answer</summary>

E. It returns 3 days and 10 days after the day you logged it, the second time as a full re-solve from a blank page.

</details>

2. **Q2:** A row is logged on day 177 with outcome H. When are its two returns, if no contest day is in the way?

<details class="answer">
<summary>Show answer</summary>

Day 180 and day 187: three and ten days after day 177.

</details>

3. **Q3:** Why is the trap code on a row restricted to one letter?

<details class="answer">
<summary>Show answer</summary>

So that rows can be counted. If a row carries two codes, the counts add up to more than the number of rows and hide which mistake mattered most.

</details>

4. **Q4:** In Mira's log, which trap codes appear twice, and what do you do about them?

<details class="answer">
<summary>Show answer</summary>

O (overflow), I (idea not found) and M (missing topic) each appear twice. For O and I, write a rule on the notes page and re-read the article. The M rows are parked with return days 295 and 311.

</details>

5. **Q5:** What do the checkpoint days after the first sweep contain, and how many are there?

<details class="answer">
<summary>Show answer</summary>

Days 190 to 193: four checkpoint days. They come before a rest day (194), a contest (195) and the gate (196). Use them to catch up, re-solve rows from the log, and read the log by outcome, trap, section and article.

</details>

6. **Q6:** Two rows say "forgot that `n = 1` is allowed" and "loop ran one step too far". Do they get the same trap code? What do you change?

<details class="answer">
<summary>Answer</summary>

Both are errors at the edge of the range, so one code is enough. The change must be a habit you can check: before each submission, run the smallest input and the largest one.

</details>

### Variants and extensions

- **A digital log.** A spreadsheet lets you count rows by trap and article at once. A notebook is fine if you count by hand at the review.
- **Tags by hand.** Add a column for the technique name, so that you can search for it later.
- **A log for contests.** The same row works for contest problems you upsolve ([[CON-02.02]]).
- **Sharing a log.** If you study with a friend, compare trap counts, not solutions.
- **Later sweeps.** The same log carries on through all seven sweeps, and the earlier rows tell you what to expect.

### What to practise next

- **Drill 1:** write a row for the last problem you did not solve alone, with all nine columns.
- **Drill 2:** take your last ten log rows, count them by trap code, and find the code that appears most.
- **Drill 3:** set return days for a row logged today, moving any that fall on a contest day.

### Quick recap

- Record every attempt promptly. Give A rows a short tally and other rows a useful diagnosis.
- The row holds an outcome code, what you missed, a trap code, an article and return days.
- H and E rows return after 3 and 10 days. S returns on the missing-topic day or scheduled retry.
- Contest days are never return days.
- At the end of the sweep, count by outcome, trap, section and article, and write one sentence.
- A phase review reads the log four ways and ends with a single change.
