---
id: LNG-03.06
title: "Fast input and output"
level: L1
hard: false
prereqs: ["LNG-03.02", "LNG-02.02"]
cues: ["fast I/O", "sync_with_stdio", "cin.tie", "cin is slow", "time limit exceeded reading input", "read 10^6 numbers", "scanf vs cin speed", "getchar fast reader", "fread", "custom fast input", "is my input too slow"]
---

> [!story] The program that did nothing and was too slow
> A problem gives you a million temperatures and asks for the warmest. One number is remembered, a million are compared. You send it in and get "Time limit exceeded", with a limit of one second. What can be slow about a program that only looks for the largest number?

Not the looking. A million comparisons take a few thousandths of a second. The slow part stands in front of it: `cin >> x;`, a million times.

I measured it. A program that reads a million numbers and adds them up needed **1.19 seconds** with `cin` as it starts. With two extra lines at the top of `main` it needed **0.11 seconds**. Nothing else was changed. So there is one habit to learn here, and one question to ask: when is the input really the problem?

### The two lines

`ios::sync_with_stdio(false);`

`cin.tie(nullptr);`

Put them first in `main`, before anything is read or printed. You will find them in nearly every solution you look at, often on one line and with `0` in place of `false` and `nullptr` [[book:CPH:15|(CPH, p. 5)]]. They are part of the template in [[LNG-02.01]], and [[LNG-02.02]] explains what they switch off. In short:

- The first line ends the cooperation with the older `scanf` and `printf`. C++ may then fetch input in large portions. The price: never mix the two styles after it.
- The second line unties `cin` from `cout`. Otherwise the output is flushed before reads, so that a question reaches the screen before the program waits for an answer.

This section answers the questions that are left. How much does each line bring? When do you need more than that? And what does "more" look like?

### The picture

> [!picture] Shopping with a basket
> You need a hundred things from the shop. You could walk there a hundred times and bring back one thing each time. Or you take a basket, fill it, and walk as rarely as possible.
>
> | Shopping | Reading |
> |---|---|
> | The shop | The input, managed by the operating system |
> | One walk | One request to the system, with its fixed cost |
> | One item per walk | Fetching single characters |
> | The basket | A buffer, a piece of memory in your program |
> | Taking the next item out of the basket | Getting the next character, almost free |
> | The basket is empty: walk again | The buffer is used up: one more request |

The number of things you bring home is the same. Only the number of walks changes.

### Example 1 · Counting the walks

Take the input `5 120 7 3300 48 9`, which has 18 characters with its line end. One reader fetches one character per trip. The other has a basket for eight. A program counted:

> [!pause] How many trips?
> 18 characters, eight per trip. How many trips does the basket need? And after the first trip, which numbers are in the basket completely?

{{trace: LNG-03/basket.trace.md}}

Eight, eight and two: three trips instead of 18. Look at the first row. To read the 5, the first reader needs two trips, not one. It has to see the space behind the 5 to know that the number is finished.

Real baskets are far bigger than eight. With room for 65,536 characters, an input of ten million characters needs 159 trips.

### What each way costs

All measurements read the same file: one million numbers from −10^9 to 10^9, about 10.4 million characters. The program adds them up and prints the sum. Each line was measured three times, and the table shows the middle value.

| Way of reading | Time | Compared with the fast line |
|---|---:|---:|
| `cin` as it starts | 1.19 s | 11 times as long |
| `scanf` | 0.39 s | 3.6 times |
| A hand-written reader with `getchar` | 0.20 s | 1.8 times |
| `cin` with the two lines | **0.11 s** | 1 |
| A hand-written reader with `fread` | 0.04 s | 0.4 times |

![Five bars of reading time. cin without the two lines is by far the longest. With them it is faster than scanf and the getchar reader.](img/speed.svg)

> [!booknote] The books and this table
> Both books by Laaksonen say that `scanf` and `printf` are usually a little faster than the C++ streams [[book:CPH:15|(CPH, p. 5)]] · [[book:GCP:28|(GCP, p. 11)]]. That can be true on other systems and with streams as they start. With the two lines, `cin` won by a wide margin on my computer (Windows, g++ 15.2). Your numbers will differ. The order of the first and the fourth line in the table will not.

Now the second line alone. This test reads a number and prints one line, a million times. The first of the two lines was switched on in both versions:

| | Time |
|---|---:|
| `cin` still tied to `cout` | 2.13 s |
| after `cin.tie(nullptr)` | 0.17 s |

Both outputs were identical. The tie costs about two millionths of a second per read. That is the same price as an `endl`, and for the same reason: before each read, the output is sent.

So the two lines do different jobs. The first makes **reading** fast. The second matters when you read and print **in turns**, as you do with many test cases.

### When does it matter?

Ask the limits, not your feeling. How many numbers does the largest input have?

| Numbers to read | `cin` as it starts | with the two lines |
|---:|---:|---:|
| 1,000 | no difference | no difference |
| 100,000 | 0.14 s | 0.03 s |
| 200,000 | 0.26 s | 0.04 s |
| 1,000,000 | 1.19 s | 0.11 s |

About 0.03 seconds in every cell is the start of the program itself. With a thousand numbers there is nothing to gain. With 2·10^5, a typical contest limit, the slow way takes a quarter of a second, which your algorithm may need. From 10^6 on it can decide the verdict by itself.

You don't have to make this decision in every problem. Leave the two lines in your template. They cost nothing, and then the question is settled.

### Example 2 · The warmest and the coldest day

**The task.** Read n and n temperatures. Print the warmest, the coldest and the difference. 1 ≤ n ≤ 10^6, and each value is from −10^9 to 10^9.

{{code: LNG-03/spread.teach.cpp region=spread}}

For `5` and `3 -2 8 0 4` it prints `8 -2 10`.

The work per number is constant, so the time is the reading time. `warmest` starts with the smallest possible value, so that the first number replaces it. `max` and `min` give the larger and the smaller of two numbers.

Do the types fit? The largest difference is 10^9 − (−10^9) = 2·10^9. An `int` reaches 2,147,483,647, so it fits, but only just. If the limit were 2·10^9 per value, you would need `long long`.

> [!why] Why the program can't be faster than its reading
> Every temperature could be the warmest, so each one has to be looked at. A correct program must read all n numbers. If reading one number costs a fixed time c, then no algorithm brings you under n · c. The only thing left to improve is c.

This is worth a moment, because it tells you when to stop. If your program needs 0.12 seconds and an empty program that only reads needs 0.11, there is nothing left to gain in your algorithm.

### A reader of your own

For nearly all problems the two lines are enough. Sometimes you meet 10^7 numbers, or a limit of a few tenths of a second. Then people write their own reader. You should be able to understand one when you see it.

The idea: read characters, and build the number digit by digit.

{{code: LNG-03/fastread.teach.cpp region=reader}}

`getchar()` returns the next character as a number. The first loop skips blanks. Then comes a possible minus sign. The second loop does the real work: multiply by ten, which moves all digits one place to the left, and add the new digit on the right. `c - '0'` turns the character `7` into the number 7.

> [!pause] Build 120 yourself
> Start with x = 0 and the characters `1`, `2`, `0`. What is x after each round?

1, then 12, then 120. The character behind the last digit ends the loop. It has been taken from the input by then, and that doesn't matter, because it is a blank.

The fastest version brings its own basket. `fread` fetches up to 65,536 characters at once:

{{code: LNG-03/fastread.contest.cpp region=block}}

`next_char()` hands out one character and walks to the shop only when the basket is empty. `next_int()` is the same idea as `readInt()` above. Both readers were tested against `cin` on 1,000 random inputs.

Three warnings before you copy one. A reader like this doesn't check anything. If the input is over, or if a word comes, you get nonsense or a loop that never ends. It holds only values that fit its type, so you need a second version for `long long`. And you can't use it together with `cin` after the fast lines, because both have their own basket and each takes characters that the other one needed.

### Fast output

Printing has the same structure as reading, and you know the rules already:

- End lines with `'\n'`, not with `endl`. [[LNG-03.02]] measured 0.07 against 1.95 seconds for a million lines.
- Print the answers as you go. The output buffer collects them for you. There is no need to store everything in a text first.

### Where the picture breaks

- A walk to the shop takes as long with an empty basket as with a full one. With computers, a large portion takes a little longer than a small one. But a hundred portions always cost far more than one of the same total size.
- You choose the size of your basket. With `cin` the library has chosen it.
- In a real shop you can put something back. A character that was taken by one reader is gone for all the others.

### Seven small failures

> [!watch] The two lines in the wrong place
> Set `ios::sync_with_stdio(false)` before any standard stream input or output. Calling it later has implementation-defined effects. You can change the tie separately with `cin.tie(nullptr)`, which affects subsequent reads.

> [!watch] Mixing styles after the fast line
> A `printf` in the middle of `cout` lines can appear in the wrong place. [[LNG-02.02]] shows it happening. Decide on one style per program.

> [!watch] endl behind the fast lines
> `endl` writes a newline and explicitly flushes the stream. Untying `cin` only removes automatic flushes before reads. It cannot cancel the flush requested by each `endl`. For batch output, write `'\n'` between lines.

> [!watch] Untying in an interactive problem
> After `cin.tie(nullptr)`, reading a reply no longer automatically flushes `cout`. If your question remains buffered, both sides may wait. Send each complete question with `cout << question << '\n' << flush;` before reading.

> [!watch] Blaming the input too early
> With n ≤ 1,000 the input is never the reason for a time limit. Count the steps of your algorithm instead.

> [!watch] A fast reader without a minus sign
> Many copied readers ignore the `-`. All your tests with positive numbers pass. Test `-5` first.

> [!watch] Passing big inputs through the terminal
> Printing a million lines into the terminal window takes many seconds. That measures your terminal and not your program. Redirect the output into a file before you take the time.

### Check yourself

**1. A problem has t ≤ 10^5 test cases with two numbers each, and one line of output per test case. Which of the two lines matters most here?**

<details class="answer">
<summary>Reading, printing, reading, printing</summary>

`cin.tie(nullptr)`. The program reads and prints in turns, so with the tie the output would be sent 10^5 times, about 0.2 seconds. The first line helps too, with 2·10^5 numbers.

</details>

**2. Your solution needs 1.3 seconds for n = 10^6. How do you find out in one minute whether the reading or the algorithm is slow?**

<details class="answer">
<summary>Take something away</summary>

Make a copy that only reads the input and prints one number. Time it on the same file. If it needs about 1.2 seconds, the reading is the problem.

</details>

**3. Why does a reader with a basket still read every character exactly once?**

<details class="answer">
<summary>Who hands out the characters?</summary>

The basket is filled in the order of the input, and `at` moves forward by one for each character handed out. A new portion is fetched only when the old one is used up. So nothing is skipped and nothing comes twice.

</details>

**4. Follow the digit loop for** `-307`. **What are the values of x?**

<details class="answer">
<summary>Shift left, add on the right</summary>

The minus sign is remembered. Then x is 3, 30 and 307. At the end the function returns −307.

</details>

**5. Someone removes the two lines because "the program is interactive". Is that a good reason?**

<details class="answer">
<summary>What does the tie do for you there?</summary>

It is one possible solution. With the tie, `cout` is sent before each read, so the questions arrive. The other solution is to keep the lines and flush after each question. Both work. Forgetting both is the mistake.

</details>

**6. Why can't you combine** `readInt()` **with** `cin >> name` **in a program with the fast lines?**

<details class="answer">
<summary>Two baskets, one shop</summary>

After `sync_with_stdio(false)` the two have separate buffers. `cin` may already have fetched characters that `getchar` should have read, and they are missing there.

</details>

### Change one thing

Run the measurement with a thousand numbers instead of a million, with and without the two lines. Which one is faster?

I got 0.029 and 0.030 seconds, 0.029 and 0.028, and one run where the first start of the program took 0.064. There is no winner. Almost all of that time is the start of the program.

This has two lessons. Measure with the largest input that the limits allow, because small ones show nothing. And don't trust a single run: the 0.064 would have "proved" something that isn't true.

### What comes next

Whole numbers come in and go out quickly now. One thing is missing: numbers with a decimal point. `cout` has its own idea of how many digits you want to see, and it is usually not the idea of the statement.
