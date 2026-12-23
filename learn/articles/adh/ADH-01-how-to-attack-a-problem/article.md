## The 60-second version

Every problem goes through **four phases**, named by the mathematician George Pólya: **understand** the problem, **find a plan**, **carry out** the plan, **look back**. Most failures come from skipping one: coding before understanding, coding a plan nobody checked, or closing the problem at Accepted without learning from it.

For contest problems the phases become a **routine**:
1. Read the statement twice: once for the story, once for every word and limit.
2. Work the samples by hand. If you cannot get the sample output, you have not understood the problem.
3. Write down the brute-force idea and how slow it is.
4. Try small cases, n = 1, 2, 3, 4, by hand and with the brute force.
5. Look for a pattern, and ask why it holds.
6. State the idea in one sentence, and the reason in one more.
7. Hunt for a counterexample: tiny inputs, ties, extremes.
8. Code it, checking each part against the plan.
9. Test the samples, your small cases and the extremes.
10. Look back: what was the key step, what was the trap? One line in the Lessons log.

When no plan comes, ask the **plan questions**: what kind of answer is it, and have I solved one like it? Can I work backwards from the goal? Solve a special case, a more general case, a part? Go back to the definitions? Did I use all the data?

When you are stuck, climb the **stuck ladder**: reread and check the limits; small examples; a brute force; ask which topic the limit allows; after the time box, read only the first hint; try 15–20 more minutes; then read the editorial, close it and write the solution from memory; add a line to the Lessons log.

## Use this when

**You open a new problem.** Always. Run the routine of [[ADH-01.01]], even on easy problems, until it runs by itself.

**The statement is long, tricky or unclear.**
- Write it as Input, Output, Rules and Limits; work the sample; build a tiny input where two readings disagree ([[ADH-01.02]]).
- Watch the small words: subarray or subsequence, distinct, at most, the order of events, the number of test cases, the sum of n.

**You understand the problem but have no idea.**
- Make it small: tables for n = 1 to 8, differences, known sequences, "why?" ([[ADH-01.03]]).
- Make it easier: smaller numbers, fewer rules, "nice" values like 9, 99, 999.
- Ask the plan questions: related problem, work backwards, special or general case, definitions, unused data, the modelling words ([[ADH-01.04]]).

**You have an idea but are not sure it is right.**
- Say it in one sentence with its reason. Attack it: think small, think exhaustively, hunt the weakness, go for a tie, seek extremes. Let a brute force try every tiny input ([[ADH-01.05]]).
- Estimate the cost before coding: about 10^8 simple steps per second.

**You got Wrong Answer.**
- Compare with the brute force on small inputs. A clean tiny input that differs means the idea is wrong; a difference only at an edge usually means the code is wrong ([[ADH-01.05]]).

**You got Accepted.**
- Check it another way, reuse the method on a variation, read other solutions, and write the Lessons log line: trigger, idea, trap ([[ADH-01.06]]).

**You have been stuck for a while.**
- Diagnose the phase, vary your attempts, solve an easier problem, then follow the stuck ladder and read editorials in layers ([[ADH-01.07]]).

**Not this article:**
- Turning practice into progress over months (time boxes as a habit, upsolving every contest, the Rating log): CON-02 (How to practise).
- Debugging tools and a full stress-testing set-up: CON-03 and CON-08.
- The full constraint table and counting steps: CPX-01 (Time complexity).
- Writing proofs (induction, contradiction, exchange arguments): MTH-02 (Proof basics).
- Constructive problems ("print any valid answer"), pictures, recasting and symmetry in depth: ADH-03 and ADH-06.

## When you're stuck on a problem like this

Ask these in order. Stop at the first one that gives you something to do.

1. **Can I produce the sample output by hand?** If not, the problem is not understood yet. Reread slowly, word by word.
2. **What exactly are the unknown, the data and the rules?** Write them in three lines, without the story.
3. **What do the limits allow?** n ≤ 10, 20, 500, 5,000, 2·10^5, 10^7 each point to a method. Do the values need `long long`?
4. **What is the brute force, and where does it waste time?** The waste often shows the plan.
5. **What happens for n = 1, 2, 3, 4?** Put the answers in a table. Look at differences, ratios, parity, known sequences.
6. **Why does the pattern hold?** Find the reason in the problem itself, or do not trust the pattern yet.
7. **What kind of answer is it, and have I solved one like it?** Use its result, or its method with a small change.
8. **Can I work backwards?** What must the last step look like? What gives the answer in one step?
9. **Is the opposite easier?** Count what you do not want and subtract.
10. **Can I solve a special case, a more general case, or a part?** Then grow it back.
11. **Did I use every fact in the statement?** An unused fact is often the key.
12. **Where could my idea break?** Tiny inputs, ties, negatives, zeros, the largest values. Does the brute force agree on all small inputs?
13. **Has the time box run out?** Then read only the first hint, and try again for 15–20 minutes.
14. **Can I write the editorial's solution from memory?** If not, reread only the part you could not write.

## Cheat card

**When.** Every problem: before coding, when stuck, after a wrong answer, after Accepted.

**The routine.**
1. Read twice. 2. Samples by hand. 3. Brute-force idea and its cost. 4. Small cases. 5. Pattern and why. 6. Idea and reason in two sentences. 7. Counterexample hunt. 8. Code against the plan. 9. Test samples, small cases, extremes. 10. Lesson.

**The four phases and their key questions.**

| Phase | Key questions |
|---|---|
| Understand | What is the unknown? What are the data? What are the rules? Can I do the sample? |
| Plan | Seen it before? Work backwards? Special case, general case, a part? Definitions? All data used? |
| Carry out | Does each piece of code match the plan? Can I see each step is right? |
| Look back | Checked another way? Size and extremes? Reuse? What goes in the log? |

**Counterexample moves.** Think small. Think exhaustively. Hunt the weakness. Go for a tie. Seek extremes. Shrink every counterexample until each part matters.

**Limits as clues (about 10^8 steps per second).**

| Largest n | Fits in about a second |
|---:|---|
| 10 | all n! orders |
| 20 | all 2^n subsets |
| 500 | O(n³) |
| 5,000 | O(n²) |
| 2·10^5 | O(n log n) |
| 10^7 | O(n) |

**The stuck ladder.** Reread, check limits → 3–4 small examples by hand → brute force → which topic, what does n allow? → time box over: first hint only → 15–20 more minutes → editorial, close it, write from memory → Lessons log line.

**Lessons log line.** Trigger (what in the statement should remind you) · Idea (one sentence) · Trap (what went wrong or nearly did).

**Snippets.** `evenpairs.brute.cpp` (the shape of a brute force: try every pair, count in `long long`), `squares.brute.cpp` (try every size and position to fill a small-case table), `product.teach.cpp` (an idea fixed by its counterexample: compare the two largest and the two smallest).

**The three most common mistakes.**
1. **Coding before understanding.** The sample was never worked by hand, so a misreading went straight into the code.
2. **Trusting an unchecked idea.** "It passes the samples" or "the pattern held four times" is not a reason. Hunt for a counterexample and compare with a brute force.
3. **Reading the whole editorial at the first wall, and never rewriting it.** Use the time box, take one hint, and finish with a solution written from memory.

### Practice assignment · Three problems

Each task asks for one complete C++20 program, but the program is the small part. Work through the routine **on paper** first: sample by hand, brute-force idea, small cases, a reason, a hunt for a counterexample. Task 01 needs a pattern, task 02 an attack on a tempting rule, and task 03 care with extreme values. Plan about an hour for all three.

**Run your code locally.** Open `learn/work/ADH-01/Practice`, write your solution in `01.cpp` (through `03.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Every rectangle

A sheet has `n` rows and `n` columns of unit squares (`1 ≤ n ≤ 60000`). Along its lines you can trace rectangles of every size, and squares count as rectangles too. Read `n` and print how many rectangles there are.

**Sample input**

```input
2
```

**Sample output**

```output
9
```

<details class="spoiler">
<summary>Hint for 01</summary>

Count by hand for n = 1, 2 and 3. You should get 1, 9 and 36. Which numbers have these as their squares? Then look for the reason: a rectangle is fixed by its left and right border and by its upper and lower border. In how many ways can you choose two of `n + 1` lines? Check the size for n = 60000 before you pick a type.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — The smallest sheet

```input
1
```

```output
1
```

**Test 2** — Another case you can count by hand

```input
3
```

```output
36
```

**Test 3** — Beyond 32 bits

```input
1000
```

```output
250500250000
```

**Test 4** — The upper limit

```input
60000
```

```output
3240108000900000000
```

</details>

#### 02 · Fewest stamps

A post office sells stamps of 1, 7 and 10 cents. Read `n` (`0 ≤ n ≤ 10^6`) and print the fewest stamps whose values add up to exactly `n` cents.

**Sample input**

```input
14
```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 02</summary>

The rule "always take the largest stamp that fits" is tempting. Attack it with small amounts before you code it: try 14. A safe way is a table: the fewest stamps for an amount is 1 plus the smallest of the values for `n - 1`, `n - 7` and `n - 10`, where they exist. Then use the table to see where the tempting rule fails.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Nothing to pay

```input
0
```

```output
0
```

**Test 2** — Only small stamps fit

```input
6
```

```output
6
```

**Test 3** — Several sevens and a ten

```input
31
```

```output
4
```

**Test 4** — The upper limit

```input
1000000
```

```output
100000
```

</details>

#### 03 · Product of three

Read `n` (`3 ≤ n ≤ 2·10^5`) and then `n` integers between `-10^6` and `10^6`. Choose three of them at different positions so that their product is as large as possible. Print that product.

**Sample input**

```input
5
-10 -9 1 2 3
```

**Sample output**

```output
270
```

<details class="spoiler">
<summary>Hint for 03</summary>

"The three largest" is the first idea. Look for a small counterexample with negative numbers. Two negatives give a positive, so the two smallest numbers can matter. Which third number would you put beside them? Then compare the two candidates. Test the case in which all numbers are negative: does your rule still hold there, and why?

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — All numbers negative

```input
4
-1 -2 -3 -4
```

```output
-6
```

**Test 2** — A zero is the best you can do

```input
3
-5 0 7
```

```output
0
```

**Test 3** — The three largest win

```input
6
1 2 3 4 5 -1
```

```output
60
```

**Test 4** — The extreme limits

```input
4
-1000000 -1000000 1000000 0
```

```output
1000000000000000000
```

</details>

#### Where to return if you get stuck

For 01, make a table as in [[ADH-01.03]]. For 02, use the counterexample moves of [[ADH-01.05]]. For 03, go through the look-back list of [[ADH-01.06]]. If nothing helps, climb the ladder in [[ADH-01.07]].
