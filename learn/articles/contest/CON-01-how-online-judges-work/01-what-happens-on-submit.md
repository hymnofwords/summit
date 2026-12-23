---
id: CON-01.01
title: "What happens when you press Submit"
level: L0
hard: false
prereqs: []
cues: ["what is an online judge", "how is my code checked", "hidden tests", "it works on my computer but not on the site", "why did I get wrong answer on test 1", "standard input and output", "do I print Enter n", "who reads my code", "what does the judge compare"]
---
> [!story] It worked at home
> You write your first program for a contest site. You type the sample input from the statement, and your program prints exactly the sample output. You press Submit, feeling good.
>
> A few seconds later the site says **Wrong answer on test 1**. Test 1 is the sample, the same one that worked at home. How can the same program pass at home and fail on the site?
>
> The answer is small and annoying. Your program printed `Enter n:` before reading the input, to be friendly. At home that line helped you. On the site, nobody is there to read it. A machine compares everything your program prints with the right answer, and the right answer does not start with `Enter n:`. This section explains what that machine is, what it does with your program, and why it behaves this way.

### The picture: an exam marked by a machine

> [!picture] A strict marking machine with a sealed answer key
> Picture a school exam that is marked by a machine, not by a teacher. You hand in your answer sheet. The machine has a sealed envelope with the correct answers. It reads only the answer boxes, one by one, and compares each with the key. It never looks at your rough work. It does not care how clever your method was, or how nice your handwriting is. If a box holds the wrong thing, that question is wrong. A clock on the wall decides when time is up.
>
> | The exam | The online judge |
> |---|---|
> | The question paper | The problem statement |
> | The questions in the sealed exam | Tests you cannot see before submitting |
> | The sealed answer key | The author's correct output for each test |
> | Your answer boxes | What your program prints |
> | Your rough work and your method | Your code and your idea: never read by the judge |
> | The machine comparing boxes with the key | The checker comparing your output with the author's output |
> | Writing "My answer is: 20" in a box that wants "20" | Printing `Answer: 20` instead of `20` |
> | The clock on the wall | The time limit |
> | The size of your desk | The memory limit |
>
> The picture has limits. They are listed under "Where the picture breaks", further down.

### The idea in plain words

An online judge is a website that tests your program automatically. A problem tells you what input your program will get and what output it must print. The judge has a set of test inputs, most of them hidden from you, and the correct output for each one. When you submit, the judge runs your program on every test, feeds it the test input, and collects what it prints. Then it compares that with the correct output. If every test matches, within the time and memory limits, you get **Accepted**. If anything goes wrong, you get a message called a **verdict** that says what went wrong and on which test.

For a standard output check, a good idea earns credit through the answers your program prints. Test the actual output, including its format.

### What a judge is, and what a problem is

You will meet several judges. Codeforces and AtCoder hold contests almost every week. CSES is a large set of practice problems ordered from easy to hard. Kattis is the judge used at the ICPC World Finals, the biggest university contest. They look different, but they all work the same way underneath.

A problem on any of them has three parts that matter to the judge:

1. **The input format.** What your program will receive, in what order. For example: "The first line contains n. The second line contains n ages."
2. **The output format.** What your program must print. For example: "Print one integer, the total price."
3. **The limits.** How long your program may run on one test (the time limit) and how much memory it may use (the memory limit). The statement also gives bounds on the input values, like "1 ≤ n ≤ 100".

Halim and his co-authors put the spirit of it in one line: you are given a known problem, and you must produce code that prints the same output as the author's solution, on the author's secret tests, within the time limit. Two things must both be right. The **idea** (the method you use) must be correct and fast enough. The **code** must carry out that idea without mistakes. Laaksonen makes the same point: a correct idea with a buggy program fails, and so does a perfect program built on a wrong idea.

> [!booknote] Where the books say this
> Laaksonen, *Competitive Programmer's Handbook*, chapter 1 [[book:CPH:13|(p. 3)]], and the expanded *Guide to Competitive Programming*, section 1.1 [[book:GCP:18|(pp. 1–2)]]. Halim, Halim and Effendy, *Competitive Programming 4*, section 1.1 [[book:CP4-1:31|(p. 1)]], including the footnote on why the tests are kept secret. Sannemo, *Principles of Algorithmic Problem Solving*, section 1.5 on the Kattis judge [[book:PAPS:24|(p. 12)]].

### The journey of one submission

Here is what happens, step by step, after you press Submit. Real judges add details, but every one of them follows this route.

1. **Your code joins a queue.** Thousands of people may submit at the same moment, so your program waits its turn. During a busy contest this can take a minute.
2. **The judge compiles your code.** It uses its own compiler, the one you picked from a list when you submitted (for example "GNU G++20"). If your code does not compile, judging stops here.
3. **The judge runs your program on test 1.** It starts your program fresh. Everything the test input contains is sent to your program as if someone typed it. Everything your program prints is collected in a file.
4. **The judge measures.** While your program runs, the judge watches the clock and the memory. If your program runs past the time limit, it is stopped.
5. **The judge compares.** A small program called a **checker** compares what you printed with the author's answer for that test.
6. **The judge moves to test 2,** starts your program fresh again, and repeats steps 3 to 5.
7. **The judge reports a verdict.** Codeforces stops at the first test that fails and tells you its number: "Wrong answer on test 3". CSES runs every test and shows the result of each one. Olympiad judges such as the IOI's report results per group of tests.

Written as a picture of the process:

```text
Submit ──> queue ──> compile ──(fails)──> Compilation error
                        │
                        v
             for each test 1, 2, 3, ...
                 run your program with the test as its input
                 too slow?        ──> Time limit exceeded
                 too much memory? ──> Memory limit exceeded
                 crashed?         ──> Runtime error
                 output differs?  ──> Wrong answer
                        │
                        v
             every test passed ──> Accepted
```

Two details in this route surprise beginners. First, your program starts **fresh** on every test. Nothing you stored during test 1 is still there for test 2. Second, the judge looks only at what your program **prints**. Your program could compute the right answer and then print it with an extra word in front, and it would still fail.

### Standard input and standard output

The judge needs a way to give your program its input and to take its output. It uses the same two channels that every console program has.

- **Standard input** is where your program reads from. When you run a program yourself, standard input is your keyboard: you type, the program reads.
- **Standard output** is where your program writes to. When you run a program yourself, standard output is your screen.

The judge swaps the keyboard and the screen for files. Your program reads the test file as if someone were typing it very fast. It writes into an output file as if it were printing to the screen. Your program cannot tell the difference, which is exactly the point. You can do the same swap at home, and the toolchain article (LNG-01) shows the commands. For now the important part is this: on the judge, **no person is watching**. Nobody reads a prompt like `Enter n:`. Nobody is impressed by `The answer is`. Every character your program prints ends up in the file that the checker compares.

> [!pause] Quick check
> In one sentence: what does the judge do with everything your program prints?
>
> <details class="answer">
> <summary>Name the two things it puts side by side</summary>
>
> It collects all of it in a file and compares it with the author's answer for that test, so every extra word counts against you.
>
> </details>

### A tiny example by hand: cinema tickets

Here is a small problem written for Learn. We will follow it through the judge.

> **Cinema tickets.** A cinema charges by age: under 12 pays 5 coins, 12 to 64 pays 9 coins, 65 and over pays 6 coins. A group of n people buys tickets. Print the total price.
> **Input:** the first line holds n (1 ≤ n ≤ 100). The second line holds the n ages (0 ≤ age ≤ 120).
> **Output:** one integer, the total price.
> **Sample input:** `3` then `8 30 70`. **Sample output:** `20`.

Check the sample by hand: 8 is under 12, so 5 coins. 30 is between 12 and 64, so 9 coins. 70 is 65 or over, so 6 coins. 5 + 9 + 6 = 20, which matches.

Here is a correct program. You do not need to understand every line yet; the C++ articles from LNG-01 on teach it. Notice only two things: it reads the input in the order the statement gives, and it prints the total and nothing else.

{{code: CON-01/tickets.teach.cpp region=tickets}}

Now the judge runs it. The judge below is a small simulation written for Learn. It has four tests: test 1 is the sample, and tests 2 to 4 are hidden. For each test it runs the program, compares token by token (word by word), and records the result.

{{trace: CON-01/judge-good-first.trace.md}}

Every test passed, so the verdict is Accepted. Look at what you would see on a real site: only the last line. You would not see tests 2 to 4 at all. You would not even know how many tests there were. The program was right because it was right for **every** age, not because it matched the sample.

### Why judges work this way

> [!why] Why judging by output alone is a good idea
> A judge has to grade thousands of programs in minutes, fairly, with nobody arguing about marks. Comparing printed output does that. It is fast, it is the same for everyone, and it does not depend on anyone's opinion of your code.
>
> Hiding the tests matters too. If you could see every test, you could write a program that only handles those inputs. Because the tests are hidden, you must think about every input the statement allows: the smallest, the largest, the strange ones. Halim and his co-authors point out that this is what testing real software feels like. The customer will not tell you which input will break your program.
>
> The price is strictness. The judge cannot tell a nearly right answer from a wrong one, or a typo in the output from a wrong idea. You learn to be exact, and that habit pays off far beyond contests.

### Example: the friendly prompt

Now the same correct calculation, but written the way many people write their very first programs: with prompts for a human.

The program prints `Enter n: ` before reading, and `Total: ` before the answer. On the sample it prints `Enter n: Total: 20`. At home that looks fine, because you know which part is the answer. The judge does not:

> [!pause] Before you read on
> Which word of the output will the checker look at first? What does it compare that word with?

{{trace: CON-01/judge-prompt-first.trace.md}}

![The first printed word, Enter, is compared with 20 and differs. The right 20 at the end is never reached.](img/compare.svg)

The judge stopped at test 1 because the very first word it compared was `Enter`, and the author's answer starts with `20`. The calculation was perfect, and the verdict is still Wrong answer. The same program, compiled and run on four test files by a small local judge used while writing this section, failed all four tests in exactly the same way: it printed `Enter n: Total: 20` on test 1.

The fix is to delete the prompts. Contest programs print only what the output section asks for.

### Example: a bug the sample cannot see

Here is a more dangerous mistake. A third version of the program writes the senior rule as "age greater than 65" instead of "age 65 or over". On the sample (ages 8, 30, 70) nobody is exactly 65, so it prints 20 and looks correct. Here is a judge that stops at the first failure, as Codeforces does:

{{trace: CON-01/judge-border-first.trace.md}}

The sample passed, test 2 passed, and test 3 failed, because it contains a person aged exactly 65 who was charged 9 coins instead of 6. You see "Wrong answer on test 3" and nothing else. You do not see the input of test 3. You must work out for yourself which kind of input could break the program. Here the statement's words "65 and over" are the clue.

A judge that runs every test, as CSES does, gives a little more information:

{{trace: CON-01/judge-border-all.trace.md}}

Now you know that two of four tests failed. That is more to go on, but you still have to find the bug yourself. Either way, the lesson is the same. **Passing the sample proves very little.** The sample is one test, usually an easy one, chosen to show the format.

> [!booknote] Which language?
> Laaksonen reports that among the best 3,000 participants of Google Code Jam 2017, 79% used C++, 16% Python and 8% Java, some using more than one [[book:CPH:13|(p. 3)]]. In 2023, 91% of submissions to the CSES Problem Set were in C++, 5% in Python and 3% in Java [[book:GCP:19|(p. 2)]]. C++ is fast and comes with a large library of ready-made data structures, and many judges support it. Python is handy when a problem needs very large integers. Check the languages and limits listed for your contest. Learn uses C++ throughout.

### Where the picture breaks

The marking machine is a good picture, but it differs from a real judge in a few ways that matter.

- A real exam happens once. On most judges you can **submit again** after a wrong verdict. In some contests each rejected try costs you penalty time, as [[CON-01.06]] explains.
- The machine marks your answer sheet once. The judge **runs your program again for every test**, starting fresh each time. Your program is not one answer; it is a recipe that must produce the right answer for any input.
- An exam marker might forgive a small slip. Some judges are a little forgiving about spaces, as the next sections show, but none forgives a wrong number or an extra word.
- The exam questions are fixed. On some sites, other contestants can add new tests that try to break your program during the contest. These are called **hacks**, and [[CON-01.06]] covers them.

### Mistakes and misconceptions

> [!watch] Printing prompts or labels
> `Enter n:`, `Answer:`, `The total is` all become part of your output. The checker compares them with the author's answer and fails you. Print exactly what the output section asks for, in the order it asks.

> [!watch] Leaving debug output in
> While testing, you might print the values of your variables to see what is going on. If you forget to remove those lines, the judge reads them as part of the answer. Either delete them before submitting or print them to the error channel (`cerr`), which the judge ignores; the debugging article (CON-03) shows how.

> [!watch] Thinking the samples are all the tests
> The sample is usually test 1, and it is usually easy. Most tests are hidden, and they include the smallest, largest and strangest inputs the statement allows. "It passes the sample" means "it reads and prints the format correctly", not "it is correct".

> [!watch] Expecting credit for a nearly right program
> The judge does not read your code or your reasoning. A program that is right for 99 ages out of 100 gets Wrong answer, the same verdict as a program that prints nonsense. In olympiad contests a test group can give partial points, but each group is still all or nothing.

> [!watch] Expecting the program to remember between tests
> Each test starts your program fresh. Nothing carries over from test 1 to test 2. When one input file holds several test cases, that is different: then your program must handle them all in one run, and [[CON-01.03]] shows how.

> [!watch] Opening a file the statement never mentioned
> Most judges give the input through standard input. A program that tries to open `input.txt` reads nothing on such a judge. Only use files when the statement says so; a few olympiads do.

> [!watch] Submitting to the wrong problem or in the wrong language
> It happens to everyone once. Choosing "C" instead of "C++", or submitting problem B's code to problem A, gives a strange verdict for a program that works. Check both boxes before you press Submit.

### Check yourself

**1. True or false, with a reason: if my program prints the sample output exactly, it will be accepted.**

<details class="answer">
<summary>Think about inputs the sample does not show</summary>

False. The sample is one test, usually an easy one. The hidden tests include inputs the sample does not show, like the person aged exactly 65 in the example above. Passing the sample only shows that you read and print the format correctly.

</details>

**2. Predict the verdict. A program for "Cinema tickets" computes the right total and prints** `Total = 20` **on the sample. What does the judge say?**

<details class="answer">
<summary>Look at the first word</summary>

Wrong answer on test 1. The checker compares word by word, and the first word it sees is `Total`, while the author's answer starts with `20`. The calculation does not matter; the printed text does.

</details>

**3. Your program stores the sum of the ages in a variable during test 1. During test 2, does that variable still hold the old sum?**

<details class="answer">
<summary>Think about how each test starts</summary>

No. The judge starts your program fresh for every test, so all variables begin from scratch. (Inside one run your variables do keep their values; that matters when one input file contains several test cases.)

</details>

**4. Explain it back: in three sentences, describe what the judge does after you press Submit.**

<details class="answer">
<summary>Compile, run, compare</summary>

The judge compiles your code with its own compiler. It then runs your program on each test, giving it the test input as standard input and collecting what it prints, while measuring time and memory. A checker compares your output with the author's answer for each test, and the judge reports Accepted if all tests pass or a verdict naming the first problem it found.

</details>

**5. Which judge tells you more after a wrong answer: one that stops at the first failed test, or one that runs every test? What does neither of them tell you?**

<details class="answer">
<summary>Ask what each one leaves out</summary>

The one that runs every test tells you more: how many tests failed and which ones. Neither shows you the hidden input that failed, so you still have to work out which kind of input breaks your program.

</details>

**6. Find the mistake. Someone says: "My program gave Wrong answer on test 3, so my code has a typo somewhere." What is wrong with this reasoning?**

<details class="answer">
<summary>Split the code from the idea</summary>

A wrong answer can come from the code or from the idea. The code may do exactly what you meant, while what you meant is wrong for some inputs, like charging the adult price at age 65. Check the idea against the statement as well as the code.

</details>

### Change one thing

The program with prompts printed `Enter n: Total: 20`. Suppose the author's answer for that test were exactly the same odd text. The program would pass, although no real problem asks for that. The checker has no idea what looks sensible. It knows only the author's output.

Now try the opposite on paper. Keep the correct program, but let it print the total **twice**, `20 20`. The first word matches. What happens next? The author's answer has run out and your output has not, so there is one word too many. That is Wrong answer again. Write down the rule in your own words: the same words, in the same order, with none missing and none left over.

### What comes next

You now know what the judge does with your program. The rest of this article fills in the details you need before your first real submission:
- how to read a problem statement and find everything the judge expects ([[CON-01.02]]);
- the exact rules for input and output, and what the checker forgives ([[CON-01.03]]);
- what the time and memory limits really mean ([[CON-01.04]]);
- every verdict, what it tells you and what to check first ([[CON-01.05]]);
- how contests are scored, with pretests, system tests and hacks ([[CON-01.06]]).
