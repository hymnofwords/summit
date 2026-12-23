---
id: LNG-01.06
title: "Running and testing"
level: L0
hard: false
prereqs: ["LNG-01.05"]
cues: ["run program with input file", "redirect input <", "save output to file >", "append >>", "pipe |", "tee", "2> stderr", "compare output with expected", "diff says different but looks the same", "carriage return windows line endings", "powershell < operator is reserved", "test all samples at once", "time a program", "measure-command", "echo $?", "lastexitcode"]
---
> [!story] Typing the sample for the twentieth time
> The sample input of today's problem is twenty lines of numbers. You run your program, type all twenty lines, and read the answer. It is wrong, so you change one line of code, compile, run, and type the twenty lines again. By the fourth time you make a typo in the input, the answer is wrong for a new reason, and you spend ten minutes hunting a bug that is not in your code.
>
> The judge never types anything. As [[CON-01.01]] explained, it hands your program a file as standard input and collects standard output in another file. You can do exactly the same at home, with three symbols: `<`, `>` and `|`. Then one more line compares your output with the expected one, and a short loop runs every sample at once. This section shows how.

### The picture: a machine on a factory floor

> [!picture] A machine with a hopper on top, a chute at the bottom, and conveyor belts
> Picture a machine in a factory. Parts go in through a hopper on top; finished items come out of a chute at the bottom. You can feed the hopper by hand, one part at a time. Or you can tip a whole box of parts into it at once. Under the chute you can let items fall on the floor in front of you, put a crate there, or run a conveyor belt to the next machine's hopper. A small reject bin on the side catches notes the machine wants to make that are not part of the product.
>
> | The factory | The terminal |
> |---|---|
> | The machine | Your program |
> | The hopper on top | Standard input |
> | Feeding parts by hand | Typing the input at the keyboard |
> | Tipping a whole box into the hopper | `< in.txt`: standard input comes from a file |
> | The chute | Standard output |
> | Items falling on the floor in front of you | Output shown on the screen |
> | An empty crate under the chute | `> out.txt`: output goes into a file, replacing what was there |
> | A crate you keep adding to | `>> log.txt`: output is added to the end of a file |
> | A conveyor belt to the next machine | `|`: one program's output becomes the next program's input |
> | A splitter: items into a crate and past a window | `tee out.txt`: output to a file and to the screen |
> | The reject bin on the side | Standard error (`cerr`), sent elsewhere with `2>` |
> | An inspector comparing your crate with a sample crate | `diff got.txt expected.txt` |
>
> The picture has limits. They are listed under "Where the picture breaks", further down.

### The idea in plain words

Every program has a standard input and a standard output, and normally they are the keyboard and the screen. The shell can **redirect** them: connect standard input to a file with `<`, connect standard output to a file with `>`, or connect one program's output to another's input with `|`. The program does not know and does not care; it reads and writes the same way. This lets you run a test from a file, save the output, and compare it with the expected answer by machine instead of by eye.

The same mechanics are behind the judge, behind the sample-checking loop at the end of this section, and behind the stress testing of later articles.

### The example program: "Practice log"

All the examples use one small program written for Learn.

> **Practice log.** You logged n practice sessions, each lasting between 1 and 600 minutes. Print the total number of minutes and the longest session, separated by a space.
> **Input:** the first line holds n (1 ≤ n ≤ 100,000). The second line holds the n session lengths.
> **Output:** the total and the longest, on one line.
> **Sample:** input `3` then `45 30 60`; output `135 60`.

{{code: LNG-01/minutes.teach.cpp region=minutes}}

The program was compiled with the release line and tested against a second program, written in a different way, on 1,000 random inputs and 7 hand-made ones, including the largest: 100,000 sessions of 600 minutes, total 60,000,000.

### Running a program and typing its input

When you run `./minutes` on its own, it waits. The cursor blinks because the program is reading standard input, which is the keyboard. Type `3`, press Enter, type `45 30 60`, press Enter, and it prints `135 60` and ends. This program knows how many numbers to read, so it stops by itself.

Some programs read until the input **ends** (the A01 module's "read until EOF", taught in LNG-03). From the keyboard, you end the input with Ctrl+D in Linux and macOS terminals, or Ctrl+Z then Enter in Windows console windows, as [[LNG-01.03]] described. If your program seems to hang, it is probably waiting for input you have not typed, or for that end signal. Ctrl+C stops it.

### Redirection: input from a file, output into a file

Laaksonen shows these symbols in his list of contest-machine skills [[book:GCP:335|(p. 328)]]. Here they are in a real bash session on this computer:

```output
$ cat sample1.in
3
45 30 60
$ ./minutes < sample1.in
135 60
$ ./minutes < sample1.in > got.txt
$ cat got.txt
135 60
$ ./minutes < sample1.in | tee got.txt
135 60
$ ./minutes < sample1.in >> log.txt; ./minutes < sample2.in >> log.txt; cat log.txt
135 60
20 20
```

Line by line:
- `cat sample1.in` showed the test file. You make such files in your editor, by pasting the sample from the problem page, or in bash with a command such as `printf '3\n45 30 60\n' > sample1.in`.
- `./minutes < sample1.in` ran the program with the file as its input. No typing, no typos, the same input every time.
- `> got.txt` sent the output into the file got.txt instead of the screen. The screen stayed quiet; `cat got.txt` showed what was saved.
- `| tee got.txt` sent the output into tee, which wrote it into got.txt **and** showed it on the screen [[book:GCP:336|(p. 329)]].
- `>>` added each run's output to the end of log.txt instead of replacing it, so log.txt held both answers.

![sample1.in flows into the program. Standard output goes to got.txt and standard error to debug.txt. diff compares got.txt with sample1.out.](img/streams.svg)

Here is the trap of `>`. It empties its file **before** the program starts. Point it at your input file by mistake, and the input is gone before it is read:

```output
$ ./minutes < sample1.in > sample1.in; cat sample1.in
0 0
```

The file was emptied first, so the program read nothing, found n = 0, and wrote `0 0` into the file that used to hold the sample. Keep output files named differently from input files: `.in` for inputs, `.out` or `got.txt` for outputs.

### Pipes: one program feeding another

`|` connects the output of the program on its left to the input of the program on its right, like a conveyor belt [[book:GCP:336|(p. 329)]]:

```output
$ ./minutes < sample1.in | wc
      1       2       8
```

`wc` counted 1 line, 2 words and 8 characters in the output (the 6 visible characters, a carriage return and a line break, explained below). Pipes become powerful later: in stress testing (CON-03), a generator program makes random inputs and pipes them straight into your solution.

### Standard error: notes that the judge never reads

Besides standard output, every program has a second output channel, **standard error**, written in C++ with `std::cerr`. It also appears on the screen, but `>` does not capture it, and the judge ignores it. That makes it the right place for debugging notes. This version of the program prints a note after every session:

```output
$ ./debug < sample1.in
after session 1: total 45
after session 2: total 75
after session 3: total 135
135 60
$ ./debug < sample1.in 2> debug.txt
135 60
$ cat debug.txt
after session 1: total 45
after session 2: total 75
after session 3: total 135
$ ./debug < sample1.in 2> /dev/null
135 60
```

On the screen, both channels mix together. `2>` redirects channel 2, standard error, into a file; `2> /dev/null` throws it away (`/dev/null` is a file that swallows everything written to it). In both cases only `135 60` remained on standard output: exactly what a judge would compare. The debugging article (CON-03) builds a whole method on this. Still remove heavy debug printing before submitting: writing millions of notes to standard error costs time even though nobody reads them.

### Comparing your output with the expected output

Reading two outputs by eye works for one short line. For anything longer, let the computer compare. Bash has `diff`, which prints nothing when two files are the same. Here is what happened on this computer with the correct program and an expected-output file `sample1.out` holding `135 60`:

```output
$ diff got.txt sample1.out && echo "same"
1c1
< 135 60
---
> 135 60
$ cat -A got.txt
135 60^M$
$ cat -A sample1.out
135 60$
$ diff --strip-trailing-cr got.txt sample1.out && echo "same"
same
$ cmp got.txt sample1.out
got.txt sample1.out differ: char 7, line 1
```

`diff` said line 1 differs and then showed two lines that look identical. `cat -A` makes invisible characters visible: `$` marks the end of a line and `^M` is a **carriage return**, an invisible character. On Windows, a C++ program that writes `"\n"` to a file writes two characters: a carriage return and a line break, called **CR LF**. The expected file, made the Linux way, had only the line break. `cmp` confirmed it: the files differ at character 7, right after `135 60`.

A checker that compares tokens usually ignores the difference between Windows and Unix line endings ([[CON-01.03]]). A local `diff` may still flag it. Try `diff --strip-trailing-cr got.txt sample1.out`. In PowerShell, `Compare-Object (Get-Content got.txt) (Get-Content sample1.out)` prints nothing when the two lists of lines match.

> [!pause] Quick check
> `diff` reports a difference, but the two lines on screen are identical. What is the first thing to check on Windows?
>
> <details class="answer">
> <summary>Think of characters you cannot see</summary>
>
> Invisible characters, usually a carriage return at the end of each line (CR LF against LF). Look with `cat -A`, or compare with `diff --strip-trailing-cr`.
>
> </details>

### Example: running every sample with one line

A problem often has three or four samples, and you test after every change. A short loop in bash runs them all and reports which ones fail. Here it is with three samples, `sample1.in` to `sample3.in`, each with its `.out` file:

```output
$ for f in sample*.in; do ./minutes < "$f" > got.txt; if diff -q --strip-trailing-cr got.txt "${f%.in}.out" > /dev/null; then echo "$f ok"; else echo "$f DIFFERENT"; fi; done
sample1.in ok
sample2.in ok
sample3.in ok
```

The loop is long but every piece is something from this section:
- `for f in sample*.in; do …; done` repeats the commands for every file whose name matches `sample*.in`, with the name in `f`.
- `./minutes < "$f" > got.txt` runs the program on that sample and saves its output.
- `"${f%.in}.out"` is the name of the matching expected file: bash removes `.in` from the end of `f` and adds `.out`.
- `diff -q --strip-trailing-cr … > /dev/null` compares quietly, and `if … then … else … fi` prints `ok` or `DIFFERENT` depending on the result.

> [!pause] Which samples will notice?
> Sample 1 is `45 30 60`. Sample 2 has one session of 20 minutes. In a version with a typo, the longest session is replaced by the running total. Which of the two samples still passes?

Now the same loop on a version with a typo: the line that updates the longest session says `longest = total;` instead of `longest = minutes;`.

```output
$ grep -n "longest = " typo.cpp
10:    int longest = 0;                     // every session is at least 1 minute
15:        if (minutes > longest) longest = total;
$ for f in sample*.in; do ./typo < "$f" > got.txt; if diff -q --strip-trailing-cr got.txt "${f%.in}.out" > /dev/null; then echo "$f ok"; else echo "$f DIFFERENT"; fi; done
sample1.in DIFFERENT
sample2.in ok
sample3.in DIFFERENT
$ ./typo < sample1.in
135 135
```

Two samples fail and one passes. Sample 2 has a single session, where the total and the longest are the same number, so the typo is invisible there. That is a small lesson about tests in general: one passing sample proves little, and a sample where two quantities coincide can hide a mix-up between them. Save the loop in a file, and you can run it after every compile with one short command; the template article (LNG-02) sets up a folder for each problem with this in mind.

### Exit codes and timing

The shell also reports how the last program ended and how long it took.

**Exit codes.** From [[LNG-01.01]]: 0 means success, anything else failure, and on a judge a non-zero code means Runtime error. Each shell shows it differently:

```output
$ ./return3; echo $?
Something went wrong
3
```

```output
PS> g++ return3.cpp -o return3; .\return3.exe; $LASTEXITCODE
Something went wrong
3
```

In cmd, type `echo %errorlevel%` as a separate command after the program. (Written on the same line after `&`, cmd fills in the value before the program runs and shows the old code; on this computer that printed 0.)

**Timing.** Laaksonen uses `time` to measure a run on one test file [[book:GCP:336|(p. 329)]]. On this computer, the largest input of Practice log (400,009 bytes) took:

```output
$ time ./minutes < big.in
60000000 600

real	0m0.067s
user	0m0.000s
sys	0m0.015s
```

`real` is the time on the clock from start to finish, 0.067 seconds here. `user` and `sys` count the processor time spent in the program and in the system for it. Here they were 0 and 0.015 for a run that took 0.067 seconds in all: on Windows they are counted in coarse steps, so for short runs trust `real`. In PowerShell, `(Measure-Command { cmd /c "minutes.exe < big.in > out.txt" }).TotalSeconds` measured the same job at about 0.09 seconds. Time with the **release** build ([[LNG-01.05]]), and with the largest input the constraints allow. A sample with three numbers tells you nothing about speed.

### PowerShell has no `<`

Windows PowerShell 5.1, the version built into Windows, does not accept `<` for input:

```output
PS> .\minutes.exe < sample1.in
The '<' operator is reserved for future use.
```

(PowerShell also printed where in the line it found the problem, and two lines naming the error's category. They are left out here.)

Two ways round it both worked on this computer:

```output
PS> Get-Content sample1.in | .\minutes.exe
135 60
PS> cmd /c "minutes.exe < sample1.in"
135 60
```

The first way reads the file and pipes its lines into the program. The second asks cmd, which does support `<`, to run the command. Output redirection `>` works in PowerShell itself, but it changes the text: on this computer, `Get-Content sample1.in | .\minutes.exe > ps.txt` saved the file in UTF-16, with two bytes for every character and a marker at the start. A byte-by-byte comparison with a normal file then fails. The simplest choice for contest work is the bash terminal from [[LNG-01.02]], where everything in this section works as shown.

> [!why] Why test from files at all
> A saved test lets you replay exactly the same input. If the output changes, first check which executable ran. If the same executable behaves differently, look for randomness, uninitialised data or a dependency on the environment.
>
> Files also make testing **cheap enough to do often**. When running every sample is one line, you run them after every edit, and you catch a broken change at once instead of after a submission. It is the same reason the judge works from files: thousands of exact repetitions, with no person in the loop.

### Where the picture breaks

- A crate under a real chute does not empty itself when you place it. `>` **empties the file first**, before the program runs. That is why `< same.in > same.in` destroyed the sample.
- A factory belt carries parts you can see. Text can carry **invisible characters**, such as the carriage return of CR LF, and an inspector comparing character by character (`diff`, `cmp`) notices them while your eyes do not.
- A machine on a belt waits for parts to arrive. In a pipe both programs start at the same time and run together, passing data as it is produced. For contest work the effect is the same.
- The reject bin is separate from the product, but on the screen standard error and standard output **mix** together. They only separate when you redirect one of them.

### Mistakes and misconceptions

> [!watch] Pointing `>` at your input file
> `./a < test.in > test.in` empties test.in before the program reads it. Use different names for inputs and outputs, such as `.in` and `.out`, and keep the official samples in files you never write to.

> [!watch] Comparing outputs by eye
> `135 60` and `135 6O` (with a letter O) look alike at midnight. So do two long lists with one swapped number. Use `diff`, `fc` or `Compare-Object`, or the loop above.

> [!watch] Trusting `diff` on Windows without `--strip-trailing-cr`
> Programs on Windows end lines with CR LF. An expected file made elsewhere may use LF only. Plain `diff` then reports every line as different, even when your answer is right. Add `--strip-trailing-cr`.

> [!watch] Using `<` in PowerShell
> "The '<' operator is reserved for future use" means PowerShell does not support it. Use `Get-Content in.txt | .\a.exe`, or `cmd /c "a.exe < in.txt"`, or a bash terminal.

> [!watch] A program that seems to hang
> Usually it is waiting for input: you ran it without `< file` and it is reading the keyboard. Type the input, send the end signal, or press Ctrl+C and run it again with a file.

> [!watch] Running the old executable after an edit
> The loop runs whatever `./minutes` is on disk. If the compile failed or you forgot it, you test the old program. Join the two with `&&` ([[LNG-01.04]]) so a failed compile stops the run.

> [!watch] Leaving debug notes on standard output
> `cout << "total so far: " << total;` becomes part of your answer, and the judge says Wrong answer ([[CON-01.01]]). Send debugging notes to `cerr`, and delete them before submitting if there are many.

### Check yourself

**1. What does each of these do:** `./a < in.txt`**,** `./a > out.txt`**,** `./a >> out.txt`**,** `./a < in.txt | tee out.txt`**?**

<details class="answer">
<summary>Read each symbol as a direction</summary>

`< in.txt` runs the program with in.txt as its standard input. `> out.txt` saves the standard output into out.txt, replacing what was there. `>> out.txt` adds the output to the end of out.txt. `< in.txt | tee out.txt` runs on in.txt and sends the output both into out.txt and to the screen.

</details>

**2. Predict the result. You run** `./solve < big.in > big.in` **by mistake. What is in big.in afterwards?**

<details class="answer">
<summary>What does the shell do first?</summary>

Only whatever the program printed when it read an empty input. The shell emptied big.in to prepare it for the output before the program started, so the program found no input. The original test data is gone.

</details>

**3. Your program prints debug lines with** `cerr` **and the answer with** `cout`**. You run** `./solve < in.txt > got.txt`**. What ends up in got.txt, and what do you see on the screen?**

<details class="answer">
<summary>Which channel does > catch?</summary>

got.txt holds only the answer, from `cout`. The debug lines from `cerr` still appear on the screen, because `>` redirects standard output only. Add `2> /dev/null` (or `2> debug.txt`) to move them off the screen too.

</details>

**4. On Windows,** `diff got.txt expected.txt` **reports a difference on every line, and** `cat -A got.txt` **shows** `^M$` **at each line end. Is your program wrong?**

<details class="answer">
<summary>What does ^M stand for?</summary>

Probably not. `^M` is a carriage return: your program's output uses CR LF line endings, which is normal on Windows, while expected.txt uses LF only. Compare again with `diff --strip-trailing-cr`. The judge compares words, so the line endings do not affect the verdict.

</details>

**5. In the sample loop, the typo version passed sample 2 and failed samples 1 and 3. What does that tell you about choosing your own tests?**

<details class="answer">
<summary>What was special about sample 2?</summary>

A test where two quantities happen to be equal (with one session, the total equals the longest) cannot tell them apart, so a mix-up between them goes unnoticed. Good tests include cases where the quantities differ, as well as the smallest case. One passing test proves little.

</details>

**6. Explain it back: in three sentences, why run tests from files instead of typing them?**

<details class="answer">
<summary>What stays the same on every run?</summary>

Saving the input removes typing mistakes from repeated tests. Keep the expected output alongside it and compare files after each build. If the same executable gives different answers on unchanged input, investigate the difference before trusting a passing run.

</details>

### Change one thing

Swap two symbols. You meant `./minutes < sample1.in > got.txt` and typed `./minutes > sample1.in < got.txt`. Say what happens before reading on.

The shell reads `> sample1.in` as "put the output into sample1.in", so it empties your sample. Then the program reads whatever was in `got.txt`, or the command fails because that file does not exist yet. Either way the sample is lost. The arrow shows the direction of the data: `<` points at the program, `>` points at the file. Read the line aloud as "from" and "into", and keep a second copy of any test you would hate to type again.
