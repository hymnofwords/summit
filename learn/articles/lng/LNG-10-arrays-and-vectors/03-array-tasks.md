---
id: LNG-10.03
title: Everyday jobs on an array
level: L1
hard: false
prereqs: [LNG-10.02]
cues: ["sum of the array", "maximum and its position", "count how many", "first position where", "is the array sorted", "longest streak", "reverse the array"]
---
> [!story]
> A step-counter app has stored your daily step counts for the last month. The summary screen wants six things: the total, your best day and which day it was, your worst day, how many days you reached 10,000 steps, the first day you reached it, and your longest streak of goal days. It also lists the days newest first.
>
> Each of these feels like a different problem. They are not. Every one of them is answered by walking along the array once, from index 0 to index n − 1, while keeping a few notes up to date. Once you see the pattern, you can write any of them in under a minute, and you can prove each one is right.
>
> These "walk once and keep notes" loops are the bread and butter of easy contest problems. Codeforces problems rated 800 are full of them, and harder problems use them as building blocks.

### The picture: a clipboard carried along the lockers

> [!picture] A clipboard carried along the lockers
> Go back to the row of lockers from [[LNG-10.01]]. You walk along the row once, from locker 0 to the last one, holding a clipboard. On the clipboard you keep a few lines, such as "total so far" and "biggest value so far, seen at locker …". At each locker you open the door, look at the value, and update the lines that change. When you reach the end of the row, the clipboard holds the answers.
>
> | In the story | In the code |
> |---|---|
> | Walking past locker i | One round of the loop, with index i |
> | The clipboard | A few variables: `total`, `best`, `bestDay`, `goalDays` |
> | What you write before the first locker | The starting values, set before the loop |
> | The rule "every line describes the lockers already passed" | The loop invariant |
> | Updating a line after looking inside locker i | The `if` and `+=` statements in the loop body |
> | Reading the clipboard at the far end | Using the variables after the loop |
>
> Where the picture breaks is discussed near the end of this section.

The rule in the third-to-last row is the important one. It has a name, the **loop invariant**: a sentence that is true before the loop starts and stays true after every round. If you can state it, the code almost writes itself, and the proof that the code is right is three short steps.

### The idea in plain words

Most questions about a whole array can be answered in one pass. Decide what you need to remember about the part you have already seen. Set it up before the first element. At each element, update it so that it now describes one more element. After the last element, it describes the whole array, which is your answer.

### A tiny example by hand

Here are 8 days of steps, with a goal of 10,000. The table was printed by a program that runs the walk and shows the clipboard after each day.

{{trace: LNG-10/tasks.trace.md}}

Read a few rows slowly:
- **Day 0** (6,200 steps). The total becomes 6,200. The best so far is 6,200 on day 0, because it is the only day seen. The goal is not reached, so the count stays 0, the first goal day is still −1 ("none yet"), and the run is 0.
- **Day 1** (11,400). It beats the best, so the best becomes 11,400 on day 1. It reaches the goal: the count becomes 1, the first goal day becomes 1, and a run of length 1 starts.
- **Day 2** (9,800). Below the goal, so the current run drops to 0. The longest run stays 1: it remembers the past.
- **Day 4** (12,100). It ties the best, but does not beat it, so the best day stays 3. The run grows to 2, the longest so far.
- **Day 7** (13,000). A new best on day 7. The run is 2 again, which ties the longest, so the longest stays 2.

The final answers: total 79,400; best 13,000 on day 7; 5 goal days; first goal day 1; longest streak 2 days.

> [!pause] Quick check
> Suppose day 4 had 12,200 steps instead of 12,100. Which clipboard lines change after day 4?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The total becomes 51,700 instead of 51,600, and the best becomes 12,200 on day 4, because 12,200 is strictly bigger than 12,100. The goal count, the first goal day and the runs do not change, because day 4 still reaches the goal.
>
> </details>

![A walk along the lockers with total, best value and goal days on the clipboard](img/clipboard.svg)

### The precise version: seven patterns

In every pattern below, a is the array, n is its size (n ≥ 1), and "the part seen" means a[0], …, a[i − 1] at the start of round i.

**1. Total.** Invariant: `total` is the sum of the part seen.

```pseudo
total ← 0
for i from 0 to n − 1
    total ← total + a[i]
```

Start at 0, because the sum of no elements is 0. Use `long long` when n × (largest value) can exceed about 2·10^9.

**2. Largest value and where it is.** Invariant: `best` is the largest value in the part seen, and `bestDay` is the first index where it occurs.

```pseudo
best ← a[0]; bestDay ← 0
for i from 1 to n − 1
    if a[i] > best
        best ← a[i]; bestDay ← i
```

Start from a real element, a[0], never from a made-up number such as 0. The strict `>` keeps the earliest index when values tie. Use `>=` if the problem wants the last index. The smallest value works the same way with `<`.

**3. Count.** Invariant: `count` is the number of elements in the part seen that pass the test.

```pseudo
count ← 0
for i from 0 to n − 1
    if a[i] passes the test
        count ← count + 1
```

**4. First position (searching).** Invariant: `first` is −1 if no element of the part seen passes the test, otherwise the smallest such index.

```pseudo
first ← −1
for i from 0 to n − 1
    if a[i] passes the test and first = −1
        first ← i
```

You can also stop the loop at the first success with `break`. The answer is the same and the loop may finish sooner. The value −1 works as "not found" because it can never be a real index.

**5. "Does every element …?" and "Is there any element …?"** To check that the values never go down, compare each element with the one before it. Invariant: `neverDown` is true exactly when no pair of neighbours in the part seen goes down.

```pseudo
neverDown ← true
for i from 1 to n − 1
    if a[i] < a[i − 1]
        neverDown ← false; stop
```

The loop starts at 1, because element 0 has no element before it. One counterexample is enough to answer "no", so you may stop at once. "Is there any …?" is the mirror image: start with false and switch to true at the first example.

**6. Longest run.** Invariant: `run` is the length of the run of passing elements that ends at the last element seen, and `longest` is the longest run anywhere in the part seen.

```pseudo
run ← 0; longest ← 0
for i from 0 to n − 1
    if a[i] passes the test then run ← run + 1 else run ← 0
    longest ← max(longest, run)
```

**7. Reverse in place.** Swap the first element with the last, the second with the second-to-last, and so on, until the two meet in the middle.

```pseudo
for i from 0 to n / 2 − 1 (integer division)
    j ← n − 1 − i
    swap a[i] and a[j]
```

For n = 8 the pairs are (0, 7), (1, 6), (2, 5) and (3, 4): four swaps. For n = 7 the pairs are (0, 6), (1, 5) and (2, 4), and the middle element, index 3, stays where it is.

**Streaming versus storing.** Patterns 1 to 6 only ever look at the current element and the one before it. You could answer them while reading the input, without storing the array at all. That is called **streaming**, and it uses O(1) memory. Pattern 7 needs the whole array, because the first value you print is the last one read. The "warmer than the average" example in [[LNG-10.01]] also needs storage, because the average is known only at the end. A good habit: ask "can I decide about this element now, or only later?" If later, store.

### Why these loops are correct

**The reason in one breath:** each loop keeps a sentence true about the elements already seen; the sentence is true before the first element, each round keeps it true for one more element, and at the end "the elements seen" means all of them.

**The full proof, for the largest value.** Claim: after the loop, `best` is the largest element of a and `bestDay` is the first index where it occurs.
1. **Before the loop** (the start). The part seen is a[0] alone. `best = a[0]` and `bestDay = 0` describe it correctly. (The code above starts the loop at 1. The teaching program starts at 0, which also works: comparing a[0] with itself changes nothing, because the test is strict.)
2. **One round keeps it true** (the step). Suppose the sentence holds for a[0..i − 1]. Look at a[i].
   - If a[i] > best, then a[i] is bigger than everything seen, so it is the new largest. It is also the first place this value appears, because every earlier value was at most `best`, which is smaller. The code sets both lines to a[i] and i.
   - If a[i] ≤ best, the largest value of a[0..i] is still `best`, and its first occurrence is still `bestDay`, because it appeared earlier. The code changes nothing.
   Either way the sentence now holds for a[0..i].
3. **At the end.** The loop has run for i = n − 1, so the sentence holds for a[0..n − 1], the whole array.

This start-step-end shape is the same for every pattern. For the longest run, the step uses one fact: the run of passing elements that ends at element i is one longer than the run ending at i − 1 if a[i] passes, and is 0 if a[i] fails. Every run ending at i must include a[i], so a failing a[i] ends every run.

**Check on the tiny example.** At day 4 the sentence says "the longest run among days 0 to 4 is 2". Days 3 and 4 are both goal days, and days 1 to 4 contain no longer run, because day 2 failed. True.

**The proof for reverse.** Each round swaps a[i] with a[n − 1 − i]. Every index below n / 2 is paired with exactly one index above the middle, and no index is swapped twice, because i only runs over the first half. After the swap, position i holds what used to be at position n − 1 − i, which is exactly what reversing requires. For odd n, the middle index n / 2 is its own partner, and leaving it alone is correct.

### What it costs

Every pattern visits each element once and does a constant amount of work there, so each costs **O(n)** time. With n = 2·10^5, that is about 2·10^5 simple steps, far below the roughly 10^8 steps a judge allows in one second. You can run all seven patterns, one after another, and still use a tiny fraction of the time.

Memory: the patterns themselves need O(1) extra memory, a few variables. Storing the array costs n elements: 2·10^5 `long long`s take 1.6 MB.

The only real cost danger is the size of the numbers. A total of n values can be n times larger than the largest value, so the total almost always needs `long long`.

### The code

**Teaching version.** The program reads n daily step counts and a goal, then runs every pattern. The single walk that keeps six clipboard lines looks like this:

{{code: LNG-10/tasks.teach.cpp region=scan}}

- Every variable is created right before the loop, with a comment stating its invariant.
- `best` and `worst` start from `steps[0]`, a real value. Starting `best` at 0 would give the wrong answer when every value is negative.
- `firstGoalDay == -1` inside the `if` makes sure only the first success is recorded. Later goal days still increase `goalDays`.

The check for "never goes down" starts at index 1 and stops at the first counterexample:

{{code: LNG-10/tasks.teach.cpp region=sorted}}

The longest run updates `longestRun` on every day, not only when a run breaks. That matters when the longest run is at the very end of the array:

{{code: LNG-10/tasks.teach.cpp region=streak}}

Reversal swaps pairs from the outside in, using a temporary variable to hold one value during the swap:

{{code: LNG-10/tasks.teach.cpp region=reverse}}

**Contest version.** The standard library has a ready-made function for most patterns. They all take a range of the vector, written `a.begin(), a.end()` (the range idea is explained in [[LNG-10.07]]).

{{code: LNG-10/tasks.contest.cpp region=snippet}}

- `accumulate(a.begin(), a.end(), 0LL)` adds everything, starting from `0LL`, which is 0 as a `long long`. The type of the starting value decides the type of the sum. Writing plain `0` would add in `int` and overflow.
- `max_element` returns the position of the first largest element. Subtracting `a.begin()` turns that position into an index.
- `count_if` and `find_if` take a test. `[&](ll x) { return x >= g; }` is a **lambda**: a tiny unnamed function written right where it is needed. This one answers "is x at least g?". The `[&]` at the front lets it see the variable g.
- `find_if` returns the end position when nothing passes, so `first == n` means "not found", which the next line turns into −1.
- `is_sorted` answers "never goes down".
- The longest run has no library function, so it stays a two-line loop.

Both versions were checked against a deliberately slow program on 1,500 random inputs and 9 hand-made edge cases. The slow program finds the largest value by comparing every pair, and the longest run by trying every start and end day. The edge cases include n = 1, all-negative arrays, ties for the maximum, sorted and reverse-sorted arrays, and values of 10^9.

### A bigger example: the longest streak, from slow to fast

**The task.** Given n daily step counts and a goal g, find the longest number of consecutive days on which the count was at least g.

**First idea: try every streak.** A streak is a block of days from some start s to some end e. For every pair (s, e), check whether all days from s to e reach the goal, and remember the longest that passes. There are about n² / 2 pairs, and checking one pair costs up to n steps, so this is about n³ / 2 steps. For n = 1,000 that is 5·10^8 steps: several seconds, too slow. For n = 2·10^5 it is hopeless.

**Second idea: grow from each start.** For each start s, walk forward while the days reach the goal, and stop at the first failure. This is about n² / 2 steps at worst: 2·10^10 for n = 2·10^5. Still far too slow.

**The key observation.** Look at the run that ends exactly at day i. If day i fails, that run has length 0. If day i passes, it is the run ending at day i − 1 with one more day on the end. So you never need to look further back than the previous day. One number, the current run, carries all the history you need.

Try goal 5 on `[5, 8, 2, 7, 5, 9, 1]`. The runs ending today have lengths `1, 2, 0, 1, 2, 3, 0`. The best lengths so far are `1, 2, 2, 2, 2, 3, 3`. The final 1 exposes a common bug. Returning the current length gives 0 even though days 4 through 6 qualify.

**The fast method.** Walk once. Keep `run`, the length of the run ending at the current day, and `longest`. That is pattern 6, and it costs O(n). For n = 2·10^5, that is 2·10^5 steps instead of 2·10^10.

**Trace on the 8 days** (goal 10,000): the passing days are 1, 3, 4, 6 and 7. The run goes 0, 1, 0, 1, 2, 0, 1, 2, and the longest is 2, matching the table above. Two streaks tie at length 2: days 3–4 and days 6–7.

**The trap.** Many people update `longest` only when a run breaks, inside the `else`. On these 8 days that still works, by luck. But for the input "2 days: 0, 1 with goal 1", the run of length 1 ends at the last day, the `else` never runs after it, and the answer comes out as 0. That exact case is in the edge-case file.

### Where the picture breaks

- **The clipboard has no fixed size.** A real clipboard fills up. The invariant method works as long as the notes are a fixed number of variables. If you find yourself wanting a note for every locker, you are really building a second array. That is fine, and it is exactly what the frequency arrays in [[LNG-10.04]] do.
- **In the corridor you can only look at the current locker.** With an array, you may open any locker at any time, including earlier ones, as pattern 5 does with a[i − 1]. The clipboard picture describes streaming. Arrays allow more.
- **A person updates the clipboard in any order.** In code, the order of updates inside one round can matter. For the longest run, `run` must be updated before `longest` reads it.

### Mistakes and misconceptions

> [!watch] Starting the maximum at 0
> `long long best = 0;` gives the wrong answer when every value is negative. Smallest breaking input: n = 1 and a = {−5}, which prints 0. Start from `a[0]`, or from the smallest possible value of the type.

> [!watch] The wrong tie rule
> `if (a[i] >= best)` moves `bestDay` to the last occurrence of the maximum, not the first. Smallest breaking input: a = {3, 3}, which gives index 1 instead of 0. Decide which index the problem wants and choose `>` or `>=` on purpose.

> [!watch] Giving up too early when searching
> `for (...) { if (a[i] == x) return i; else return -1; }` returns −1 after looking at a[0] only. Smallest breaking input: a = {1, 5} and x = 5. Return −1 only after the loop has finished.

> [!watch] Reversing twice
> Running the swap loop for i from 0 to n − 1 swaps every pair twice, which puts the array back as it was. Smallest breaking input: a = {1, 2}, which stays {1, 2}. Run i only to n / 2 − 1.

> [!watch] Comparing with the next element and running off the end
> `for (int i = 0; i < n; i++) if (a[i] > a[i + 1]) …` reads a[n] in the last round. Smallest breaking input: n = 1. Either compare with the previous element and start at 1, or stop at n − 2.

> [!watch] Updating the longest run only when a run breaks
> A run that lasts until the final day is never compared. Smallest breaking input: two days {0, 1} with goal 1: the answer 1 comes out as 0. Update `longest` in every round.

> [!watch] accumulate with an int starting value
> `accumulate(a.begin(), a.end(), 0)` adds in `int`, even when a holds `long long` values, because the starting value decides the type. Smallest breaking input: three values of 10^9. Write `0LL`.

### Check yourself

**1. Predict the output.**
For a = {4, 9, 9, 2}, the teaching program's "largest value and first index" line. What does it print?

<details class="answer">
<summary>Answer</summary>

`9 1`. The largest value is 9. It first appears at index 1. At index 2 the test `9 > 9` is false, so `bestDay` stays 1.

</details>

**2. Find the bug.**
`int first = -1; for (int i = 0; i < n; i++) if (a[i] >= g) first = i;` is meant to find the first index with a[i] ≥ g.

<details class="answer">
<summary>Answer</summary>

It finds the last such index, because every later success overwrites `first`. Add `&& first == -1` to the test, or `break` right after the assignment.

</details>

**3. True or false, with a reason.**
The number of values above the average can be found in a single pass while reading, without storing the values.

<details class="answer">
<summary>Answer</summary>

False, in general. Whether a value is above the average depends on values read later, so the first values cannot be judged when they arrive. You need to store them, or read the input twice. (The total and the maximum, by contrast, can be found while streaming.)

</details>

**4. Compute by hand.**
Run the longest-run loop on a = {5, 1, 5, 5, 5, 0, 5} with goal 5. Write the value of `run` after each element, and the final `longest`.

<details class="answer">
<summary>Answer</summary>

`run` goes 1, 0, 1, 2, 3, 0, 1. The final `longest` is 3, from indices 2 to 4.

</details>

**5. What changes if …**
the problem asks for the **last** day with the largest value, and also the number of days that share the largest value?

<details class="answer">
<summary>Answer</summary>

Use `>=` so that ties move `bestDay` to the later day. For the count, keep a third line `ties`: reset it to 1 when a strictly bigger value appears, and add 1 when a value equal to `best` appears. Both changes keep the start-step-end proof working.

</details>

**6. Explain it back.**
In three sentences, explain what a loop invariant is and why it proves that a one-pass loop gives the right answer.

<details class="answer">
<summary>Answer</summary>

A loop invariant is a sentence about the elements already processed that is true before the loop and stays true after every round. If it is true at the start and each round keeps it true, then after the last round it is true about all the elements. When the sentence says "this variable is the answer for the elements seen", that final state is exactly the answer for the whole array.

</details>

### Variants and next steps

- **Second largest.** Keep two lines, `first` and `second`. When a value beats `first`, the old `first` moves down to `second`. Decide whether equal values count as a separate "second".
- **Running maximum from the right.** Walk from n − 1 down to 0 to answer "is a[i] bigger than everything after it?". This is the same pattern in the other direction.
- **Counting pairs** such as "how many pairs (i, j) with i < j have a[i] = a[j]?" needs either two nested loops, which cost O(n²), or the frequency arrays of [[LNG-10.04]], which cost O(n).
- **Searching a sorted array** can be much faster than pattern 4. Binary search ([[SRC-03]]) needs only about 18 looks for 2·10^5 elements.
