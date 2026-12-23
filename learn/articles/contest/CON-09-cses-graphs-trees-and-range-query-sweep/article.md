## The 60-second version

Forty days, days 806 to 845. First a sweep of CSES graphs, trees and range queries, then mixed practice at ratings 1700 to 1900 ([[CON-09.01]]).

- **Block 98** names 20 CSES problems over seven days, 9 of them redos, and most are from Advanced Graph Problems.
- **Block 99** rotates four kinds of day: weak spot, mixed set with tags hidden, re-solve, and virtual contest.
- **The log** drives the choice: what you missed decides what comes next.

## Use this when

**You are on Ladder days 806 to 845.**

**You want a rule for mixed practice** that stops you from choosing only comfortable problems.

**You have a list of unsolved problems** and no plan for when to return to them.

**Not this article:**
- How a sweep works in general: [[CON-06]].
- Attacking a single stuck problem: [[ADH-01]].
- Contest-day technique: [[CON-07]].

## When you're stuck on a problem like this

1. **Do you know which block and kind of day you are on?** The routine differs ([[CON-09.01]]).
2. **Did you count the unsolved list?** Without the count you cannot plan.
3. **Are tags hidden on a mixed day?** If not, hide them now.
4. **Has the time box run out?** Use the stuck ladder once, then record the outcome.
5. **Is it a redo?** Start from a blank file.
6. **Does every unfinished problem have a date?** Write one before you close the day.

## Cheat card

| Kind of day | Solve | Then |
|---|---|---|
| CSES sweep | the named problems | log outcome and trap |
| Codeforces, tags hidden | 2 problems | write guess and truth |
| Weak spot | 3 of one tag | note what was missing |
| Mixed set | 3, tags hidden | compare guess with truth |
| Re-solve | 2 old, 1 new | mark old rows |
| Virtual | full round | upsolve 1 |

**Outcome codes** (from CON-06): A independent, H after a hint, E after the editorial, S still open.

**Return days:** H and E after 3 and 10 days; S on the day you choose for it.

**Before you close the day,** write the outcome, the minutes and one line about what you missed. A row without the line cannot help you later.

### The picture behind the routine

Think of the forty days as two tests of different things. The first asks: **can you carry it out?** The second asks: **can you tell what is needed?** A learner can be strong at the first and weak at the second for a long time without noticing, because study material nearly always announces its topic. Hiding the tags is the cheapest way to find out.

### What a good log row looks like

A useful row is short and specific. It gives the day, the problem, the minutes, the outcome code, the trap code, the article to reread and the return days. The most valuable field is the single line about what was missed. Compare these two:

- "Hard graph problem, did not get it."
- "Did not notice that `k` was at most 40, so the used-edges count could be part of the state."

The first records a feeling. The second records a signal that will appear again in another problem, and rereading it on a re-solve day teaches something even if the code is forgotten.

### A weekly check

Once a week, spend ten minutes on three questions. Which trap code has the most rows? Which return days passed without the redo? Is the next weak-spot tag still the one with the most rows? Adjust the coming week from the answers, not from how the week felt.

### If you fall behind

Missed days happen. Do not add them on to the following days, which makes each day longer and worse. Keep the order of the plan, carry unfinished sweep problems to the re-solve days of block 99 with their dates, and let the mixed days shrink from three problems to two if needed. The plan has contest and review days built in; leave those alone.

### A short script for a mixed day

Open the next problem in your fixed order with tags hidden. Read the statement twice and write the largest values of `n` and of any other bound. Under them write one sentence that restates the task without the story. Then write your guess: the technique, and the single fact in the statement that points to it. Only after that, think about the details.

If nothing points anywhere, try small cases by hand for a few minutes and look for a pattern, or ask what a brute force would do and which part of it repeats work. When the box ends, use one hint. When the second period ends, read the editorial, close it, and write the solution from memory.

Finally, compare your guess with the truth and write one line. Over seven mixed days this gives you about twenty guesses, enough to see whether you miss the same kind of signal again and again: a small limit that invites bitmasks, a monotonic property that invites binary search, or a tree shape hidden inside a list of pairs.

### A short script for a virtual contest day

Choose the round before the day and do not read its problems early. Sit at the usual contest time if you can, silence other things, and run the full length. Read every problem in the first ten minutes and order them by how quickly you could finish. Write down when you started and finished each one. Afterwards, upsolve the first problem you failed, and add its line to the log before you stop for the day. Compare the time spent on the easy problems with your earlier rounds, since speed there is often the cheapest gain available, and note any submission that failed on a case you could have tested yourself.

### Practice assignment · Three small planning tasks

Do these on paper before day 806. Each has one answer, given in the fold.

#### 01 · Count the block

You have 4 unsolved problems in the three basic sections. How many CSES problems are on your list for block 98, counting the named ones?

<details class="spoiler">
<summary>Answer to 01</summary>

`20 + 4 = 24`.

</details>

#### 02 · Redos and new work

Of the named problems in block 98, how many are new rather than redos?

<details class="spoiler">
<summary>Answer to 02</summary>

`20 - 9 = 11`.

</details>

#### 03 · The size of block 99

Count the problems you will attempt on the weak-spot, mixed and re-solve days of block 99, using 3 problems on each.

<details class="spoiler">
<summary>Answer to 03</summary>

There are `4 + 7 + 4 = 15` such days, so `45` problems. The three virtual contests are extra.

</details>

### Where to return if you get stuck

- The routine for each day: [[CON-09.01]].
- Outcome codes and return days: [[CON-06.03]].
- Time boxes and upsolving: [[CON-02]].

**A last word on the log.** A sweep is only as useful as what you write down. A problem solved without a note teaches once. A problem solved with a note about the signal you missed can teach again on a re-solve day, when the memory of the code is gone and only the idea is left. Keep the line short and concrete: not "was hard", but "did not see that the queries could be answered in order of their right end". At the end of block 99, read the whole page of notes from top to bottom. The lines that repeat are your syllabus for the weeks after.

**If the block goes badly.** Some weeks most rows will end in E or S. That is information about the difficulty band, not a verdict on you. Drop the band by a hundred points for three days, rebuild the habit of finishing, then raise it again. Keep the dates on the unsolved rows, so nothing quietly disappears.
