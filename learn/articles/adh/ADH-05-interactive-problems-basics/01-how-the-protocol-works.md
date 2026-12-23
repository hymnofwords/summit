---
id: ADH-05.01
title: "How the protocol works"
level: L3
hard: false
prereqs: [ADH-01]
cues: ["how the protocol works", "interactive problem", "this is an interactive problem", "judge and solution talk", "read the reply before the next question", "question and answer lines", "print a question and flush", "the final answer line", "reply minus one means stop", "query format", "local judge for testing", "solve with in and out", "the judge speaks first", "n queries allowed", "hidden data you cannot read", "protocol from the statement"]
---

> [!story] The service hatch
> A records office has a hatch in a wall. Behind the wall sits a clerk with a large cabinet of cards. You cannot see the cabinet. You can only write one question on a slip of paper, push it through the hatch, and wait. After a while a slip comes back with a short reply. You may then push another slip. You are allowed a certain number of slips, and at the end you must push through one last slip that says "my answer is...". If you push two slips at once, the clerk throws both away. If you ask a question the office does not understand, the clerk writes "-1" on the slip and closes the hatch. A good visitor reads the rules on the door before the first slip, writes each question exactly as the rules say, and never pushes a slip without knowing what the reply will let her do next.

Most problems in a contest hand you the whole input as a file. You read it, think, and print the answer. An **interactive problem** does not. The data stays hidden inside the judge. Your program and the judge's program run at the same time and talk to each other through standard input and output, one line at a time. What your program prints, the judge reads. What the judge prints, your program reads. You learn about the data only by asking.

The skills for this are small, but each one is needed. You must read the statement as a *protocol*, a list of messages that each side may send and in what order. You must write programs that wait for replies. And you must be able to test the whole conversation on your own machine, because the real judge gives you very little feedback when something goes wrong. This section is about the protocol and about how to test it. The next one is about flushing, and the last two are about counting questions and using them well.

### The picture: the hatch and the slips

> [!picture] A conversation through a hatch
> The hatch makes the rules of an interactive problem concrete.
>
> | At the records office | In the problem |
> |---|---|
> | the clerk and the cabinet | the judge and the hidden data |
> | a slip of paper | one line of output (a question) |
> | the slip coming back | one line of input (the reply) |
> | waiting at the hatch | reading the reply before the next question |
> | the rules on the door | the input and output format in the statement |
> | the number of slips you may use | the **query limit** |
> | the last slip with the answer | the final line, usually starting with `!` |
> | the clerk writing "-1" and closing the hatch | the judge telling you that your last line was wrong: stop at once |
> | a visitor who pushes two slips at once | a program that prints several questions before reading a reply |

![Two dashed vertical lines, one for your program on the left and one for the judge on the right. Arrows alternate between them. The judge first sends ten. Your program sends question five, and the judge replies up. Your program sends question eight, and the judge replies down. Your program ends with the line exclamation mark seven.](img/phone.svg)

The picture shows the usual shape. The judge often speaks first and gives a small piece of public data, such as the size `n`. After that the two sides take turns. Each side sends exactly one message and then waits.

The first trace shows a complete conversation for a tiny task: find the largest number in a hidden row of four numbers by asking for the numbers one by one. The program has no way to see the row, so it asks for place 1, place 2, and so on. The table shows every line in both directions, in the order they travel.

{{trace: ADH-05/maxrow.trace.md}}

### The idea in plain words

**The input is hidden, the output is a question.** In an ordinary problem you print once, at the end. Here you print many times, each print is a question, and each question is followed by a read. The program's shape is a loop: *print a question, read the reply, decide, repeat*.

**The statement is a contract.** It tells you exactly what the judge sends first, what a question looks like, what the replies can be, how to end, and how many questions you may use. Copy the formats character by character: a question may need to be `? 5` and not `?5`, `! 7` and not `!7`, and a reply of `YES` is not the same as `yes`. Counting places from 1 or from 0 is stated, and a wrong base gives a wrong answer on the very first query.

**Exactly one line each way.** Print one question per line, then read the reply. Do not print the next question before you have read the reply to this one. Some judges allow several questions in one message, but then the statement says so.

**Never print anything else to standard output.** A debug message in the output stream is read by the judge as a question. Debug text goes to `cerr`.

**Stop at once on a bad reply.** If the statement says that the judge replies `-1` to an invalid question, read the reply and exit when you see it. A program that carries on may read garbage, loop for ever, or print more lines, and the verdict is worse than it needs to be.

**The final line is part of the conversation.** The answer is printed as a line of its own, in the format of the statement, and it must be flushed like any question. After the answer the program ends. Printing the answer twice is an error.

**Test with a pretend judge.** Because the real judge cannot be run on your machine, you write a small one in your own program. It owns the hidden data, answers the questions, counts them and checks the answer. The tests in this chapter all use one, and Section 02 explains how it fits the two streams. The point is simple: if your solution is written as a function that takes an input stream and an output stream, then `cin` and `cout` are one pair of streams for the real judge and a pair of pretend streams for the test.

### A tiny example by hand

**The largest number in a row.** The judge has a row of numbers. It tells you `n`, and then you may ask `? i` for the number at place `i`. You must finish with `! m` where `m` is the largest number. With `n = 4` and the hidden row `6 2 9 4`:

1. The judge sends `4`. Your program reads it.
2. Your program prints `? 1` and reads `6`. The best so far is 6.
3. It prints `? 2` and reads `2`. The best stays 6.
4. It prints `? 3` and reads `9`. The best is now 9.
5. It prints `? 4` and reads `4`. The best stays 9.
6. It prints `! 9` and ends.

Four questions were asked and one answer was given. The query limit in this problem is `n`, so the program is within it. There is no cleverer method: the largest number could be at any place, so every place must be looked at.

**The smallest number by comparisons.** Now the judge does not tell you values. It answers `? i j` with `1` if the number at `i` is smaller than the number at `j`, and `0` otherwise. You must find the position of the smallest number in at most `n - 1` questions. Keep a *champion*, the position of the smallest number seen so far, and let every other place be a *challenger*. Ask whether the challenger beats the champion. For the numbers `8 3 9 1 6`:

- champion 1 (the 8); challenger 2 (the 3): `? 2 1` gives `1`, so the champion is now 2;
- challenger 3 (the 9): `? 3 2` gives `0`, the champion stays;
- challenger 4 (the 1): `? 4 2` gives `1`, the champion is 4;
- challenger 5 (the 6): `? 5 4` gives `0`.

The answer is `! 4`, after four questions.

{{trace: ADH-05/tournament.trace.md}}

### The precise version

A solution to an interactive problem has this shape:

1. **Read what the judge sends first.** Often one number, such as `n`.
2. **Loop:** print a question in the exact format, flush, read the reply.
3. **Update** what you know (a best value, an interval, a set of candidates).
4. **When you know the answer,** print it in the answer format, flush, and finish.

The best way to write this is as a function that takes the input and output streams, and not as code that uses `cin` and `cout` directly:

{{code: ADH-05/maxrow.teach.cpp region=solve}}

In a real submission the whole `main` is one line, `solve(cin, cout);`. The tests call the very same function with the streams of the pretend judge. This is the whole reason for the stream parameters: they let the same code run in both worlds. The `endl` after every question matters, and Section 02 explains why.

The helper functions of the pretend judge, `LocalJudge` in `judge.h`, are written once and used by every test in this chapter. You do not need to read them to use the idea. You need to know what they promise: the judge sees a line only after your program has flushed it, a reply can be read only after the judge has produced it, and a read that would wait for ever is detected and reported.

Rules to remember:

1. **Read the statement as a protocol.** List what is sent, by whom, in what order and in what exact format.
2. **One question, then one read.** Do not queue questions.
3. **Flush after every line you send** (Section 02).
4. **Use only the allowed questions.** An index outside the range, a repeated question where repeats are forbidden, or a malformed line is an error.
5. **Exit on** `-1` or at the end of the conversation.
6. **Write** `solve(in, out)` and test it with a pretend judge before you submit.

### Why it works

**In one breath.** The judge holds a fixed or adaptive answer, and each reply narrows what the answer can be; a program that asks only legal questions, reads every reply and stops when only one answer is possible must end up with a correct answer, as long as its logic about what each reply means is right.

**The full argument for the first problem.** Let the hidden row be `a_1, ..., a_n`. The program asks for every place `i = 1..n` and keeps `best = max(best, a_i)`. After the loop, `best` is the maximum of all `a_i`, by induction on `i`: after step `i` the value equals the maximum of `a_1..a_i`. The number of questions is `n`, which is the limit.

**The full argument for the second problem.** After processing challenger `c`, the champion is the position of the smallest number among the places `1..c`. This holds at the start (one place, the champion is place 1). Suppose it holds before challenger `c`. The question `? c champion` compares `a_c` with the smallest number among `1..c-1`. If `a_c` is smaller, then it is the smallest among `1..c`; if not, the champion stays the smallest. So the claim holds after `c`. All numbers are different, so there are no ties. The program asks exactly one question per challenger: `n - 1` questions. This is also the least possible: every number except the smallest must lose a comparison, and one comparison has only one loser, so `n - 1` comparisons are needed.

**Check on the tiny examples.** The pretend judge checks both programs on random rows. The stress tests run each one a thousand times against a plain program that reads the whole row and finds the answer directly. The query count is checked in every run: the pretend judge fails the test if more than `n` (or `n - 1`) questions are used, or if a reply was never read.

### What it costs

Both programs use `n` or `n - 1` questions and `O(n)` time. In an interactive problem the work of the program is usually small and the *number of questions* is what counts. Each question also costs real time, because the two programs must switch back and forth. For `n = 10^5` questions on a judge, the exchange itself can take a good fraction of a second, which is why problems with large `n` usually allow only about `log n` questions.

The run in Section 02 shows what happens to the conversation when the flush is missing. Here it is enough to note one cost: a conversation can use up the time limit without computing anything, if the two sides wait for each other.

### Example problem E1: the largest number in a row

> **Problem (interactive).** The judge has a row of `n` integers. First the judge prints `n`. You may ask `? i` (for `1 ≤ i ≤ n`) and the judge replies with the number at place `i`. You may ask at most `n` questions. Finish with `! m`, where `m` is the largest number in the row.
>
> Limits: `1 ≤ n ≤ 1000`, numbers between `-10^9` and `10^9`.
>
> Example conversation, for the row `6 2 9 4`: the judge prints `4`; you print `? 1`, read `6`; print `? 2`, read `2`; print `? 3`, read `9`; print `? 4`, read `4`; print `! 9`.

**Plan.**
1. **Read** `n` from the judge.
2. **For each place,** print `? i`, flush, read the number, keep the largest.
3. **Print** `! best` and flush.

{{code: ADH-05/maxrow.teach.cpp region=solve}}

The reply can be as small as `-10^9`, so the starting value of `best` must not be 0. The code takes the first reply as the starting value.

The program was compared with a plain one that reads the whole row and prints its largest number. The pretend judge in the test counts every line sent. The random rows have 1 to 8 numbers, in three modes: small numbers from -10 to 9; numbers up to a billion; and numbers down to minus a billion. The hand-made inputs include one number (positive and negative), `1 2 3`, `3 2 1`, `-3 -2 -1`, four equal numbers, and a row with `10^9` at both ends.

**Cost.** `n` questions, `O(n)` time.

**Contest version.** The same loop with shorter names; the stream parameters stay.

{{code: ADH-05/maxrow.contest.cpp region=snippet}}

### Example problem E2: the smallest number by comparisons

> **Problem (interactive).** The judge has `n` different integers. First the judge prints `n`. You may ask `? i j` (for `1 ≤ i, j ≤ n`, `i ≠ j`). The judge replies `1` if the number at place `i` is smaller than the number at place `j`, and `0` otherwise. You may ask at most `n - 1` questions. Finish with `! k`, where `k` is the place of the smallest number.
>
> Limits: `1 ≤ n ≤ 1000`.
>
> Example conversation, for the numbers `8 3 9 1 6`: the judge prints `5`; you print `? 2 1`, read `1`; `? 3 2`, read `0`; `? 4 2`, read `1`; `? 5 4`, read `0`; and print `! 4`.

**Plan.**
1. **Champion** starts as place 1.
2. **Challengers** 2 to `n` in turn: ask whether the challenger is smaller than the champion; if the reply is `1`, the challenger becomes the champion.
3. **Print the champion.**

{{code: ADH-05/tournament.teach.cpp region=solve}}

The question order matters: the challenger goes first (`? challenger champion`) because the reply `1` means "the first is smaller". Swapping the two numbers inverts the meaning of every reply and gives the position of the largest. That kind of slip is the most common source of wrong answers in interactive problems, and a pretend judge finds it on the first test.

The program was compared with a plain one that reads all numbers and prints the position of the smallest. The random inputs have 1 to 9 different numbers between -20 and 19. The hand-made inputs include one number, two numbers in both orders, `5 3 4`, increasing and decreasing rows of three, `9 8 7 6`, a row with negative numbers and a row whose smallest number is last.

**Cost.** `n - 1` questions, `O(n)` time.

**Contest version.**

{{code: ADH-05/tournament.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the hatch stops helping
> The records office explains turn-taking well. It leaves out several things that matter in code.
>
> | The office says | What to remember |
> |---|---|
> | the cabinet never changes | the judge may be *adaptive*: it may change its hidden data as long as it stays consistent with its earlier replies. Your strategy must then work for every possible choice, not only for one |
> | each slip is one line | some problems allow or demand several numbers in one reply, or a question made of several lines. The statement decides |
> | the clerk answers every slip | a judge that receives something it does not understand may print `-1` and stop; reading beyond that point waits for ever |
> | you can see the door rules | a long statement hides a detail in one sentence: "indices start at 0", "the answer is `YES` in capitals", "the reply is `-1` if the limit is exceeded" |
> | the visitor and the clerk are two people | here the two are programs, and each one buffers its output. What you printed has not left your program until you flush |

### Mistakes and misconceptions

> [!watch] Printing debug lines to standard output
> The judge reads every line you print. A message such as `got 6` is taken for a question and gives a wrong answer or a stuck program. Print debug text to `cerr`, or remove it before submitting.

> [!watch] Counting places from 0 when the statement says 1
> A question `? 0` is outside the allowed range. The judge may reply `-1`, and a program that ignores it reads garbage. Check the base of every index against the statement.

> [!watch] Reading the reply before the question has left the program
> If a question is written but not flushed, the judge never receives it and the program waits for ever. Flush after every line. The next section is about exactly this.

> [!watch] Asking more questions than allowed
> The limit is part of the problem, and the judge counts. A loop that asks one question too many gives a wrong answer even if every reply is used correctly. Count questions in your own test.

> [!watch] Swapping the meaning of a comparison
> `? i j` replying `1` for "smaller" is one convention; others reply for "larger", "equal" or "greater or equal". Write the meaning down before you write the update, and test with a pretend judge on tiny rows.

> [!watch] Printing more than one answer line
> The answer line is printed once. A program that prints the answer inside the loop (when it first seems right) and carries on will print it again, and the judge reads the second line as a bad question.

> [!watch] Asking before the opening line has been read
> Many judges send `n` first. If you begin with a question and then read, the `n` is taken for the reply. With 3 numbers `5 1 8`, the program believes that the first one is 3, and all replies are shifted by one. Read everything the judge sends by itself, and then ask.

### Check yourself

**1. Spot the protocol.** A statement says: "The jury chooses a number `n`. First print `n` lines of the form `? i`. After each, read the reply." Is it legal to print all `n` questions at once and then read the replies?

<details class="answer">
<summary>Show answer</summary>

Only if the statement says so. The default is one question and then its reply. Printing all questions at once usually breaks the protocol, because the judge is waiting to answer the first one before it will read the next.

</details>

**2. Hand run.** The hidden row is `5 1 8`. Write the whole conversation for the largest-number program.

<details class="answer">
<summary>Show answer</summary>

The judge prints `3`. Your program prints `? 1`, reads `5`; prints `? 2`, reads `1`; prints `? 3`, reads `8`; prints `! 8`.

</details>

**3. Comparisons.** For the numbers `4 9 2 7`, which questions does the smallest-number program ask, and what are the replies?

<details class="answer">
<summary>Show answer</summary>

`? 2 1` reads `0` (9 is not smaller than 4); `? 3 1` reads `1` (2 is smaller than 4), so the champion is 3; `? 4 3` reads `0` (7 is not smaller than 2). The answer is `! 3`.

</details>

**4. Fewest questions.** Why is `n - 1` the fewest comparisons that can find the smallest of `n` different numbers?

<details class="answer">
<summary>Show answer</summary>

Every number except the smallest must be shown to be larger than something, which means it must lose a comparison. One comparison has exactly one loser, so at least `n - 1` comparisons are needed.

</details>

**5. Debug output.** A student prints `cout << "champion is " << c << "\n";` after each question while testing. What goes wrong on the judge?

<details class="answer">
<summary>Show answer</summary>

The judge reads the line as the next question, finds it does not start with `?` or `!`, and gives a wrong-answer verdict, or the program and the judge wait for each other. Debug text goes to `cerr`.

</details>

**6. Spot the bug.** A student writes `int best = 0;` at the start of the largest-number program. Which row breaks it?

<details class="answer">
<summary>Show answer</summary>

Any row of negative numbers, for example `-3 -2 -1`. The best value stays 0, which is not in the row, and the answer is wrong. Start from the first reply, or from the smallest possible value.

</details>

### Variants and extensions

- **Several numbers per reply.** A question may ask for a whole range and get several numbers back. The loop is the same; the reading is `for (...) in >> x`.
- **The judge reads first.** Some problems start with you printing a number (for example the number of questions you intend to ask), and the judge answers after that.
- **Several test cases.** The judge may start with `t` and run `t` conversations one after another. Reset your state at the start of each one.
- **Function interfaces.** Some contests (the IOI among them) have no input or output at all. The grader calls functions you define and you call functions it provides. The thinking is the same: you learn about hidden data only through the functions you are allowed to call, and the number of calls may be limited. A sample grader that reads a file lets you test offline, in the same spirit as the pretend judge here.
- **Adaptive judges.** A judge that may change its mind is the subject of [[ADH-09]]; the way to design for it is to count *how many answers are still possible* after each reply, as in [[ADH-05.03]].

### What to practise next

- Go on to [[ADH-05.02]] for flushing, the single most common source of stuck programs.
- Write a pretend judge of your own for the largest-number problem, without looking at the code of `judge.h`. Use two `std::stringstream` objects and run the solver step by step.
- Change the comparison problem so that the reply is `1` for "greater". Which two lines of the solution change?

### Quick recap

- An interactive problem hides the data in the judge; you learn it only by asking.
- The statement is a protocol: what is sent, in what order, in what exact format, and how many questions are allowed.
- The program loops: print a question, flush, read the reply, update.
- Standard output carries only protocol lines. Debug text goes to `cerr`.
- Write `solve(in, out)` so that a pretend judge can test it on your machine.
- Exit on `-1`, print the answer once, and count your questions.
