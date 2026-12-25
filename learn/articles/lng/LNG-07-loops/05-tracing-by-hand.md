---
id: LNG-07.05
title: "Tracing by hand"
level: L1
hard: false
prereqs: [LNG-07.04]
cues: ["dry run","trace by hand","first wrong row","longest streak","earliest tie","update order"]
---

> [!story] The right length and the wrong winner
> A club gives a prize for the longest stretch of days with at least five points every day. If two stretches are equally long, the earlier one wins. Your program prints length two, starting on day four. The judge expects length two, starting on day one. Which line would you change?

It is tempting to change the final arithmetic. Maybe the days start at zero. Maybe you should subtract one somewhere. Before editing anything, find out when the program first stopped telling the truth. The final print might be reporting a mistake made several trips earlier.

A **hand trace** is a record of what the program does, one operation or one trip at a time. A useful trace also says what you expected. Those two records let you identify the first disagreement. That is usually a much smaller problem than explaining the final output.

### Write the contract before drawing the table

The first input line contains the number of days `n` and a target score. The next `n` integers are daily scores in order. A day qualifies when its score is **at least** the target. A stretch must use consecutive days. A missed day ends a stretch even if the next day is excellent.

Print the longest qualifying length followed by the earliest starting day of a stretch with that length. Day numbers begin at one. If no day qualifies, print `0 0`. The empty record has no starting day. These last two decisions matter as much as the main rule.

Use seven scores for our first test. Read them aloud as five, six, three, five, eight, two, five. For a target of five, the first two pass. Day three fails. Days four and five pass, day six fails and day seven passes.

![Seven scores form passing stretches of two, two and one. The first stretch wins the tie.](img/streak.svg)

You can solve this example without thinking about C++. That gives you an independent answer. The two longest stretches are days one through two and days four through five. Their lengths tie. The first one wins. Write `2 1` on paper and leave it visible.

### Decide what survives between trips

> [!picture] Chalk marks and a record board
> Put one chalk mark on a small slate for each successful day in a row. Wipe the slate on a failure. Keep a separate record board for the best result ever seen.
>
> | On the wall | In the program |
> |---|---|
> | Today's calendar square | `day` |
> | Marks still on the slate | `run` |
> | Largest number of marks ever held | `best` |
> | First day of that record | `start` |
> | Equal record | Leave the board alone |

**Where the picture breaks.** A person might remember which dates the chalk marks represent. A program holding only their count must reconstruct the starting date. It can do that because the marks represent consecutive days ending today. If absences were allowed, a count alone would no longer tell you where the stretch began.

The numbers `run` and `best` answer different questions. Ask first, “How long is the qualifying stretch ending exactly here?” Then ask, “What is the longest stretch anywhere up to here?” On a failing day the first answer becomes zero. The second one cannot get smaller. Confusing the two questions causes a large fraction of streak bugs.

### Example 1 · Make a trace before looking at the solution

Draw seven columns. Use the day, the incoming score, the run before this score, the run after it, the best length, the saved start and a second possible start. That last column will record what happens when an equal stretch is allowed to replace the winner.

Before day one write a small note above the table. The current run, record length and saved start all begin at zero. This note is the answer for an empty input. It also gives the first row its old values.

For each row, copy the previous new run into the old run column. Read exactly one score. On success add one to the old run. On failure write zero. Compare the **new** run with the previous record. If the new run is longer, replace the record and calculate its starting day. Otherwise carry the old record forward.

> [!pause] Stop at day four
> On day four the score reaches five. The new run has length one. Which day started the current run? Which day started the best run? Keep those answers separate before revealing the next row.

The current run starts at four. The saved best still starts at one. Here is the complete trace, including the result of a deliberately wrong tie rule in the last column.

{{trace: LNG-07/streak.trace.md}}

Compare the last two columns from the top. They agree for four rows. On day five both programs see a run of two. The correct version keeps the earlier start. The other version replaces it with four. Both length columns would still say two. A debugging print that shows only the length would never expose this bug.

### Locate the first wrong decision

Focus on a single row. Just before day five the old run is one. The previous record is length two starting on day one. The score is eight, so the new run is two. Which question should the comparison ask?

- “Does this day qualify?” Equality **does** count. Use `score >= target`.
- “Has this stretch beaten the saved record?” Equality **does not** count. Use `run > best`.

Those two comparisons are adjacent in the program. They differ by one character because the words in the contract differ. The first says “at least.” The second says “earliest among the longest.” A later equal stretch cannot improve that answer.

Try shrinking the test. The trailing two days occur after the first disagreement, so remove them. Then replace both two-day runs with one-day runs. The scores 5, 0, 5 at target five still expose the tie. The correct result is `1 1`. The wrong comparison gives `1 3`. This three-day example is easy to keep as a permanent regression test, a test that guards against the same bug returning.

There is an even shorter failure of that particular wrong program. With one failing day it compares zero against zero, accepts the tie and records a start of two. That day is beyond the entire input. This exposes a second consequence of the bug. Keep both small tests because they explain different parts of the contract.

### Example 2 · Recover the start without storing scores

Suppose today is day 8 and the new run has length 3. Write the days backward. Day 8 is already the first of the three days you count. Two steps back reach day 6. Subtracting three would reach day 5 and include an extra day.

For a positive length, the formula is `day - run + 1`. Read it as “back up by one fewer than the length.” A run of one starts today. A run covering the first eight days starts at one. These two checks catch the missing plus one.

```pseudo
begin with run, best and start equal to zero
for each day in order
    read this score
    if it meets the target, extend the current run
    otherwise reset the current run to zero
    if the current run is strictly longer than the record
        save its length
        save its starting day
report the saved length and starting day
```

```input
7 5
5 6 3 5 8 2 5
```

```output
2 1
```

{{code: LNG-07/streak.teach.cpp}}

The first two integers set the loop limit and the success condition. Initialize the three saved values before entering. Use a one-based day because the statement wants a day number. Each trip reads the score first. The two branches either extend a qualifying suffix or remove it. A suffix here means a stretch ending at the most recent day.

Only after updating `run` do we compare it with the record. Both record fields change in the same pair of braces. This prevents a length from one stretch being paired with a starting date from another. The final print happens after the entire loop. There is no special last-day branch. A new record is saved as soon as it exists.

### Why checking only the current run is enough

> [!why] Ask which answers became possible today
> A stretch that ends before today already had its chance to set the record. Every genuinely new stretch includes today and ends today. Among those stretches the current run is the longest.

Before processing any day, the best and current lengths are both zero. Assume the report is correct through yesterday. If today fails, there is no positive qualifying stretch ending today. The current run becomes zero and yesterday's record remains valid.

If today passes, yesterday's longest qualifying suffix can be extended by one. A longer suffix today would imply a longer suffix yesterday after removing today. That contradicts our starting assumption. The new run is therefore exactly the longest stretch ending today.

Every possible winner is either yesterday's winner or a stretch ending today. We already know the best of each group. If today wins by length, save it. If lengths tie at a positive value, the older stretch ends earlier and therefore starts earlier. Keeping it satisfies the tie rule. If both are zero, leaving the start at zero preserves the empty result.

The sample demonstrates all three decisions. Day two improves the record. Day three ends a run without losing the record. Day five ties it without replacing it. After day seven there are no more candidates. The saved pair is the required answer.

### Cost and an independent way to think

Let `0 <= n <= 200000` and let scores and target lie from zero through one billion. Every day is visited once. There are a fixed number of comparisons and assignments per day. Time is `O(n + 1)` and extra storage is `O(1)`. All three saved values are between zero and `n`. Ordinary signed 32-bit integers suffice.

{{code: LNG-07/streak.contest.cpp}}

The second program remembers the most recent failed day. Imagine a failure just before the first day, at position zero. If the latest failure was on day three, the qualifying days through day five are four and five. Their count is `5 - 3`. If today fails, setting `lastMiss` to today makes the difference zero.

This gives two different representations of the same state. One counts upward from zero. The other subtracts a remembered boundary. Try both on paper and check `run == day - lastMiss` after each trip. That equation lets you compare intermediate results even when the two programs use different variable names.

### What to write when your own program fails

Make a column for each input read, each branch whose choice matters and each value carried into the next trip. Put a vertical line between old and new values if several updates depend on one another. If a variable changes twice on the same trip, temporarily give those assignments separate rows. Trace the actual code in its actual order.

Use a dash for an instruction that never ran. Zero is a real value. Writing a zero for a skipped assignment invents a change to the program. If the loop has a condition that reads input, record whether the read succeeded. For a normal counting loop add a final note for the failed condition. No score is read on day `n + 1`.

For a larger input, isolate the first place where a promise fails. Temporarily print the relevant variables to `cerr` in a local run. That stream is useful for diagnostics. Remove those prints before submission. Shrink the input while keeping the failure. Do not change two lines at once until you know which line broke the promise.

### Six traps in a trace

> [!watch] Check the record too early
> There is one day, and it passes. The answer should be `1 1`, but the program prints `0 0`. It compared the run with the record **before** it made the run longer, so it saw 0. In the last day of a stretch, one day is always missing. First extend the run, then compare.

> [!watch] Forget to reset
> The days are success, failure, success. The longest stretch is 1, but the program reports 2. It counted the successful days, because nothing set the run back at the failure. "Consecutive" means that a missed day starts a new stretch. On each failure write `run = 0;`.

> [!watch] Erase the record on a miss
> A success is followed by a failure. The best length is 1, but the program prints 0. At the failure it cleared `run` and `best` together. The slate is wiped, but the record board must stay. Reset only the current run, and change `best` only when a longer run appears.

> [!watch] Save only when a run ends
> Two passing days at the end may have no later failure to trigger a save. Updating at each improvement handles the final run automatically.

> [!watch] Treat equality the same everywhere
> A score exactly equal to the target passes. A length equal to the record loses the tie. Annotate each comparison with the question it answers.

> [!watch] Confuse day and length
> The only success is on day 6. The run has length 1, so it starts on day `6 − 1 + 1 = 6`. Without the `+ 1`, the program reports day 5, a day that failed. The day itself belongs to the run. Test the formula `start = day - run + 1` with a run of one day.

> [!watch] Write down what the line should do
> You expect the length to grow, so you write 3, although the code has just reset it. The table then agrees with your hopes and hides the error. Cover your notes, read one line of code, and write only what **it** does.

### Check yourself

**1. At target 3, what do scores 2, 3, 3, 1, 3 produce?**

<details class="answer">
<summary>Locate both stretches</summary>

The stretch on days two and three wins. The final day starts a shorter stretch. Print `2 2`.

</details>

**2. Can the best length fall when the current run resets?**

<details class="answer">
<summary>Consider yesterday's winner</summary>

No. Every old stretch still exists in the longer input. A new day can only preserve or improve the best length.

</details>

**3. If the target is zero and all scores are nonnegative, what should the answer be?**

<details class="answer">
<summary>Include the empty case</summary>

The test includes equality, so even a score of zero qualifies. For `n > 0`, every day belongs to one continuous stretch starting on day 1. Print `n 1`. For `n = 0` there is no starting day, so print `0 0`.

</details>

**4. How would you select the latest start instead?**

<details class="answer">
<summary>Keep the empty case valid</summary>

Replace the record when `run > 0 && run >= best`. A positive tie now moves the start to the later stretch. The positive guard prevents recording an empty run.

</details>

**5. Why is one row per day sometimes insufficient?**

<details class="answer">
<summary>Look inside a trip</summary>

If a later assignment reads a value that an earlier assignment already changed, a final snapshot hides the dependency. Split the row at the assignments and mark which version each expression reads.

</details>

**6. At target 5, the scores are 5, 4, 5, 5. What is the longest stretch, and on which day does it start?**

<details class="answer">
<summary>Answer</summary>

Two days, starting on day 3. The first success is followed by a miss, so it counts only as a stretch of one.

</details>

### Your blank-page challenge

Close the solutions. Draw the smallest table that distinguishes a total count from a consecutive run and an earlier winner from a later tie. Explain each column to someone who cannot see the code. Then implement the program twice, once using a run length and once using the last missed day. If both versions pass your table, add an empty input and a record that ends on the final day. You have now used a hand trace to design, explain and test a loop.

### Now write a program · five coding problems

**Start with Back row first.** There are eight rows of seats. Release the last three rows, starting from the back. Your program should read `8 3` and print `8 7 6`. Now make it work for any permitted pair of numbers, including a request to release zero rows.

The complete assignment follows the cheat card below. Each task has a statement, input limits, a required output and extra cases. The five linked judge problems in the Practice Ladder are separate.

> [!pause] Try it in your editor
> Open `learn/work/LNG-07/Practice/01.cpp` in the Summit project. Write your code inside `main` and save. Open a terminal in the Practice folder and run `node check.mjs 01`. The checker runs your own program and shows the first difference between expected and actual output. You need Node.js and a C++20 compiler named `g++`.
