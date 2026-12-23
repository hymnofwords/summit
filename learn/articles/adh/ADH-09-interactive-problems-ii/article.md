## The 60-second version

**Interactive problems II** is about spending a question budget well. Five ideas cover most of it.

1. **Read the limit as a clue.** `log₂ n` means halving. `√(2n)` points at a few costly replies. `n + log n` points at a tournament with records.
2. **Balance the branches.** Make the worst reply of every question as small as you can. With two phones and 100 floors, jump by 14, then 13, then 12 floors, and so on.
3. **Reuse replies.** A range count minus its left half gives the right half for free. A winner's list of victims finds the runner-up.
4. **Peaks need two readings.** Compare `h(m1)` with `h(m2)` and drop one end. Fibonacci spacing reuses a probe and saves questions.
5. **Assume the judge may be hostile.** It may choose replies that keep the most candidates. Count the explanations: `q` questions with `k` replies separate at most `k^q`.

### One-minute example

A tower of 100 floors and two phones. Drop at 14, 27, 39, 50, 60, 69, and so on. When a phone breaks, walk up from the last safe floor. No case needs more than 14 drops.

Before coding any interactive problem, spend a minute on the arithmetic. Count the answers that are possible. Read what one reply can be. Then compare the smallest number of questions that could work with the limit given. If the two are close, the problem wants balanced questions. If the limit is far larger, a plain method will do.

If the two numbers are far apart, some structure in the statement is still unused.

## Use this when

- The statement gives a query limit that looks tight, such as `n + 10`, `2 log n` or 45 for a range of 1000.
- Values **rise then fall** and you may ask for one value at a time.
- A query returns a **count**, a sum or a comparison, and you can derive other answers from it.
- The statement says the interactor is **adaptive**.
- You want to know whether a limit is **possible** before you design anything.

Choose something else when the whole input is given. Then it is an ordinary search or DP. For the basic protocol, flushing and yes-or-no binary search, read [[ADH-05]] first.

### Recognition clues

| Statement says | Move | Lesson |
|---|---|---|
| "at most two times may the reply be yes" | shrinking steps, reach recurrence | [[ADH-09.01]] |
| "find the two largest, at most n + 10 comparisons" | knockout with records | [[ADH-09.01]] |
| "heights increase then decrease" | ternary, slope or Fibonacci search | [[ADH-09.02]] |
| "how many in l..r" | split and derive the other half | [[ADH-09.02]] |
| "the jury program is adaptive" | worst reply, keep candidates | [[ADH-09.03]] |
| "at most 3 weighings" | count endings, search splits | [[ADH-09.04]] |

### Map of the article

| Lesson | What you get |
|---|---|
| [[ADH-09.01]] | Budget design, the two-phone problem, reach tables, champion and runner-up |
| [[ADH-09.02]] | Peak searches and their question counts, range-count search |
| [[ADH-09.03]] | Adaptive judges, hostile test judges, the keyholder |
| [[ADH-09.04]] | Information bound, the odd coin, computing the true optimum |

Read them in order. The later lessons use the hostile-judge idea and the budget habit of the earlier ones.

## When you're stuck on a problem like this

1. **Write down the secret.** What exactly is hidden, and what must you print?
2. **Count the possible answers.** Then find the smallest `q` with `k^q ≥ N`, using integers.
3. **Look at one reply.** What values can it take? What does it rule out in the worst case?
4. **Compare the limit with** `n`. The table in [[ADH-09.04]] reads common limits.
5. **Ask what is already known.** Totals, parents, earlier winners.
6. **Play the hostile judge** on a tiny size. If one reply leaves almost everything, the question is weak.
7. **Search small sizes by machine.** A minimax on tiny cases often shows the pattern.
8. **Build a local judge** that counts questions, then stress test your program against it.

## Cheat card

| Situation | Method | Questions |
|---|---|---|
| threshold, any replies | binary search | `⌈log₂(n+1)⌉` |
| threshold, `k` costly replies | reach `R(t,e) = R(t-1,e-1) + 1 + R(t-1,e)` | smallest `t` with `R(t,k) ≥ n` |
| two phones | jumps `x, x-1, ...` with `x(x+1)/2 ≥ n` | `x` |
| largest and runner-up | knockout, then the champion's victims | `n + ⌈log₂ n⌉ - 2` |
| peak, by values | Fibonacci search | about `1.44 log₂ n` |
| peak, by neighbours | slope binary search | `2⌈log₂ n⌉` |
| all `d` marked items | split and derive the other half | at most `1 + d⌈log₂ n⌉` |
| the one everyone knows | eliminate, then verify | at most `3(n-1)` |
| is the limit possible? | `k^q ≥ N` | a lower bound only |

**Three most common bugs.** Probing past the end, or looping for ever on a range of three. Asking a question you could have deduced. Designing for the average case when the judge is adaptive.

**Code.** The tested snippets are in the lessons, from the two-phone solver to the odd-coin planner.

**Book shelf.** [[book:CP4-2:321|CP4 Book 2, section 9.31]] gives a short overview of interactive problems and lists practice names. The lessons here add design methods, adversaries and lower bounds. CLRS treats the selection bounds in its chapter on medians and order statistics.

**Where this leads.** Harder interactive problems build on these ideas: noisy judges, permutations and graph queries.

### Practice assignment · Five problems

Each problem is a replay or a calculation with a fixed expected output, so you can check it offline. The local pack is in `learn/work/ADH-09/Practice`: open `START-HERE.txt` and follow it.

#### 01 · Two phones, every drop

A tower has floors 1 to n, and the lowest floor that breaks a phone is p, or `n + 1` if none does. Let x be the smallest number with `x(x+1)/2 ≥ n`. Climb in jumps of `x`, `x-1`, `x-2` and so on, never past floor n. After the first break, walk up from the last safe floor. Print each drop, then the answer. Skills: [[ADH-09.01]].

Input: `n p`, with `1 ≤ n ≤ 10000` and `1 ≤ p ≤ n + 1`.

```input
100 64
```

```output
drop 14 safe
drop 27 safe
drop 39 safe
drop 50 safe
drop 60 safe
drop 69 break
drop 61 safe
drop 62 safe
drop 63 safe
drop 64 break
answer 64
```

<details class="answer">
<summary>Hint</summary>

The jump length falls by one after every safe drop. The walk never repeats the broken floor.

</details>

<details class="answer">
<summary>Boundary cases</summary>

A one-floor tower, no breaking floor (`p = n + 1`), and a jump that would pass floor n.

</details>

#### 02 · A summit, probe by probe

A hill of n heights rises strictly and then falls strictly. While `hi - lo ≥ 3`, look at `m1 = lo + (hi-lo)/3` and then `m2 = hi - (hi-lo)/3`. If `h(m1) < h(m2)`, set `lo = m1 + 1`, else `hi = m2 - 1`. Then look at `lo..hi` from left to right. Print `? i h(i)` the first time you look at a place, then `! peak`. Skills: [[ADH-09.02]].

Input: `n`, then n integers, with `1 ≤ n ≤ 50`.

```input
12
4 9 15 22 30 41 39 33 26 18 11 6
```

```output
? 4 22
? 9 26
? 7 39
? 10 18
? 6 41
? 8 33
? 5 30
! 6
```

<details class="answer">
<summary>Hint</summary>

Keep a flag per place so that a second look prints nothing.

</details>

<details class="answer">
<summary>Boundary cases</summary>

One place, two places, and a list that only rises or only falls.

</details>

#### 03 · Broken lamps with a free half

A row of lamps is a string of 0 and 1. Ask the whole row first. A range with count c is finished when c is 0 or equals its length. Otherwise ask only `l..m` with `m = (l+r)/2`, derive the rest, and do the left part first. Print each question as `? l r count`, then `! d p1 ... pd`. Skills: [[ADH-09.02]].

Input: `n string`, with `1 ≤ n ≤ 200`.

```input
16 0010000000000110
```

```output
? 1 16 3
? 1 8 1
? 1 4 1
? 1 2 0
? 3 3 1
? 9 12 0
? 13 14 1
? 13 13 0
? 15 15 1
! 3 3 14 15
```

<details class="answer">
<summary>Hint</summary>

The right half's count is the parent's count minus the left half's count.

</details>

<details class="answer">
<summary>Boundary cases</summary>

All lamps fine, all broken, and one lamp.

</details>

#### 04 · The judge that waits

You are the judge. The secret is in `1..n` and not yet chosen. For each guess x, count the candidates below and above x. If both are zero, reply `=`. Otherwise keep the larger side, preferring the lower on a tie, and reply `<` or `>`. Print the reply and the number of candidates left. Skills: [[ADH-09.03]] and [[ADH-09.04]].

Input: `n q`, then q guesses, with `1 ≤ n ≤ 10^9`, `1 ≤ q ≤ 12` and `1 ≤ x ≤ n`.

```input
20 5
10 15 18 16 17
```

```output
> 10
> 5
< 2
> 1
= 1
```

<details class="answer">
<summary>Hint</summary>

Keep only `lo` and `hi`. A guess outside the range keeps everything.

</details>

<details class="answer">
<summary>Boundary cases</summary>

A tie between the sides, a repeated guess, and `n = 1`.

</details>

#### 05 · The budget auditor

Answer m questions. `B N k` asks for the smallest q with `k^q ≥ N`. `D n e` asks for the fewest drops that always finds the breaking floor among n floors with e phones. Skills: [[ADH-09.04]] and [[ADH-09.01]].

Input: `m`, then m lines, with `1 ≤ m ≤ 8`, `N ≤ 10^18`, `2 ≤ k ≤ 10`, `n ≤ 100000` and `e ≤ 20`.

```input
4
B 1000 3
D 100 2
B 24 3
D 1000 2
```

```output
7
14
3
45
```

<details class="answer">
<summary>Hint</summary>

Use 128-bit multiplication for the powers. Update the reach row from the largest e down.

</details>

<details class="answer">
<summary>Boundary cases</summary>

`N = 1`, an exact power and one above it, and one phone.

</details>
