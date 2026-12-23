## The 60-second version

A story about buses might ask you to simulate a timetable, count passengers or find a shortest route. **Start with the requested output.** Then write down the shape of the input and its largest possible size. A method has to explain how to get that output and fit those limits.

- **The classification table** ([[CON-04.01]]). Every statement has three signals: what is asked (the output), the shape of the data, and the limits. Answer them in one line each before you think about a method. The answers point to a *family* (simulation, construction, complete search, sorting and greedy, binary search, two pointers, prefix sums, dynamic programming, graphs, trees, number theory, strings, bits). Name a family before a technique and check it on a small example. Rate yourself on each problem as well: A1 (solved before, fast), A2 (solved before, slow), B (seen, not solved yet) or C (new).
- **Constraint signals** ([[CON-04.02]]). A judge allows about 10^8 simple steps a second. Limit of about 10 allows all orders, 20 all subsets, 500 three loops, 5,000 two loops, 2·10^5 n log n, and a value up to 10^18 a formula or about 60 steps. The limit sits a little above what the intended method handles, so the gap is the hint. Values choose the type (sums of many 10^9 values need `long long`), "modulo a prime" says counting, and a small odd limit is nearly always the key.
- **Which tags go together** ([[CON-04.03]]). Tags are labels from the setters, about 2.9 a problem. Read them after solving. Across 11,417 tagged problems, *dfs and similar* goes with *trees* (lift 5.3) and *graphs* (4.8), *math* with *number theory* (2.4), *combinatorics* with *dp* (2.3), *greedy* with *sortings* (1.75). The beginner band (rating up to 1,100) is mostly *implementation*, *math*, *greedy* and *brute force*; *dp* falls from 22.6% to 4.3%.

## Use this when

**You open a new statement and do not know where to start.** Write the three signals, then pick a family ([[CON-04.01]]).

**A solution is too slow.** Do the budget arithmetic from the limits and compare ([[CON-04.02]]).

**You finished a problem and want to learn from it.** Write the tags with one signal for each ([[CON-04.03]]).

**You are on the first Div. 4 and ABC practice days** (Ladder days 184 to 187): use the table while you solve, and fill your A1, A2, B, C table at the end ([[CON-05]]).

**Not this article:**
- How to attack a problem step by step once you know the family: [[ADH-01]].
- The rules of complexity and the full constraint table: [[CPX-01]].
- The rules of contests and how to hide tags: [[CON-01]].
- Practice habits such as time boxes and upsolving: [[CON-02]].

## When you're stuck on a problem like this

Walk down these eight checks in order and stop at the first one that explains the trouble.

1. **Did you write the output in your own words?** If you cannot, read the question sentence again ([[CON-04.01]]).
2. **Did you underline every number?** Sizes, values, number of tests, time and memory ([[CON-04.02]]).
3. **Does your method fit the largest n?** Count the steps before coding ([[CON-04.02]]).
4. **Is there a small, odd limit** such as 20, 12 or 60 that your method ignores? It is likely the key ([[CON-04.02]]).
5. **Did you choose the integer type from the values?** Sums of many 10^9 values need `long long` ([[CON-04.02]]).
6. **Do two families fit?** Write both and let a small example decide ([[CON-04.01]]).
7. **Does a pair of tags you have seen before fit here?** Check your notebook ([[CON-04.03]]).
8. **Is this a B or a C problem?** If it is a C, read the article for the nearest family before you try again ([[CON-04.01]]).

## Cheat card

**Three signals.** Output (a number, yes or no, any valid arrangement, a state after a process). Data (row, string, grid, pairs that form a graph, tree). Limits (*n*, *q*, values, tests, time, memory).

**Budget at 10^8 steps a second.**

| Limit on *n* | Method that fits |
|---|---|
| about 10 | all orders (10! = 3.6 million) |
| about 20 | all subsets (2^20 = 1.05 million) |
| about 500 | three loops (500^3 = 125 million, the edge) |
| about 5,000 | two loops (25 million) |
| about 2·10^5 | n log n (3.5 million) |
| value up to 10^18 | formula or about 60 steps |

**Types.** `int` up to 2,147,483,647. `long long` up to about 9.2·10^18. A sum of 2·10^5 values of 10^9 is 2·10^14 and needs `long long`. 4 bytes an int: 10^7 ints = 40 MB, 5,000 × 5,000 = 100 MB, 10^4 × 10^4 = 400 MB.

**Lift of two tags.** (problems with both) ÷ ((problems with A) × (problems with B) ÷ all problems). 1.0 means unrelated.

**A1, A2, B, C.** A1 solved before and fast. A2 solved before and slow. B seen before but not solved. C never seen.

**The three most common mistakes.** Guessing a technique from one word. Reading only the first limit. Reading the tags before solving.

### Practice assignment · Four tasks

You do not need a computer for these, only paper and a calculator. The numbers are made up, so the answers can be checked. Plan about an hour. Write your answer before you open a check.

#### 01 · Budgets

Use 10^8 simple steps a second and a limit of one second. For each method, count the steps and say whether it fits, is at the edge or is too slow.

1. Two nested loops over all pairs, *n* = 3,000.
2. Two nested loops over all pairs, *n* = 100,000.
3. Three nested loops, *n* = 300.
4. Every subset of *n* = 18 items, about 18 steps for each subset.
5. Every order of *n* = 11 items.
6. Every order of *n* = 13 items.
7. Sorting *n* = 1,000,000 numbers (about *n* log₂ *n* steps).
8. A sum of 300,000 values up to 10^9: which integer type? And a 20,000 × 20,000 table of 4-byte integers: how many megabytes?

<details class="spoiler">
<summary>Hint for 01</summary>

Write the count as a power of 10 first. For all orders, use 11! = 39,916,800 and 13! = 6,227,020,800. For all subsets, 2^18 = 262,144.

</details>

<details class="spoiler">
<summary>Check 01</summary>

1. 9·10^6 steps, 0.09 s: **fits**.
2. 10^10 steps, 100 s: **too slow**.
3. 2.7·10^7 steps, 0.27 s: **fits**.
4. 2^18 × 18 = 4,718,592 steps: **fits**.
5. 11! = 39,916,800 steps, 0.4 s: **fits**.
6. 13! ≈ 6.2·10^9 steps, about 62 s: **too slow**.
7. About 2·10^7 steps, 0.2 s: **fits**.
8. The sum can reach 3·10^14, above the `int` limit of 2,147,483,647, so use **long long**. The table needs 20,000 × 20,000 × 4 bytes = **1,600 MB**, far above a usual 256 MB limit.

The three-loops case with *n* = 1,000 would be 10^9 steps, 10 s: also too slow. The largest *n* for two loops is 10,000, and for three loops it is 464.

</details>

#### 02 · Classify six statements

For each made-up statement, write the output, the data, the limits and the family.

- **A.** A shop has *n* items with prices. A customer has *k* coins. What is the largest number of items they can buy? (*n* up to 10^5, prices up to 10^9.)
- **B.** A rook stands on an 8 × 8 board and receives *m* moves. Print its final square. (*m* up to 1,000.)
- **C.** Print any string with exactly *x* letters a and *y* letters b where no three equal letters are in a row, or -1. (*x* and *y* up to 1,000.)
- **D.** *n* guests must sit in a row. Some pairs of guests refuse to sit next to each other. Count the seatings that respect every refusal. (*n* up to 10.)
- **E.** A network has *n* computers and *m* cables. Can every computer be reached from computer 1? (*n* up to 10^5, *m* up to 2·10^5.)
- **F.** Count the binary strings of length *n* with no two ones next to each other, modulo 10^9 + 7. (*n* up to 10^6.)

<details class="spoiler">
<summary>Hint for 02</summary>

Fill the three questions in order: the output, the data, the limits. Then look at the table in [[CON-04.01]]. Statement D has a small limit.

</details>

<details class="spoiler">
<summary>Check 02</summary>

- **A.** Output: a number. Data: a row of prices. Limits: n = 10^5, so n log n. Family: **sorting and greedy**: sort, take the cheapest first. The sum of prices can be 10^14, so use `long long`.
- **B.** Output: a position. Data: a grid and a list of moves. Limits: small. Family: **simulation**.
- **C.** Output: any valid string, or -1. Data: two numbers. Limits: up to 1,000. Family: **construction**: "print any" is the signal.
- **D.** Output: a number. Data: a list of refused pairs. Limit: n = 10, the small limit. Family: **complete search over orders**: 10! = 3,628,800 seatings, each checked in about 10 steps, so about 36 million steps.
- **E.** Output: yes or no. Data: pairs of nodes. Limits: 10^5 and 2·10^5. Family: **graphs**: a search from computer 1.
- **F.** Output: a count modulo a prime. Data: only n. Limit: 10^6. Family: **dynamic programming**: "modulo" says counting, and the count for length *n* comes from the counts for lengths *n* − 1 and *n* − 2.

</details>

#### 03 · Lifts from counts

A catalogue holds 1,000 tagged problems. For each pair below, compute the number of problems you would expect to have both tags if the tags were unrelated, then the lift, and say whether the tags keep company.

| Pair | With the first tag | With the second tag | With both |
|---|---:|---:|---:|
| X and Y | 200 | 150 | 90 |
| P and Q | 500 | 400 | 200 |
| R and S | 100 | 50 | 10 |
| U and V | 300 | 250 | 45 |

<details class="spoiler">
<summary>Hint for 03</summary>

Expected = (first × second) ÷ 1,000. Lift = both ÷ expected.

</details>

<details class="spoiler">
<summary>Check 03</summary>

- **X and Y:** expected 200 × 150 ÷ 1,000 = 30, lift 90 ÷ 30 = **3.0**: strong link.
- **P and Q:** expected 500 × 400 ÷ 1,000 = 200, lift 200 ÷ 200 = **1.0**: no link. The big count (200) comes from both tags being common.
- **R and S:** expected 5, lift 10 ÷ 5 = **2.0**, but with only 10 problems the number is shaky. Look for more data before you trust it.
- **U and V:** expected 75, lift 45 ÷ 75 = **0.6**: the tags avoid each other.

</details>

#### 04 · Plan a month with A1, A2, B, C

You list 30 recent problems: 9 are A1, 7 are A2, 10 are B and 4 are C.

1. What share is known (A1 and A2 together)? What share is A1?
2. You read the article and re-solve 3 B problems a week, and 2 C problems a week. How many weeks do the B and C problems need?
3. A month later the table reads 12, 8, 7 and 3. What changed in each group, and what is the new known share?

<details class="spoiler">
<summary>Hint for 04</summary>

Divide by 30 for the shares. For the weeks, round up.

</details>

<details class="spoiler">
<summary>Check 04</summary>

1. Known: 16 of 30 = **53.3%**. A1: 9 of 30 = **30.0%**.
2. B: 10 ÷ 3 rounded up = **4 weeks**. C: 4 ÷ 2 = **2 weeks**. They can run side by side, so the whole plan is about 4 weeks.
3. A1 +3, A2 +1, B −3, C −1. Known share: 20 of 30 = **66.7%**. A1 share: 40.0%. Problems moved up the table, which is the measure of progress.

</details>
