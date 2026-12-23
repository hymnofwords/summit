## The 60-second version

Blocks 120 and 121 cover days 1107 to 1181. First you sweep 36 named CSES problems, mostly from sections that do not tell you the method. Then you spend 40 study days on mixed problems rated 2000 to 2200.

- **Examine before you name.** Write the shapes of input and output, then the limits, then the smallest cases.
- **When stuck on a count,** write a brute force, make a table, guess a rule, then prove it.
- **Budget honestly.** A day has about 180 minutes: three boxes of 60 and nothing spare.
- **Date everything unfinished.** Returns never land on a contest day.

The full lesson is [[CON-10.01]].

## Use this when

- You are on Ladder days 1107 to 1181.
- You open a problem and cannot tell which topic it belongs to.
- You want to practise counting by table and proof.
- You are planning a sweep day and three problems will not fit.
- You are choosing what to do on a weak-spot, re-solve or virtual day.

**Not this article:**

- The basic sweep method and the Ladder's notes such as redo and stretch: [[CON-06.01]].
- Outcome codes and the log: [[CON-06.03]].
- Graph, tree and range sweeps at 1700 to 1900: [[CON-09.01]].
- The last sweep of advanced graph and additional problems has its own article, the one numbered CON-11.

## When you're stuck on a problem like this

Walk down the list and stop at the first line that helps.

1. **Have you written the input, the output and the limits?** If not, do it now.
2. **Can you state the task in one sentence without the story?** A story can name a graph and hide arithmetic.
3. **Have you solved the three smallest cases by hand?** Patterns show up there first.
4. **What would a brute force do, and what does it repeat?** The repetition is often the idea.
5. **Does a limit suggest a family?** About 20 means subsets, about 40 means two halves, about 200 000 means near-linear.
6. **Is it two problems joined together?** Solve the part you can and ask what the rest needs.
7. **Has the box run out?** Take the first hint only, then try for 15 to 20 minutes, then read the editorial, close it and write the code.

### A section map for the sweep

The local catalog groups the named problems by CSES section. Open this map only after your own first attempt. A section tells you where to look, not which idea a given problem needs.

| Section | Read first if stuck | Later or deeper |
|:---|:---|:---|
| Mathematics | [[NT-03]], [[CMB-02]] | [[NT-05]], [[NT-06]], [[CMB-05]], [[GAM-01]] |
| String Algorithms | [[STR-01]], [[STR-02]] | [[STR-03]], [[STR-04]], [[STR-05]] |
| Advanced Techniques | [[SRC-07]] | [[SRC-09]], [[BITS-03]], [[DS-16]], [[DP-08]], [[ALG-04]] |
| Counting Problems | [[CMB-01]], [[CMB-02]] | [[CMB-04]], [[CMB-05]], [[DP-06]] |
| Additional Problems | [[CON-04]] | then the row of the section the problem resembles |

The full map for all eighteen sections is [[CON-06.02]].

### A script for one mixed day

On a mixed day the tags stay hidden. Open the first problem in your fixed order. Write the shapes and limits in the margin of your notebook. Spend ten minutes on small cases before you choose a method. When you choose, write one line: "I think this is X because Y." That line is your guess.

After the box, compare the guess with the truth and add the signal to your log. After a week you will have a list of guesses. If most misses share one signal, that is your weak spot, and it is a better target than any topic name.

### What each kind of day is for

- **Mixed set (16 days).** Practise recognition. Order the three problems by how quickly you expect to finish.
- **Re-solve (8 days).** Start from a blank file. If you cannot rebuild a solution, the outcome is not A.
- **Virtual contest (8 days).** Read everything in the first ten minutes. Upsolve one problem afterwards.
- **Weak spot (8 days).** Choose from the log, not from mood.

### What a day of the sweep can look like

Here is one plan for a day with three named problems. It is an example, not a rule.

1. Spend the first five minutes reading all three statements. Write the shapes and limits of each.
2. Order them by how much you already know about the data. Start with the one whose limits point somewhere.
3. Run one full box. Stop when it ends, even if the idea feels close.
4. Spend the next box on the second problem.
5. Use what is left for one hint on a stuck problem, then the log.

The reading step costs little and often pays twice. While you work on the first problem, the other two stay in the back of your mind, and an idea may arrive on its own.

### Two questions to ask after solving

**What told me the method?** Write the single fact: a limit, a word in the statement, or a pattern in small cases. If nothing told you, and you found it by trying things, write that too.

**What would have told me sooner?** This is the line that changes your next problem. "Compare the limit with the number of subsets" is useful. "Think harder" is not.

### If the sweep falls behind

The sweep days are few and some problems take far longer than others. Do not add yesterday's work on top of today's. Keep the order of the list, give each skipped problem a date, and use the checkpoint week that starts on day 1184. If more than a third of the rows are still open near the end, choose which ones matter: redos the plan marked, then problems whose section you keep missing.

## Cheat card

- **Blocks:** 120 (days 1107 to 1125), 121 (days 1128 to 1181).
- **Block 120:** 12 CSES days (36 problems), 3 Codeforces days, 2 contests, 2 review days.
- **Block 121:** 40 study days: mixed 16, re-solve 8, virtual 8, weak spot 8; also 7 contests and 7 reviews.
- **Order:** shapes, limits, restate, small cases, brute force, guess, prove, log.
- **Box:** 60 minutes; a full fight costs about 105.
- **Returns:** after 3 and 10 days, never on a contest day.
- **Three common bugs:** naming a method from the story; trusting a short table; letting one problem eat the day.

![Of the 36 named problems, 20 are Additional Problems I, 6 Counting, 5 Mathematics and 5 from four other sections.](img/block.svg)

### Practice assignment · Three programs

Each task uses one skill from the lesson: keeping the log honest, turning a small-case rule into a proof, and reading a limit to choose a method. All three are original. Try task 01 first. The other two are folded so that you do not see them early.

#### 01 · Return days that skip contests

You keep a sweep log. A problem solved with a hint (`H`) or after the editorial (`E`) comes back 3 days later and 10 days later. A return that lands on a contest day moves forward to the next day that is not a contest day.

**Input.** Two integers `c` and `m`. Then `c` contest days. Then `m` lines, each a day and an outcome letter `A`, `H`, `E` or `S`.

**Output.** For each `H` or `E` line, the two return days. For `A` or `S`, a single `-`.

**Limits.** `0 ≤ c ≤ 1000`, `1 ≤ m ≤ 1000`, days up to `10^6`.

**Sample**

```input
3 4
1112 1119 1126
1109 H
1116 E
1110 A
1111 S
```

```output
1113 1120
1120 1127
-
-
```

Day 1109 plus 3 is 1112, a contest day, so it moves to 1113. Day 1109 plus 10 is 1119, also a contest day, so it moves to 1120.

<details>
<summary>Hint</summary>

Two contest days can be next to each other. One check is not enough.

</details>

<details>
<summary>Check yourself on the edges</summary>

Three contest days in a row:

```input
3 1
8 9 10
5 E
```

```output
11 15
```

Two returns, two different blocks of contests:

```input
2 2
20 21
10 E
17 H
```

```output
13 22
22 27
```

</details>

<details>
<summary>Task 02 · Labels that are not a repeat</summary>

A word of `n` letters is a **repeat** if it is a shorter block written two or more times, such as `abab` or `aaa`. Count the words of length `n` over `k` letters that are not a repeat, modulo 998244353.

**Input.** `k` and `q`, then `q` values of `n`.

**Output.** One count per line.

**Limits.** `1 ≤ k ≤ 10^9`, `1 ≤ q ≤ 1000`, `1 ≤ n ≤ 200 000`.

**Sample**

```input
2 3
1
4
6
```

```output
2
12
54
```

With two letters and length 4, there are 16 words. Four are repeats (`aaaa`, `abab`, `baba`, `bbbb`), so 12 remain.

<details>
<summary>Hint</summary>

Every word is its smallest block written some number of times. What can that block look like?

</details>

<details>
<summary>Check yourself on the edges</summary>

One letter:

```input
1 3
1
2
12
```

```output
1
0
0
```

A large alphabet, where the subtraction can go below zero:

```input
998244352 2
2
3
```

```output
2
0
```

</details>

</details>

<details>
<summary>Task 03 · One banner for every slogan</summary>

A banner must contain every slogan as a contiguous piece. Print the length of the shortest possible banner.

**Input.** `n`, then `n` words of lowercase letters.

**Output.** One number.

**Limits.** `1 ≤ n ≤ 14`, each word has 1 to 100 letters. Words may be equal or lie inside one another.

**Sample**

```input
3
abc
cde
eab
```

```output
6
```

The banner `eabcde` holds all three and has 6 letters. No shorter string does.

<details>
<summary>Hint</summary>

Look at the limit on `n`. Then ask what you need to remember about a half-built banner.

</details>

<details>
<summary>Check yourself on the edges</summary>

Equal words:

```input
3
ab
ab
ab
```

```output
2
```

One word inside another:

```input
2
abcd
bc
```

```output
4
```

Joining the pair that overlaps most is not always best:

```input
3
cabab
babab
ababc
```

```output
8
```

</details>

</details>

### Where to return if you get stuck

- Return dates and outcome codes, for task 01: [[CON-06.03]].
- Counting by the smallest piece, for task 02: [[CON-10.01]].
- States over subsets, for task 03: [[DP-04]].
