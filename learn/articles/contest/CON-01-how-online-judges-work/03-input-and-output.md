---
id: CON-01.03
title: "The exact rules for input and output"
level: L0
hard: false
prereqs: []
cues: ["multiple test cases", "the first line contains t", "read until end of file", "input ends with 0", "presentation error", "extra blank line", "does the judge ignore spaces", "YES or yes", "how many decimals", "absolute or relative error", "checker", "special judge", "print any answer", "interactive problem", "grader functions"]
---
> [!story] Same answer, different verdict
> Two friends solve the same problem: "print the probability, with an absolute or relative error of at most 10^-6". The true answer for the first test is one third. One friend's program prints `0.3333333333`. The other's prints `0.33`.
>
> The first gets Accepted. The second gets Wrong answer on test 1. Both programs knew the answer was one third; the second one printed too few digits. And a third friend, whose program printed `0.333333333333333`, was also accepted, even though that is not the same text as the author's `0.333333`.
>
> So the judge does not always demand identical text. It forgives some differences and not others. This section explains exactly which, and how the input side works too: how a file can hold many test cases, and how your program knows when to stop reading.

### The picture: the supermarket self-checkout

> [!picture] A self-checkout scanner reading your shopping
> At a self-checkout you put items on the belt one by one. The scanner reads each barcode and compares it with what should be there. It does not care whether you leave a big gap or a small gap between items. An item that should not be there, like a bag of crisps you did not mean to buy, makes the total wrong. A missing item does too. Loose fruit goes on a scale, and the scale accepts a tiny difference in weight. Some older machines are fussier and complain if anything is out of place. And for some items, like alcohol, a staff member checks your ID instead of a barcode: any valid ID will do.
>
> | At the self-checkout | At the judge |
> |---|---|
> | Items on the belt, read one by one | **Tokens** in your output: words and numbers, read one by one |
> | Gaps between items do not matter | Spaces and line breaks between tokens do not matter (on most judges) |
> | An item that should not be there | An extra token, like `Enter n:` or a debug value |
> | A missing item | Output that ends too early |
> | The scale accepting a tiny weight difference | A decimal answer accepted within a small error |
> | An old, fussy machine | A strict checker where every space and blank line counts |
> | Staff checking that any valid ID is shown | A special checker that tests whether your answer is valid, when many answers are right |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

The judge reads your input and output as a sequence of **tokens**: numbers and words separated by spaces or line breaks. When your program reads the input, it takes the tokens in order, and on most problems it does not matter how they are spread over lines. When the judge checks your output, a small program called the **checker** compares your tokens with the author's, in order. Most checkers ignore the amount of space between tokens. Some compare every character. For decimal answers, the checker allows a small error. For problems with many right answers, the checker tests whether yours is valid.

On the input side, one input file often holds many test cases. The statement tells you which of three layouts it uses, and your program must follow that layout exactly.

### Tokens: how input is read

Here is the most useful fact about reading input: when a program reads a number, it first skips any spaces and line breaks, then reads the digits. So these three inputs look different but are read in exactly the same way:

```input
3
8 30 70
```

```input
3 8 30 70
```

```input
3
8
30
70
```

Each one is the same sequence of four tokens: `3`, `8`, `30`, `70`. Laaksonen points this out in his first chapter: reading values one by one works whatever the mix of spaces and newlines [[book:CPH:14|(pp. 4–5)]].

Line breaks matter only when the meaning depends on them. The two common cases are a line of text that contains spaces, such as a full name, and a line whose number of values is not given. Reading a whole line is a different operation in C++ (`getline`), and the input/output article (LNG-03) shows it.

### Multiple test cases in one file

Some problems run your program once per test case. Many others put many test cases into one input file, so your program must solve them all in one run. Halim and his co-authors list three common layouts [[book:CP4-1:53|(pp. 23–24)]]. We will see all three on one small task written for Learn.

> **Daily steps.** Each test case describes one walker: the number of days k, then k step counts. For each walker, print the total number of steps.

The same three walkers will appear in each layout: 4000 and 6500 steps; 12000 steps; 800, 900 and 1000 steps. The answers are 10500, 12000 and 2700.

#### Layout 1: the number of test cases comes first

This is by far the most common layout on Codeforces and AtCoder today. The first token says how many test cases follow.

```pseudo
read t
repeat t times:
    read k
    read k step counts and add them up
    print the total
```

Here is the input `3` / `2 4000 6500` / `1 12000` / `3 800 900 1000` read token by token. The table was printed by a program that reads exactly this way:

{{trace: CON-01/formats-count.trace.md}}

#### Layout 2: a stop value marks the end

Older problems often end the input with a special value, usually 0, that is **not** a test case. Your program reads test cases until it meets that value, and then stops, even if more text follows.

```pseudo
repeat:
    read k
    if k is 0: stop
    read k step counts and add them up
    print the total
```

{{trace: CON-01/formats-stop.trace.md}}

#### Layout 3: read until the input ends

Some problems give no count and no stop value. The test cases go on until the end of the file. Your program tries to read the next k; when the input has run out, the read fails, and that failure is your signal to stop.

```pseudo
while reading k succeeds:
    read k step counts and add them up
    print the total
```

{{trace: CON-01/formats-eof.trace.md}}

![The same three walkers in three layouts: a 3 in front, a 0 at the end, or nothing at the end.](img/layouts.svg)

All three layouts give the same output. What changes is only how the program knows when to stop. Use the layout the statement describes, and nothing else. A program written for layout 2 that meets a layout 1 file will read the count 3 as "3 days" and get everything after it wrong.

> [!booknote] One test case per file
> Halim and co-authors note that Kattis prefers one test case per file and discourages the multiple-case layouts [[book:CP4-1:53|(p. 23, footnote)]]. On Kattis, the judge itself runs your program once for each file. On Codeforces, a single test file very often holds thousands of small test cases, and the statement then promises a bound on their total size. [[CON-01.04]] shows why that promise matters.

### Case numbers and blank lines

Some problems want each answer labelled, for example `Case #1: 10500`. Some also want a blank line between answers. Read the output section carefully, because "between answers" and "after each answer" are different:

{{trace: CON-01/formats-cases.trace.md}}

This output has a blank line **between** cases: two blank lines for three cases, none after the last. A program that prints a blank line **after** every case prints one more blank line at the end. Halim and co-authors warn that on strict judges this gives a separate verdict, **Presentation Error**: the numbers are right but the layout is not [[book:CP4-1:54|(pp. 24–25)]]. They also note that Kattis ignores such whitespace differences. Codeforces, too, usually compares tokens, so the extra blank line passes there. You cannot know without reading the site's rules, so the safe habit is to match the output section exactly.

When the number of values on a line varies, the statement usually gives the count first ("k, then k values"). If it does not, the end of the line is the only marker, and your program must read line by line. Both appear in the same pages of Halim and co-authors [[book:CP4-1:55|(p. 25)]].

### Files, graders and conversations

Three other arrangements turn up now and then. You only need to recognise them for now.

- **Files instead of the keyboard and screen.** Old olympiad tasks read from a file named `INPUT.TXT` and wrote to `OUTPUT.TXT`. Laaksonen shows the IOI 1994 task that did exactly this [[book:GCP:328|(p. 321)]]. Some olympiads still name files in the statement. Laaksonen also shows two lines of C++ that redirect the standard streams to named files, so the rest of the program does not change [[book:CPH:16|(p. 6)]]. Only use files when the statement names them.
- **Function-style tasks.** Modern IOI tasks do not use standard input at all. You write one or more **functions**, and the judge's own program, the **grader**, calls them and checks what they return. For local testing you get a **sample grader** that reads ordinary input and calls your functions [[book:GCP:337|(pp. 330–331)]]. Laaksonen's advice is to practise this kind of task before an olympiad, so the interface does not cost you time on the day.
- **Interactive problems.** Here your program has a conversation with the judge: it prints a question, the judge answers, your program asks again, until it prints its final answer. The judge's answers depend on your questions. These problems have their own rules (you must flush your output after each question) and their own verdict for a program that stops talking, covered in [[CON-01.05]]. A later article treats them in full.

### What the judge compares: checkers

After your program finishes a test, the judge runs a **checker**: a small program that decides whether your output is acceptable. Different problems use different checkers.

| Checker | What it compares | Where you meet it |
|---|---|---|
| Exact | Every character, every space, every line | Old strict judges; rare today |
| Tokens | The words and numbers in order; any spacing between them | Most problems on Codeforces, AtCoder, CSES, Kattis |
| Ignore case | Tokens, but `YES`, `Yes` and `yes` count as equal | Problems whose statement says the case does not matter |
| Decimal with tolerance | Numbers equal within a small error, such as 10^-6 | Problems with decimal answers |
| Special | Whether your answer is valid at all | "If there are several answers, print any of them" |

Here is the heart of a real token checker, written for Learn. The first part decides whether two tokens count as equal in a given mode. You do not need to follow every line; read the comments.

{{code: CON-01/checker.teach.cpp region=same}}

The second part walks through both outputs token by token and reports the first difference:

{{code: CON-01/checker.teach.cpp region=loop}}

This checker was tested against a second checker written in a different way, on 1,500 random cases and 13 hand-made ones, and the two always agreed.

### Example: ten outputs through four checkers

Here are ten things a program might print, each compared with the author's answer by the four checkers above. Every cell was computed by the same rules as the checker program.

{{trace: CON-01/checker-cases.trace.md}}

Read the table row by row, because each row is a lesson.

> [!pause] Predict one row
> The author's answer is `2.50` and a program prints `2.5`. Which of the four checkers accept it? Decide, then find that row in the table.

- The **prompt** fails everywhere. No checker forgives an extra word.
- **Different spacing** and **a space at the end of a line** fail only the exact checker. On a token checker they are harmless.
- **An extra blank line at the end** is the Presentation Error case: wrong for an exact checker, fine for a token checker.
- `yes` **instead of** `YES` passes only when the problem says the case does not matter. Many Codeforces statements say exactly that ("you can output the answer in any case"); others do not. Check every time.
- **More decimals** pass a tolerance checker. **Too few decimals** fail it, because 0.33 is 0.003333 away from one third, far more than 10^-6.
- **Scientific notation** (`1e+06`) and **a missing trailing zero** (`2.5` for `2.50`) pass the tolerance checker, which compares values, not text. A token checker compares text and rejects them. This is why problems with decimal answers use a tolerance checker, and why problems with whole-number answers expect whole numbers printed plainly.

### Decimal answers: what "error at most 10^-6" means

A statement may say: "Your answer is accepted if its absolute or relative error does not exceed 10^-6." In plain words:

- The **absolute error** is how far your number is from the true one. For an answer near 0.33, being within 0.000001 is enough.
- The **relative error** is that distance divided by the size of the true answer. For an answer near 5,000,000, being within 5 is enough, because 5 is 10^-6 of 5,000,000.
- "Absolute **or** relative" means either one being small enough is fine. In practice: for small answers the absolute error decides; for large ones the relative error does.

Two habits follow. First, print **more digits than needed**: if the error allowed is 10^-6, printing 9 or 10 digits after the point is safe. Second, make sure your program prints a plain decimal, not scientific notation, unless the statement allows it. The types article (LNG-04) shows how to fix the number of digits.

> [!why] Why checkers forgive some things and not others
> A checker's job is to accept every correct answer and reject every wrong one. Spacing does not change what an answer says, so most checkers ignore it. A decimal computed on a computer is almost never exact, so a tolerance is fair. Several correct answers can exist, so a special checker tests validity instead of matching one answer.
>
> But a checker cannot guess what you meant. An extra word might be a label or might be a wrong answer, and the checker has no way to tell. So anything that changes the tokens is treated as wrong.

### Where the picture breaks

- A shop scanner does not care in which **order** you scan your items. A checker does: the third token you print is compared with the third token of the answer.
- The scanner knows every product. A token checker knows nothing about meaning. `20` and `20.0` are different tokens to it, though the same number to you; only a tolerance checker sees them as equal.
- At the shop, staff can help with a stuck item. No one at the judge looks at your output by hand; if the checker rejects it, the verdict stands.
- The self-checkout handles one customer's basket. A single input file may hold thousands of test cases, and your program must handle every one of them in one run.

### Mistakes and misconceptions

> [!watch] Using the wrong multiple-test layout
> A program written for "read until 0" that receives "count first" treats the count as data. A program written for "count first" that receives "until end of file" reads the first walker's k as the count. Read the input section and follow its layout exactly.

> [!watch] Treating the stop value as a test case
> In layout 2, the final 0 is a marker, not a walker with no steps. A program that prints an answer for it prints one extra line, and the verdict is Wrong answer. Stop as soon as you read the marker.

> [!watch] An extra blank line on a strict judge
> "A blank line between cases" means none after the last. On judges that compare exactly, the extra blank line gives Presentation Error or Wrong answer. Print the separator before every case except the first.

> [!watch] `Yes` when the statement says `YES`
> Unless the statement says the case does not matter, the checker compares letters exactly. Copy the exact spelling from the output section, including capitals and punctuation.

> [!watch] Too few decimal places
> Printing 2 decimals when the error allowed is 10^-6 throws away the precision your program computed. Print at least as many digits as the tolerance needs, plus a few more.

> [!watch] Scientific notation by accident
> C++ prints large decimal numbers like 1000000.0 as `1e+06` unless you ask for fixed notation. A tolerance checker that reads numbers may accept it, but many checkers compare text. Ask for fixed notation when printing decimals.

> [!watch] Trying to match the sample when any answer is allowed
> If the statement says "print any of them", your answer may differ from the sample and still be right. Spending time to reproduce the sample's exact answer is wasted.

### Check yourself

**1. Predict. A program reads n and then n numbers, number by number. The input is** `2` **on the first line and** `5` **and** `7` **on separate lines below it. Does the program read it correctly?**

<details class="answer">
<summary>Count tokens, not lines</summary>

Yes. The first read sets `n = 2`. The next two integer reads skip the line breaks and consume 5 and 7. A program that reads only the first line and tries to extract the whole case from that line would miss both values.

</details>

**2. Which layout is this, and when should the program stop? Input:** `2 4000 6500` **/** `1 12000` **/** `0` **/** `5 1 2 3 4 5`**.**

<details class="answer">
<summary>Look for the marker</summary>

Layout 2, a stop value. The program handles the walkers with k = 2 and k = 1, then reads k = 0 and stops. The line after the 0 must be ignored, even though it looks like a walker.

</details>

**3. True or false, with a reason: if the author's answer is** `0.500000` **and my program prints** `0.5`**, every checker accepts it.**

<details class="answer">
<summary>Ask which checker</summary>

False. A tolerance checker accepts it, because the values are equal. A token checker or an exact checker compares the text, and `0.5` is not the text `0.500000`. Problems with decimal answers normally use a tolerance checker, but print the number of digits the statement shows to be safe.

</details>

**4. Find the bug. The output section says: "Print a blank line between consecutive test cases." The program prints** `Case #i: answer` **and then a blank line, for every case. What is wrong, and when does it matter?**

<details class="answer">
<summary>Look after the last case</summary>

It prints a blank line after the last case too, one more than asked. On a judge that compares exactly, this gives Presentation Error or Wrong answer. On a token checker it passes. Printing the blank line before every case except the first matches the statement everywhere.

</details>

**5. What changes if the statement says "If there are several answers, print any of them"?**

<details class="answer">
<summary>Ask who decides what is valid</summary>

The judge uses a special checker that tests whether your answer is valid, instead of comparing it with one fixed answer. Your output may differ from the sample output and still be accepted.

</details>

**6. Explain it back: in two or three sentences, what is a token, and why do most judges compare tokens rather than exact text?**

<details class="answer">
<summary>Think of words and gaps</summary>

A token is one word or number, separated from its neighbours by spaces or line breaks. Comparing tokens checks what the answer says while ignoring how it is spaced. Spacing does not change the meaning of an answer, so most judges see no reason to fail a program for it.

</details>

### Change one thing

Take the stop-value layout and suppose a walker may have **no** recorded days, so k = 0 is now a real test case. The marker 0 no longer works: the program cannot tell an empty walker from the end. What could the author of the problem do instead?

Two repairs are common. Put the number of walkers first, or choose a marker that can never be a real k, such as −1. A marker is only safe when it can never appear as data. When you meet a stop value in a statement, check that promise in the constraints. If the marker is "two zeros on a line", one zero alone is still data.
