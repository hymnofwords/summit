---
id: DP-02.04
title: "Weighted interval scheduling and Counting Towers"
level: L4
hard: false
prereqs: [DP-02.01]
cues: ["weighted interval scheduling", "choose non-overlapping intervals with profit", "projects with start end and reward", "sort by end time", "binary search for the last compatible", "dp over sorted events", "greedy by earliest finish fails with weights", "gap between events", "choosing states carefully", "state design", "count strings with exactly k equal neighbours", "counting towers", "extra parameter in the state", "last element and a counter in the state"]
---

> [!story] The conference organiser
> A conference has one room and a list of requested talks. Each request has a start time, an end time and a profit. Two talks may not overlap, and the organiser wants a break of 1 minute between talks. Which talks should be accepted to make the most profit?
>
> The tempting rule is the one from the scheduling problems without profits: always take the talk that ends first. On the six requests below it earns 12. The best plan earns 17.

Two ideas meet in this section. The first is **weighted interval scheduling**: sort the intervals, and for each one ask "if I take this, what is the best I can have done before it?", answered by one binary search. The second is **choosing the state**: some counting problems look hopeless until you decide *what extra number to carry*, and then they are a short table.

### The picture: a timeline with a ruler

> [!picture] A timeline where each talk looks back
> Lay the talks on a timeline, sorted by the time they end. Each talk is a small bar. For a talk, look to the left: the talks that finish at least one minute before it starts form a block on the left of the sorted list, ending at some position. If you take this talk, you may also use the best plan from that block. If you skip it, you keep the best plan so far.
>
> | On the timeline | In the program |
> |---|---|
> | talks sorted by end time | the array `talk[1..n]` |
> | the best plan using the first `i` talks | `best[i]` |
> | the block of talks that end early enough | the first `before` talks, found by `upper_bound` |
> | take the talk | `best[before] + profit` |
> | skip the talk | `best[i - 1]` |

![Six talks drawn as bars on a time axis from 9 to 20, sorted by end time. For the fourth talk, from 13 to 16, a bracket marks the two earlier talks that end by 12, the block before it. The best plan, worth 17, takes the talks 10 to 14 and 15 to 19.](img/talks.svg)

### The idea in plain words

**Sort by end time.** After sorting, every earlier talk in the list ends no later than this one. The talks compatible with talk `i` are exactly a prefix of the list: those that end at least `gap` minutes before it starts. A prefix is cheap to find by binary search.

**Take or skip.** The best plan over the first `i` talks either skips talk `i`, which is `best[i - 1]`, or takes it, which adds its profit to the best plan over that prefix. That is the whole recurrence.

**Why greedy fails.** Without profits, the earliest-ending talk is always safe to take. With profits, a cheap talk that ends early can block a dear one that starts a little later.

**Counting needs the right state.** A counting problem has a rule about *how* a string, a tower or a path is built. If the next step depends on something about the past, that something goes into the state.

### A tiny example by hand

Six talks `(start, end, profit)`: `(9, 12, 6)`, `(10, 14, 8)`, `(13, 16, 5)`, `(9, 11, 3)`, `(15, 19, 9)`, `(17, 20, 4)`, with a gap of 1 minute.

> [!pause] Before the table: predict
> After sorting by end time, the talk 13 to 16 starts at 13. Which earlier talks end by 12? That count is `before`.

{{trace: DP-02/talks.trace.md}}

For the fourth talk, 13 to 16, the talks that end by `13 - 1 = 12` are the first two, so `before = 2` and taking it gives `best[2] + 5 = 6 + 5 = 11`. The last talk, 17 to 20, would give `11 + 4 = 15`, which is less than the 17 already reached, so it is skipped. The best total is 17.

### The precise version

**Weighted interval scheduling with a gap** `g`**.**
1. Sort the talks by end time.
2. `best[0] = 0`.
3. For `i = 1..n`: let `before` be the number of talks whose end is at most `start_i - g`. Set `best[i] = max(best[i - 1], best[before] + profit_i)`.
4. The answer is `best[n]`.

{{code: DP-02/talks.teach.cpp region=solve}}

The value of `before` comes from `upper_bound` on the sorted list of end times, with the value `start_i - g`. Using `upper_bound` counts the talks that end *at or before* that time, so touching talks are allowed. With `lower_bound` they would be excluded.

**Choosing the state for counting.** The strings of length `n` with exactly `k` places where two neighbours are equal look like a counting problem with no structure. The way in: ask what the next bit needs. To know whether it makes an equal pair, it must know the last bit. To know whether the total stays at `k`, it must know how many pairs there are so far. So the state is `(number of equal pairs so far, last bit)`.

Rules to remember:

1. **Sort first.** The prefix trick only works on the sorted order.
2. **Search with** `start - gap`**, not** `start`**.** The gap moves the boundary.
3. **Use** `upper_bound` **when touching is allowed.** A talk ending at 5 and one starting at 5 are compatible when the gap is 0.
4. **A state is what the future needs.** Add numbers to it until the next step can be decided from the state alone.
5. **Use** `long long`**.** Profits add up.

### Why it works

**In one breath.** A best plan for the first `i` talks either leaves talk `i` out, or contains it along with a best plan on the talks compatible with it, and those are a prefix of the sorted list.

**Proof.** We show `best[i]` is the largest total profit of a compatible set among the first `i` talks (in end-time order), by induction on `i`.

- *Base case.* With no talks the best is 0.
- *Step.* A best set `S` over the first `i` talks either excludes talk `i`, so it is a compatible set over the first `i - 1` talks and its profit is at most `best[i - 1]`; or it includes talk `i`. In that case every other talk in `S` ends at or before talk `i` (they are earlier in the sorted order) and is compatible with it, which means it ends at most `start_i - g`. So the rest lies in the first `before` talks, and its profit is at most `best[before]`. Conversely, `best[before]` plans can always be extended by talk `i`, because everything in them ends early enough. So `best[i]` is the larger of the two cases.

**Why the prefix is exactly the compatible set.** Talks are sorted by end time, so those with end at most `start_i - g` come first in the list. Any later talk has a larger end time and therefore overlaps or is too close.

**State design.** In the strings problem, the number of strings with `e` equal pairs ending in bit `b` at length `l + 1` splits by the previous bit: if it differs, the pairs stay at `e`; if it is the same, the pairs were `e - 1`. Those are the only two cases, and each string is counted once.

**Check on the tiny example.** For the fourth talk, `before = 2` because the two talks ending at 11 and 12 end by `13 - 1 = 12`. ✓

### What it costs

Weighted scheduling: `O(n log n)` for the sort and one binary search per talk. The counting table: `O(n k)` time with two rolling rows. Sums of profits need `long long`.

### Example problem E1: the talk schedule

> **Problem.** There are `n` talk requests, each with a start, an end and a profit. Accepted talks must not overlap and must leave a gap of `g` minutes: if talk `A` comes before talk `B`, then `end_A + g ≤ start_B`. Print the largest total profit.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, times up to `10^9`, profits up to `10^9`, `0 ≤ g ≤ 10^9`.
>
> Example: the six talks above with `g = 1` give 17. With `g = 0`, two talks `(0, 5, 7)` and `(5, 9, 3)` that touch give 10.

**Plan.** Sort by end, find `before` by binary search, and apply the recurrence.

The earliest-finish greedy takes the talk ending first, then the next compatible one. On the six talks above it earns 12 against the optimum 17.

The program was compared with a brute force over all subsets, checking that every pair of chosen talks is compatible. The random inputs have 1 to 9 talks, gaps from 0 to 3 and short talks starting in the first 20 minutes. The hand-made inputs include a single talk (7), two touching talks with `g = 0` (10) and with `g = 1` (7), two talks separated by exactly the gap (10), a long talk against two short ones (6), three talks with `g = 2` where only the outer two fit (8), four talks worth `10^9` each (`3 * 10^9`), and one dear talk that blocks two small ones (11).

**Cost.** `O(n log n)`.

**Contest version.**

{{code: DP-02/talks.contest.cpp region=snippet}}

### Example problem E2: repeating bits

> **Problem.** Count the binary strings of length `n` that have exactly `k` places where two neighbouring bits are equal. Print the count modulo 998244353.
>
> Limits: `1 ≤ n ≤ 2000`, `0 ≤ k ≤ 2000`.
>
> Example: `n = 5`, `k = 2` gives 12. `n = 4`, `k = 1` gives 6. `n = 3`, `k = 1` gives 4 (`001`, `011`, `100`, `110`).

**Plan.** The state is `(e, b)`: `e` equal pairs so far and last bit `b`. The next bit equal to `b` moves `e` to `e + 1`; a different bit keeps `e`.

{{trace: DP-02/equal.trace.md}}

Look at the row for length 5. The column `e = 2` shows `6 / 6`: six strings ending in 0 and six ending in 1, which is the 12 of the example. The numbers in each row add up to `2^length`.

{{code: DP-02/equalpairs.teach.cpp region=solve}}

The program was compared with a brute force over all strings. The random inputs have `n` from 1 to 14 and any `k`. The hand-made inputs include `n = 1` with `k = 0` (2) and `k = 1` (0), `n = 2` with `k = 0` (2) and `k = 1` (2), `n = 3`, `k = 2` (2), `n = 4`, `k = 0` (2), `n = 5`, `k = 2` (12), `n = 14` with `k = 13` (2) and `k = 7` (3432).

**Cost.** `O(n k)` time, `O(k)` memory.

**Contest version.**

{{code: DP-02/equalpairs.contest.cpp region=snippet}}

### Worked example: cutting a row into blocks

The recurrence "best up to `j` = best up to the start of the last block + value of the block" solves more than talks.

**Fitting lines.** Six measurements have the heights 1, 2, 3, 3, 2, 1. A single straight line fits badly: the best one is level at height 2, with the squared errors `1 + 0 + 1 + 1 + 0 + 1 = 4`. Two lines, one rising and one falling, fit perfectly. But if more lines are always allowed, everyone takes a new line for every pair. So each line costs a fixed price `C`.

`best[j] = min over i ≤ j of (best[i - 1] + error(i, j) + C)`

With `C = 1`: one line costs `4 + 1 = 5`, two cost `0 + 2 = 2`. So take two. With `C = 10`: 14 against 20, so one. This is called **segmented least squares**. If all `error(i, j)` are computed in advance from prefix sums of `x`, `y`, `x²` and `xy`, each takes O(1), and the whole DP O(n²).

**Splitting a text into words.** Someone wrote `themenu` without spaces. A dictionary gives each word a quality. Taking the longest word first gives `them`, and then `enu` is stuck. The DP tries for each end `j` every possible last word: `menu` with the rest `the` is found.

In both cases the block at the end is chosen freely, and everything before it is an **independent** smaller problem. If the value of a block depended on the block before it, you would have to put that into the state.

### Where the picture breaks

> [!picture] Where the timeline stops helping
> The timeline explains the scheduling. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | the compatible talks are on the left | only after sorting by end time |
> | a talk looks back one step | it looks back to a *position*, found by binary search |
> | every talk is independent | with two rooms, or with room choices, the state grows |
> | state design is a recipe | it is a habit: ask what the next step needs to decide |
> | one counter is enough | some rules need two counters or a last pair |

### Mistakes and misconceptions

> [!watch] Greedy by earliest finish
> With profits the greedy rule earns 12 on the six talks, against 17. A cheap talk that ends early blocks a dear one that starts just after it.

> [!watch] Searching with the start time instead of start minus the gap
> The compatible talks end at most `start - g`. With `g = 1` and the talks `(0, 5, 7)`, `(5, 9, 3)`, searching with `start` accepts the second after the first, giving 10 instead of the right 7.

> [!watch] Excluding touching talks by accident
> With `lower_bound`, a talk ending at 5 and one starting at 5 are treated as overlapping when `g = 0`. The two talks `(0, 5, 7)` and `(5, 9, 3)` then give 7 instead of 10.

> [!watch] Forgetting to sort
> The prefix is a prefix only in sorted order. On an unsorted list the binary search returns nonsense.

> [!watch] Overflow in the total
> Four talks worth `10^9` each add up to `4 * 10^9`, which does not fit in a 32-bit `int`. Use `long long`.

> [!watch] A state that is too small
> For the equal-pairs problem, a table with only the number `e` cannot tell whether the next bit makes a pair. With `n = 3` and `k = 1`, the answer must be 4. A state without the last bit cannot reproduce it.

> [!watch] Allowing `k` larger than `n - 1`
> A string of length `n` has `n - 1` neighbouring pairs, so `k > n - 1` is impossible. For `n = 1` and `k = 1` the answer is 0, and a table with a negative index must not be read.

### Check yourself

**1. Predict.** Talks `(0, 4, 5)`, `(2, 6, 7)`, `(5, 9, 6)` and `g = 0`. What is the best profit?

<details class="answer">
<summary>Which pairs are compatible?</summary>

11, from the talks `(0, 4)` and `(5, 9)`: `5 + 6`. The only compatible pair is that one, and the best single talk is worth 7.

</details>

**2. True or false.** With profits all equal to 1, the greedy rule of earliest finish is optimal.

<details class="answer">
<summary>What does the table maximise?</summary>

True. Then the problem is to maximise the number of talks, and the earliest-finish rule is optimal for that. The table gives the same answer.

</details>

**3. Find the bug.** A program searches for `before` with the *start* of the talk instead of `start - g`, with `g = 1`. What goes wrong?

<details class="answer">
<summary>Which talks does it accept as compatible?</summary>

It accepts talks that end exactly at the start, which are too close. For the talks `(0, 5, 7)` and `(5, 9, 3)` it prints 10 instead of 7.

</details>

**4. What changes if...** you may choose at most `k` talks?

<details class="answer">
<summary>Add a counter to the state</summary>

Add the number of talks chosen: `best[i][j]` is the best profit using the first `i` talks and exactly `j` of them. The recurrence is the same with `j - 1` for the take case.

</details>

**5. Compute by hand.** How many strings of length 4 have exactly 2 equal pairs?

<details class="answer">
<summary>Use the trace for length 4</summary>

6. In the trace, the row for length 4 and `e = 2` shows `3 / 3`, so 3 strings end in 0 and 3 in 1.

</details>

**6. Explain it back.** In three sentences, say why the state of the equal-pairs table has two parts.

<details class="answer">
<summary>What must the next bit know?</summary>

The next bit must know the last bit, to tell whether it makes an equal pair. The total must know how many pairs there are so far, to reach exactly `k`. No other fact about the string matters, so the state is these two.

</details>

### Change one thing

Run the six-talk table with gaps 0, 1, 2 and 3. Predict first: at which gap does the best profit first drop, and why?

The best profits are 17, 17, 15 and 15. The plan with the talks 10 to 14 and 15 to 19 needs a gap of only 1, so it survives gaps 0 and 1. With a gap of 2 the two talks are too close (`14 + 2 = 16 > 15`), and the best plan changes to 9 to 12 and 15 to 19, worth 15. Output of `learn/work/DP-02/demos/variations.py`:

```text
talks sample g=0,1,2,3: [17, 17, 15, 15]
```

For the touching talks `(0, 5, 7)` and `(5, 9, 3)` the gap matters at once: with `g = 0` they are compatible (10), with `g = 1` they are not (7).

### Variants and extensions

- **Number of talks limited.** A counter in the state, as in check 4.
- **Several rooms.** The state must say which rooms are busy; usually a different technique.
- **Counting plans.** Replace `max` by a sum and add instead; the same prefix works.
- **Towers and tilings.** State design for tilings of a strip is a family of problems, for example blocks of width 1 and 2, where the state holds the shape of the top row.
- **Counting with a count.** "Exactly `k`" problems often add one counter to the state.
- **Strings with a forbidden pattern.** The state is the last few characters.

### What to practise next

- Write the six-talk table by hand with gap 2 and see which talks drop out.
- Change E2 to count strings with exactly `k` places where neighbours differ. How does the table change?
- Continue with the next section: probability tables and game positions.

### Quick recap

- Weighted interval scheduling: sort by end, take or skip, and find the compatible prefix by binary search.
- With profits the earliest-finish greedy fails; the table does not.
- The gap moves the search boundary to `start - gap`; use `upper_bound` so touching talks are allowed.
- Choose the state by asking what the next step needs: here the last bit and the number of equal pairs.
- Use `long long` for profits and a modulus for counts.
