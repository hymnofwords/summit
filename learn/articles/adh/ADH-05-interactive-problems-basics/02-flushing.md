---
id: ADH-05.02
title: "Flushing"
level: L3
hard: false
prereqs: [ADH-05.01]
cues: ["flushing", "flush output", "endl or newline", "idleness limit exceeded", "program waits for ever", "cout flush", "fflush stdout", "cin tie cout", "cin.tie(nullptr)", "sync_with_stdio false interactive", "unitbuf", "output buffer", "print debug to cerr", "do not mix printf and cout", "judge never receives the question", "interactive loop reads until sentinel", "stop asking after the answer is found"]
---

> [!story] The out-tray
> A small office has an out-tray on the desk. A clerk writes letters all day and puts each one in the tray. The post boy comes only when the tray is full or when someone rings the bell. If the clerk writes a letter that needs a reply today, puts it in the tray and sits down to wait, nothing happens. The post boy does not come, the other office never receives the letter, and so no reply ever comes back. The clerk waits for the reply and the other office waits for the letter. The fix costs one second: ring the bell after each letter that needs a reply.

Section 01 showed that an interactive program must print a question and then read a reply. There is one more step in the middle, and forgetting it is the most common cause of a stuck program: the question has to actually *leave* the program. Output in C++ is collected in a buffer and sent to the other side in larger pieces, because that is faster for ordinary programs. In an interactive problem the other side waits for your line, so a line that stays in the buffer is a line the judge never sees. **Flushing** forces the buffer to be sent.

This section explains where the buffer is, which commands empty it, why a program that works on one machine may hang on another, and how to find the problem on your own machine before the judge finds it for you.

### The picture: the out-tray and the bell

> [!picture] A letter in the tray is not a letter sent
> Writing a letter and sending it are two different things. Ringing the bell is the flush.
>
> | In the office | In the program |
> |---|---|
> | writing a letter | `cout << "? 5"` |
> | the out-tray | the output buffer |
> | the post boy | the system that delivers output to the judge |
> | ringing the bell | a flush: `endl`, `flush`, `cout.flush()`, `fflush(stdout)` |
> | a letter that needs no reply today | ordinary output of a normal problem: no hurry to send |
> | waiting for the reply with the letter still in the tray | reading from `cin` with the question still in the buffer |
> | the clerk who rings the bell automatically before sitting down to wait | `cin` tied to `cout`: reading flushes the output first |
> | a clerk who takes the bell away to save time | `cin.tie(nullptr)`, found in the usual fast-input preamble |

![Two lanes. In the top lane your program writes the line question five, the line waits in a buffer box, the flush opens the way and the judge receives the line. In the bottom lane the line is written but no flush happens, the dotted link to the judge shows nothing arriving, the program waits for the reply, the judge waits for a question, and neither moves.](img/buffer.svg)

The picture shows the two outcomes. In the first lane the program flushes and the judge gets the line. In the second the line stays in the buffer. Both sides wait, nothing is computed, and the judge ends the run after the time limit, usually with a verdict such as *idleness limit exceeded* or *time limit exceeded*.

The trace below is a conversation where the judge leads. It sends a number, and your program must answer it with a running total before the judge will send the next number. If the answer stayed in a buffer, the judge would not send the second number and the conversation would stop at once.

{{trace: ADH-05/totals.trace.md}}

### The idea in plain words

**There are two buffers, in effect, and you control the first.** The C++ stream has its own buffer. Underneath, the operating system and the judge's side have theirs. What matters to you is only that, when stdout is connected to a pipe (as it is in an interactive judge), the output is held back until the buffer is flushed or full. When the output is a terminal, it is usually sent at the end of each line, which is why a program may seem to work on your own screen and hang on the judge.

**A newline is not a flush.** `"\n"` ends a line. It does not send it. The judge's reading code waits for a full line, so you need both the newline (so the line is complete) and the flush (so it is sent).

**Four equivalent ways to flush.** `cout << endl;` writes a newline and flushes. `cout << "\n" << flush;` does the same in two steps. `cout.flush();` flushes whatever is there. `fflush(stdout);` is the C version, for programs that print with `printf`.

`cin` **is tied to** `cout` **by default.** The language promises that, before any read from `cin`, the output stream `cout` is flushed. This is why a simple interactive program using `"\n"` often works without any explicit flush. It is also why the same program stops working after someone adds the fast-input preamble `ios::sync_with_stdio(false); cin.tie(nullptr);`: the second call removes the tie. The first call separates the C++ streams from `printf` and `scanf`, which has another consequence: mixing `printf` with `cout` can then print in a different order than the code says.

**The safe rule is to flush explicitly.** Do not rely on the tie. Write `endl` after every question and after the answer. In interactive problems the cost of `endl` does not matter: you are about to wait for the judge anyway, and the number of questions is small.

**Debugging text must not go to standard output.** Use `cerr`, which is not buffered and is not read by the judge. Remove the debug lines, or guard them with a macro, before you submit.

**Test with the pretend judge.** The pretend judge from Section 01 keeps what you printed in a pending buffer and passes it to its handler only when your program flushes. If your program then reads a reply that is not there, the judge marks itself *starved*: the program would have waited for ever. The test fails on your machine instead of on the real judge.

### A tiny example by hand

**A running total, with the judge leading.** The judge sends `4`, then waits. Your program must reply `4` (the total so far). Then the judge sends `-1` and your program replies `3`. Then `6`, reply `9`. Then `0`, which means stop.

1. Read `4`. Total is 4. Print `4` and flush.
2. Read `-1`. Total is 3. Print `3` and flush.
3. Read `6`. Total is 9. Print `9` and flush.
4. Read `0`. Stop, with nothing more to print.

Suppose the flush is missing in step 1. The `4` sits in the buffer. The program reads the next number: the judge has not sent it, because it is waiting for your reply. Both wait for ever.

**The first closed door.** The judge has a row of doors. Doors before some place `p` are open and door `p` and all later ones are closed. You may ask `? i` and get `open` or `closed`. You must find the first closed door, or `n + 1` if there is none. With `n = 5` and `p = 3`:

1. Read `5`. Print `? 1`, flush, read `open`.
2. Print `? 2`, flush, read `open`.
3. Print `? 3`, flush, read `closed`. Stop asking.
4. Print `! 3` and flush.

The program stops asking as soon as the answer is known. Each extra question costs a full round trip and counts against the limit.

### The precise version

Here are the four ways to send one question, written as small functions. The first is the one to use every time in contest code.

{{code: ADH-05/snippets.cpp region=flush-variants}}

Now the trap in its natural place. This is what a typical contest file looks like with the fast-input preamble. Everything that goes out through `cout` inside `solve` must flush by hand, because reading no longer does it:

{{code: ADH-05/snippets.cpp region=fast-io-main}}

When the judge may answer `-1` to say that your last line was wrong, read replies through a small helper that returns false on `-1` or on the end of input, and leave the loop when it does:

{{code: ADH-05/snippets.cpp region=read-reply}}

The run below sends the query `? 5` in seven different ways and reports, for each, whether the reply arrives. It uses the pretend judge, so the run is exact and takes no time.

{{code: ADH-05/flush.run.md}}

Rules to remember:

1. **End every line you send with** `endl` (or `"\n"` followed by an explicit flush).
2. **Flush the answer line too.** It costs nothing, and the judge may be waiting for it before it lets your program finish.
3. **Do not rely on the tie** between `cin` and `cout`, and take the fast-input preamble out of interactive solutions, or keep it and flush by hand.
4. **Pick one family of output functions.** Either `cout` and `endl`, or `printf` and `fflush(stdout)`. Mixing them after `sync_with_stdio(false)` loses the order.
5. **Send complete lines.** A judge that reads by line does not see a line without its newline.
6. **Debug to** `cerr`.
7. **Stop asking** as soon as the answer is known.

### Why it works

**In one breath.** A flush hands everything you wrote so far to the judge, and a newline marks the end of a line, so after `endl` the judge has a whole line to read and can reply; in the other order of events, neither side has anything to read and both wait.

**The full argument.** Consider one exchange. The program writes the line `L` into its output buffer and then calls a read. The judge is blocked in a read that waits for the line `L`. There are two cases. *If the buffer is flushed before the read blocks,* the bytes of `L` reach the judge, which wakes up, processes `L` and writes its reply. The reply reaches the program's read, which wakes up. The exchange is complete, and the next one begins in the same way. *If the buffer is not flushed,* the bytes of `L` stay inside the program's process. The judge sees no input and stays blocked. The program is blocked in its read, waiting for a reply that cannot be produced until the judge sees `L`. There is a cycle: each side waits for the other, and no event can break it. This is a deadlock, and the only thing that ends it is the time limit.

The tie changes the first case into a guarantee: when `cin` is tied to `cout`, every read first flushes `cout`. The cycle then cannot occur, whether or not the code flushed. Untying the streams removes the guarantee.

**Check on the tiny examples.** The pretend judge makes the argument executable. In the run above, the first, second, third and fourth rows flush, so the reply arrives. The fifth row does not flush, but it relies on the tie, so the reply arrives. The sixth row has neither a flush nor a tie, so the program is starved. The seventh row flushes but never ends the line, so the judge, which reads by line, still has nothing to process. The stress tests run every solution of this chapter against the pretend judge a thousand times, and any missing flush would be reported as a starved program.

### What it costs

A flush is a system call, which takes microseconds, much less than the round trip to the judge. For a conversation of up to a few thousand questions the flushes add nothing noticeable. The famous warning against `endl` applies to programs that print *large* outputs with `endl` after every line: a million flushes can take seconds. An interactive conversation has far fewer lines, and it must flush each of them anyway.

Another cost is easy to miss: the judge's own time. A conversation with `10^5` questions needs `10^5` switches between your program and the judge. On many judges this alone takes close to the time limit, which is why the usual limit is about `log n` questions, or at most a few thousand.

### Example problem E1: running totals, the judge leads

> **Problem (interactive).** The judge sends whole numbers, one per line. After each number your program must print the sum of all numbers received so far, on a line of its own, before the judge sends the next one. The judge ends the conversation by sending `0`; your program prints nothing for it.
>
> Limits: at most 1000 numbers before the `0`; each number is between `-10^9` and `10^9`.
>
> Example conversation: the judge sends `4`, `-1`, `6`, `0`. Your program prints `4`, `3`, `9`.

**Plan.**
1. **Loop** reading numbers until you read `0` (or until the judge closes the conversation).
2. **Add** each number to a running total.
3. **Print** the total on its own line with `endl`.

{{code: ADH-05/totals.teach.cpp region=solve}}

The loop condition reads and tests in one step: `in >> x && x != 0` stops at the end of input as well as at the zero, so a judge that closes early does not leave the program in an endless loop. The total is a `long long` because 1000 numbers of size `10^9` add up to `10^12`.

The program was compared with a plain one that reads the numbers from a file and prints the running totals. The pretend judge sends the next number only after it has received the previous reply, so a missing flush shows up at once. The random inputs have 0 to 8 numbers between -10 and 10, never zero until the end. The hand-made inputs include an empty conversation (only `0`), one number, two numbers that cancel, three numbers of one billion each, and four numbers of minus one.

**Cost.** One flush per number, `O(1)` work for each.

**Contest version.**

{{code: ADH-05/totals.contest.cpp region=snippet}}

### Example problem E2: the first closed door

> **Problem (interactive).** `n` doors stand in a row. The doors before some place `p` are open, and door `p` and every door after it is closed (`p = n + 1` means that all doors are open). The judge sends `n`. You may ask `? i` and the judge replies `open` or `closed`, up to `n` times. Finish with `! k`, where `k` is the first closed door, or `n + 1` if there is none.
>
> Limits: `1 ≤ n ≤ 1000`.
>
> Example conversation with `n = 5` and `p = 3`: the judge sends `5`; you print `? 1`, `? 2` and `? 3` and read `open`, `open`, `closed`; you print `! 3`.

This is a linear scan. The next two sections show how to do better with a bounded number of questions, but a linear scan is the right place to practise the mechanics of stopping early and of the final line.

**Plan.**
1. **Ask** for door 1, then door 2, and so on.
2. **Stop at the first** `closed` and remember its number; if there is none, the answer is `n + 1`.
3. **Print the answer** with `endl`, whichever way the loop ended.

{{code: ADH-05/firstclosed.teach.cpp region=solve}}

The program was compared with a plain one that computes the answer from `n` and `p`. The pretend judge fails the test if more than `n` questions are asked, if the answer line is missing, or if the program reads a reply that was never sent. The random inputs have `n` from 1 to 12 and every `p` from 1 to `n + 1`. The hand-made inputs include `n = 1` with `p = 1` and `p = 2`, `n = 2` with all three values of `p`, `5 3`, `5 6`, `8 1`, `8 8` and `12 12`.

**Cost.** At most `n` questions.

**Contest version.**

{{code: ADH-05/firstclosed.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the out-tray stops helping
> The tray and the bell explain the need to flush. They hide some details.
>
> | The tray says | What to remember |
> |---|---|
> | the post boy comes when the tray is full | a full buffer also flushes by itself; a long answer may be partly sent and partly held back. Do not count on this for short lines |
> | one bell rings the tray for every office | `cout` and `printf` can have separate buffers when `sync_with_stdio(false)` is used. Flush the stream you wrote to |
> | the bell is a rare action | in an interactive problem it is a habit: after every line |
> | the tray belongs to you | in other languages the name differs (`System.out.flush()` in Java, `flush=True` in Python's `print`) but the idea is the same |

### Mistakes and misconceptions

> [!watch] Believing that "\n" sends the line
> A newline ends the line in the buffer. It does not send it. Only a flush, or a read on a tied `cin`, does.

> [!watch] Adding the fast-input preamble to an interactive solution
> `cin.tie(nullptr)` removes the automatic flush. A program that worked becomes a program that hangs. Leave the preamble out, or flush by hand after each question.

> [!watch] Mixing `printf` and `cout`
> You print the question with `printf` and the number with `cout`. After `sync_with_stdio(false)`, each one has its own buffer. `cout << flush` sends the number, but the question is still waiting, and the judge reads nonsense. Use only one of the two, and flush **this** one after every question.

> [!watch] Forgetting to flush the final answer
> The judge may be waiting for the answer line before it ends the run. The buffer is flushed when the program exits normally, but a program that reads again or loops after the answer can stall first. Flush the answer like any other line.

> [!watch] Leaving debug output in standard output
> A line such as `total = 9` is read by the judge as part of the conversation. Send debug text to `cerr`, and remove it or guard it before submitting.

> [!watch] Reading a reply that will not come
> A loop such as `while (true) { in >> x; ... }` never ends if the judge closes the conversation and the program ignores the end of input. Test the stream (`while (in >> x)`) or stop on the stated sentinel.

> [!watch] Flushing the wrong side
> `fflush(stdin)` looks as if it helped, but it is about the **input**, and the C++ standard does not define what it does. Your question is still in the output buffer, and the program waits. Use `cout << flush`, `endl`, or `fflush(stdout)` after `printf`.

### Check yourself

**1. Which of these flush?** `cout << "? 5\n";`, `cout << "? 5" << endl;`, `cout << "? 5\n" << flush;`, `printf("? 5\n");`

<details class="answer">
<summary>Show answer</summary>

The second and the third flush. The first and the fourth only write to the buffer. With the default tie between `cin` and `cout` the first one is flushed by the next read from `cin`; the `printf` line needs `fflush(stdout)`.

</details>

**2. The preamble.** A solution works with `"\n"` and stops working after the line `cin.tie(nullptr);` is added. Why?

<details class="answer">
<summary>Show answer</summary>

By default `cin` is tied to `cout`, so every read first flushes the output. That is what made `"\n"` enough. `cin.tie(nullptr)` removes the tie, so the question stays in the buffer while the program waits for the reply.

</details>

**3. Hand run.** The judge sends `2`, `3`, `0`. What does the running-total program print?

<details class="answer">
<summary>Show answer</summary>

`2` and then `5`, each on its own line. For the `0` it prints nothing.

</details>

**4. Stop early.** In the first-closed-door problem with `n = 1000` and `p = 4`, how many questions does the linear scan use?

<details class="answer">
<summary>Show answer</summary>

Four: doors 1, 2, 3 (open) and 4 (closed). It stops there and prints `! 4`.

</details>

**5. Where does debug text go?** A student wants to see the champion after each step. Where should the line be printed, and why?

<details class="answer">
<summary>Show answer</summary>

To `cerr`. Standard output belongs to the conversation, and the judge reads every line printed there. `cerr` is separate and is not read by the judge.

</details>

**6. Spot the bug.** A loop reads replies with `while (true) { in >> x; ... }`, and the program hangs on a judge that closes the conversation early. What is the fix?

<details class="answer">
<summary>Show answer</summary>

Check the result of the read, for example `while (in >> x)`, or test for the sentinel the statement defines. After the end of input, `in >> x` keeps failing and leaves `x` unchanged, so the loop never ends.

</details>

### Variants and extensions

- **Other languages.** In Java call `System.out.flush()` after printing (or print with `println` on a `PrintStream` with autoflush); in Python use `print(..., flush=True)`. Interactive solutions in those languages need the same discipline.
- **Several lines per exchange.** If a question or a reply spans several lines, send and read them all, then flush once at the end of the question.
- **Unit buffering.** `cout << unitbuf;` makes every output operation flush by itself. It is a way to turn the problem off for the whole program, at some cost in speed, and the run shows it works.
- **A wrapper.** Put the flush inside a small function `ask(...)` that prints, flushes, reads and returns the reply. Then no question can be sent without a flush. [[ADH-05.03]] adds counting to the same wrapper.
- **Normal problems.** For a non-interactive problem with large output, use `"\n"` and no flush: it is much faster than `endl`.

### What to practise next

- Go on to [[ADH-05.03]] to count questions against the limit.
- Take any interactive solution from this chapter, add `cin.tie(nullptr);` and replace `endl` by `"\n"`. Run it against the pretend judge and watch the test report a starved program.
- Write the first-closed-door program with `printf` and `fflush(stdout)` and run it through the same test.

### Quick recap

- Output is buffered; a line you wrote is not a line the judge has.
- Flush after every line you send. `endl` does a newline and a flush.
- `cin` is tied to `cout` by default, and `cin.tie(nullptr)` (a common fast-input line) removes the tie.
- A missing flush means a deadlock: both sides wait, and the verdict is idleness or time limit.
- Debug text goes to `cerr`, and loops must stop at the end of input.
- A pretend judge turns a hang on the real judge into a failed test on your machine.
