---
id: CON-10.01
title: "Mixed practice at 2000–2200: CSES advanced, strings and maths"
level: L6
hard: true
prereqs: [DS-09]
cues: ["CSES advanced, strings, maths; mixed 2000–2200", "CSES additional problems sweep", "CSES counting problems sweep", "mixed practice 2000 to 2200", "tags hidden at 2000", "no topic label on the problem", "brute force then guess the formula", "which technique is this", "unbordered strings", "days 1107 to 1181", "block 120", "block 121"]
---

> [!story] A page with no chapter names
> Day 1110 of the Ladder. Devi opens the CSES list to do the day's three problems. Two of them sit under a heading called Additional Problems I. The heading says nothing about the method. It could be a greedy, a segment tree, a game, a counting argument or something that has no name.
>
> For two years Devi has studied topic by topic, so the topic came free. Now it is missing. Devi stares at the first statement for twenty minutes, thinking "I don't know what this is about". The clock says forty minutes are left.

This lesson covers two blocks. Block 120 (days 1107 to 1125) sweeps the CSES problems in advanced techniques, strings and maths, plus some harder mixed sections. Block 121 (days 1128 to 1181) is forty study days of mixed practice at Codeforces ratings 2000 to 2200. The skill both blocks test is the same: **work out what a problem is, before you work out how to solve it.**

How to run a sweep in general is in [[CON-06.01]]. The log and its outcome codes are in [[CON-06.03]]. This page covers what changes at 2000 and above.

### What the block really contains

The block's name mentions advanced techniques, strings and maths. The local Ladder names 36 CSES problems on 12 study days, and their sections tell a different story.

| CSES section | Named in days 1107 to 1122 |
|:---|---:|
| Additional Problems I | 20 |
| Counting Problems | 6 |
| Mathematics | 5 |
| String Algorithms | 2 |
| Advanced Techniques | 1 |
| Graph Algorithms | 1 |
| Dynamic Programming | 1 |
| **Total** | **36** |

Five of the 36 are marked as redos, and one is marked as a stretch problem that returns in the next phase. Days 1123 to 1125 give two Codeforces problems each, with tags hidden. There are two contest days and two review days inside the block.

![Of the 36 named problems, 20 are Additional Problems I, 6 Counting, 5 Mathematics and 5 from four other sections.](img/block.svg)

So 26 of the 36 problems come from sections whose names give little away. That is the real lesson of the block. A sweep at this point is practice in recognition as much as in coding.

The sweep also leaves things unnamed. By the end of day 1125 the plan has not named 9 of the 25 Advanced Techniques problems, or 7 of the 30 in Additional Problems I. Check your own ticks. A named problem you already solved alone is a redo only if the plan says so.

> [!pause] Recap
> The block is 36 named problems, mostly from sections that do not name a method. Quick question: which two sections hold most of them?
>
> <details class="answer">
> <summary>Count the table</summary>
>
> Additional Problems I with 20, and Counting Problems with 6.
>
> </details>

### The first picture: the drawer of odds and ends

> [!picture] The kitchen drawer nobody labelled
> Most kitchen drawers have one purpose: forks here, towels there. One drawer holds everything else. To use something from it you must pick the object up and work out what it is.
>
> | In the drawer | In the sweep |
> |:---|:---|
> | a labelled drawer of forks | a CSES section named after a topic |
> | the odds-and-ends drawer | Additional Problems |
> | weighing the object in your hand | reading the limits |
> | checking its shape | looking at the input and what is asked |
> | trying it on a screw | testing an idea on a tiny case |
> | putting a label on it afterwards | the line you write in your log |

The habit that saves you is to **examine before you guess.** A label comes at the end of the work, not the start.

### The routine for one unlabelled problem

Use this order. Do not skip to step 5.

1. **Write the shapes.** What is the input: a string, an array, a grid, a graph, one or two numbers? What is the output: a count, a best value, a construction, answers to many questions?
2. **Write the limits** and what they allow. About `n = 20` invites bitmasks. About `n = 5000` allows a quadratic DP. About `n = 200 000` asks for `n log n`. A value of `n` up to `10^18` means a formula, matrix power or digits.
3. **Restate the task without the story** in one sentence.
4. **Solve the smallest cases by hand.** Then say what a brute force would do.
5. **Name a candidate** from the signals. The table below suggests where to look.
6. **Test the candidate** against a case that could break it.
7. **Prove it in one or two sentences,** or compare it with your brute force on many small inputs, as in [[CON-03.07]] and [[CON-08]].
8. **Write the log line,** including the signal that would have told you sooner.

| Signal in the statement | First place to look | Article |
|:---|:---|:---|
| answer modulo a prime, "how many ways" | combinatorics, DP for counting | [[CMB-04]], [[DP-06]] |
| count under rotations or symmetries | orbit counting | [[CMB-05]] |
| `gcd`, divisors, coprime pairs, `n` up to `10^7` | number theory | [[NT-05]], [[NT-06]] |
| a text and many patterns, or repeated substrings | string structures | [[STR-04]] |
| equality of many substrings | hashing or prefix structure | [[STR-03]] |
| array, `q` questions, answers can wait | offline order | [[DS-14]] |
| `n` near 40 | split in halves | [[SRC-09]] |
| subsets of at most 20 items | bitmask DP or sums over subsets | [[BITS-03]] |
| two sequences combined by adding positions | convolution | [[ALG-04]] |
| build any valid answer | invariant and construction | [[ADH-10]], [[MTH-04]] |

The table is a starting point. If the limits do not fit, the row is wrong.

### Planning: the arithmetic of a sweep day

Phase 6 plans about 3 hours a day, with a time box of 60 minutes for each problem. Three boxes of 60 are exactly 180 minutes. That leaves no minute for a hint, an editorial or a log line.

#### Worked example 1 · A day that overruns

Suppose all three problems need a full fight. Take a 60 minute box, then 20 minutes with the first hint, then 20 minutes for the editorial and the rewrite, then 5 minutes for the log. That is 105 minutes per problem, or 315 for the day. A 180 minute period holds one full fight and 75 spare minutes, which is one more box and a little over.

So decide before you start:

- The first problem gets the full box.
- The second gets the full box if the first ended early.
- A problem that is not finished gets a log row and a return date. It does not steal tomorrow's time.

The Ladder's note on these days says to come back to stuck problems in the next checkpoint week. That week starts on day 1184.

#### Worked example 2 · Return days that miss the contests

An outcome of H (after a hint) or E (after the editorial) returns after 3 and after 10 days. A return day must not be a contest day; push it to the next day. Contest days near the block are 1112, 1119 and 1126.

A problem from day 1109 with outcome H is due on 1112 and 1119. Both are contest days. The returns move to 1113 and 1120. A problem from day 1116 is due on 1119 and 1126, so it moves to 1120 and 1127.

> [!pause] Recap
> Three boxes fill the whole day, so the log needs its own plan. Quick question: what happens to a third problem that does not fit?
>
> <details class="answer">
> <summary>Keep the date</summary>
>
> It gets a row and a dated return. It is not squeezed into the next day.
>
> </details>

### The second picture: two strips of tracing paper

Many string problems in this block turn on how a word overlaps itself. You can feel this with paper.

> [!picture] Sliding a word over its own copy
> Write a word on a strip. Write it again on a second strip of tracing paper. Slide the copy to the right and see whether the overlapping letters agree.
>
> | With the strips | In the maths |
> |:---|:---|
> | the word | a string `w` of length `n` |
> | how far you slide | a shift of `n − b` places |
> | the overlapping part agreeing | a **border** of length `b` |
> | no slide ever agreeing | an **unbordered** word |
> | a short overlap inside a long one | a shorter border inside a longer one |

A **border** is a proper, non-empty prefix that is also a suffix. "Proper" means shorter than the whole word. The word `abcab` has the border `ab`. The word `aaaa` has borders of lengths 1, 2 and 3. The word `aabab` has none.

![The word abcab laid over a shifted copy of itself: the last two letters agree with the first two, so ab is a border.](img/border.svg)

### Example problem E1 · Labels that never echo

*This is an original problem written for this lesson.* A printer makes labels of exactly `n` letters from an alphabet of `k` letters. A label "echoes" if some shorter beginning of it is also its ending. How many labels of length `n` do not echo, modulo 998244353? Limits: `n` up to one million, `k` up to one billion.

**Read the shapes and limits.** The input is two numbers. The output is a count modulo a prime. A million rules out anything quadratic. So the answer is a recurrence or a formula.

**Brute force first.** For tiny sizes, list every word and test every border length. This is slow and easy to trust.

{{code: CON-10/unbordered.brute.cpp region=brute}}

**Look at a table.** With two letters, the brute force and a few sums give this:

{{trace: CON-10/unbordered.trace.md}}

Look at the last two columns. On odd lengths the count is exactly twice the line above. On even lengths it is twice the line above **minus** the count at half the length. That suggests a rule, with `u(n)` for the number of non-echoing words and `k` for the alphabet size:

$$u(2m+1) = k \cdot u(2m), \qquad u(2m) = k \cdot u(2m-1) - u(m).$$

In words: add one letter to a shorter good word, then on even lengths remove the words whose two halves are the same good word.

A rule read from a table is a **guess.** Do not submit it yet.

> [!pause] Predict the next line
> What is `u(9)` for two letters? Decide before reading on.
>
> <details class="answer">
> <summary>Odd lengths double</summary>
>
> `u(9) = 2 · u(8) = 148`.
>
> </details>

### Why the guess is true

> [!why] The one-line idea
> If a word echoes at all, its shortest echo is at most half the word long, and that shortest echo never echoes itself.

**Step 1: the shortest border is short.** Suppose a word of length `n` has a border of length `b` with `2b > n`. The prefix and the suffix of length `b` overlap. So the word repeats itself after `n − b` places. Then the border itself has a border of length `2b − n`, which is shorter and is also a border of the whole word. So a border longer than half is never the shortest one.

**Step 2: the shortest border is unbordered.** If it had a border of its own, that smaller piece would be a shorter border of the whole word.

**Step 3: count echoing words by their shortest border.** Fix its length `b`, with `2b ≤ n`. Choose the border: `u(b)` ways. The word is that border, then `n − 2b` free letters, then the border again: `k^(n−2b)` ways. Each echoing word has one shortest border, so it is counted once.

$$u(n) = k^n - \sum_{b=1}^{\lfloor n/2 \rfloor} u(b)\,k^{n-2b}.$$

In words: all words, minus the ones that echo, grouped by their shortest echo.

**Step 4: get the short rule.** Write the same sum for `n − 1` and multiply it by `k`. Every term matches, except one: when `n` is even, the sum for `n` has an extra term at `b = n/2`, and it equals `u(n/2)`. So `u(n) = k·u(n−1)`, minus `u(n/2)` when `n` is even. That is the guess, now proved.

**Check on the table.** For `n = 4`: the echoes of length 1 give `u(1)·2² = 8` words, the echoes of length 2 give `u(2)·1 = 2`, and `16 − 10 = 6`.

### The code, two ways

The first program follows the proof. It costs about `n²/4` steps, fine for small `n` and too slow for a million.

{{code: CON-10/unbordered.teach.cpp region=teach}}

The second uses the short rule. It takes `O(n)` time and `O(n)` memory.

{{code: CON-10/unbordered.contest.cpp region=contest}}

The numbers stay below the modulus, so every product fits in a 64 bit integer: two values below about `10^9` multiply to about `10^18`. Reduce `k` before the first multiplication, because `k` can be larger than the modulus. Both programs were compared with the listing method on 1,000 random tests and the edge cases.

**What the example teaches.** The order was: limits, brute force, table, guess, proof, code. The guess came from data, and the proof came from one fact about overlaps. You can use that order on any counting problem in the sweep.

### Block 121: forty mixed days

Block 121 holds 40 study days, 7 contests and 7 review days. The study days are of four kinds.

| Kind | Days | What you do | What it trains |
|:---|---:|:---|:---|
| Mixed set, tags hidden | 16 | 3 problems rated 2000 to 2200 | finding the type |
| Re-solve | 8 | 2 from the log without notes, then 1 new | keeping the idea |
| Virtual contest | 8 | a full past Div. 2, then 1 upsolve | order and time |
| Weak spot | 8 | 3 problems of your commonest tag in the log | closing a gap |

The routine for a single day is the same as in [[CON-09.01]]. What is new is the level. At 2000 to 2200, one problem often mixes two ideas, such as a search on the answer around a DP, or a reduction before a known structure. When your first idea solves only half, do not throw it away. Ask what the other half needs.

On weak-spot days, count rows by trap code first, not by topic alone. Five rows marked "did not see the signal" under five topics point to one weakness: you name a method too early.

### Where the picture breaks

The drawer picture says you can tell an object by looking. A problem can be disguised on purpose: the story names a graph, but the task is arithmetic. So the shapes you write in step 1 should describe the data, not the story. Also, a drawer holds one object at a time, while a 2000 rated problem can hold two methods joined together.

The paper strips picture shows one word at a time. It cannot show the count over all words; for that you need the argument about the shortest border.

### Mistakes to avoid

> [!watch] Trusting a pattern after three rows
> The guess `2^n − 2^⌈n/2⌉` gives the right answers 2 and 4 at lengths 2 and 3, then 12 at length 4, where the truth is 6.

> [!watch] Summing every border length, not only the shortest
> Subtracting `k^(n−b)` for every `b` counts one word many times. At length 3 with two letters it gives 2 instead of 4.

> [!watch] Dropping the factor `u(b)`
> Writing `k^b` for the border counts words with several borders twice. At length 4 it gives 4 instead of 6.

> [!watch] Starting with a method name
> "This feels like a segment tree", because the story has ranges. You write 80 lines, and then you see that nothing is ever changed: prefix sums would have been enough. The name came from the story, not from the task. First write down the limits, the operations and what is asked. Then choose.

> [!watch] Reading tags on a mixed day
> The tag says "flows", and the problem is suddenly easy to start. But a mixed day trains just this first step, choosing the method, and now it is gone. In a contest there are no tags. Fill in your box first: limits, idea, reason. Open the tag only after that, to compare.

> [!watch] Forgetting that returns skip contest days
> A problem from day 1109 returns on day 1112, and that is a contest day. There is no time, nobody moves the entry, and the problem is never repeated. Look at the calendar when you write the return date. If it is a contest day, write the next free day, here 1113.

> [!watch] Spending a full day on one problem
> You are "almost there" for four hours, and the two others are not even read. The time box protects them. When it is over, write one line about where you got stuck, and go on. Often the idea comes later, while you work on something else.

### Check yourself

**1. Predict.** A word of two letters has length 5. How many of the 32 words do not echo?

<details class="answer">
<summary>Read the table</summary>

12, so 20 words echo. The numbers for the lengths 1 to 5 are 2, 2, 4, 6 and 12.

</details>

**2. True or false.** A word with a border of length 4 in a word of length 5 also has a shorter border.

<details class="answer">
<summary>Use the overlap</summary>

True. Here `2b − n = 3`, so it has a border of length 3.

</details>

**3. Find the fault.** "I added `u(b)·k^(n−2b)` for every `b` below `n`."

<details class="answer">
<summary>Look at the range</summary>

The sum stops at `n/2`. A longer border is never the shortest one, and `n − 2b` would be negative.

</details>

**4. Compute.** How many minutes do three full fights need, at 105 each?

<details class="answer">
<summary>Multiply</summary>

315 minutes: `3 · 105`. That is far above the 180 of the plan, so plan fewer full fights.

</details>

**5. What changes if** the limit on `n` were `10^18`?

<details class="answer">
<summary>Think about memory</summary>

The linear loop is too slow and a table is impossible. You would need a different idea, such as a closed form or a structured recursion, and you should not assume one exists.

</details>

**6. Which technique fits?** "At most 20 items, choose a subset with the best total under pair rules."

<details class="answer">
<summary>Look at the limit</summary>

Bitmask DP, or meet in the middle if the number were nearer 40.

</details>

**7. Explain it back.** Why does writing the data shapes help more than reading the story twice?

<details class="answer">
<summary>Think about disguise</summary>

The story can hide the structure. The shapes and limits are facts that decide what can run in time.

</details>

### Change one thing

The alphabet now has one letter. Predict the counts before you compute. With `k = 1` the only word of length 1 counts, so `u(1) = 1`. Every longer word is all the same letter and echoes, so the count is 0. The formula agrees: `u(2) = 1·u(1) − u(1) = 0`, and each later line stays 0.

### Variants and extensions

- **Words with a given shortest period.** The same "count by the smallest piece" idea, with divisors of `n` in place of borders. Practice task 02 asks you to do it yourself.
- **Borders of one given word.** That is a different question, answered by the prefix function in [[STR-02]].
- **Counting with symmetry.** When rotations count as the same, see [[CMB-05]].

### Quick recap

- Block 120: 36 named CSES problems over 12 days, mostly in sections with no method in the name.
- Block 121: 40 study days of four kinds, with 7 contests.
- Examine first: shapes, limits, small cases, brute force, guess, proof.
- A day holds three boxes and no more; unfinished work gets a date.
