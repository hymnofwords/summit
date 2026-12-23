---
id: CON-01.02
title: "Reading a problem statement"
level: L0
hard: false
prereqs: []
cues: ["how to read a problem", "what do the constraints mean", "parts of a statement", "input section", "output section", "it is guaranteed that", "print any answer", "sample works but wrong answer", "how to use the samples", "what does 1 ≤ n ≤ 2·10^5 mean"]
---
> [!story] Twenty minutes on the wrong problem
> You open a problem about a library. The first paragraph is a charming story about a librarian and overdue books. You get the idea at once, start coding, and twenty minutes later your program prints the late fee of every book, one per line.
>
> Then you look at the sample output. It is a single number. The problem wanted the **total** fee. Worse, a line you skipped says the days can be as large as 10^9, and your program keeps the fee in a type that cannot hold numbers that big. The story told you what the problem was about. The parts you skipped told you what the judge will check.
>
> This section is about reading a statement the way the judge reads your output: every word, in the right order, missing nothing.

### The picture: flat-pack furniture instructions

> [!picture] The instruction booklet in a flat-pack box
> You buy a wardrobe that comes flat in a box. Inside is a booklet. The first page is a glossy photo of a happy family next to the wardrobe. Then comes a parts list: 2 side panels, 1 back panel, 24 screws of type A, 8 hinges. Then a drawing of the finished wardrobe, with its exact size. Small print says "Two people needed. Takes about 45 minutes." A warning box says "Do not tighten the hinges before step 6". A worked step shows one hinge being fitted.
>
> | The instruction booklet | The problem statement |
> |---|---|
> | The glossy photo of the family | The story (the "legend"): sets the scene, often holds no rules |
> | The parts list, with exact counts and types | The input section: what arrives, in what order, how many |
> | "24 screws of type A, never more" | The constraints: promises about sizes and values |
> | The drawing of the finished wardrobe with its exact size | The output section: exactly what your program must produce |
> | "Two people, about 45 minutes" | The time and memory limits |
> | One worked step shown in pictures | The sample: one small input with its correct output |
> | The warning box | The notes, and phrases like "it is guaranteed that" |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

A problem statement has a fixed set of parts, and each part tells you something different. The story tells you what the problem is about. The input and output sections tell you exactly what your program receives and what it must print. The constraints tell you how big things can get, which decides both the types you need and how fast your method must be. The sample shows the format on one small case. Read all of them, in an order that puts the precise parts first, and work the sample by hand before writing any code.

### The parts of a statement

Almost every judge uses the same parts, with small differences in names and order.

1. **The title and the limits line.** On Codeforces the top of the page says, for example, "time limit per test: 1 second, memory limit per test: 256 megabytes". On AtCoder it says "Time Limit: 2 sec / Memory Limit: 1024 MB". [[CON-01.04]] explains what these mean.
2. **The story, or legend.** It sets the scene: a librarian, a robot, a kingdom. Halim and his co-authors warn that easy problems are often dressed up to look hard, with extra details added to distract you. Hard problems are usually written briefly, because they are hard enough already.
3. **The input section.** A formal description of what your program will receive. "The first line contains one integer n. Each of the next n lines contains two integers."
4. **The output section.** A formal description of what your program must print. "Print one integer, the total fee."
5. **The constraints.** Bounds such as "1 ≤ n ≤ 2·10^5" and "1 ≤ d ≤ 10^9". Codeforces puts them inside the input section. AtCoder and CSES give them a section of their own.
6. **The examples.** One or more sample inputs with the correct outputs.
7. **The notes.** An explanation of the sample, a hint, or a footnote. Read them. They often answer the question you were about to get wrong.

Sannemo explains why the limits and constraints must be there at all. A real computer has finite time and memory, so the size of the input must be bounded too, or no limit could ever be met [[book:PAPS:24|(p. 12)]]. Halim and co-authors list the same parts and add the warning about distracting stories [[book:CP4-1:53|(p. 23)]].

### A full statement, read part by part

Here is a complete statement written for Learn. Read it once, then we will go through it.

> **Library returns** (time limit 1 second, memory limit 256 MB)
>
> The town library has a strict librarian. Every book has a due day. A book returned on its due day or earlier costs nothing. A book returned late costs 3 coins for each day it is late, but the librarian never charges more than 40 coins for one book.
>
> **Input.** The first line contains one integer n, the number of books. Each of the next n lines contains two integers: the due day and the day the book was returned.
>
> **Output.** Print one integer: the total fee for all the books.
>
> **Constraints.** 1 ≤ n ≤ 2·10^5. 1 ≤ due day, returned day ≤ 10^9.
>
> **Example.** Input: `4`, then the lines `10 9`, `10 12`, `5 25`, `7 7`. Output: `46`.
>
> **Note.** The first book is early and the fourth is on time, so both are free. The second is 2 days late: 6 coins. The third is 20 days late: 60 coins, capped at 40.

Now part by part.

- **The limits line** says one second and 256 MB for each test. Keep it in mind; it matters once the input is large.
- **The story** carries the rules this time: 3 coins a day, at most 40 per book, nothing if on time. Not every story does. Here, "on its due day or earlier costs nothing" is a rule you must not miss.
- **The input section** says: one number n, then n lines, each with two numbers in a fixed order: due day first, returned day second. Swapping them would turn every late book into an early one.
- **The output section** says one integer. Not one per book. Not "Total: 46". One integer.
- **The constraints** say n can be as small as 1 and as large as 200,000, and the days go up to a billion. Both facts matter, as you will see below.
- **The example** shows the exact layout of the input and the output.
- **The note** works the example for you. When a note exists, check your own reading against it.

### Read in a good order

The story is at the top, but it is not the best place to start. A good order is:

1. Glance at the title and the limits line.
2. Read the **input and output sections** carefully. They are the contract with the judge.
3. Read the **story** to understand what the numbers mean.
4. Read the **constraints**, slowly, one bound at a time.
5. Work the **example** by hand, and compare with the note.
6. Read everything once more, looking for words you passed over: "or earlier", "at most", "distinct", "any".

![The page shows limits, story, input, output, constraints, example. Read limits first, then input and output, then story, constraints and example.](img/reading-order.svg)

Reading the input and output first gives you a frame. When you then read the story, you already know which details the program needs and which are decoration.

### What the common phrases promise

Statements reuse the same phrases. Each one is a promise from the author about the tests, and each changes what your program must do.

| Phrase in the statement | What it promises | What it means for your program |
|---|---|---|
| "The first line contains n" | n comes before everything else | Read n first, then the rest in the order given |
| "separated by spaces" | values on one line, with spaces between | Reading number by number works; line breaks rarely matter |
| "1 ≤ n ≤ 2·10^5" | n is never 0 and never above 200,000 | A test with n = 1 exists; a slow method may be too slow at 200,000 |
| "0 ≤ n" | n can be zero | A test with nothing in it exists; dividing by n would crash |
| "1 ≤ a_i ≤ 10^9" | each value fits in an `int`, but sums of many values may not | Totals need a 64-bit type (`long long`) |
| "It is guaranteed that …" | the tests never break this rule | You do not need to check it, and you may rely on it |
| "All values are distinct" | no two values are equal | Ties never happen; without this phrase, they do |
| "If there are several answers, print any of them" | many outputs can be right | The judge uses a special checker; any valid answer passes |
| "If there is no answer, print -1" | some tests have no answer | Your program must detect that case and print exactly -1 |
| "Print the answer modulo 10^9 + 7" | the true answer is huge | Keep reducing as you compute, so the numbers stay small |
| "The first line contains t, the number of test cases" | one input file holds many cases | Repeat the whole solution t times, in one run ([[CON-01.03]]) |

### A tiny example by hand: work the sample

Before writing any code, work the sample on paper. It takes two minutes and catches most misreadings. Here is the sample of "Library returns", worked book by book. The table was printed by a small program, so every number in it is computed.

> [!pause] Do it yourself first
> Cover the table. Work out the fee of each of the four books: due and returned on days `10 9`, `10 12`, `5 25` and `7 7`. Which one needs the cap?

{{trace: CON-01/statement-sample.trace.md}}

The result, 46, matches the sample output. If it did not, you would know your reading of the rules was wrong before writing a single line of code.

Next, invent a few tests of your own, aimed at the places the sample does not reach:
- **one book** (n = 1, the smallest case the constraints allow);
- **a book returned exactly on its due day** (does "on its due day or earlier" really cost nothing?);
- **a book exactly 13 or 14 days late** (13 days gives 39 coins; 14 days gives 42, capped to 40);
- **the largest gap**: due on day 1, returned on day 10^9.

The last test leads to the most important lesson of this section.

### Example: what the constraints give away

Look at the last constraint again: days go up to 10^9. A book due on day 1 and returned on day 10^9 is 999,999,999 days late. At 3 coins a day, that is 2,999,999,997 coins before the cap.

Programs keep whole numbers in a type with a fixed size. The usual type, `int`, holds numbers up to 2,147,483,647, about 2.1 billion. The product does not fit. Here is what happens when the program computes it in an `int` anyway:

{{trace: CON-01/statement-overflow.trace.md}}

The product wraps around to a large negative number. The cap "at most 40" does not help, because the wrapped number is already below 40. The program then adds a negative fee to the total.

This is not a made-up worry. A version of the program that keeps the fee in an `int` was run on four test files with a small local judge while writing this section. It passed the sample and a small test, then printed −1294967269 on a test where one of the two books was due on day 1 and returned on day 10^9 (the correct answer was 70). The verdict was "Wrong answer on test 3".

The constraint line warned about this before any code existed. The safe program keeps the days and the fee in `long long`, a type that holds numbers up to about 9.2·10^18:

{{code: CON-01/returns.teach.cpp region=returns}}

The types article (LNG-04) explains `int`, `long long` and overflow in full. The habit to take from here is simpler: **for every bound in the constraints, ask what the biggest number your program computes could be.**

> [!booknote] A first submission that missed a case
> Halim and his co-authors walk through a first submission to a simple Kattis problem [[book:CP4-1:57|(p. 27)]]. The quick program gets Wrong answer, even though many teams solved the problem. The cause was a small value of n that the constraint line allowed and the quick program never considered. The fix took one condition. They call this **case analysis**: some problems have cases that must be handled separately, and the constraints tell you where they hide.

### Samples are easy on purpose

You may wonder why the sample did not include a huge gap. It is deliberate. Problem authors usually keep the sample simple and keep the tricky inputs for the hidden tests [[book:CP4-1:33|(p. 3)]]. The sample exists to show the format and to check that you understood the rules. It is not there to test your program for you.

So use the sample for what it is good at: checking your reading. Then test the rest yourself. Never submit a program that fails the sample; there is nothing to gain from that verdict. But never trust a program just because it passes the sample, either.

On Ladder day 3 you practise exactly this: you read two real problems and work their samples by hand, without writing code.

> [!why] Why statements are written so formally
> A statement has to be exact enough that thousands of people, who cannot ask questions, all understand the same task. The story makes it interesting. The input, output and constraints make it exact. When the two seem to disagree, the formal parts win, because they are what the tests were built from.
>
> The constraints do a second job. They tell you how fast your method must be. A method that is fine for n = 100 can be far too slow for n = 200,000. [[CON-01.04]] shows how to read that from the bounds, and the complexity article (CPX-01) goes much deeper.

### Where the picture breaks

The flat-pack booklet is a useful picture, but a problem statement differs from it in important ways.

- The booklet shows **every step** of the assembly. A statement never tells you the method. Finding the method is the whole problem.
- The booklet's worked step is one of many steps you will repeat. The sample is one input out of many, and the hidden inputs can be very different from it.
- If a screw is missing, you can phone the shop. In a contest there is usually a way to ask the judges a question, but answers are short, and often just "read the statement".
- A booklet with a misprint is still usable. A statement is read literally by the tests: one missed word, like "or earlier", changes the right answer.

### Mistakes and misconceptions

> [!watch] Skipping the constraints
> The constraints decide which types you need and how fast your method must be. Skipping them leads to overflow (as with the library fees) and to programs that are correct but far too slow. Read every bound and ask what it allows.

> [!watch] Trusting the story over the formal sections
> When the story says "a few books" and the constraints say up to 200,000, the constraints are what the tests use. The story is there to make the task easier to picture, not to tell you the sizes.

> [!watch] Missing "multiple test cases"
> Many statements start with "The first line contains t, the number of test cases". A program that solves only one case reads the first case, prints one answer, and stops. The verdict is Wrong answer on test 1, even though your method is right. [[CON-01.03]] shows the formats.

> [!watch] Printing more, or less, than the output section asks
> If the output section asks for one integer, print one integer. If it asks for the indices of the books, check whether they count from 0 or from 1. If it asks for "YES" or "NO", check the exact spelling and case it wants.

> [!watch] Ignoring "print any of them"
> When many answers are correct, the sample shows just one of them. Your program may print a different correct answer, and that is fine. Do not waste time trying to match the sample exactly in such problems.

> [!watch] Overlooking the smallest case
> "1 ≤ n" means a test with n = 1 exists. "0 ≤ n" means a test with nothing in it exists. A quick idea often breaks on the smallest case, so it is the first test to try by hand.

> [!watch] Submitting before working the sample by hand
> If you cannot get the sample output with pen and paper, your program will not get it either. Work the sample first; it is the cheapest check there is.

### Check yourself

**1. Which part of a statement tells you whether your totals need a 64-bit type: the story, the output section, or the constraints? Explain.**

<details class="answer">
<summary>Ask which part gives the largest values</summary>

The constraints. They give the largest possible values, and from them you work out the largest number your program computes. In "Library returns", days up to 10^9 mean a fee before the cap of almost 3·10^9, more than an `int` holds.

</details>

**2. Compute by hand. For "Library returns", what is the output for this input:** `3`**, then** `1 14`**,** `1 15`**,** `20 20`**?**

<details class="answer">
<summary>Work one book at a time</summary>

The fine is 79 coins. The first book contributes `(14 − 1) · 3 = 39`. The second would cost `(15 − 1) · 3 = 42`, but the per-book cap reduces it to 40. The last book is on time. Apply the cap before adding the three fines.

</details>

**3. True or false, with a reason: a statement says "1 ≤ n ≤ 10". I may assume n is at least 2, because a problem about pairs with one item makes no sense.**

<details class="answer">
<summary>Read the bound, not your instinct</summary>

False. The constraint allows n = 1, so a test with n = 1 may exist, and your program must print the right answer for it (often 0). The constraints are the promise, not your sense of what is sensible.

</details>

**4. What changes if the statement says "If there are several answers, print any of them"?**

<details class="answer">
<summary>Ask who decides what is valid</summary>

The judge no longer compares your output with one fixed answer. It runs a special checker that tests whether your answer is valid. Your output may differ from the sample output and still be accepted.

</details>

**5. A problem's sample has n = 3 and small numbers. Name two tests you would make yourself before submitting, and say why.**

<details class="answer">
<summary>Go to the two ends of the bounds</summary>

The smallest case the constraints allow (for example n = 1), because quick ideas often break there. And a test with the largest values allowed, because sums or products may overflow, and slow methods show up only on big inputs. Ties or equal values are a good third choice when the statement does not say the values are distinct.

</details>

**6. Explain it back: why read the input and output sections before the story?**

<details class="answer">
<summary>Ask what each part is a promise about</summary>

They are the exact contract with the judge: what arrives and what must be printed. Reading them first tells you which details of the story your program needs. Then the story is easier to follow, and you are less likely to solve a different problem from the one the tests check.

</details>

### Change one thing

Change a single sentence of "Library returns": the cap of 40 coins now applies to the **total**, not to each book. Work the sample again with the same four books. The fees before any cap are 0, 6, 60 and 0, which add up to 66. The answer becomes 40 instead of 46.

Now ask the questions from this section about the new version. Does the output still ask for one integer? Can the total before the cap still be too large for an `int`? It can be far larger than before, because 200,000 books may each be almost a billion days late. One changed phrase moved the cap, and with it the largest number your program has to hold. That is why the second slow reading is worth the time.
