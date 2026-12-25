---
id: CON-04.01
title: "The classification table"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["the classification table", "how do I know what kind of problem this is", "problem type", "what does the statement ask", "shape of the data", "A1 A2 B C classification", "which technique fits this problem", "family of problems", "read a problem and name its type", "recognise a problem type", "I cannot tell what the problem is about", "problem types table", "classify before coding", "solved before fast or slow", "not seen yet"]
---

> [!story] Two ways to open a problem
> Two learners open the same new problem. The statement is half a page: a row of *n* numbers, a number *k*, and a question about the longest stretch in which something holds.
>
> The first learner reads it once and says, "This is a DP, I know it." She starts writing a table, gets stuck after twenty minutes, and starts again with a different table. She never writes down why she thought it was a DP. After an hour she has two half-finished programs and no idea which part of her guess was wrong.
>
> The second learner reads it twice and fills in three short lines on paper. *The answer is one number. The data is a row of up to 200,000 numbers. The limit allows about n log n steps, not n squared.* Then she asks which family of problems has that shape. Five minutes later she writes: "A stretch with a property, one pass, limits too large for all pairs: probably two pointers or prefix sums." She tries it on a small example, and it fits.
>
> The second learner was not smarter. She did not guess a type. She **read signals** and let them narrow the choice.

Recognising the type of a problem is a skill you can train, and a small table does most of the work. This section gives you the table: three questions to ask of every statement, a list of families with the Learn articles behind them, and a way to measure your own progress.

### The picture: a post office sorting frame

> [!picture] A post office sorting frame
> In a post office, letters arrive in one big heap. A clerk does not read each letter and think about it for a long time. The clerk looks at one thing, the postcode, and drops the letter into the right pigeonhole. The heap becomes twelve small piles. Each pile goes to a different van and a different driver. The clerk is fast because the frame is fixed and the signal (the postcode) is on the envelope.
>
> | At the post office | In problem solving |
> |---|---|
> | the heap of letters | the problems you meet |
> | the postcode on the envelope | the signals in the statement: what is asked, the data, the limits |
> | the pigeonholes | the families of problems (sorting, searching, counting, graphs and so on) |
> | the van and the driver | the technique and the Learn article that goes with the family |
> | a letter with no clear postcode | a problem that fits two families or none yet |
> | the clerk's speed | recognition: seeing the family in a minute, not in an hour |

![A sorting frame with six pigeonholes labelled by family. Three statements are shown above it with arrows to the pigeonholes they belong to.](img/pigeonholes.svg)

### The idea in plain words

Every statement contains the same three kinds of signal.

1. **What is asked.** The form of the answer: *a number* (count, sum, minimum, maximum), *yes or no*, *a position or a value*, *any valid arrangement*, or *the result of a process*.
2. **The shape of the data.** A row of numbers, a string, a grid, a set of pairs, a network of nodes and links, or a tree.
3. **The limits.** How big *n* is, how large the values are, how many questions, and the time limit ([[CON-04.02]] goes deep into this one).

The three together point to a handful of families. A "yes or no, on a network, with 100,000 nodes" and a "count of ways modulo a prime, on a row of numbers" are not in the same pigeonhole, even before you think about how to solve them.

**Do not name the technique yet.** At this stage the aim is a *family*, not an algorithm. A family narrows the search, and then you check it against a small example. If it fails, you move to the next family on the list, not to a random one.

### The table

The families below are the ones you meet in the first phases of the plan. The right-hand columns say which Learn articles teach the family. Later families (heavier graph algorithms, advanced structures) have their own articles further on.

| The statement asks | Typical signals | Family | Learn articles |
|---|---|---|---|
| Print the result of a process that is described step by step | long rules, small limits, a story with moves | implementation and simulation | [[LNG-07]], [[LNG-08]], [[ADH-02]] |
| Print any valid answer that satisfies some rules | "print any", "if there is no answer print -1" | constructive problems | [[ADH-03]], [[ADH-04]] |
| Try everything and report the best or the count | tiny limits (n up to about 10 or 20) | complete search | [[SRC-01]], [[SRC-04]] |
| Sort, then answer | pairs, intervals, "closest", "smallest" | sorting and greedy | [[LNG-15]], [[SRT-01]], [[GRD-01]] |
| Find the smallest or largest x such that something holds | a yes/no test that gets easier in one direction | binary search | [[SRC-03]], [[SRC-05]] |
| A stretch or a pair of positions with a property | a row, limits too big for all pairs | two pointers, prefix sums | [[SRC-02]], [[DS-02]] |
| Many questions about the same data | "q queries", limits on both n and q | prefix sums and later trees | [[DS-02]], [[DS-07]], [[DS-08]] |
| Count items by a key, find duplicates | values up to 10^9, "how many times" | arrays and maps | [[DS-01]] |
| Nested or matching structure, undo, order of arrival | brackets, "last in, first out" | stacks and queues | [[DS-03]] |
| Best value or number of ways over a sequence of choices | "maximum total", "number of ways", small repeated sub-questions | dynamic programming | [[DP-01]], [[DP-02]] |
| Things joined by links | nodes, edges, "connected", "shortest route" | graphs | [[GR-01]], [[GR-02]], [[GR-04]] |
| A hierarchy with n − 1 links | "root", "parent", "subtree" | trees | [[TR-01]], [[TR-02]] |
| Divisors, primes, remainders, gcd | huge values, "modulo", "divisible by" | number theory and maths | [[NT-01]], [[NT-02]], [[MTH-01]] |
| Letters and words | strings, prefixes, palindromes, counts of letters | strings | [[LNG-11]], [[STR-01]] |
| Numbers as bits | "xor", "binary", "subset of up to 20 items" | bit operations | [[BITS-01]], [[BITS-02]] |

**A table from a book.** Halim and co-authors count eleven categories in recent ICPC Asia regional sets: ad hoc, heavy data structures, complete search, divide and conquer, greedy, dynamic programming, graphs, mathematics, strings, geometry and a last group of rare or harder topics. A regional set holds 10 to 17 problems, and the authors list how many of each kind to expect: one or two ad hoc, one or two dynamic programming, about one each of graphs, strings and geometry [[book:CP4-1:38|(p. 8)]]. They add two warnings. Sorting is left out because it is mostly a step inside a bigger solution, and a problem can belong to more than one category [[book:CP4-1:38|(p. 8)]]. Our table follows the same idea but is cut to the families of the first phases.

Read the table from the left. Find the line that matches the question and then check the signals. A statement can match two lines: a counting question on a tree (trees and dynamic programming) is common. Write both and let the limits and a small example decide.

### Three questions, in this order

1. **What is the output?** One number, yes or no, a list, an arrangement, or the state after a process. This alone separates construction, counting and simulation.
2. **What does the input look like?** One row, two rows, a grid, pairs that define a graph. This points to arrays, grids or graphs.
3. **What do the limits allow?** If *n* is 10 or 20, try everything. If *n* is 2·10^5, a quadratic method is out. If a value is up to 10^18, the answer is in a formula or in a loop that runs about 60 times.

Write the three answers in one line each before you think about a method. It takes a minute, and it stops the "this must be DP" reflex.

### Reading a statement twice

The three questions work best if you read the statement twice, with different aims.

**First read: the story and the question.** Read to the end without stopping. Ignore the names and the plot. Find the sentence that starts "Find", "Count", "Print" or "Determine". That sentence is the output. If you cannot say it in your own words, read it again before you do anything else.

**Second read: the numbers.** Go back and underline every number: the sizes, the value ranges, the number of tests, the time and memory. Write each one on paper, with its name. You will use the list in the next section, and again when you choose a method.

A learner who skips the second read often discovers the limits only after submitting, when the judge says "time limit exceeded". Another often finds a word that changes the question: *distinct*, *at most*, *consecutive*, *exactly*. Mark those words as well. They decide between two families that look the same.

After the two reads, write the one-line summary: *"Given [data], print [output]; sizes up to [limit]."* A statement that cannot be squeezed into this line is a statement you have not understood yet, and that is worth knowing before you spend an hour on it.

### Measuring yourself: the A1, A2, B, C table

A second table classifies **you** against each problem, not the problem itself. Halim and co-authors suggest sorting every problem you meet into four groups [[book:CP4-1:38|(p. 8)]].

| Group | Meaning | What to do |
|---|---|---|
| A1 | you have seen this type and solve it quickly | keep it fresh with an occasional repeat |
| A2 | you have seen it, but you solve it slowly | practise it until it becomes A1 |
| B | you have seen the type, but you cannot solve it yet | read, solve with help, and log it; this is the main place to grow |
| C | you have never seen this type | read the article and try an easy example first |

Practice moves problems up the table: C becomes B after you read, B becomes A2 after you solve it, A2 becomes A1 after repetition. A week of study should move a few problems up one level. It is a fine measure of progress, because it does not depend on a rating or on a single contest.

### Example 1: six statements, six families

Read each made-up statement and fill in the three questions.

| Statement | Output | Data | Limits | Family |
|---|---|---|---|---|
| A shop lists *n* prices; find the cheapest pair of items whose total is at least *k* | one number | a row | n up to 2·10^5 | sorting, two pointers |
| A robot follows *m* commands on a grid; print where it ends | a position | a grid and a list | m up to 1000 | simulation |
| Print any order of the numbers 1 to *n* where neighbours differ by more than 1, or -1 | an arrangement | none (only n) | n up to 1000 | construction |
| Count the binary strings of length *n* with no two ones next to each other, modulo 10^9 + 7 | a number | none | n up to 10^6 | dynamic programming |
| Is a graph of *n* towns and *m* roads connected? | yes or no | pairs of nodes | n up to 10^5 | graphs |
| How many numbers up to 10^12 are divisible by 6 or 10? | a number | none | value up to 10^12 | number theory |

The third column fills the gap between what is asked and what the limits allow. In the fifth row the output is yes or no, but the data are pairs; the family comes from the data. In the sixth the data are tiny (a single number) and the limit is huge, which says *formula*, not loop.

### Example 2: classifying twenty problems

A learner lists the twenty problems of the last two weeks. She puts 6 in A1, 5 in A2, 6 in B and 3 in C. That is 11 of 20 (55%) known, either quickly or slowly. The six B problems are the plan for this week: she reads the matching articles and solves each with the time box. Four weeks later the table reads 8, 6, 4 and 2: two more in A1 and one fewer in C. She has not changed her rating, but she has changed what she can do, and the table shows it.

> [!why] Why a table before a technique
> A technique is an answer, and you need a question first. If you pick an algorithm by what you know best, you solve the problems that look like your favourite ones and fail on the others. Classifying first forces you to look at the statement in a fixed order: output, data, limits. That order is cheap, and it narrows the field before you spend any time coding. It also trains the habit that decides contests: reading before writing. When you later learn a new family, you add one row to the table, and everything else stays in place.

### What it costs

| Item | Amount |
|---|---|
| the three questions | 1 to 2 minutes per problem |
| building the first table | 30 minutes once, then a line per new family |
| classifying a problem as A1, A2, B or C | 30 seconds after you log it |
| a weekly review of the table | 10 minutes |

The saving is the hour you do not spend on a wrong approach.

### Where the picture breaks

- **A postcode is printed on the envelope.** A problem's family is not written on it. You infer it from signals, and sometimes you infer wrongly.
- **A letter goes in one pigeonhole.** A problem can belong to two, such as "count on a tree" (trees and dynamic programming), or to a family you have not met.
- **Sorting a letter takes no thought.** Classifying needs thought and a check against a small example. The table narrows; it does not decide.
- **The frame never changes.** Your table grows as you learn. A problem that was a C last month is a B today.

### Common mistakes

> [!watch] Guessing the technique from one word
> "Find the **fewest** coins" sounds greedy, and you start with the largest coin. For the coins 1, 3, 4 and the amount 6, greedy pays `4 + 1 + 1`, three coins, but `3 + 3` needs only two. One word says what is asked, not how to find it. Ask all three questions: output, shape of the data, limits.

> [!watch] Ignoring the limits
> A family that fits the statement but not the limits is the wrong family, or the right family with a better method. Check the limits last, but always check them.

> [!watch] Stopping at the first family
> "Choose items with the largest total value" looks greedy, and you begin to code. With weights 3, 2, 2, values 5, 3, 3 and room for 4, taking the most valuable item first gives 5, but the two small ones give 6. Write down two candidates, here greedy and DP, and let a small example choose.

> [!watch] Never updating the A1/A2/B/C table
> The table is from March, and it says that you are weak in graphs. Since then you have solved 20 graph problems, and you still train graphs, while DP is waiting. An old table sends you to the wrong work. Classify each problem on the day when you log it: one letter, ten seconds.

> [!watch] Classifying after reading the editorial
> You solve nothing for 40 minutes, read the editorial, and write "B, I nearly had it". After reading, every idea looks near. The honest entry would have been C, and the training plan is now wrong. Decide on the letter **before** you open any help, from the statement and your own notes.

> [!watch] Confusing the problem's type with its difficulty
> A problem can be an easy member of a hard family or a hard member of an easy one. The family tells you what to read, not how long it will take.

> [!watch] Reading the story and not the question
> A story about roads and towns need not be a graph problem. If the task is "in how many towns is the price above the mean?", the roads play no part, and one pass over a row is enough. Read the output section first, and then see which data it really needs.

### Check yourself

1. **Q1:** Name the three signals in a statement.

<details class="answer">
<summary>Show answer</summary>

What is asked, the shape of the data, and the limits. Each one alone fits many techniques, but together only a few remain.

</details>

2. **Q2:** The statement says "print any valid arrangement, or -1 if none exists". Which family does that point to?

<details class="answer">
<summary>Show answer</summary>

Constructive problems. The phrase "print any" means many answers are accepted and you must build one, so the question is about construction, not counting.

</details>

3. **Q3:** You have solved a type before, but it took you a long time. Which group is it in?

<details class="answer">
<summary>Show answer</summary>

A2: seen before, solved slowly. Practise it until it becomes A1.

</details>

4. **Q4:** A learner has 6 A1, 5 A2, 6 B and 3 C problems. What share is in A1 and A2 together?

<details class="answer">
<summary>Show answer</summary>

A1 and A2 account for `6 + 5 = 11` problems. The total across all four groups is `6 + 5 + 6 + 3 = 20`, so the share is `11 / 20 = 55%`.

</details>

5. **Q5:** Why should you write two candidate families when you are unsure?

<details class="answer">
<summary>Show answer</summary>

Because a problem may belong to two families, and a small example is a better judge than a first impression. If the first family fails, the second is already on paper.

</details>

6. **Q6:** A statement gives `n ≤ 200,000` heights and asks for the largest number of pairs with a difference of at most `k`, each person in one pair only. Fill in the three signals and a family.

<details class="answer">
<summary>Answer</summary>

Output: one number, a maximum. Data: a row, and its order plays no part. Limits: `n log n` is allowed. So sort, and then pair neighbours greedily.

</details>

### Variants and extensions

- **Your own table.** Add your own rows as you meet families that the table does not hold.
- **Classify old problems.** Take ten problems from your Lessons log and write their family and group.
- **Classify in a contest.** In a contest, write the family next to each problem as you read it ([[CON-01.06]]).
- **A second axis.** Add a column for the difficulty you felt, and compare it with the family.

### What to practise next

- **Drill 1:** write the three questions for the last three problems you solved.
- **Drill 2:** build your A1, A2, B and C table for the last twenty problems.
- **Drill 3:** pick the three B problems you care about most and plan which article to read for each ([[CON-04.03]]).

### Quick recap

- Every statement has three signals: what is asked, the shape of the data, the limits.
- The three answers point to a family, and a family points to Learn articles.
- Name a family before you name a technique, and check it against a small example.
- Classify yourself too: A1 fast, A2 slow, B seen but not solved, C new.
- Practice moves problems up the table, and the table shows progress.
- The table grows as you learn; add a row for each new family.
