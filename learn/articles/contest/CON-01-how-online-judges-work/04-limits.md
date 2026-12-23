---
id: CON-01.04
title: "Time and memory limits"
level: L0
hard: false
prereqs: []
cues: ["what does time limit 1 second mean", "how many operations per second", "is my solution fast enough", "memory limit 256 megabytes", "how big can my array be", "time limit per test", "sum of n over all test cases", "clearing arrays between test cases", "stack overflow at home", "big array inside main crashes", "slow input reading"]
---
> [!story] Right answers, too late
> Your program for "Library returns" (from [[CON-01.02]]) works out each fee by walking through the calendar: day after day, it checks every book and adds 3 coins to each late one. On the sample it answers at once. You submit.
>
> The verdict: **Time limit exceeded on test 4**. The program was never wrong. It was too slow. Test 4 has 200,000 books with due days and return days spread up to a billion. Walking a billion days, checking 200,000 books on each, is about 2·10^14 checks. The judge stopped it after one second.
>
> Every problem has two silent rules printed at the top of the page: how long your program may run, and how much memory it may use. This section explains what those rules measure, how to tell in advance whether your program will fit, and the few traps that catch almost everyone once.

### The picture: back in the exam hall

> [!picture] A clock for each question, and a desk of fixed size
> Go back to the exam from [[CON-01.01]], the one marked by a machine. Now look at the room. Each question paper comes with its own timer, which starts when you turn the paper over. When the timer runs out, an invigilator takes the paper away, finished or not. Your desk has room for only so many sheets. And in one corner of the desk is a small tray where you pile the sheets you have started but must come back to.
>
> | The exam hall | The judge |
> |---|---|
> | A timer for each question paper | The time limit, which applies to each test file separately |
> | Several small questions printed on one paper share its timer | All test cases inside one input file share that file's time limit |
> | The invigilator taking the paper away when time is up | The judge stopping your program: Time limit exceeded |
> | Your desk, which holds only so many sheets | The memory limit |
> | Sheets that will not fit on the desk | Arrays too big for the limit: Memory limit exceeded |
> | The small tray of unfinished sheets | The stack: functions that have started and are waiting to finish |
> | Reading a very long question paper before you can start | Reading a huge input, which takes time too |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

The time limit is how long your program may run on **one test file**, and the memory limit is how much memory it may use at once. A computer does a few hundred million simple steps per second, so before coding you can count roughly how many steps your method needs for the largest input the constraints allow, and see whether it fits. Memory works the same way: each value takes a fixed number of bytes, so you can work out what your arrays will cost. A few details, such as the small stack on your own computer and the cost of resetting arrays between test cases, deserve a closer look.

### What the time limit measures

The top of a Codeforces problem might say "time limit per test: 1 second". Three things are packed into that line.

1. **"Per test" means per test file.** The judge runs your program once for each test file, and each run has its own limit. If a file contains 10,000 small test cases, they all share that one second.
2. **It counts the time your program spends computing.** Most judges measure the processor time your program uses on that run. Waiting in the queue does not count.
3. **It is measured on the judge's machine,** not yours. The judge's computer may be slower or faster than your laptop. So "it ran in 0.9 seconds at home" is not a promise.

![Three test files, each with its own clock. Many test cases inside file 2 share one clock. File 3 reaches the limit and is stopped.](img/clocks.svg)

AtCoder often gives 2 seconds, and Codeforces often gives 1 or 2. Whatever the number, the question is the same: will my program finish in time on the **largest** input the constraints allow?

### How much work fits in one second

Laaksonen's rule of thumb is that a modern computer does "some hundreds of millions" of operations per second [[book:CPH:31|(p. 21)]]. Halim and his co-authors use a rounder figure of about 100 million per second for a 2020 processor [[book:CP4-1:40|(p. 10)]]. Here are two measurements made on the computer used to write this section, with the release flags from the toolchain article:

- a loop of 10^9 steps, each one a multiplication, an addition and a remainder, took 2.55 seconds: **about 393 million steps per second**;
- a loop of 10^9 very cheap steps (one addition and two quick bit operations each) took 0.65 seconds: **about 1.5 billion per second**.

So it depends on how heavy each step is. A safe working rule for contests:
- up to about **10^8** simple steps: comfortable;
- around **10^9**: only if each step is very cheap, and even then risky;
- **10^10 or more**: never, whatever you do to the code.

#### Example: two programs for Library returns

Count the steps for both versions of "Library returns", with the largest input allowed: n = 200,000 books, days up to 10^9.

- **The careful program** from [[CON-01.02]] handles each book once, with a few steps per book. That is about 200,000 × (a few) steps: a tiny fraction of a second. On a real 200,000-book test file it ran in about 0.4 seconds on this computer, most of it spent reading the 400,000 numbers of the input.
- **The calendar walk** from the story checks every book on every day. In the worst case that is 10^9 days × 200,000 books = 2·10^14 checks. At even a billion checks per second, that is 200,000 seconds, more than two days.

The second program was run by a small local judge with a 1-second limit on four test files. It passed three, including one with only two books but a gap of a billion days, where it needed 0.9 seconds. On the 200,000-book file it was stopped at the limit: **Time limit exceeded on test 4**. The count said so before any code was written.

#### The constraints tell you how fast to be

Turn the rule around. If you know the largest n, you know roughly which methods can fit. Here is the short version of a table that appears in many books, for a 1-second limit (Laaksonen, [[book:CPH:31|(p. 21)]]):

| Largest n | Methods that can fit, roughly |
|---|---|
| n ≤ 10 | trying every order of the items (n! steps) |
| n ≤ 20 | trying every subset of the items (2^n steps) |
| n ≤ 500 | three nested loops over the items (n^3 steps) |
| n ≤ 5,000 | two nested loops over the items (n^2 steps) |
| n ≤ 10^6 | sorting or one pass (about n·log n or n steps) |
| n much larger | a formula, or halving the range each step |

Halim and co-authors give a longer version, from n ≤ 11 up to n of 100 million, in their Table 1.4 [[book:CP4-1:42|(p. 12)]]. You do not need to understand these methods yet. The complexity article (CPX-01) explains them and the table in full. For now, remember the habit: **read the largest n, and ask whether your method's step count fits under about 10^8.**

> [!booknote] Constants matter too
> Both books add a warning. A step count is an estimate. A method doing 5 steps per item and one doing 50 have the same "shape" but very different running times [[book:CPH:31|(p. 21)]]. Halim and co-authors add that problem authors usually set limits so that several reasonable programs with the intended method all pass [[book:CP4-1:40|(p. 10)]]. You rarely need to squeeze out the last few percent; you need the right method.

### Reading the input takes time too

A large input costs time just to read. On this computer, reading 1,000,000 numbers with C++'s plain `cin` took 0.91 seconds. The same program with two extra setup lines at the top, which make C++'s input faster, took 0.07 seconds: thirteen times faster. On a 1-second limit, those two lines can be the difference between Accepted and Time limit exceeded, with no change to your method. The input/output article (LNG-03) shows them and explains what they do.

This is also why judges rarely use inputs much larger than about a million numbers. Halim and co-authors note that input speed varies so much between programs that very large tests would measure reading speed rather than the method [[book:CP4-1:42|(p. 12)]].

### What the memory limit measures

The memory limit, often 256 MB, is the most memory your program may use at any moment: all its arrays, vectors, strings and everything else together. Judges count a megabyte as 1,048,576 bytes, so 256 MB is 268,435,456 bytes.

Each value has a fixed size, so you can work out what an array costs before you write it:

{{trace: CON-01/sizes-types.trace.md}}

So 256 MB holds about 67 million `int` values, or about 33 million `long long` values. That is plenty for one array of a million values (4 MB as `int`). It is not enough for a two-dimensional table over a large n:

{{trace: CON-01/sizes-grids.trace.md}}

A table of 10^5 × 10^5 `int` values needs 40 billion bytes, about 38,000 MB. No judge will give you that. When the constraints say n ≤ 10^5, a method that needs an n × n table is ruled out by memory alone, before you even count the time.

A program for "Library returns" that tried to keep one counter for every possible day, from 1 to 10^9, would ask for 4,000,000,004 bytes: almost 15 times a 256 MB limit. On a judge it gets **Memory limit exceeded**, or a crash if the memory cannot be handed out at all. It was not run on purpose while writing this section.

### The stack: a small corner of memory

Memory has one small special area, the **stack**. When a function is called, it gets a little space there for its own local variables, and that space is handed back when the function returns. If a function calls another, which calls another, each waiting call keeps its space. This is the "tray of unfinished sheets" in the picture.

On your own computer the stack is small. With the compiler used in Learn on Windows, it is 2 MB unless you ask for more. Two measurements on this computer:

- A function that calls itself, using about 115 bytes of stack per call, crashed after about **18,000** calls deep. The crash code was 0xC00000FD, which is Windows' code for a stack overflow. Built with a setting that asks for a 256 MB stack, the same program reached about **2,396,000** calls.
- An array of a million `int` values (4 MB) declared **inside a function** crashed the program at once, with the same code. The same array declared **outside all functions** (a "global" array) worked fine, because global arrays do not live on the stack.

Judges differ here. Some give your program a stack as large as the whole memory limit; others keep it small. The site's help pages say which. The safe habits are simple to state: declare big arrays outside functions (or use a `vector`, whose contents do not live on the stack), and be careful with recursion that can go hundreds of thousands of calls deep. The toolchain article (LNG-01) shows how to give your own programs a larger stack, so that home and judge behave alike.

### Example: many test cases and the sum of n

Many Codeforces problems start like this:

> The first line contains t (1 ≤ t ≤ 10^5), the number of test cases. Each test case starts with n (1 ≤ n ≤ 2·10^5) … It is guaranteed that the sum of n over all test cases does not exceed 2·10^5.

Read that last sentence slowly. A single file may hold 100,000 test cases. Each one **could** be as large as 200,000, but not all of them at once: together they add up to at most 200,000. So a method that costs about n steps per test case costs about 200,000 steps for the whole file, which is nothing.

Here is the classic trap. Suppose each test case needs an array of counters, one per value up to 200,000. A natural first program clears the **whole** array at the start of every test case. That costs 200,001 steps per test case, whatever n is. With 100,000 test cases, that is about 2·10^10 steps, just for clearing.

> [!pause] Estimate before you look
> 100,000 test cases, and 200,001 boxes cleared for each one. How many steps is that? Does it fit in one second at a few hundred million steps per second?

A small program measured both ways on this computer, with 100,000 test cases of size 2:

- clearing all 200,001 counters for every test case took **1.03 seconds**;
- clearing only the counters that the test case had used took **0.000042 seconds**.

Same answers, roughly 25,000 times apart. With a 1-second limit, the first version gets Time limit exceeded, and on a slower judge machine it fails by more. The rule: **the work per test case must depend on that test case's n, not on the largest possible n.** Reset only what you touched, or create the array at the size of the current test case.

> [!why] Why judges have limits at all
> Without a time limit, a judge could never stop a program that loops forever, and one bad submission could block the queue for everyone. Without a memory limit, one program could take the whole machine. So limits are partly housekeeping.
>
> But mostly they are part of the problem. The author knows a method that runs in, say, 0.1 seconds on the biggest test, and a slower method that takes an hour. The limit separates them. When a problem says n ≤ 2·10^5 and gives one second, it is telling you, quietly, that a method with two nested loops over n will not do. Learning to hear that message is a big part of getting better.

### Where the picture breaks

- In an exam you can write faster when time is short. A program runs at a fixed speed; only a better method or better code makes it faster.
- Your exam desk is the same size everywhere. The judge's computer is not the same as yours: it may be slower, and its stack may be a very different size. Measure at home, but leave a safety margin.
- A sheet on your desk stays there until you remove it. Memory that a program gives back, for example when a function returns or a vector is destroyed, can be used again at once. The limit is about the most memory used **at one moment**, not the total over the whole run.
- An invigilator might let you finish a sentence. The judge stops your program the instant it passes the limit, and the verdict tells you nothing about whether its answer would have been right.

### Mistakes and misconceptions

> [!watch] Thinking the time limit covers all the tests together
> The limit applies to each test file separately. A program that takes 0.8 seconds on every one of 50 test files passes a 1-second limit. But inside one file, all its test cases share the limit.

> [!watch] Timing only on the sample
> The sample is tiny, so every program looks fast on it. Make a test with the largest values the constraints allow, and time your program on that before deciding it is fast enough.

> [!watch] A huge array declared inside main
> A local array of a million `int` values crashes at home with a stack overflow, even though the judge might accept it. Declare large arrays outside all functions, or use a `vector`.

> [!watch] Clearing a full-size array for every test case
> When t can be 10^5 and the sum of n is bounded, clearing a 200,000-element array per test case costs 2·10^10 steps. Reset only what the test case used, or size the array to the current n.

> [!watch] Assuming more memory is always free
> A two-dimensional table over n = 10^5 needs 40 billion bytes. Work out the bytes before you write the declaration: count × bytes per value. Compare with the limit.

> [!watch] Ignoring the cost of reading the input
> A million numbers read with plain `cin` took 0.91 seconds on this computer. The method was not the problem; the reading was. Use the fast input lines from LNG-03 when the input is large.

> [!watch] Trusting "it ran in 0.9 seconds at home"
> The judge's computer may be slower, and it may be busy. A program that needs 90% of the limit at home is in danger. Aim for a method that fits with room to spare.

### Check yourself

**1. Compute. A method does about n^2 steps. The constraints say n ≤ 2·10^5 and the time limit is 1 second. Will it fit? Show the estimate.**

<details class="answer">
<summary>Square the largest n</summary>

No. n^2 = (2·10^5)^2 = 4·10^10 steps. At a few hundred million steps per second, that is over a hundred seconds. You need a method closer to n or n·log n steps.

</details>

**2. How many** `long long` **values fit in a 256 MB memory limit, roughly? And how many bytes does an array of 10^7 of them take?**

<details class="answer">
<summary>Divide by eight</summary>

A `long long` takes 8 bytes, so 268,435,456 / 8 = 33,554,432, about 33 million. An array of 10^7 takes 8·10^7 bytes, about 76 MB, which fits.

</details>

**3. True or false, with a reason: if t ≤ 10^4 test cases each have n ≤ 10^5, and nothing else is said, the whole file may contain 10^9 numbers.**

<details class="answer">
<summary>Look for a promise about the sum</summary>

True as far as the statement goes: without a promise about the sum of n, the worst case is 10^4 × 10^5 = 10^9. In practice no judge uses such a huge file, and statements nearly always add a bound on the sum of n. If such a bound is missing, read the statement again, because it is probably there.

</details>

**4. Find the bug. A program declares** `int seen[1000000];` **inside** `main`**. It crashes at home before reading any input. Why, and what are two fixes?**

<details class="answer">
<summary>Ask where local variables live</summary>

The array takes 4 MB, and local variables live on the stack, which is 2 MB by default with this compiler on Windows. The program runs out of stack at once. Fixes: declare the array outside all functions, or use a `vector<int>` of size 1,000,000, whose contents are not on the stack. (A larger stack setting also works at home.)

</details>

**5. What changes if a problem with many test cases bounds the sum of n by 2·10^5, and your program creates its array at the size of the current n in every test case?**

<details class="answer">
<summary>Add up the sizes</summary>

The total work for creating and filling the arrays is about the sum of the n values, at most 2·10^5 steps, so it is fast. Creating a full-size array of 2·10^5 for every test case would instead cost about t × 2·10^5 steps, which can be 2·10^10.

</details>

**6. Explain it back: why does a time limit tell you something about the method the author expects?**

<details class="answer">
<summary>Combine the limit with the largest n</summary>

Combine the largest allowed input with the growth rate to estimate the amount of work. Divide by the time limit to estimate the throughput you would need. Compare that with measurements for similar operations. A loop over adjacent integers and a loop that allocates tree nodes can have very different costs.

</details>

### Change one thing

A quadratic loop visits 25 million pairs at `n = 5,000` and 2.5 billion at `n = 50,000`. Increasing the input tenfold multiplies the work by 100. At an assumed 100 million visits per second, the estimates change from 0.25 seconds to 25 seconds against a one-second limit.

Try the same change on a method that does about n steps: 5,000 becomes 50,000, and nobody notices. So when you compare two problems that look alike, compare their largest n first. A small change there can mean a completely different method. The time complexity article (CPX-01) turns this into a system.
