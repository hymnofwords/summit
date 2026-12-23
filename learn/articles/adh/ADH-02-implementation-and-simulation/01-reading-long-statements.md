---
id: ADH-02.01
title: "Reading long statements"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["reading long statements", "long problem statement", "implementation problem", "rule list", "numbered rules", "boundary words", "at least and more than", "sample by hand", "what the statement leaves out", "reading in passes", "statement traps", "units and indexing", "the sample is a test"]
---

### When the algorithm is already written down

Some problems have no clever idea. The statement tells you exactly what to do, rule by rule, and your job is to do it without a slip. These are called **implementation problems**. They look easy because nothing in them needs a new technique, and they are easy to fail for the same reason: the difficulty has moved from *finding* the method to *reading it correctly* and *coding it without a mistake*.

A well-known textbook on problem solving reports a long ranking-system problem from a university contest. It was the second most solved problem of the day, yet it had the worst success ratio: teams needed 3.59 attempts on average to get it accepted, and none of the top six teams got it right the first time (*Principles of Algorithmic Problem Solving*, chapter 4). Nobody lacked an algorithm. They lacked a careful reading, and each wrong attempt cost minutes and a penalty.

This section is about the first half of the cure: **how to read a long statement so that the code you write later is the code the statement asks for**. The second half, turning each rule into code, is [[ADH-02.02]]. The general routine for understanding any problem is in [[ADH-01.02]]. This section applies it to the case where the text is long, the rules are many and the cost of a misreading is high.

> [!picture]
> **Everyday picture: a flat-pack furniture manual.** You open the box and find a long sheet. It has a parts list, a numbered list of steps and a picture of the finished cupboard on the front. Nobody builds the cupboard by skimming. You count the parts first, follow the steps in order, and compare the result with the picture. If a screw is left over at the end, you know a step was skipped, and you go back before the shelf collapses.
>
> | In the manual | In the statement |
> |---|---|
> | the parts list | the **input** and its limits: what is given, in what order, how big |
> | the numbered steps | the **rules**, in the order the statement gives them |
> | the picture on the box | the **output** and its exact format |
> | the sample assembly drawn in the manual | the **sample**: a worked case you can check by hand |
> | a spare screw | a **detail you skipped**: a number, a condition or a word that you did not use |
> | counting the parts before starting | reading the constraints before choosing integer types |

![A flat-pack manual in three panels: a parts list for the input and its limits, numbered steps for the rules in order, and a picture on the box for the output. A spare screw on the table stands for a skipped detail.](img/flatpack.svg)

### The idea in plain words

Read a long statement in **three passes**, and do not write code until the third is finished.

1. **Pass one: the shape.** Read for the story only. Say aloud, in one sentence each, what goes in, what comes out and what the program has to do. If you cannot, the shape is not clear yet. Do not try to follow every rule on this pass.
2. **Pass two: the pencil.** Read again slowly with a pencil. Number every rule. Underline every number, every unit and every **boundary word** (*at least*, *more than*, *from*, *until*, *every*, *each*, *only if*, *unless*, *otherwise*). Circle anything that says *what happens first*. Write the rules on your scrap paper as a short numbered list in your own words.
3. **Pass three: the sample.** Take the sample input and compute the sample output **by hand, using your rule list**. If your list gives a different answer, the list is wrong, and finding out now costs one minute instead of one wrong submission.

After the third pass ask: **which detail have I not used?** In a good statement every sentence is there for a reason. A sentence that does not appear in your rule list is a spare screw.

### The precise version

Here is a statement in the style of an implementation problem. The rules are my own, written for this article.

> **Library fines.** A library lends each book for 14 days. A book that is returned after its due date is *late*, and the number of late days is the number of days after the due date. The library charges a fine for late books by these rules.
>
> - The first 3 late days are free.
> - Late days 4 to 10 cost 2 coins per day.
> - From late day 11 on, each late day costs 5 coins.
> - The fine for one book never exceeds the price of that book.
> - A member of the library pays half of the fine, rounded down. The discount is applied after the cap.
>
> **Input.** The first line holds an integer *n*, the number of books. Each of the next *n* lines holds three integers: the price of the book, the number of late days (0 if it was on time), and *m*, which is 1 if the borrower is a member and 0 otherwise.
>
> **Output.** One integer: the total fine for all books.

Pass one gives the shape: *a list of books goes in, a total of fines comes out, and a fine depends on the lateness, the price and membership*. Pass two gives this rule list on paper:

1. late days = the number given (0 means no fine);
2. days 1–3: 0 each;
3. days 4–10: 2 each (that is 7 days at most);
4. days 11 and on: 5 each;
5. fine = min(fine, price);
6. if member: fine = fine / 2 (integer division), **after** step 5;
7. answer = the sum over all books.

The boundary words did most of the work here. *The first 3* means days 1, 2 and 3. *4 to 10* includes both ends, so there are 7 paid days at the lower rate. *From 11 on* has no upper end. *Never exceeds* means the cap is `min`. *After the cap* fixes the order of steps 5 and 6. The code mirrors the list line for line:

{{code: ADH-02/fines.cpp region=fine}}

The helper `fine` is the whole of the logic. The reading side is a count followed by that many records, and the loop only reads them and adds:

{{code: ADH-02/snippets.cpp region=read-input}}

The reading function and `fine` meet in a three-line `main`. The table below was printed by the program for a book that costs 20 coins. Read it as the check that the three tiers and the cap meet where the statement says they do:

{{trace: ADH-02/fines.trace.md}}

Look at the rows for 3 and 4 days late: the fine jumps from 0 to 2, which is the end of the free period. The rows for 11, 12 and 13 show the second tier taking over and then the cap at 20 holding the fine flat. The last column shows a member's half, rounded down: 19 becomes 9, and 24 becomes 20 and then 10.

### Example 1 · Turning the pencil pass into questions

A reading pass is not finished when you understand the text. It is finished when you have *listed what the text does not say*. For the library statement, the questions are:

- Can a book be returned **early**? The statement says "number of late days (0 if it was on time)", so the input never has a negative number. If it could, `max(0, …)` would be needed.
- Is the cap applied to **each book** or to the **total**? "For one book" answers it: per book.
- Is the member discount applied before or after the cap? "After the cap" answers it, and the sample will confirm it.
- Is *half, rounded down* applied per book or on the total? The sentence says "of the fine", and the fine is per book, so per book. Halving the total would round differently (two books with fines of 3 and 3 give 1 + 1 = 2 per book but 3 for the total).
- How large can the answer be? The statement gives no limits yet, so you would look at the constraints: with *n* up to 200,000 books and prices up to 10⁹, the total can reach 2·10¹⁴, which needs `long long` ([[LNG-04]]).

Each question is a place where two programmers could write two different programs from the same text. If the statement answers it, write the answer next to the rule. If it does not, the **sample** and the **constraints** are the only evidence you have, and the next example uses the first of them.

### Example 2 · The sample as the referee

The sample for the library statement is one book: price 20, 12 days late, a member. The expected fine is 10. Compute it by hand with the rule list:

- late days 12: days 1–3 free, days 4–10 are 7 days at 2 coins, that is 14, days 11 and 12 are 2 days at 5 coins, that is 10, so the raw fine is 24;
- cap at the price: min(24, 20) = 20;
- member: 20 / 2 = 10.

The answer is 10, as the sample says. Now try the **wrong order**: halve first, then cap. 24 / 2 = 12, and min(12, 20) = 12. The sample says 10, so that reading is rejected, even if the sentence "after the cap" had been missing. A sample that was chosen by the setter often exists to settle exactly such a doubt.

Put this to work before you write the main program. Turn the sample into asserts:

{{code: ADH-02/snippets.cpp region=sample-first}}

If an assert fails, your reading is wrong, and you know it before the program has a single other line. The two extra asserts check the edges of the free period: day 3 costs nothing and day 4 costs 2. Edges that sit exactly on a boundary word are where programs most often disagree with statements.

### Example 3 · A short statement with four traps

Length is not the only danger. Here is a short one.

> A shop opens at 09:30 and closes at 17:00. Customers arrive at times given as `hh:mm`. Print the number of customers who arrive *strictly before the first hour* of opening has passed, or `-1` if nobody does.

Walk the pencil pass over it:

- **Units.** Times are `hh:mm`. Compare them as minutes since midnight (`h * 60 + m`), or the string `10:05` will compare wrongly against `9:30` if hours have no leading zero.
- **Boundary word.** *Strictly before the first hour has passed* means the arrival minute is less than 09:30 + 60 minutes = 10:30. An arrival at exactly 10:30 does not count.
- **A hidden condition.** Is a customer who arrives at 09:00, before opening, counted? The statement says "arrive" and "before the first hour has passed". Nothing says the shop must be open. This is a real ambiguity: a careful setter writes "arrive *while the shop is open* and ...". Without that, ask yourself what the sample shows, and look for a sample with an early arrival.
- **The special output.** `-1` replaces a count of zero. A count of zero is a valid number but the statement forbids printing it. A program that prints 0 is wrong, even if its logic is perfect.

The lesson is not about shops. It is that a short text can hold four traps, and the pencil pass finds them in about two minutes. Reading *slowly* here costs much less than being wrong.

> [!why]
> **Why three passes work.** Your attention is limited. If you read a long text once, with code on your mind, you collect the first idea you meet and stop checking it. Splitting the reading by purpose gives each pass one job: the first builds a frame, the second fills it in with exact numbers and words, the third tests it. The third pass matters most, because it replaces your belief about the statement with an observation. If your rule list gives the sample's answer, you have evidence that the list is at least consistent with the setter's. If it does not, you found a bug without writing any code.

### What it costs

A careful reading of a long statement takes three to six minutes. Writing the rule list takes two more. In a contest that feels like a lot, and the price of skipping it is higher. A wrong submission on a problem that you "know how to do" costs the time to find the bug (usually ten minutes or more, because the code looks right) and, in many contests, a penalty. The pencil pass is the cheapest debugging you will do.

The cost of the **input reading** is in the types, not the time. Read the constraints for each number in the statement and choose the type before you write the first line: a price that reaches 10⁹ summed over 2·10⁵ books needs 64 bits ([[LNG-04.02]], [[CPX-01.04]]).

### Where the picture breaks

The manual is a good picture, and it is kinder than a statement in four ways:

- **A manual is tested.** Someone built the cupboard from it. A contest statement is also tested, and still a statement can be vague in a corner the setter did not think about. When that happens you cannot ask the writer (in most contests you can send a clarification, but the answer is slow).
- **The manual's steps never conflict.** Rules in a statement can overlap, and the statement then gives a priority ("the discount is applied after the cap"). Missing that sentence is easy.
- **A spare screw is visible.** A skipped sentence in a text is not. The habit of asking "which detail did I not use?" is the replacement for seeing the screw.
- **A manual has pictures.** A statement has the sample, and the sample is small. It rarely covers the edge cases, so make your own ([[CON-03.06]]).

### Common mistakes

> [!watch]
> **Reading once, coding at once.** Symptom: the first submission is wrong and you re-read the statement for the first time afterwards. Cause: the first idea felt complete. Fix: do the three passes before the first line of code, however simple the problem looks.

> [!watch]
> **Boundary words read as their opposites.** Symptom: *more than 10* coded as `>= 10`, or *at most 10* coded as `< 10`. Cause: reading by sense, not by symbol. Fix: write the word and its symbol next to each other in your rule list: "more than 10 → `> 10`".

> [!watch]
> **Keeping the rule list in your head.** Symptom: you forget a rule on the fifth page of a long statement and code only six of seven. Cause: no written list. Fix: write the numbered list on paper, tick each rule when it is in the code.

> [!watch]
> **Ignoring units.** Symptom: minutes mixed with hours, or coins with cents. Cause: treating the input as plain numbers. Fix: next to each number write its unit, and convert to one unit before the logic starts.

> [!watch]
> **Wrong order of rules that overlap.** Symptom: the answer is close to the sample and off by a few. Cause: cap and discount, or discount and tax, in the wrong order. Fix: look for the words *before*, *after*, *then* and *of the result*, and check the order against the sample by hand.

> [!watch]
> **Not reading the output format.** Symptom: correct numbers rejected as wrong answers. Cause: a missing `-1`, wrong case of `YES`, or two numbers on a line when two lines were wanted. Fix: copy the output line of the statement into a comment before you write the print.

> [!watch] **Taking an example for a rule.** Symptom: the program fits the sample and nothing else. Cause: the statement says "for instance, 3 friends pay 4 euros each", and you build the 3 or the 4 into the code. Fix: mark in the text what is a rule and what is only an illustration. Every number in your code must come from the input or from a rule.


### Check yourself

1. **Q1:** What are the three passes, and what is the single job of each?

<details class="answer">
<summary>Show answer</summary>

Pass one builds the shape (input, output, goal). Pass two numbers the rules and marks the numbers, units and boundary words. Pass three computes the sample by hand with the rule list and compares.

</details>

2. **Q2:** The statement says "the first 5 days are free". On which days does a fee apply?

<details class="answer">
<summary>Show answer</summary>

From day 6 on. Days 1, 2, 3, 4 and 5 are free. In code, a fee is charged for `day > 5`, or the number of paid days is `max(0, days - 5)`.

</details>

3. **Q3:** Why can the sample settle whether to cap before or after halving?

<details class="answer">
<summary>Show answer</summary>

The two orders give different results on a suitable case. If the sample is such a case, only one reading produces the printed answer, so the sample acts as the referee.

</details>

4. **Q4:** A price can reach 10⁹ and there can be 2·10⁵ books. Which type holds the total?

<details class="answer">
<summary>Show answer</summary>

Use `long long` for the running total from the first addition. The maximum is `200,000 · 1,000,000,000 = 200,000,000,000,000`. Each price fits a signed 32-bit integer, but the sum of just three maximum prices already exceeds its range.

</details>

5. **Q5:** You finish the rule list and one sentence of the statement is not used anywhere. What do you do?

<details class="answer">
<summary>Show answer</summary>

Treat it as a spare screw. Read the sentence again and find the rule it adds or the case it excludes. Do not code until every sentence is used or you can explain why it is background only.

</details>

6. **Q6:** The statement says "members pay half, but at least 2 euros". What does a member pay for 10, for 3 and for 1 euro? Which question should you ask about the last case?

<details class="answer">
<summary>Answer</summary>

5, 2 and 2. For 1 euro the member would pay **more** than the normal price. So ask whether the minimum also holds when the price itself is lower, and look for a sample or a sentence that decides it.

</details>

### Variants and extensions

- **Multiple test cases.** A statement may start with `t`. Reset every counter at the start of each case ([[LNG-03.03]]).
- **Statements with a story.** A long story often hides a short rule. Strip the names and keep the quantities: *who* does what to *which* numbers.
- **Statements with pictures or tables.** Copy the table into a comment, as data, and check one row by hand.
- **Interactive problems.** The statement describes a protocol. The rule list becomes a list of messages and what to send in reply (a later article).
- **Statements in another language or translated.** Boundary words are the first to be translated badly. Trust the sample over the sentence when they disagree, and send a clarification if the contest allows it.
- **Rewriting the statement.** For a very long problem, rewrite it as a half-page of your own words with all numbers kept. Your rewrite is the rule list.

### What to practise next

- **Drill 1:** take a statement of about 15 lines from an old contest at your level, and write only the rule list and the questions the text leaves open. Do not code.
- **Drill 2:** add a line to a statement you know, "the discount is applied before the cap", and recompute the sample. See how many answers change.
- **Drill 3:** after each solved problem, write down the boundary words it had and the symbol each became.

### Quick recap

- In an implementation problem the algorithm is given, so the work is reading it correctly.
- Read in three passes: shape, pencil, sample by hand. Code only after the third.
- Number the rules, write units, and turn each boundary word into a symbol.
- Check the sample against your rule list before writing code, and put it into asserts.
- A sentence you did not use is a spare screw: go back and find the rule it carries.
- Choose integer types from the constraints before the first line.
