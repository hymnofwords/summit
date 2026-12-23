---
id: LNG-02.02
title: "The fast I/O line"
level: L0
hard: false
prereqs: ["LNG-02.01"]
cues: ["fast io c++", "ios::sync_with_stdio(false)", "ios_base::sync_with_stdio(0)", "cin.tie(nullptr)", "cin.tie(0)", "what does sync_with_stdio do", "what does cin.tie do", "endl vs \\n", "why is endl slow", "flush output", "cin cout too slow time limit exceeded", "scanf printf faster than cin cout", "printf and cout output in wrong order", "mixing printf and cout", "interactive problem idleness limit", "output missing after crash", "buffer"]
---
> [!story] The same program, twenty times faster
> A problem gives you a million numbers and asks for a running total after each one. Your solution is correct: one loop, one addition per number. You submit it and get Time limit exceeded on test 9.
>
> On this computer, that exact program took **2.9 seconds** to read 1,000,000 numbers and print 1,000,000 totals. Then two lines were added at the start of `main`, and nothing else changed. The same input took **0.14 seconds**.
>
> The two lines are the fast I/O line of Learn's template ([[LNG-02.01]]):
>
> ```text
> ios::sync_with_stdio(false);
> cin.tie(nullptr);
> ```
>
> This section explains what they switch off, why that is so much faster, and the two rules you must follow once they are in your program. It also explains why `endl` undoes most of their work.

### Where the time goes: storing output before sending it

Printing is slower than it looks. Every time a program hands text to the operating system, there is a fixed cost for the handover, whether the text is one character or ten thousand. So programs do not hand over every character at once. They collect output in a storage area in memory, called a **buffer**, and hand over the whole buffer when it is full. Handing over the buffer is called **flushing** it.

Reading works the same way in reverse: the program fetches a big block of input at once and then takes numbers from that block.

How often the buffer is flushed decides most of the cost. One flush per million lines is fast. One flush per line is slow. The fast I/O line, and `endl`, are both about when flushing happens.

### The picture: the factory machine and its output crate

> [!picture] The factory machine, with a crate under the chute and a porter
> In [[LNG-01.06]] your program was a machine on a factory floor: parts go in through the hopper (standard input), and finished items drop out of the chute (standard output). Now look closer at the chute. Items do not fly straight to the customer. They drop into a **crate**. When the crate is full, a **porter** carries it to the customer in one trip.
>
> The factory has a second, older machine, the C machine, which makes the same kind of items for programs that use `printf` and `scanf`. To keep their items in the right order, the house rules say that the C++ machine must hand every single item over to the C machine's chute, one at a time. There is a second house rule: before the hopper may take in new parts, the porter must first carry away whatever is in the output crate.
>
> | The factory | Your program |
> |---|---|
> | The crate under the chute | The output buffer |
> | The porter carrying a full crate to the customer | A flush: the buffer is handed to the screen or the output file |
> | Calling the porter for every single item | `endl`: a line break **and** a flush, every time |
> | Ending a line without calling the porter | `"\n"` inserts a newline without explicitly requesting a flush |
> | The C++ machine handing each item to the C machine's chute | The default: `cin` and `cout` kept in step with `scanf` and `printf` |
> | Giving the C++ machine its own crate | `ios::sync_with_stdio(false);` |
> | "Empty the output crate before taking new parts" | `cin` is **tied** to `cout`: `cout` is flushed before every read |
> | Cancelling that house rule | `cin.tie(nullptr);` |
>
> The picture has limits, listed under "Where the picture breaks" near the end of this section.

### The idea in plain words

By default, C++ plays it safe. `cin` and `cout` work in small steps, in step with C's `scanf` and `printf`, so that you can mix the two styles freely. And before every read, `cout` is flushed, so that a question you print always appears before the program waits for an answer.

Contest programs almost never need either kind of safety. All input is in a file, and nobody reads the output until the program ends. The fast I/O line switches both safety features off. Reading and printing then happen in big blocks, which is much faster. In exchange, you must follow two rules, described below.

### What each line does

`ios::sync_with_stdio(false);` By default the C++ streams (`cin`, `cout`) and the C functions (`scanf`, `printf`) share their input and output, so that you could print one line with `cout`, the next with `printf`, and they come out in the right order. Keeping them in step costs a lot of small steps for every number read or printed. With `false`, the C++ streams get **their own buffers** and work in big blocks.

`cin.tie(nullptr);` By default, `cin` is **tied** to `cout`: before `cin` reads anything, it flushes `cout`. That is why a program that prints "Enter n:" and then reads shows the question before it waits. In a contest, the judge has written all the input before your program starts, so these flushes do nothing useful. They only cost time, especially in programs that read and print in turns, one test case after another. `cin.tie(nullptr)` removes the tie. (`nullptr` means "no stream". Untying is what the line does.)

Both lines must come **first in** `main`, before any reading or printing. Switching `sync_with_stdio` off after the program has already used `cin` or `cout` is not safe: the C++ standard does not promise what happens then. That is why Learn's template puts them on the first two lines.

You will see other spellings in books and in other people's code. They all mean the same:

| Spelling | Same as |
|---|---|
| `ios::sync_with_stdio(0); cin.tie(0);` (Laaksonen's books) | `0` means `false`, and a tie to `0` means no tie |
| `ios_base::sync_with_stdio(false); cin.tie(NULL);` | `ios_base` is the full name; `NULL` is the older way to say "nothing" |
| `cin.tie(nullptr)->sync_with_stdio(false);` | Both in one line; harder to read, so Learn keeps two lines |

Laaksonen gives the first spelling in both of his books [[book:CPH:14|(p. 4)]] · [[book:GCP:28|(p. 11)]].

### Measured: five ways to read and print a million numbers

This program reads n numbers and prints the running total after each one. Its first argument chooses the style: `plain` (the defaults), `fast` (with the fast I/O line) or `stdio` (C's `scanf` and `printf`). Its second chooses `"\n"` or `endl` after each total. It was compiled with the release line and run on a file of 1,000,000 numbers (7,388,151 bytes), twice for each style:

| Style | Line ending | Time (two runs) |
|---|---|---|
| plain `cin` / `cout` | `"\n"` | 2.90 s, 2.95 s |
| plain `cin` / `cout` | `endl` | 2.87 s, 2.87 s |
| fast I/O line | `"\n"` | 0.14 s, 0.14 s |
| fast I/O line | `endl` | 2.01 s, 2.04 s |
| `scanf` / `printf` | `"\n"` | 0.50 s, 0.50 s |

![Plain streams hand over every small piece, 2.9 seconds. With endl there is one trip per line, 2.0 seconds. With a plain line break only full crates travel, 0.14 seconds.](img/trips.svg)

Read the table row by row:
- **The fast I/O line is the big win**: 2.9 seconds down to 0.14, about twenty times faster.
- `endl` **undoes most of it**: 0.14 seconds becomes 2.0. `endl` flushes after every line, so the porter makes a million trips.
- Without the fast I/O line, `endl` and `"\n"` cost the same here. The plain streams already hand their output over in small pieces, so the extra flushes add nothing that was not already slow.
- `scanf` and `printf` were faster than the plain streams but slower than the fast ones on this computer. Laaksonen says they are "usually a bit faster" than `cin` and `cout` [[book:CPH:14|(p. 4)]]; that compares them with the plain streams. With the fast I/O line, `cin` and `cout` won here.

And for smaller inputs, the same program with `"\n"`:

| Numbers | plain | fast I/O line |
|---|---|---|
| 100,000 | 0.31 s | 0.03 s |
| 200,000 | 0.60 s | 0.05 s |

So the plain streams cost about 0.3 seconds per 100,000 numbers read and printed. Many problems have 2·10^5 numbers in the input, which is 0.6 seconds of a 1-second limit spent on input and output alone. With the fast I/O line it is 0.05 seconds, and the time goes to your algorithm instead.

> [!pause] Quick check
> A program has the fast I/O line, but prints each answer with `cout << ans << endl;` inside a loop that runs 500,000 times. Will it be fast?
>
> <details class="answer">
> <summary>Count the flushes</summary>
>
> No. `endl` flushes the buffer on every line, which is half a million separate handovers. In the measurements above, `endl` turned 0.14 seconds into 2.0 seconds for a million lines. Use `"\n"` instead.
>
> </details>

### Rule 1: never mix `printf` or `scanf` with `cout` or `cin`

Once `sync_with_stdio` is off, the C++ streams and the C functions have separate buffers. Each buffer is flushed at its own time, so their output can come out in the wrong order. Here is a short program that prints three lines, the middle one with `printf`:

{{code: LNG-02/order.cpp region=order}}

> [!pause] Predict the order
> Lines 1 and 3 go into one buffer and line 2 into another. Nothing is flushed until the program ends. Which orders are possible?

{{trace: LNG-02/order.run.md}}

The `printf` line came out **first**, although it was printed second. Lines 1 and 3 waited in `cout`'s buffer, line 2 waited in C's buffer, and at the end of the program C's buffer happened to be flushed first. A judge compares lines in order, so this is Wrong answer, even though every line is correct.

The same happens with input: after the fast I/O line, a number read with `scanf` and a number read with `cin` can come from the wrong places, because each has fetched its own block of the input.

The rule is easy to follow: with the fast I/O line, use **only** `cin` and `cout`. If you prefer `scanf` and `printf`, use only those and leave out the fast I/O line. Never both.

### Rule 2: in interactive problems, flush after every question

Most problems give all the input at once. **Interactive** problems are different: your program and the judge take turns, like a game of twenty questions. You print a question, the judge reads it and replies, you read the reply, and so on. (A later article covers interactive problems; here you only need the flushing rule.)

Now think about the crate. With `cin.tie(nullptr)`, nothing flushes `cout` before you read. Your question sits in the buffer, the judge never sees it, and both sides wait for each other forever. The judge reports Idleness limit exceeded or Time limit exceeded.

This was tested on this computer with a tiny program that asks "? 50", reads a reply, and prints what it got:

{{code: LNG-02/interact.cpp region=interact}}

A small bash script played the judge: it waited up to 3 seconds for a question, then answered `smaller`. Here is what happened with each mode:

```output
plain: judge received: ? 50
plain: judge received: ! got smaller
flush: judge received: ? 50
flush: judge received: ! got smaller
noflush: judge waited 3 s, no question arrived (both sides now wait for each other)
```

- **plain** (no fast I/O line, no flush): it worked, because `cin` is still tied to `cout` and flushed the question before reading.
- **flush** (fast I/O line, plus `cout.flush()` after the question): it worked.
- **noflush** (fast I/O line, nothing else): the question never left the buffer.

So in an interactive problem, flush after every question: `cout << "? " << x << endl;` or `cout.flush();`. This is the one place where `endl` is exactly right. Interactive problems have few lines, so the cost of flushing does not matter.

### Example: lines that vanish when the program crashes

Buffers have one more surprise, and it confuses people when they debug. This program prints two answers and then divides by zero, which crashes it:

{{code: LNG-02/crash.cpp region=crash}}

Here is what came out, without and with the fast I/O line, with the output going to a file as on a judge:

{{trace: LNG-02/crash-plain.run.md}}

{{trace: LNG-02/crash-fast.run.md}}

Nothing at all, in both cases. The two answer lines were printed before the crash, but they were still in a buffer, and a crash ends the program without flushing it. (Without the fast I/O line, `cout` passes its text to C's buffer, and when the output is a file, C collects it too. So the plain version lost its lines as well.)

The lesson for debugging: **if a crashing program printed nothing, that does not mean it crashed before its first print**. To find where it really stops, print debugging notes to `cerr`, the error channel of [[LNG-01.06]]. `cerr` is never held back in a buffer: each note is handed over at once. Here is the same program with one note added before the crash:

{{code: LNG-02/crash-cerr.cpp region=cerr}}

{{trace: LNG-02/crash-cerr.run.md}}

The note came out, so you know the program got that far. Look at the first line too: the answer for test 1 survived this time. Before `cerr` writes anything, it flushes `cout`, because C++ ties `cerr` to `cout` in the same way it ties `cin` to `cout`. The answer for test 2, printed after the note, was lost in the crash. (The run shows standard output first and standard error after it; here the first line came from `cout` and the second from `cerr`.) The debugging article (CON-03) builds on this.

> [!why] Why switching the safety off is safe in a contest
> In a batch problem, the next input value is already available. The judge does not need to see a question from your program before supplying it. If you use C++ streams throughout, you can also disable synchronisation with C streams without having to coordinate two output buffers.
>
> Normal program termination flushes standard output. In an interactive problem the judge may need the question much earlier. Flush each query before waiting for a reply. A crash can also leave buffered output unwritten.

### Where the picture breaks

- A stream may send buffered output before you explicitly request it. The newline alone gives no guarantee about when another program will see the line.
- In the factory, a crate left behind at closing time would still be found the next morning. A crashing program loses its buffers for good, as the crash example showed.
- The picture shows one crate for output. Input has a buffer too, filled in big blocks from the input file. That is why mixing `scanf` and `cin` goes wrong in the same way.
- A real porter is fast or slow in the same way every trip. The cost of a flush depends on where the output goes: a file, a pipe or the screen. That is why timings should be made the way the judge runs your program, with input and output in files ([[LNG-01.06]]).

### Mistakes and misconceptions

> [!watch] Using `endl` for every line
> `endl` is a line break plus a flush. In a loop that prints many lines, it made the fast program fourteen times slower (0.14 s to 2.0 s). Write `"\n"`, and keep `endl` for interactive problems.

> [!watch] Mixing `printf` and `cout` after the fast I/O line
> The two have separate buffers, and the lines came out in the wrong order in the test above. Choose one style per program.

> [!watch] Forgetting to flush in an interactive problem
> With `cin.tie(nullptr)`, the question stays in the buffer and both sides wait. Flush after every question with `endl` or `cout.flush()`.

> [!watch] Putting the fast I/O line after the first read
> The line must run before any input or output. Written in the middle of `main`, after a `cin >> n`, its effect is not guaranteed. Keep it as the first two lines of `main`, as in the template.

> [!watch] Expecting the fast I/O line to fix a slow algorithm
> It speeds up reading and printing, nothing else. A solution that does 10^10 steps stays far too slow ([[CON-01.04]]). If your program is slow with small output, look at the algorithm.

> [!watch] Concluding a crash happened before the first print
> Output still waiting in a buffer is lost when a program crashes, with or without the fast I/O line. Use `cerr` for debugging notes when hunting a crash.

> [!watch] Typing the line from memory with a typo
> `ios::sync_with_stdio(false)` has several underscores, and `cin.tie(nullptr)` is easy to write as `cout.tie`. A typo is usually a compile error, which is harmless. `cout.tie(nullptr)` compiles but does nothing useful, because `cout` is not tied to anything by default. Keep the line in your template so you never type it in a hurry.

### Check yourself

**1. In your own words, what does** `endl` **do that** `"\n"` **does not?**

<details class="answer">
<summary>Two jobs in one word</summary>

Both end the line. `endl` also requests a flush of the stream. In a batch loop, allowing many lines to share a buffered write can save time. In a conversation with a judge, flushing after a complete question lets the judge see it before you wait for a reply.

</details>

**2. Predict the output order. With the fast I/O line, a program does** `cout << "A\n"; printf("B\n"); cout << "C\n";`**. Can it print B first? Why?**

<details class="answer">
<summary>How many buffers are there?</summary>

Yes, and that is what happened on this computer: B, then A, then C. After `sync_with_stdio(false)`, `cout` and `printf` keep separate buffers, and each buffer is flushed at its own time, here at the end of the program, C's buffer first. A judge would see the lines out of order and say Wrong answer.

</details>

**3. True or false: the fast I/O line makes every program faster. Give a reason.**

<details class="answer">
<summary>What does the line not touch?</summary>

False. It speeds up only reading and printing. A program with little input and output, or one whose time goes into a slow algorithm, does not get noticeably faster. It is in the template anyway because it never hurts a normal contest program, and it matters a lot when the input is large: 0.6 s down to 0.05 s for 200,000 numbers here.

</details>

**4. Find the bug. This is an interactive solution. It compiles, and on the judge it gets Idleness limit exceeded on test 1.**

```text
ios::sync_with_stdio(false);
cin.tie(nullptr);
cout << "? " << 500000 << "\n";
cin >> reply;
```

<details class="answer">
<summary>Where is the question waiting?</summary>

The program can wait indefinitely. A newline alone does not request a flush, and `cin.tie(nullptr)` removes the automatic flush before input. If the question is still buffered, the judge cannot answer it. Write `cout << "? " << 500000 << endl;` before reading the reply.

</details>

**5. What changes if you remove only the line** `cin.tie(nullptr);` **from Learn's template, and keep** `sync_with_stdio(false)`**?**

<details class="answer">
<summary>When is cout emptied now?</summary>

`cin` is tied to `cout` again, so `cout` is flushed before every read. For a program that reads all input first and prints at the end, almost nothing changes. For a program that reads a test case, prints its answer, reads the next one, and so on, `cout` is flushed once per test case, which costs time when there are many test cases. Interactive programs would then work without explicit flushing, but it is clearer to flush on purpose.

</details>

**6. Explain it back: in three sentences, why is the fast I/O line safe in a normal contest problem but dangerous in an interactive one?**

<details class="answer">
<summary>Who is waiting for whom?</summary>

The line lets `cin` and `cout` collect input and output in big blocks and stops `cout` from being flushed before every read. In a normal problem the whole input exists before the program starts and nobody reads the output until it ends, so holding output back costs nothing and saves a lot of time. In an interactive problem the judge must see each question before it replies, so a question held back in the buffer makes both sides wait forever unless you flush it.

</details>

### Change one thing

In the program that printed its three lines in the wrong order, delete only `ios::sync_with_stdio(false);`. Keep `cin.tie(nullptr);` and the `printf`. What comes out?

The lines appear in order again: 1, 2, 3. With the two kinds of output kept in step, `cout` hands each piece to C's output straight away, so there is only one queue. The other line did not matter here, because `cin.tie` is about **reading**, and this program reads nothing.

Two lines stand next to each other in every template, and they solve two different problems. When output is in the wrong order, look at the first. When a question never arrives, look at the second.
