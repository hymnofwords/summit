---
id: LNG-03.02
title: "Line ends: newline and endl"
level: L1
hard: false
prereqs: ["LNG-03.01"]
cues: ["'\\n' vs endl", "newline in C++", "endl is slow", "print numbers separated by spaces", "trailing space", "blank line between test cases", "presentation error", "multi-character character constant", "escape characters", "print a quote or backslash"]
---

> [!story] Four trains, one number
> The station asks you for a board with the next four departures, in minutes: 10, 25, 40 and 55. Your program calculates them correctly and prints `10254055`. Every digit on the board is right, and nobody can read it.

What is missing? Three spaces and one line end. You don't see them when you read a printed line, and that is why beginners forget them. A judge sees them, and so does every person who stands in front of your board.

Count once more: four numbers need **three** spaces, not four. Keep that in mind. It is the only tricky thing in the first half of this section. The second half is about speed. There are two usual ways to end a line, and in a large output one of them took 27 times as long as the other.

### Making the invisible visible

The line end is a real character, like a letter. You write it as `\n`, with a **backslash**, the one that leans to the left. Two signs in your code, one character in the output.

Here are four ways to print the departures. The program replaced every space by `·` and every line end by `⏎`, so you can see what is really there:

{{trace: LNG-03/marks.run.md}}

| Version | Good for |
|---|---|
| A space after every number | Most judges accept it. There is one space too many at the end |
| A space between the numbers | Exactly what a statement means by "separated by spaces" |
| A line end after each number | A statement that says "one per line" |
| Nothing in between | Never |

Most checkers compare word by word and ignore extra spaces at the end of a line. [[CON-01.03]] explains that. A few older judges compare every character and answer "Presentation Error" or "Wrong answer" for a space too many. The second version is right everywhere, so learn to write that one.

### Example 1 · A row with spaces between

**The task.** Read n, the first departure and the gap between two trains. Print the n departure times on one line, with one space between them. Here 1 ≤ n ≤ 1,000, and the other two numbers are from 0 to 1,000.

```input
4 10 15
```

```output
10 25 40 55
```

The program needs to do the same thing n times. That is a loop, and loops have their own article, [[LNG-07]]. For now one sentence is enough: the line `for (int i = 0; i < n; i++)` runs the block behind it n times, and `i` counts 0, 1, 2 and so on up to n − 1. An `if (…)` runs the instruction behind it only when the condition is true.

> [!pause] Before the code
> You want a space **between** the numbers. You print one number per round. In which rounds do you print a space, and do you print it before the number or after it?

{{code: LNG-03/row.teach.cpp region=row}}

{{trace: LNG-03/row.run.md}}

The idea is in the `if`. Every number brings its own space **in front**, except the first one. So in the round with `i = 0` there is no space, and in the rounds 1, 2 and 3 there is one. That makes three spaces for four numbers.

You could also think from the other side: every number gets a space **behind** it, except the last. Then the condition is `i < n - 1`. Both are correct. I prefer the first, because "am I the first?" is easier to answer than "am I the last?". When you read numbers until the input ends, you don't know that a number is the last one until it is too late.

The line end stands after the closing brace of the loop. It belongs to the row, not to the number.

Test the edges. For n = 1 there is one number and no space at all. If n = 0 were allowed, the program would print an empty line, and you would have to look in the statement whether that is wanted.

The values are small: at most 1,000 + 999 · 1,000 = 1,000,000. An `int` holds that easily. The program does a fixed amount of work per number, so the time grows in step with n.

Contest code often squeezes the choice into one expression:

{{code: LNG-03/row.contest.cpp region=row}}

Read the end of that line slowly. `" \n"` is a text with two characters: a space at position 0 and a line end at position 1. The square brackets pick one of them. The comparison `i == n - 1` is 0 in every round but the last, and then it is 1. So every number gets a space behind it, and the last one gets the line end. It is short and common in other people's solutions. Use it when you can explain it without stopping. Note that for n = 0 this version prints nothing at all, not even a line end.

### Example 2 · Blank lines between blocks

Some statements want a blank line between two answers. A blank line is nothing more than a second line end directly after the first. The question is the same as with the spaces: between them, or after each one?

{{code: LNG-03/blanks.cpp region=blanks}}

{{trace: LNG-03/blanks.run.md}}

Three blocks have two blank lines between them. The program prints the blank line at the **start** of a block, if it is not the first. Compare that with the spaces in Example 1. It is the same `if`.

When the statement says "print a blank line **after** each test case", leave the `if` out and print it at the end of every block. Read the word in the statement: *between* or *after*. Competitive Programming 4 shows both versions next to each other and warns that one blank line too many can cost you a Presentation Error on some judges [[book:CP4-1:54|(pp. 24–25)]].

### Characters that need a backslash

The backslash tells the compiler that the next sign has a special meaning. You need four of them:

| In your code | In the output |
|---|---|
| `\n` | a line end |
| `\t` | a tab, which jumps to the next column |
| `\"` | a double quote inside a text |
| `\\` | one backslash |

{{code: LNG-03/escapes.cpp region=escapes}}

{{trace: LNG-03/escapes.run.md}}

Look at the last line of the code. One piece of text can hold several line ends, and two in a row make an empty line.

You can write the line end in single quotes, `'\n'`, or in double quotes, `"\n"`. Single quotes hold exactly **one** character. Double quotes hold a text of any length. For a line end both work, and I measured no difference worth talking about: one million lines took between 0.055 and 0.099 seconds in three runs of each.

What if you lean the stroke to the wrong side?

{{code: LNG-03/slash.cpp}}

{{trace: LNG-03/slash.run.md}}

Two different accidents. In double quotes, `"/n"` is ordinary text, a slash and an n, and it is printed as it stands. In single quotes, `'/n'` tries to put two characters into a place for one. C++ turns them into a strange number, here 12142. The program still compiles, and the compiler gives you a hint:

{{trace: LNG-03/slash.diag.md}}

When an answer has a mysterious number glued to its end, look for single quotes with two characters inside.

### endl, and what it does on top

Many books end a line like this: `cout << total << endl;`. `endl` is written without quotes. It prints the same line end, and then it does a second thing. To see it, you have to know where output goes.

> [!picture] The crate and the porter
> Your program is a shop, and the screen or the output file is the customer across the street. A porter carries the goods over in a crate. One trip takes far longer than putting one more bread into the crate.
>
> | The shop | Your program |
> |---|---|
> | Goods | The characters you print |
> | The crate at the door | A piece of memory called the **output buffer** |
> | Putting something into the crate | `cout << x`, which is very quick |
> | The porter walks across the street | The operating system takes over the characters, which is slow |
> | "Go when the crate is full" | What happens with `'\n'` in a large output |
> | "Go now, even with one bread" | `endl`, or `flush` |
> | Closing time: the last crate goes over | The program ends, and everything left is sent |

Sending the buffer away before it is full is called **flushing**. `endl` means "end the line **and** flush".

How many trips is that? A small program simulated a crate with room for 16 characters and printed six words, each with its line end. A real buffer holds thousands of characters, but the pattern is the same.

> [!pause] Count the trips
> `bread`, `milk` and `eggs` with their line ends have 6, 5 and 5 characters. When does the first full crate leave in the `'\n'` version? How many trips does the `endl` version need for six words?

{{trace: LNG-03/crate.trace.md}}

![With a plain line end three lines fill a crate and two trips are enough. With endl each of the six lines is a trip of its own.](img/crate.svg)

After `eggs` the crate is exactly full, and it still stands at the door. It leaves when `apples` needs room. In the end: 2 trips against 6.

Now the same with real programs. Both print the numbers from 1 to N, one per line, into a file. The fast input and output line of [[LNG-02.02]] is in both.

| Lines printed | with `'\n'` | with `endl` |
|---:|---:|---:|
| 10,000 | 0.03 s | 0.05 s |
| 100,000 | 0.03 s | 0.23 s |
| 1,000,000 | 0.07 s | 1.95 s |

Both files were identical, down to the last byte. The only difference is the walking.

### Which one to use

Ask how much you print, and who is waiting for it.

- **A few lines.** It does not matter. With 10,000 lines you cannot feel the difference.
- **Many lines.** Use `'\n'`. With 10^5 lines `endl` costs a noticeable part of a one-second limit, and with 10^6 it costs all of it.
- **A dialogue with the judge.** In an interactive problem the judge waits for your question before it answers. There the flush is necessary, and `endl` is the right tool. [[LNG-02.02]] treats that case.

You don't want to think about this for every line, so make it a habit: `'\n'` always, and `endl` only when somebody is waiting. The Competitive Programmer's Handbook gives the same advice [[book:CPH:15|(p. 5)]].

> [!why] Why does a wrong habit cost nothing at first?
> The cost of `endl` is per line, and it is small: about two millionths of a second on my computer. With ten lines you lose nothing. The loss only shows in the problems with the largest outputs. There it looks like a slow algorithm, so people search in the wrong place.

There is one more moment when the flush helps you. If a program crashes, whatever is still in the crate can be lost. So when you hunt for a crash, print your notes to `cerr`. That output does not wait in a crate.

### Other ways to print a line

In C programs you will find three small functions. `puts("bread")` prints the text and adds a line end by itself. `fputs("milk", stdout)` prints the text and adds **nothing**. `putchar('A')` prints one character. I ran `puts("bread")`, then `putchar('A')` with a line end, then `fputs` with milk and with eggs. The result was `bread`, `A` and `milkeggs`. So if two lines stick together in such a program, look for `fputs`. Modern C explains the three on [[book:MC:127|pages 115–116]].

### Where the picture breaks

- A porter brings you news from the other side. Flushing does not. You don't learn whether the output was right, or whether anybody read it.
- The crate does not only leave when it is full or when you call. By default it also leaves just before `cin` reads. The fast line switches that off, and [[LNG-03.06]] measures what it costs.
- On your own screen you see no difference between the two versions of a short program. At the end everything is sent. The crate is only visible in the timing.

### Seven small failures

> [!watch] The space test with the wrong number
> With `if (i > 1)` the board shows `1025 40 55`. The first space belongs in front of number 1, the second number. Test with two numbers, the smallest row that has a space.

> [!watch] The line end inside the loop
> Put `cout << '\n';` inside the braces and every number stands on its own line, with a space in front of all but the first. See "Change one thing" below.

> [!watch] No line end between two test cases
> Two answers `12` and `7` become `127`. The sample with one test case looks fine. The second test case shows the bug.

> [!watch] Quotes around endl
> `cout << "endl";` prints the four letters. `endl` is not a text, it is an instruction to the stream.

> [!watch] endl in a loop with 10^5 rounds or more
> The program is right and gets Time limit exceeded. Search your code for `endl` before you search for a better algorithm.

> [!watch] A comma instead of arrows
> `cout << 4, 5;` prints only 4. With warnings switched on, the compiler tells you that the part after the comma has no effect. Every piece needs its own `<<`.

> [!watch] An extra line end that means something
> Most judges ignore one blank line too many. Some count lines, above all in problems about text. Print exactly what the statement shows.

### Check yourself

**1. You print seven numbers in a row, separated by spaces. How many spaces, and how many line ends?**

<details class="answer">
<summary>Draw three numbers first</summary>

Six spaces and one line end. With three numbers you can see it: two gaps, then the end of the row.

</details>

**2. What does** `cout << "a\n\nb\n";` **print?**

<details class="answer">
<summary>Two line ends in a row</summary>

It prints three lines. The first newline ends the line containing `a`. The second ends an empty line. The final newline ends the line containing `b`. It leaves the cursor at the start of the next line.

</details>

**3. A program prints 200,000 lines with** `endl` **and needs 0.6 seconds, with a limit of one second. Is there anything to change?**

<details class="answer">
<summary>Where do the 0.6 seconds go?</summary>

Yes. Going by the table, 200,000 flushes alone cost around 0.4 seconds. Replace `endl` by `'\n'`. The judge's computer may be slower than yours, and 0.6 is too close to the limit.

</details>

**4. Why is "a space in front of every number except the first" easier than "behind every number except the last"?**

<details class="answer">
<summary>What do you know, and when?</summary>

You always know whether a number is the first. Whether it is the last you know only if you know how many there are. When you read until the input ends, you don't.

</details>

**5. Your friend says:** `endl` **is wrong and should never be used. What do you answer?**

<details class="answer">
<summary>Who is waiting for the output?</summary>

It is a line end plus a flush. In an interactive problem you need that flush, otherwise the judge never sees your question and both sides wait. In all other programs the flush is wasted time.

</details>

**6. What does** `cout << 1 << '/n' << 2;` **tell you about its author?**

<details class="answer">
<summary>Look at the stroke and the quotes</summary>

They wanted a line end and used the wrong slash. In single quotes the two characters become a number, so the output is the digits 1, 12142 and 2 in one row. The fix is `'\n'`.

</details>

### Change one thing

In Example 1, move the line `cout << '\n';` up into the loop, behind the number. What does the board look like now, for `4 10 15`?

Four lines: `10`, ` 25`, ` 40` and ` 55`. The last three start with a space, because the `if` still does its job. The numbers are right, and a checker that compares word by word would even accept it. On a strict one it fails, and on a real board it looks broken.

A line end is an instruction like any other. It runs as often as the braces around it say. When your output has too many or too few lines, look at the braces before you look at the numbers.

### What comes next

You can read a fixed number of values and print a row. Most contest inputs hold many small tasks in one file. The next section reads them one after the other without losing its place.
