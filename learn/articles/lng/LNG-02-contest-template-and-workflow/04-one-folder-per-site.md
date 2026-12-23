---
id: LNG-02.04
title: "One folder per site, and two small scripts"
level: L0
hard: false
prereqs: ["LNG-02.03"]
cues: ["how to organise competitive programming files", "folder structure for codeforces", "one folder per contest", "where to save solutions", "script to copy template", "script to run all samples", "test script bash", "compile and test all samples one command", "A-1.in A-1.out naming", "add folder to PATH bashrc", "chmod +x script", "workflow for each problem", "keep old solutions for review"]
---
> [!story] Three files called a.cpp
> It is review day, and the Ladder asks you to re-solve a problem from last week and compare it with what you wrote then. You remember solving it. You search your computer and find `a.cpp` on the desktop, `a.cpp` in Downloads, `a (1).cpp` next to it, and `test.cpp` in Documents. Two of them are about a different problem. One of them was the version that got Wrong answer. You cannot tell which one was Accepted.
>
> During the contest itself, you typed the same three sample inputs by hand after every change. [[LNG-01.06]] showed why that goes wrong. And once you tested an old program, because the compile had failed and you did not notice.
>
> The Ladder's day 5 task includes "one folder per site". This section turns that into a complete working set-up: a fixed place for every file, and two tiny scripts. One starts a problem from the template. The other compiles it and checks every sample in one short command. All of it was recorded in a real bash session on this computer.

### The picture: a filing cabinet

> [!picture] A filing cabinet with one drawer per site
> Think of an office filing cabinet. Each drawer has a label: one for each organisation you deal with. Inside a drawer, each case has its own hanging folder, labelled with the case number written on the letters. Each sheet in the folder is one document, with its receipts clipped to it. A pad of blank forms sits on top of the cabinet, and a few rubber stamps sit on the desk next to it.
>
> | The filing cabinet | Your contest folder |
> |---|---|
> | The cabinet | The folder `~/cp` |
> | One drawer per organisation | One folder per site: `codeforces`, `atcoder`, `cses`, `practice` |
> | A hanging folder per case, labelled with the case number | A folder per contest, named with the contest's number from its web address |
> | One sheet per document | One file per problem: `A.cpp`, `B.cpp`, … |
> | Receipts clipped to the sheet | The tests next to it: `A-1.in`, `A-1.out`, `A-2.in`, … |
> | The pad of blank forms on top | `~/cp/template.cpp` |
> | A drawer of ready-made parts | `~/cp/snippets` ([[LNG-02.05]]) |
> | Rubber stamps on the desk | The scripts in `~/cp/bin`: `new` and `t` |
>
> The picture has limits, listed under "Where the picture breaks" near the end of this section.

### The idea in plain words

Decide once where every file goes, and never decide again. Every problem gets its own file in a folder that says which site and which contest it came from. Its tests sit right next to it, named so that a script can find them.

Then let two small scripts do the repetitive work. `new A B C` copies the template into `A.cpp`, `B.cpp` and `C.cpp`. `t A` compiles `A.cpp` and runs it on every test of problem A, printing `ok` or `WRONG` for each. Everything you type during a contest becomes short and the same every time.

### The layout

Here is the layout Learn suggests. `~` means your home folder (on Windows, in the Git Bash terminal, that is `C:\Users\<your name>`):

```text
~/cp/
    template.cpp            the template from LNG-02.01
    bin/                    your scripts: new and t
    snippets/               tested pieces of code (LNG-02.05)
    codeforces/
        <contest number>/   A.cpp  A-1.in  A-1.out  B.cpp  B-1.in  B-1.out ...
    atcoder/
        <contest name>/     a.cpp  a-1.in  a-1.out ...
    cses/                   <problem number>.cpp  <problem number>-1.in ...
    practice/
        day05/              problems from your daily practice, by day
```

How to name things:
- **Contest folders** take the number or name in the web address. On Codeforces a problem lives at `codeforces.com/contest/<number>/problem/<letter>`, so its file is `codeforces/<number>/<letter>.cpp`. On AtCoder the address holds the contest name, such as `abc` followed by a number. When you meet the problem again, the folder name takes you straight to the page, and the page straight to the folder.
- **Problem files** take the problem's letter or number: `A.cpp`, `B1.cpp`, `1234.cpp`.
- **Test files** are the problem name, a dash, the test number, and `.in` or `.out`: `A-1.in` holds the input of test 1 and `A-1.out` its expected output. The dash matters. Codeforces sometimes has problems called `B1` and `B2` (an easy and a hard version). Without the dash, test 1 of problem B1 and test 11 of problem B would both be called `B11.in`. With it, they are `B1-1.in` and `B-11.in`.
- **No spaces** anywhere in the path. [[LNG-01.03]] showed how a space splits one name into two in the terminal. Keep the whole thing in a short path such as `~/cp` or `C:\cp`.

### The two scripts

A **script** is a text file of terminal commands that you can run as if it were a program. Both scripts below are bash scripts, for the Git Bash terminal of [[LNG-01.02]] (or any Linux or macOS terminal). Create them in your editor as `~/cp/bin/new` and `~/cp/bin/t`, with no file extension. Here they are, shown with `cat` in the recorded session:

```output
$ cat ~/cp/bin/new
#!/usr/bin/env bash
# new A B C   copies the template into A.cpp, B.cpp, C.cpp (never overwrites a file)
for name in "$@"; do
    if [ -e "$name.cpp" ]; then
        echo "$name.cpp already exists, left alone"
    else
        cp ~/cp/template.cpp "$name.cpp"
        echo "made $name.cpp"
    fi
done
```

Line by line:
- `#!/usr/bin/env bash` is the first line of every bash script. It tells the system which program should read the file: bash.
- Lines starting with `#` are comments, notes for you that bash skips.
- `for name in "$@"; do … done` repeats the inside once for each word you typed after `new`. `"$@"` means "all the words given to the script". So `new A B C` runs it three times, with `name` set to `A`, then `B`, then `C`.
- `if [ -e "$name.cpp" ]` asks: does a file called `A.cpp` already exist? If it does, the script says so and **leaves it alone**. This protects a half-written solution from being replaced by a blank template, a mistake that is very easy to make at minute 70 of a contest.
- Otherwise `cp ~/cp/template.cpp "$name.cpp"` copies the template under the new name, and `echo` reports it.

```output
$ cat ~/cp/bin/t
#!/usr/bin/env bash
# t A         compiles A.cpp with the release line, then runs every test A-*.in
# t A check   the same with the checking line
name=$1
if [ "$2" = "check" ]; then
    flags="-std=c++20 -O1 -g -Wall -Wextra -Wshadow -D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC -fsanitize=undefined -fsanitize-undefined-trap-on-error"
else
    flags="-std=c++20 -O2 -Wall -Wextra -Wshadow"
fi
g++ $flags "$name.cpp" -o "$name" || exit 1    # stop here if it does not compile
for test in "$name"-*.in; do
    if [ ! -e "$test" ]; then echo "no tests named $name-*.in"; exit 0; fi
    ./"$name" < "$test" > got.txt
    expected="${test%.in}.out"
    if [ ! -e "$expected" ]; then
        echo "$test (no $expected to compare with), output:"; cat got.txt
    elif diff -q --strip-trailing-cr got.txt "$expected" > /dev/null; then
        echo "$test ok"
    else
        echo "$test WRONG"
        echo "  expected: $(tr -d '\r' < "$expected" | tr '\n' ' ')"
        echo "  got:      $(tr -d '\r' < got.txt | tr '\n' ' ')"
    fi
done
```

This is the sample loop of [[LNG-01.06]], saved in a file and made a little smarter:
- `name=$1` stores the first word after `t` (the problem name, such as `A`). `$2` is the second word.
- The `if` chooses the compiler flags: the release line of [[LNG-01.04]] normally, and the checking line of [[LNG-01.05]] when you type `t A check`.
- `g++ $flags "$name.cpp" -o "$name" || exit 1` compiles. `||` means "if this failed, do the next thing", and `exit 1` stops the script. So when the code does not compile, you see the compiler's errors and **nothing is run**. You can never test an old program by accident.
- `for test in "$name"-*.in` goes through every file whose name starts with `A-` and ends with `.in`.
- Each test is run with input from the file and output into `got.txt`. `${test%.in}.out` is the name of the matching expected file: `A-1.in` becomes `A-1.out`.
- `diff -q --strip-trailing-cr` compares the two quietly, ignoring the Windows line ending that [[LNG-01.06]] warned about. The script prints `ok`, or `WRONG` followed by both outputs on one line each, so you see the difference at once.
- If a test has no `.out` file yet (for a test you made up and have not solved by hand), it prints the output so you can check it yourself.

Finally, make the scripts runnable from any folder. `chmod +x` marks the two files as programs that may be run (Linux and macOS need this; it does no harm in Git Bash). The `echo` line adds `~/cp/bin` to the PATH of [[LNG-01.02]], in the file `~/.bashrc` that bash reads every time a terminal opens. `source` makes the current terminal read it now:

```output
$ chmod +x ~/cp/bin/new ~/cp/bin/t
$ echo 'export PATH="$HOME/cp/bin:$PATH"' >> ~/.bashrc
$ source ~/.bashrc
$ which new t
/tmp/lng02home/cp/bin/new
/tmp/lng02home/cp/bin/t
```

`which` found both scripts. (The recording used a fresh, empty test folder as its home folder, `/tmp/lng02home`, so that nothing on this computer was touched. On your computer, the path starts with your own home folder.)

> [!pause] Quick check
> You type `new A` while `A.cpp` already holds 40 lines of your solution. What happens, and which line of the script decides it?
>
> <details class="answer">
> <summary>Read the if line again</summary>
>
> Nothing is overwritten: the script prints "A.cpp already exists, left alone". The line `if [ -e "$name.cpp" ]` checks whether the file exists before the `cp` line can run.
>
> </details>

### Example 1: a practice day, start to finish

Here is the recorded session for two problems of a practice day. Problem A is "Daily totals" from [[LNG-02.03]]. First the folder and the files:

```output
$ mkdir -p ~/cp/practice/day05 && cd ~/cp/practice/day05
$ new A B
made A.cpp
made B.cpp
$ new A
A.cpp already exists, left alone
$ ls
A.cpp
B.cpp
```

Then the solution was written into `A.cpp` in the editor, and the tests were saved. The first test is the sample from the statement. The second is a test made up by hand: two test cases with a negative total and a large number. `printf` writes text into a file, with `\n` for each line break. Pasting the sample into a new file in your editor works as well:

```output
$ printf '3\n2\n4 6\n1\n5\n3\n1 2 3\n' > A-1.in
$ printf '10\n5\n6\n' > A-1.out
$ printf '2\n4\n-1 -2 -3 -4\n1\n1000000000\n' > A-2.in
$ printf -- '-10\n1000000000\n' > A-2.out
$ ls
A-1.in
A-1.out
A-2.in
A-2.out
A.cpp
B.cpp
```

The fourth line needs `printf --`. Its text starts with a minus sign, and without the `--`, `printf` would read it as an option. Now the test, first with the release line, then with the checking line:

```output
$ t A
A-1.in ok
A-2.in ok
$ t A check
A-1.in ok
A-2.in ok
```

Two short commands compiled the program twice and ran four tests. This is the moment to submit.

### Example 2: what failure looks like

Problem B was given the buggy version from [[LNG-02.03]], where the total is a global variable that is never reset. It got the same sample as A:

```output
$ cp A-1.in B-1.in; cp A-1.out B-1.out
$ t B
B-1.in WRONG
  expected: 10 5 6 
  got:      10 15 21 
```

The script shows both outputs side by side, and the pattern (right first, then growing) points straight at the global variable.

Last, a file with a typo: in `C.cpp`, `solve` prints a variable called `answer` that was never declared:

```output
$ printf '1\n' > C-1.in
$ t C
C.cpp: In function 'void solve()':
C.cpp:7:13: error: 'answer' was not declared in this scope
    7 |     cout << answer << "\n";
      |             ^~~~~~
$ ls C*
C-1.in
C.cpp
```

The compiler's error appeared, and the script stopped. `ls` shows there is no program `C` at all, so no test ran on an old or missing program.

At the end of the day, the folder looked like this:

```output
$ cd ~ && find cp -type f | sort
cp/bin/new
cp/bin/t
cp/practice/day05/A-1.in
cp/practice/day05/A-1.out
cp/practice/day05/A-2.in
cp/practice/day05/A-2.out
cp/practice/day05/A.cpp
cp/practice/day05/A.exe
cp/practice/day05/B-1.in
cp/practice/day05/B-1.out
cp/practice/day05/B.cpp
cp/practice/day05/B.exe
cp/practice/day05/C-1.in
cp/practice/day05/C.cpp
cp/practice/day05/got.txt
cp/template.cpp
```

`find cp -type f` lists every file under `cp`, and `sort` puts them in order. The `.exe` files are the compiled programs: on Windows, g++ adds `.exe` to the name you give with `-o`. `got.txt` holds the output of the last test run. Both can be deleted at any time; the `.cpp` files and the tests are what you keep.

### The routine for every problem

With the folder and the scripts in place, every problem follows the same steps:

1. **Make the folder and copy the template.** `mkdir -p ~/cp/codeforces/<number> && cd ~/cp/codeforces/<number>`, then `new A B C D` for the contest's problems.
2. **Read the statement** with the method of [[CON-01.02]]. Delete `cin >> t;` if there is no t ([[LNG-02.03]]).
3. **Save every sample** as `A-1.in` and `A-1.out`, `A-2.in` and `A-2.out`, by copying them from the problem page. Copy, never retype.
4. **Write the solution** inside `solve`.
5. **Run** `t A` after every change, until every sample says `ok`.
6. **Add your own tests.** Use the smallest input, an input with several test cases that differ from each other ([[LNG-02.03]]), and the largest input the limits allow. Time the largest one with the release build ([[LNG-01.06]]).
7. **Run** `t A check`, so the checking build sees every test.
8. **Submit** `A.cpp` itself, not a copy you edited somewhere else.
9. **Leave the folder as it is.** It is your record for review days.

![new A once, write solve, then t A after every change. WRONG goes back to solve, ok goes on to t A check and submit.](img/loop.svg)

Steps 1 and 3 take a few seconds each, and from then on every test of every change costs one short command.

> [!why] Why fixed places and scripts help
> During a contest you have a limited amount of attention, and every small decision uses some. What do I call this file? Where does it go? Which flags? Did I compile already? A fixed layout and two scripts make all those decisions once, in advance. What is left is the problem.
>
> The scripts also remove the mistakes people make when tired: overwriting a solution with the template, retyping a sample wrongly, running an old program after a failed compile, comparing outputs by eye. Each of these is impossible with `new` and `t`, because the script does the step the same way every time.
>
> And the folder is a record. On a review day, the Ladder asks you to solve a problem again without notes. You find last week's version in seconds, by the contest number in the problem's address, and you can compare the two.

### Keeping your solutions

Do not delete solved problems. The folder of a contest holds your code and the tests you made. Both are useful later:
- On review days, re-solve the problem from scratch, then compare with the old file.
- When a later problem needs a trick you used before, `grep -r` finds the file. It is the search command of [[LNG-01.03]], and `-r` makes it look in every folder below. `grep -r "lower_bound" ~/cp/codeforces` lists every solution that used `lower_bound`.
- When you find a piece of code you keep rewriting, test it properly and move it to `snippets` ([[LNG-02.05]]).

How to keep a practice log and plan review days is the subject of the practice article (CON-02).

### Where the picture breaks

- A filing cabinet cannot search the text of its documents. Your folder can: `grep -r` looks inside every file at once. The labels still matter, because they tell you where to look first.
- A rubber stamp prints the same mark whatever you are doing. A script **runs commands**, and a script with a mistake in it can do damage, such as copying over the wrong file. That is why `new` checks before it copies.
- A drawer of paper stays tidy. A contest folder also collects files you never asked for, such as `A.exe` and `got.txt`. They are harmless and can be deleted.
- Shredding a document in an office is usually a decision. `rm` in a terminal is instant and has no undo ([[LNG-01.03]]). Never clean up with `rm` inside `~/cp` in a hurry.

### Mistakes and misconceptions

> [!watch] Saving every solution as `a.cpp` in one place
> A week later you cannot tell which file belongs to which problem. You cannot even tell which one was Accepted. One folder per contest, named with the contest's number, and one file per problem.

> [!watch] Spaces in the folder path
> `~/my contests/round 1` breaks commands that are not quoted perfectly ([[LNG-01.03]]). Use names without spaces, such as `~/cp/codeforces/<number>`.

> [!watch] Copying the template over a half-written solution
> A plain `cp template.cpp A.cpp` replaces your work without asking. The `new` script refuses to overwrite an existing file.

> [!watch] Test names without a separator
> `A1.in` for problem A and `A1-…` for problem A1 get mixed up as soon as a contest has problems A1 and A2. Write `A-1.in`, `A1-1.in`, with a dash between the problem name and the test number.

> [!watch] Testing after a failed compile
> Without `|| exit 1`, a failed compile leaves the old program in place, and the script happily tests it. Keep that part of `t`, and read the compiler's output when it appears.

> [!watch] Trusting the samples alone
> `t A` saying `ok` on the samples is a start, not a proof. Add your own tests, including several test cases that differ, the smallest case and the largest one.

> [!watch] Editing the solution in one place and submitting another
> If you copy code into a browser text box from an older file, you submit old code. Submit the file you tested, from its folder.

### Check yourself

**1. A Codeforces problem has the address** `codeforces.com/contest/<number>/problem/C`**. Where does its solution go, and what are the names of its first two test files?**

<details class="answer">
<summary>Read the address from left to right</summary>

`~/cp/codeforces/<number>/C.cpp`, with tests `C-1.in` and `C-1.out`, then `C-2.in` and `C-2.out`. The folder takes the contest number from the address, the file takes the problem letter, and each test is the problem name, a dash, the test number and `.in` or `.out`.

</details>

**2. Predict the output. In a folder that holds only** `A.cpp`**, you run** `new A B`**. What does the script print?**

<details class="answer">
<summary>Take the names one at a time</summary>

First it prints `A.cpp already exists, left alone`, then `made B.cpp`. The existing-file check applies to each name separately. Skipping A leaves its contents intact and still allows the script to create B from the template. Running the same command again should skip both.

</details>

**3. Your solution has a missing semicolon, and you run** `t A`**. What do you see, and why is it important that the script stops?**

<details class="answer">
<summary>What would run if it went on?</summary>

You see the compiler's error message, and no test results. The line `g++ … || exit 1` stops the script when the compile fails. Without it, the script would run whatever program `A` was left over from the last successful compile. You would be testing old code without knowing it.

</details>

**4. True or false: once** `t A` **prints** `ok` **for every sample, the solution is correct. Give a reason.**

<details class="answer">
<summary>What are samples for?</summary>

False. The samples are a few small tests chosen to explain the problem. The hidden tests include the largest inputs, edge cases and many test cases in one file. In [[LNG-02.03]], a global variable that was never reset passes any sample with a single test case and fails on the judge. Add your own tests, and run `t A check` too.

</details>

**5. What changes if you name the test files** `A1.in`**,** `A2.in` **instead of** `A-1.in`**,** `A-2.in`**, in a contest with problems A1 and A2?**

<details class="answer">
<summary>Read A1.in in two ways</summary>

The names collide. Test 1 of problem A and a test of problem A1 could both end up as `A1.in`. A script looking for problem A's tests with the pattern `A*.in` would also pick up the files of problems A1 and A2. The dash separates the problem name from the test number, so `A-1.in` and `A1-1.in` can never be confused.

</details>

**6. Explain it back: in three sentences, why set up a fixed folder layout and the two scripts before your first contest?**

<details class="answer">
<summary>Which decisions disappear?</summary>

A fixed layout means you never decide where a file goes during a contest, and you can find any old solution from the problem's address. The scripts turn starting a problem and testing every sample into one short command each. They also prevent tired mistakes, such as overwriting a solution or testing an old program after a failed compile. Your attention then goes to the problem instead of the file handling.

</details>

### Change one thing

You save the expected output of a sample as `A1.out` instead of `A-1.out`. The solution is correct. What does `t A` say?

It finds `A-1.in`, looks for `A-1.out`, and does not find it. So it prints `A-1.in (no A-1.out to compare with), output:` and then your program's answer. It does not print `ok`, and it does not print `WRONG`. Nothing was compared.

This matters when you are tired. A quick look shows no `WRONG`, and you feel safe. Train yourself to look for the word `ok`, once per test, and not for the absence of a complaint. The same is true for every tool in this article: silence means "nothing was found", and sometimes also "nothing was checked".
