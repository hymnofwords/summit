---
id: REF-11.002
title: "Programming Pearls: fifteen columns and their lessons"
level: L2
book: PEARLS
pages: [16, 173]
---

Jon Bentley's columns tell small stories from real work. Each ends in one lesson that you can use the same day. The table of tasks below follows the book, one entry per column.

> [!picture] A notebook of an old craftsman
> He does not explain wood. He tells of the day a table wobbled.
>
> | Notebook | Pearls |
> |---|---|
> | A story of a mistake | A column |
> | The trick he learned that day | The lesson |
> | You still have to plane yourself | You still have to solve the exercises |

### Part 1: thinking before coding

**1 Cracking the Oyster.** Sort up to ten million different seven-digit numbers in very little memory. Topics: [[LNG-20.07]] · [[SRT-01.05]]

<details class="spoiler">
<summary>Idea for 1 Cracking the Oyster</summary>

A bitmap. Set bit `i` if number `i` occurs, then read all bits in order. Ten million bits are 1.25 MB. This works because the numbers are different and have no other data attached. **Lesson:** the right question ("why sort at all?") was half of the solution.

</details>

**2 Aha! Algorithms.** Find a missing number, rotate a vector, collect anagrams. Topics: [[SRC-03.05]] · [[LNG-11.08]]

<details class="spoiler">
<summary>Idea for 2 Aha! Algorithms</summary>

Rotation by three reversals: to turn `ABCDEFGH` left by 3, reverse the first 3 (`CBADEFGH`), the rest (`CBAHGFED`), then everything (`DEFGHABC`). Anagrams get the same signature: their sorted letters. **Lesson:** sorting brings together what belongs together.

</details>

**3 Data Structures Programs.** A long program with hundreds of similar lines. Topics: [[LNG-06.05]]

<details class="spoiler">
<summary>Idea for 3 Data Structures Programs</summary>

Put the lines in a table and loop over it. **Lesson:** let the data shape the program.

</details>

**4 Writing Correct Programs.** Binary search, which most professionals got wrong at the first attempt. Topics: [[SRC-03.03]] · [[LNG-10.03]]

<details class="spoiler">
<summary>Idea for 4 Writing Correct Programs</summary>

Write down what is true at the start of each round (the invariant), and check start, step and end. **Lesson:** correct by thought, not by luck.

</details>

**5 A Small Matter of Programming.** From the idea to code that you trust. Topics: [[SRC-01.07]]

<details class="spoiler">
<summary>Idea for 5 A Small Matter of Programming</summary>

Test frames, assertions, automatic tests, time measurements. **Lesson:** build the scaffold before the tower.

</details>

### Part 2: speed

**6 Perspective on Performance.** A simulation of moving bodies became 400 times faster. Topics: [[CPX-01.06]]

<details class="spoiler">
<summary>Idea for 6 Perspective on Performance</summary>

Not by one trick, but by working on several levels: algorithm, data structure, code, machine. Factors multiply. The gains were 12 (a tree instead of all pairs), four times about 2, and 2.5. **Lesson:** six modest steps made one enormous one.

</details>

**7 The Back of the Envelope.** How much water flows out of the Mississippi in a day? Topics: [[CPX-01.03]]

<details class="spoiler">
<summary>Idea for 7 The Back of the Envelope</summary>

Estimate with round numbers and check in a second way. **Rule of 72:** something that grows by `r` percent per year doubles in about `72/r` years. At 6 percent: 12 years, and `1.06¹² ≈ 2.01` ✓.

</details>

**8 Algorithm Design Techniques.** The largest sum of a run, in four versions. Topics: [[DS-02.04]] · [[CPX-01.04]]

<details class="spoiler">
<summary>Idea for 8 Algorithm Design Techniques</summary>

`O(n³)`, `O(n²)`, `O(n log n)`, `O(n)`. For large `n` the slowest computer with the last beats the fastest with the first. **Lesson:** keep what you already know while scanning.

</details>

**9 Code Tuning.** Small changes in the hot spot. Topics: [[LNG-20.08]] · [[LNG-20.03]]

<details class="spoiler">
<summary>Idea for 9 Code Tuning</summary>

Measure first; most of the time is spent in few lines. **Lesson:** tune only there, and only after measuring.

</details>

**10 Squeezing Space.** Data that does not fit. Topics: [[LNG-13.05]]

<details class="spoiler">
<summary>Idea for 10 Squeezing Space</summary>

Do not store, but compute; store sparse tables as lists; share equal parts. **Lesson:** simple often means small, too.

</details>

### Part 3: the product

**11 Sorting.** Insertion sort and quicksort, step by step. Topics: [[SRT-01.04]]

<details class="spoiler">
<summary>Idea for 11 Sorting</summary>

Equal elements ruin a careless quicksort. Two pointers that stop at equal elements keep the halves balanced. **Lesson:** for daily use take the library; know why it works.

</details>

**12 A Sample Problem.** Choose `m` different random numbers below `n`, sorted. Topics: [[PRB-03.02]] · [[CMB-03.03]]

<details class="spoiler">
<summary>Idea for 12 A Sample Problem</summary>

Go through 0 … `n − 1` and take each with probability (still needed)/(still left). The result has exactly `m` numbers, and every choice is equally likely. **Lesson:** look at the space of solutions before taking the first.

</details>

**13 Searching.** Five structures for a set of numbers. Topics: [[LNG-17.04]] · [[DS-04.05]]

<details class="spoiler">
<summary>Idea for 13 Searching</summary>

Array, list, tree, boxes by value range, bit vector. None wins always. **Lesson:** measure with your own data.

</details>

**14 Heaps.** A tree in an array. Topics: [[DS-04.01]]

<details class="spoiler">
<summary>Idea for 14 Heaps</summary>

Two repairs, up and down, give a priority queue and a sort without extra memory. **Lesson:** a good invariant makes code short.

</details>

**15 Strings of Pearls.** Words, long repeats and artificial text. Topics: [[STR-04.05]] · [[LNG-17.05]]

<details class="spoiler">
<summary>Idea for 15 Strings of Pearls</summary>

The longest repeated part of a text: sort all suffixes, compare neighbours. **Lesson:** the right order makes the search short.

</details>

### Random text that sounds like English

Column 15 ends with a toy. Read a text and note for each pair of words which word follows. Then start with a pair and choose the next word at random from the noted ones. Repeat.

Text: "the cat sat on the mat the cat ran on the mat".

| Pair | Following words |
| --- | --- |
| the cat | sat, ran |
| cat sat | on |
| cat ran | on |
| sat on | the |
| ran on | the |
| on the | mat, mat |
| the mat | the |
| mat the | cat |

Start with "the cat". Choose "ran": then "on", "the", "mat", "the", "cat", and choose again. Each three neighbouring words occur in the original, so it sounds familiar. With single words instead of pairs it gets wilder, with triples it nearly copies the text. This is a **Markov chain**: the next step depends only on the present state ([[PRB-02.04]]).

> [!watch] Learning tricks instead of questions
> The bitmap of column 1 is useless if numbers repeat a thousand times. What carries over is the question: "What is special about **my** data?"

> [!watch] Tuning by feeling
> You rewrite the loop that looks slow. The time goes into reading the input. Measure first.
