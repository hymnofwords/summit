---
id: ADH-01.02
title: "Phase 1: understand the problem"
level: L2
hard: false
prereqs: [LNG-10]
cues: ["I misread the problem", "my answer differs from the sample output", "what exactly is the input", "subarray or subsequence", "multiple test cases", "sum of n over all test cases", "read the statement carefully", "what does the limit on n allow", "the statement is long and confusing"]
---
> [!story] The wrong question, answered well
> A programmer once phoned an expert with a simple question: "How do I sort a file on disk?" The expert explained a disk sort that would take a week to write. Only later, by asking more questions, did they learn the real situation: about ten million numbers, all different, each below ten million, and roughly one megabyte of memory free. With those facts the job shrank to a few dozen lines that ran in about ten seconds. The first answer was correct, but it answered the wrong question.
>
> Contest problems do the same thing to you on purpose. A small word like "distinct", "subsequence" or "at most" changes the whole problem. A limit like n ≤ 20 tells you the intended method. This section is about getting the question right before you try to answer it.

### The picture: a tailor taking an order

> [!picture] Measure twice, cut once
> A tailor making a suit does not start cutting cloth when you say "I need a suit". They first find out **what** to make (a suit for a wedding, light fabric, two buttons), take your **measurements**, note the **rules** (it must be ready by Friday, it must fit a phone in the inside pocket), and repeat the order back to you. Only then do they cut. Cloth that is cut wrong cannot be uncut.
>
> | At the tailor | In a problem |
> |---|---|
> | What to make | The **unknown**: what the output must be |
> | Your measurements | The **data**: the input values |
> | "Ready by Friday", "fits a phone" | The **condition**: the rules connecting input and output |
> | The size of the shop's largest roll of cloth | The **limits**: how big n and the values can get |
> | Repeating the order back to you | Restating the problem in your own words |
> | A trial fitting with pins | Working the sample by hand before coding |
> | "Measure twice, cut once" | Read twice, code once |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

Pólya's first questions are three: **What is the unknown? What are the data? What is the condition?** In contest language: what must I print, what am I given, and what rules connect them? Add a fourth: **how big can everything be?**

Understanding means you can answer all four in your own words, without the story, and you can produce the sample output yourself. Until then, any idea you have is an idea about a problem you made up.

### A tiny example by hand

A statement says: "Mira writes down the height of each tree along a road. Print how many times the height changes." The sample input is 4 4 7 4 9 and the sample output is 3.

"How many times the height changes" can be read two ways. Reading A: count neighbouring trees with different heights. Reading B: count the different heights and subtract one. A program computed both on the sample:

{{trace: ADH-01/read-heights.trace.md}}

Only reading A gives 3, so reading A is the intended one. One minute with the sample settled a question that could have cost a wrong submission. This is why the routine says: work the sample **before** you plan.

![Five trees and the two ways to count height changes](img/readings.svg)

### The precise version: understanding step by step

1. **Skim the Input and Output sections first.** They tell you the shape of the problem in seconds: one number or an array, one test or many, a number or a YES/NO.
2. **Read the whole statement for the story.** Get a rough feeling for what is going on.
3. **Read it again slowly, for every word.** Underline every rule and every number. Watch for small words that change everything: *distinct*, *at most*, *at least*, *subarray* (contiguous) versus *subsequence* (any order-keeping selection), *modulo*, *any valid answer*, *1-indexed*.
4. **Write it in three lines.** Input: … Output: … Rules: … Then add a fourth line, Limits: …
5. **Name things.** Give short names to the objects: n, aᵢ, c, the answer. A good name is short and suggests its meaning. Never use one name for two things.
6. **Separate the parts of the condition** and write each on its own line. A rule like "people leave, then people board, and the bus must never hold more than c" is three rules.
7. **Draw something.** A table, a number line, a small grid, arrows. Paper holds details your head drops.
8. **Read the limits as clues.** They tell you how fast the solution must be and how big the numbers get.
9. **Work the sample by hand.** If your result differs from the sample output, go back to step 3. Do not move on.
10. **Make one tiny test of your own**, especially an edge: n = 1, all values equal, no valid answer.
11. **Ask whether the condition can be met.** Can there be no answer (print −1)? Several answers (which one to print)? Is any rule there that you have not used?

For step 8, here is the short version of the table that CPX-01 (Time complexity) explains in full. It assumes roughly 10^8 simple steps per second.

| Largest n | Methods that fit in about a second |
|---:|---|
| 10 | try all n! orders |
| 20 | try all 2^n subsets |
| 500 | three nested loops, O(n³) |
| 5,000 | two nested loops, O(n²) |
| 2·10^5 | sorting or a tree structure, O(n log n) |
| 10^7 | one pass, O(n) |

Values matter too. Anything that can pass about 2·10^9 needs `long long`. Products of two values up to 10^9 reach 10^18, the edge of `long long`.

> [!booknote] Understanding in the books
> Pólya's list starts with "What is the unknown? What are the data? What is the condition?", then asks whether the condition can be met, whether it is enough, too much, or contradictory, and suggests drawing a figure, choosing notation and separating the parts of the condition [[book:POLYA:fm4.html|("How to Solve It" list)]]. The disk-sorting story is Bentley's opening column, which ends with a precise Input/Output/Constraints statement and the remark that defining the problem was most of the battle [[book:PEARLS:16|(pp. 3–7)]]. Sannemo's tip to skim the Input and Output sections first is in [[book:PAPS:16|(p. 4)]]. Skiena tells of a lottery program built on the wrong model: it covered far more combinations than needed, and a small example worked by hand with the customer would have exposed it [[book:ADM:39|(pp. 22–24)]].

### Why understanding comes first

> [!why] Why not start planning while still reading?
> Every later phase uses the problem as you understood it. A plan for a misread problem can be clever and still worthless. Worse, you will not find out until the verdict, because your own tests come from the same misreading. The sample is the only outside check you get before submitting, so it must be used at the start.
>
> Understanding also feeds the plan directly. The limits suggest the method. An unusual rule ("all values are distinct", "n is even") is often there because the solution needs it. Pólya's question "Did you use all the data?" works because contest problems carry almost no decoration: a fact that seems unused is often the key.

### Example: turning a story into Input, Output and Rules

Here is a full statement, the kind you meet at Codeforces Div. 3 level.

> *A bus makes n stops. At stop i, bᵢ passengers get off and then aᵢ passengers get on; passengers always leave before new ones board. The bus starts empty and holds at most c passengers. Print the number of the first stop after which the bus holds more than c passengers, or −1 if that never happens. There are t test cases. Limits: 1 ≤ t ≤ 10^4, the sum of n over all tests is at most 2·10^5, 1 ≤ c ≤ 10^18, 0 ≤ aᵢ, bᵢ ≤ 10^9, and bᵢ never exceeds the number of people on the bus.*

Written in three lines plus limits:

| Part | Content |
|---|---|
| Unknown (output) | For each test, the first stop number i (counting from 1) with load > c after stop i, or −1 |
| Data (input) | t; then for each test n, c and the pairs (bᵢ, aᵢ) |
| Rules | load starts at 0; at each stop, first subtract bᵢ, then add aᵢ; compare with c after the stop |
| Limits | sum of n ≤ 2·10^5, so O(n) per test is fine; load can reach 2·10^5 · 10^9 = 2·10^14, so `long long` |

Now the sample: n = 5, c = 10, stops (off, on) = (0, 6), (2, 5), (4, 3), (0, 6), (8, 2), expected output 4. A program worked it under the stated order and under the order a hasty reader might assume, everyone boarding first:

{{trace: ADH-01/read-bus.trace.md}}

The stated order gives 4, which matches. The hasty order gives 2. The clause "passengers always leave before new ones board" was half a line long, and it decides the answer. The sample confirms it, but only if you work it.

Notice what else the three lines caught. The output counts stops from 1, not 0. There is a −1 case. The load needs `long long`. And "the sum of n over all tests" means each test may be large, but all of them together are not, so you must not clear a big array for every test.

### Example: the reading the sample rules out

Go back to the trees. Suppose you had planned for reading B (different heights minus one): put all heights in a `set`, print its size minus one. On the sample that prints 2, not 3. If you never worked the sample, you would submit, fail on test 1, and still not know why. If you work it, the mismatch tells you that your reading is wrong, and the fix takes a minute.

There is a second lesson. When two readings exist, try to build a tiny input where they **disagree**, and check which one the sample supports. If the sample cannot tell them apart, read the statement again for a clue. In a real contest you can also ask the judges a clarification question; use it when the statement is truly unclear.

### Problems to find and problems to prove

Pólya distinguishes **problems to find** from **problems to prove**. In the first, you compute a number or build an object. In the second, you start with a **hypothesis** (what you may assume) and establish a **conclusion** (what you must show). Contest tasks often need both. If a statement guarantees a solution, you still have to explain why your method finds one. See MTH-02 (Proof basics).

Real-life problems are different again. A practical problem may hide what is really asked and may give too much or too little information, as in the disk-sorting story. There, you must ask questions until the problem is exact. A contest problem is already exact, which makes every word matter.

### Where the picture breaks

- **A tailor can ask you questions; a statement cannot be asked much.** In a contest, the sample is almost your only conversation with the setter. Clarification requests exist, but answers are short and slow.
- **A tailor measures one customer; your code meets hidden tests.** The suit only has to fit you. Your program must fit every input within the limits, including ones you never see. So "the sample works" is necessary but far from enough.
- **The customer may not know what they want.** That is the disk-sorting story, and it is real in jobs and projects. In contests the problem is precise; if it feels vague, you have not read closely enough.

### Mistakes and misconceptions

> [!watch] Subarray versus subsequence
> A **subarray** (also called a substring or segment) is contiguous: a[l..r]. A **subsequence** keeps the order but may skip elements. "Count subarrays with sum k" and "count subsequences with sum k" are completely different problems. Underline which one the statement says.

> [!watch] Forgetting multiple test cases
> Many statements start with t, the number of test cases. Code that solves one test and stops fails at once. Also look for "the sum of n over all test cases does not exceed …": it allows big single tests, but forbids work proportional to the maximum n for every test, such as clearing a 2·10^5 array t = 10^4 times.

> [!watch] Getting the output format slightly wrong
> Counting from 1 instead of 0, printing "Yes" when the statement says "YES", forgetting −1 for the impossible case, or printing all answers on one line when each should have its own. The sample output shows the exact format; copy it.

> [!watch] Missing the order of events inside a step
> "Leave, then board", "move, then check", "add, then take the maximum". The order inside one step often changes the answer, as the bus example shows. When a step has several actions, write them as a numbered list in the stated order.

> [!watch] Ignoring the size of the values
> Limits on n tell you the speed you need. Limits on the values tell you the type you need. Sums of up to 2·10^5 values of up to 10^9 reach 2·10^14, far beyond `int`. Check the largest possible answer during reading, not after a Wrong Answer.

> [!watch] Leaving a given fact unused
> "All numbers are distinct", "n is even", "the array is a permutation". If your plan never uses such a fact, either the fact is a hint you missed, or your plan solves a harder problem than needed. Ask Pólya's question: did I use all the data?

> [!watch] Reading "at most" and "at least" as the same
> "Use at most `k` colours" allows fewer. "Exactly `k`" does not. For `n = 3` and `k = 2` the first question has 8 colourings, the second only 6. Mark such words in the statement, and count one tiny case for both readings.

### Check yourself

**1. Find the unknown, data and condition.**
"Given a string s, print the length of its longest block of equal neighbouring letters." Write the three parts.

<details class="answer">
<summary>Answer</summary>

Unknown: one number, the length of the longest block. Data: the string s. Condition: a block is a run of consecutive equal letters, and we want the longest run. For "aabbbc" the answer is 3.

</details>

**2. Read the limits.**
A statement says n ≤ 18. Which method does that suggest, and why that number?

<details class="answer">
<summary>Answer</summary>

Trying all 2^n subsets: 2^18 = 262,144, and even with n work per subset that is about 5 million steps. A limit near 20 usually means the setter expects something exponential in n, such as subsets or bitmasks.

</details>

**3. Spot the reading.**
"Print the number of pairs of equal elements." For the array 5 5 5, a friend prints 1 ("one value appears more than once") and another prints 3. Which reading does each use, and how would you decide?

<details class="answer">
<summary>Answer</summary>

The first counts values that repeat; the second counts pairs of positions (i, j), i < j, with equal values: (1, 2), (1, 3), (2, 3). "Pairs of equal elements" usually means pairs of positions, but the sample decides. Build or find a sample where the two readings give different outputs and check.

</details>

**4. Predict the output.**
For the bus problem with c = 5 and stops (off, on) = (0, 3), (1, 4), (6, 0), what is printed?

<details class="answer">
<summary>Answer</summary>

Print 2, the first stop where the load exceeds 5. Stop 1 leaves 3 on board. At stop 2 the load goes from 3 to 2 after one passenger leaves, then to 6 after four board. At the last stop all six leave. Looking only at the final load would miss the earlier violation.

</details>

**5. Explain to a friend.**
Why work the sample by hand when the program will check it anyway?

<details class="answer">
<summary>Answer</summary>

Because the program checks your code, not your understanding. If you misread the problem, your program may match your misreading perfectly and still be wrong. Working the sample by hand, before planning, tests the reading itself, and a mismatch tells you exactly where to reread.

</details>

**6. What changes if …**
… the bus statement did not say who leaves first, and the sample output had been 2 instead of 4?

<details class="answer">
<summary>Answer</summary>

Then the intended order would be "board first, then leave", and the check must happen at the moment the load peaks: load + aᵢ before subtracting bᵢ. The trace's reading B column is exactly that rule. The sample would be your only evidence, so you would follow it.

</details>

### Variants and next steps

- **Small cases and patterns**, the next step after the sample: [[ADH-01.03]].
- **Very long statements with many rules** (simulation problems): ADH-02 (Implementation and simulation) turns each rule into code.
- **The full constraint table** and how to count steps: CPX-01 (Time complexity).
- **Recognising the type of a problem** from its limits and words: CON-04 (Recognising problem types).
