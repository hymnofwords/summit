---
id: ADH-02.03
title: "Counters and flags"
level: L2
hard: false
prereqs: [ADH-02.02]
cues: ["counters and flags", "counter", "flag", "running maximum", "peak", "streak", "longest run", "reset a counter", "first time flag", "toggle a flag", "remember the previous value", "state in a loop", "close the last run", "count events in a log"]
---

### Remembering things while the input goes by

Many problems hand you a long list of events and ask a question whose answer depends on **what happened earlier**. How many people are in the hall now? How long was the longest run of good days? Has the alarm ever gone off? You cannot answer from the current event alone. You must carry some memory from one event to the next.

In a simulation that memory is made of very small things: whole numbers that go up and down, and yes/no switches that get turned on. We call them **counters** and **flags**. They are the simplest variables in programming and the source of a large share of wrong answers in implementation problems, because each one has three questions attached to it, and the bug is nearly always the one you did not ask.

> [!picture]
> **Everyday picture: the clicker and the door sign.** A steward at the hall door holds a hand clicker. Each person in: click. Each person out: click the other way. The number on the clicker is **how many are inside now**. A sign hangs on the door that the steward turns to *"it was full today"* the first time the hall fills up. The sign is never turned back. The clicker answers *how many*. The sign answers *whether it ever happened*.
>
> | At the door | In the program |
> |---|---|
> | the clicker's number | a **counter**: an `int` that changes by small steps |
> | pressing the clicker | `++count` or `--count` when an event happens |
> | setting the clicker back to zero | a **reset**: `count = 0` when a streak breaks |
> | the sign turned over | a **flag**: a `bool` set to `true` once |
> | the highest number seen on the clicker today | a **running maximum**: `peak = max(peak, count)` |
> | the steward's notebook of the day | the **state** of the simulation: all counters and flags together |

![A hall door with a clicker showing the number of people inside and a hanging sign that says the hall was full. The clicker is a counter, the sign is a flag.](img/clicker.svg)

### The idea in plain words

A counter or a flag answers three questions. Write the answers as comments before you write the code:

1. **What does it remember?** (*people inside now*, *length of the current run*, *has the alarm fired*.)
2. **Which events change it, and how?** (*an entry adds one, an exit takes one away, only if somebody is inside*.)
3. **When is it reset, if ever?** (*a bad reading ends the run, so the counter goes to zero*, or *never*.)

Most counters and flags in contest problems are one of six kinds. Learn the names, and a new problem will remind you of one of them.

| Kind | What it holds | Typical update |
|---|---|---|
| **Count** | how many events of a kind | `++count` |
| **Balance** | a quantity that goes up and down | `inside += 1` or `inside -= 1` |
| **Running maximum or minimum** | the best value so far | `peak = max(peak, value)` |
| **Streak** | length of the current run of something | `streak = good ? streak + 1 : 0` |
| **First-time flag** | whether something has already happened | `if (!seen) { seen = true; ... }` |
| **Mode flag** | which of two modes we are in now | `mode = !mode` when a toggle event arrives |

A streak counter is the one that causes the most trouble, because it is *reset* and *used* at different moments, which is the topic of Example 2.

### The precise version

Take a hall door with capacity 3. The log is a string of events: `E` means a person enters and `X` means a person leaves. The report wanted has five numbers: how many are inside at the end, the highest number inside at any moment, whether the hall was ever full, how many times it went from busy to empty, and how many exits were ignored because nobody was inside.

Each of these is one counter or flag, and the loop updates the ones that an event touches:

{{code: ADH-02/door.cpp region=door-log}}

Read the loop through the three questions. `inside` is a balance: an entry adds one, an exit takes one away, but **only when someone is inside**. That condition is the "ignored exit" rule of the statement and it keeps the balance from going negative. `peak` is a running maximum, and it is updated right after the balance goes up, never after it goes down (it cannot grow on an exit). `wasFull` is a flag that is set when the balance reaches the capacity and is never cleared. `emptied` counts the moments the balance falls to zero, and it is checked **inside the exit branch** because only an exit can empty the hall.

Now watch all the five numbers move together, one event at a time:

{{trace: ADH-02/door.trace.md}}

Follow the first table, which has one row per event. At step 6 the second `X` brings `inside` to zero, and `emptied` becomes 1. At step 7 another `X` arrives with nobody inside, so `ignored` becomes 1 and nothing else changes. Steps 8 to 10 fill the hall to 3, and at step 10 both `peak` and `wasFull` change in the same step. The last four steps move the balance down and up and leave `peak` and `wasFull` where they were. A trace like this is a good habit: print the state after every event for a small log, and compare it with what you worked out by hand.

### Example 1 · The invariants of a door log

When a program keeps several counters, some facts must stay true after every event. Writing them down finds bugs and gives you asserts for free. For the door:

- `0 <= inside`, always (the ignored exits are what guarantee it);
- `inside <= peak`, always (the peak is the maximum of all past values of `inside`);
- `wasFull` is `true` only if `peak >= capacity`;
- `emptied + ignored <= number of X events`, since each of these comes from an exit.

Put the first two into the loop as `assert`s during testing ([[CON-03.05]]). If a later change to the program breaks one, the failure points at the event that did it. These statements are small *invariants*, the same idea as in [[MTH-02.07]].

The invariants also tell you what *not* to do. A programmer who writes `--inside` without checking for zero gets `inside = -1`, then an entry brings it to 0, and every number afterwards is one too low. The assert on `0 <= inside` fails at the first bad exit and shows it.

### Example 2 · Longest run, and the run that never closed

A run is a stretch of equal letters. For `aabbbc`, the runs are `aa`, `bbb`, `c`: three runs, and the longest has length 3. Two counters give the answer: the **length of the current run** and the **longest so far**.

There are two ways to organise the update. In the first, you extend the current run when the letter equals the previous one, start a new run otherwise, and **update the maximum at every step**:

{{code: ADH-02/door.cpp region=runs}}

In the second, tempting way, you update the maximum only when a run *ends*, that is, when you see a letter that differs from the previous one. It looks right, and it fails whenever the **last** run is the longest, because no letter after it exists to close it. The second table of the trace above compares the two versions on five strings. The columns on the right are the version that forgets the last run.

The forgetful version gets `aabbbc` right (the longest run sits in the middle) and gets `aabbbb` wrong: it reports 2 where the answer is 4. For `zzzzz` it reports 0, because the only run never closes. The lesson is general: **if you update something when a run ends, you need one more update after the loop**, or you should update at every step so that no run is special. The count of runs needs the same care. Counting the *starts* of runs, as the first version does, avoids the problem.

### Example 3 · A flag that goes back and forth

Some state is not a number. It is a mode, and some events switch it. Suppose a text contains quotation marks, and you must count the digits that are **not** inside quotes. The state is one `bool`, *am I inside quotes right now*, and each quote mark flips it:

{{code: ADH-02/snippets.cpp region=quote-flag}}

For `a1 "b22" c3` the digits are `1`, `2`, `2` and `3`. The two inside the quotes are skipped, so the answer is 2. For `"12"` the answer is 0. The order of the two tests matters: a quote character itself is not a digit, and the flag must be toggled before the next character is looked at, which the `if / else if` guarantees.

The general pattern is a small **state machine**: a flag (or a small number) says what mode you are in, and each character or event either changes the mode or does the work that the mode allows. The same shape handles *"ignore everything after the word STOP"*, *"count only lines between BEGIN and END"* and *"is the lamp on or off"*. And the *locked account* example below has the same skeleton with a counter and a flag at once:

{{code: ADH-02/snippets.cpp region=rule-flags}}

The account counts wrong passwords **in a row**: a right password resets the counter, a wrong one adds one. After enough failures in a row the flag `locked` is set, and from then on every attempt is ignored. Note the early `return` for a locked account: without it, a later correct password would reset the counter and, in a variant of the statement, could unlock the account. A flag that must stay set should be checked first.

> [!why]
> **Why small state is enough.** A long log has millions of events, and you do not need to remember them. For each question the statement asks, you need only a handful of values that summarise the past *for that question*: a count, a balance, a best value, a run length. The art is to choose the summary so that the next event, together with the summary, determines the next summary. That is exactly what a counter update is. If you cannot write the update without looking back at old events, the summary is missing something, and you need another counter or flag, or a different approach such as storing the events.

### What it costs

A counter or a flag costs one variable and one update per event, so a pass over the input with ten of them is still *O(n)* with a small constant. The cost is in **thinking**, not time: each variable has three answers to write down, and each pair of variables may have a relationship (an invariant) to keep.

The main risk is the **type**. A counter of events over 2·10⁵ log lines fits in `int`. A counter that sums prices or lengths may not, and a streak length is at most `n`. Choose the type from the constraints before writing the loop ([[LNG-04.03]]).

### Where the picture breaks

The clicker and the sign are a fine start, and a program differs in four ways:

- **A clicker has one number.** A program has many counters that depend on each other. The relationships between them (peak is at least inside) are as important as each one alone.
- **A steward resets the clicker by hand, once a day.** In code, every counter has an exact rule for when it resets, and forgetting it between test cases is a real bug ([[LNG-03.03]]).
- **The sign is turned once, by hand.** A flag in a program can be set at the wrong moment: inside the wrong branch, or before the check that should guard it.
- **The steward sees the whole hall.** A program sees one event at a time, and the order of the updates inside one event step matters (peak after the entry, never before it).

### Common mistakes

> [!watch]
> **Forgetting to reset.** Symptom: the second test case, or the second streak, starts with the old value. Cause: the counter is declared outside the loop and never reset. Fix: reset at the start of each test case and at each streak break, and write the reset in the same place as the rule that causes it.

> [!watch]
> **Not closing the last run.** Symptom: correct on the samples, wrong when the best run is at the end. Cause: the maximum is updated only when a run ends. Fix: update at every step, or update once more after the loop.

> [!watch]
> **Updating in the wrong order.** Symptom: the peak is one too low or one too high. Cause: `peak = max(peak, inside)` placed before the balance changes, so it sees the old value. Fix: update the balance first, then the maximum.

> [!watch]
> **A counter that goes below zero.** Symptom: a negative count, then every later answer is off. Cause: an exit with nobody inside was not guarded. Fix: write the guard the statement describes, and assert that the counter stays non-negative.

> [!watch]
> **A flag set too early or too late.** Symptom: `wasFull` is true for a hall that never reached the capacity, or false for one that did. Cause: `==` against the wrong value, or the check outside the branch that causes the change. Fix: put the flag update next to the counter update it depends on.

> [!watch]
> **One variable for two jobs.** Symptom: a variable is used as the current run in one place and as the best run in another. Cause: saving a name. Fix: one variable, one meaning, with a comment that says which.

> [!watch] **Starting a maximum with 0.** Symptom: the answer is 0 for a list in which all values are negative. Cause: `best = 0` pretends that a value 0 was seen. For `−4, −2, −9` it stays 0 instead of becoming −2. Fix: start with the first element, or with the smallest value of the type.


### Check yourself

1. **Q1:** What are the three questions to ask about every counter or flag?

<details class="answer">
<summary>Show answer</summary>

Ask what the variable remembers, which events update it and when it resets. For a current run length, it remembers the consecutive successes ending here. A success adds one and a failure resets it to zero. The best length seen so far survives that reset.

</details>

2. **Q2:** For `bbbaa`, what does the "update only when a run ends" method report as the longest run?

<details class="answer">
<summary>Show answer</summary>

It reports 3. The run `bbb` is closed by the first `a`, and the final run `aa` is never closed, so it is never compared. Here the answer happens to be right, but for `aabbb` it would report 2 and the true answer is 3.

</details>

3. **Q3:** In the door log, why is `emptied` updated inside the exit branch?

<details class="answer">
<summary>Show answer</summary>

Only an exit can make the hall empty. Checking in the entry branch would never see a transition to zero, and checking outside the branches would count the same empty moment again at every later event.

</details>

4. **Q4:** What is the invariant that connects `peak` and `inside`?

<details class="answer">
<summary>Show answer</summary>

`inside <= peak` at all times, because `peak` is the maximum of every past value of `inside`.

</details>

5. **Q5:** A flag is toggled by each quote mark. For the text `"a" b "c"`, what is the flag when the character `b` is read?

<details class="answer">
<summary>Show answer</summary>

`false`. The first quote sets it to true, the second sets it back to false, so `b` is outside quotes.

</details>

6. **Q6:** You need the second largest of the distinct values in one pass. Which two variables do you keep, and what do you do when a new largest value arrives?

<details class="answer">
<summary>Answer</summary>

Keep `first` and `second`. When `x > first`, set `second = first` before `first = x`. Otherwise, if `x < first` and `x > second`, set `second = x`. In the other order the old largest value would be lost.

</details>

### Variants and extensions

- **Two counters that must match.** Brackets, begin and end markers: the balance must never go negative and must end at zero.
- **Counters per category.** When the categories are letters or small numbers, use an array of counters indexed by the category ([[LNG-10.04]]).
- **Previous-value memory.** Some rules compare each element to the one before it. Keep `prev` and update it at the end of the iteration.
- **Streaks with a threshold.** *First time the streak reaches k*: a counter and a "first" variable that is set only once.
- **Counters that need big types.** Sums of 2·10⁵ values up to 10⁹ need `long long`.
- **Replacing flags with state numbers.** When there are three or four modes, use an `int` or an `enum` instead of several `bool`s that must be kept consistent ([[ADH-02.04]]).

### What to practise next

- **Drill 1:** write the door-log program for a new rule, *an entry when the hall is full is refused and counted*, and update the invariants.
- **Drill 2:** compute the longest run of `1` in a binary string, then the longest run of equal letters, using the update-at-every-step pattern.
- **Drill 3:** for a list of numbers, count the number of times the running maximum changes, and print the state after each element for a short list.

### Quick recap

- A counter remembers a number, a flag remembers a fact. Both are state carried from event to event.
- Ask of each: what does it hold, what changes it, when does it reset.
- Update a running maximum right after the value changes.
- Update streak results at every step, or once more after the loop, so the last run counts.
- Guard counters that must not go negative, and assert the invariants while testing.
- Keep one meaning per variable, and print the state per event on a small log.
