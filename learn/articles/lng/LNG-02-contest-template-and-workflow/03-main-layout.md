---
id: LNG-02.03
title: "The layout of main: solve() and many test cases"
level: L0
hard: false
prereqs: ["LNG-02.01"]
cues: ["multiple test cases c++", "int t cin >> t while t--", "how does while (t--) work", "solve function per test case", "first test case right second wrong", "reset global variables between test cases", "global variable not reset", "return in solve vs return in main", "stop reading input early wrong answer next test", "case #i output", "single test case delete cin >> t", "sum of n over all test cases", "clear array every test case too slow"]
---
> [!story] Right on the first test case, wrong on the second
> A problem says: "The first line holds t, the number of test cases. Each test case gives n and then n numbers. For each test case, print the sum of its numbers." The sample has three test cases, and the expected output is `10`, `5`, `6`.
>
> Your program prints `10`, `15`, `21`. The first answer is right. Every answer after it is too big, and it grows. You stare at the addition, and the addition is fine.
>
> The bug is not in what the program does but in **where a variable lives**. The total was declared outside the part that handles one test case, so it was never set back to zero. This section shows the layout of `main` that Learn's template uses, what lives where, and the three classic mistakes of multi-test problems, each run on a real input.

### The picture: a hairdresser with a queue

> [!picture] A hairdresser working through the customers waiting in the shop
> A hairdresser opens the shop and counts the people waiting: that is how many haircuts to do today. For each customer she follows the same routine: listen to the whole order, cut, take the payment, and sweep the floor. A fresh towel is used for each customer and thrown in the wash afterwards. The scissors and the till stay on the counter all day.
>
> | The hairdresser | Your program |
> |---|---|
> | Counting the customers waiting | `cin >> t;`: reading the number of test cases |
> | The same routine for each customer | `solve()`: the code for one test case |
> | Working through the queue, one customer at a time | `while (t--) solve();` |
> | A fresh towel for each customer | A variable declared **inside** `solve`: it starts fresh for every test case |
> | The scissors and the till, there all day | A **global** variable, declared outside every function: it keeps its value between test cases |
> | Sweeping the floor between customers | Resetting global variables at the start of each test case |
> | Listening to the whole order before cutting | Reading **all** of a test case's input, even when the answer is already known |
> | Closing the shop | `return` inside `main`: the program ends, whoever is still waiting |
>
> The picture has limits, listed under "Where the picture breaks" near the end of this section.

### The idea in plain words

Put everything about one test case into a function called `solve`, and let `main` call it once per test case. A variable declared inside `solve` is created fresh each time, so nothing can leak from one test case into the next. If you must keep something outside `solve`, you must clean it yourself before each test case.

Each test case must also read exactly its own input: all of it, and nothing more. Then the next call of `solve` starts reading at the right place.

### The layout, line by line

Here is Learn's template again, from [[LNG-02.01]]. This section is about its second half: `solve` and the lines at the end of `main`.

{{code: LNG-02/template.cpp region=template}}

- `int t = 1;` makes a whole-number variable `t` that starts at 1.
- `cin >> t;` reads the number of test cases from the input into `t`.
- `while (t--) { solve(); }` calls `solve` exactly `t` times. (`while` repeats its body as long as its condition holds; the loops article, LNG-07, explains it in detail.)

The only puzzling part is `t--`. It does two things: it hands back the **current** value of `t` to the `while`, and then it makes `t` one smaller. `while` keeps going as long as the value it got is not zero. Here is exactly what happens when `t` starts at 3, printed by a small program:

{{trace: LNG-02/tloop.trace.md}}

Read the table one row at a time. At the first check, `t` is 3, which is not zero, so the loop body runs, and `t` has already become 2. At the fourth check, `t` is 0, so the loop ends, and `t` still decreases, to −1. `solve` ran exactly three times. (The −1 is harmless, but do not use `t` after the loop expecting 0.)

**Problems with a single test case.** Many problems have no t at all: the input is one test case. Then delete the line `cin >> t;`. `t` keeps its starting value 1, the loop runs once, and you never have to restructure your program. This is why the template writes `int t = 1;` instead of `int t;`.

> [!pause] Quick check
> The template's loop is `while (t--) solve();`. The input starts with `5`. How many times does `solve` run, and what is `t` after the loop?
>
> <details class="answer">
> <summary>Follow the checks: 5, 4, 3 …</summary>
>
> Five times. The checks see 5, 4, 3, 2, 1 (all non-zero, so `solve` runs) and then 0 (the loop ends). Each check also decreases `t`, so after the last check `t` is −1.
>
> </details>

### Fresh variables and shared variables

Here is a correct solution to the story's problem, "Daily totals", written in the template. Each test case gives n and then n numbers; print their sum.

{{code: LNG-02/totals.cpp region=totals}}

On the sample input from the story:

```input
3
2
4 6
1
5
3
1 2 3
```

it prints:

{{trace: LNG-02/totals.run.md}}

The line that matters is `long long total = 0;` **inside** `solve`. Each call of `solve` creates a new `total`, starting at 0, and throws it away at the closing brace. A variable that lives inside a function like this is called **local**. Every test case gets a fresh one, like a fresh towel.

#### Example 1: the total that was never reset

Now the same program with one change: `total` is moved above `solve`, where every part of the program can see it. A variable declared outside all functions is called **global**.

{{code: LNG-02/totals-bug.cpp region=bug}}

On the same input:

{{trace: LNG-02/totals-bug.run.md}}

The global `total` is set to 0 once, when the program starts, and never again. The first test case adds 4 + 6 = 10 and prints 10, which is right. The second test case adds 5 to the 10 that is still there and prints 15. The third adds 1 + 2 + 3 and prints 21. Only the first answer is right, which is exactly why this bug survives a sample with one test case and fails on the judge.

There are two fixes:
- Declare the variable inside `solve`, as in the correct version. This is the default choice.
- If it must be global (for example a large array, see below), set it back to its starting value at the **start** of `solve`, every time.

> [!pause] Quick check
> A solution keeps a global `bool found = false;` and sets it to `true` when it finds what it is looking for. It passes the first test case and prints "found" for every later one. Why?
>
> <details class="answer">
> <summary>Who sets it back?</summary>
>
> Once `found` becomes `true`, nothing sets it back to `false`, so every later test case starts with `found` already `true`. Declare it inside `solve`, or write `found = false;` at the start of `solve`.
>
> </details>

#### Example 2: stopping before the test case is fully read

A second problem, "Any negative?": each test case gives n and then n numbers; print `YES` if at least one is negative, otherwise `NO`. Here is the input:

```input
3
3
-5 2 8
2
1 -1
1
4
```

The expected answer is `YES`, `YES`, `NO`. A natural idea is to stop as soon as a negative number appears, because the answer is already known:

{{code: LNG-02/anyneg-early.cpp region=early}}

> [!pause] Where will test case 2 begin?
> The program returns right after it reads −5. Put your finger on the next unread number in the input. What will the second test case take for its n?

It prints:

{{trace: LNG-02/anyneg-early.run.md}}

The second and third answers are wrong. Follow the input as the program reads it:
1. Test case 1 reads n = 3, then −5. It is negative, so it prints `YES` and returns. The numbers `2` and `8` are **still waiting** in the input.
2. Test case 2 reads n. The next number in the input is `2` (left over from test case 1), so it thinks n = 2. It reads `8` and then `2` (the real n of test case 2). Neither is negative: it prints `NO`.
3. Test case 3 reads n = 1 (from `1 -1`), then −1: `YES`.

![After reading -5 the early version stops. Its second test case then starts at the leftover 2 and reads 8 and 2 as data.](img/leftovers.svg)

The input is one long line of numbers to the program, as [[CON-01.03]] explained. It has no idea where one test case ends. If `solve` leaves numbers unread, the next call reads them as its own.

The fix: read every number of the test case, and decide the answer afterwards (or keep reading after you know it). This version was tested against a second, differently written program on 1,000 random inputs and 5 hand-made ones:

{{code: LNG-02/anyneg.teach.cpp region=anyneg}}

{{trace: LNG-02/anyneg.run.md}}

The comment on the `cin >> x` line says it: read every number, even when the answer is already known. Stopping early is fine only if the rest of the test case is still read (and ignored).

### `return` in `solve` and `return` in `main`

`return` leaves the function it is written in. Inside `solve`, it ends the current test case, and the loop in `main` moves on to the next one. Inside `main`, it ends the **whole program**.

This matters when you turn a single-test solution into a multi-test one. Here is a solution that was written for one test case, with `return 0;` to stop as soon as it printed `YES`. Then a loop was put around it, and the `return 0;` stayed:

{{code: LNG-02/anyneg-return.cpp region=return}}

On the same input:

{{trace: LNG-02/anyneg-return.run.md}}

One line instead of three. After the first `YES`, `return 0;` closed the whole shop, with two customers still waiting. The judge sees too few lines and says Wrong answer.

This is the reason Learn's template puts each test case into its own function from the start. In `solve`, `return` means "this test case is done", which is almost always what you want. You never need `return` inside `main`.

### Forgetting to delete `cin >> t`

The opposite mistake: a problem has a single test case, and you forget to delete `cin >> t;`. Here is a solution for "print the sum of n numbers" (one test case: n, then the numbers), with the line still in:

{{code: LNG-02/keep-t.cpp region=keept}}

On the input `3` / `4 6 5`, where the right answer is 15, it printed:

{{trace: LNG-02/keep-t.run.md}}

The `3` was read as the number of test cases. The first call of `solve` then read n = 4 and tried to read four numbers, but only `6` and `5` were left; it printed 11. The input was used up, so the next two calls read nothing and printed 0. Three lines of nonsense from a correct idea. When a problem has no t, the first thing to do with the template is delete that line.

### Printing case numbers

Some problems, often older ones and those from Google's past contests, want each answer labelled: `Case #1: 10`. The number of the test case is known in `main`, so pass it to `solve`:

{{code: LNG-02/totals-cases.cpp region=cases}}

{{trace: LNG-02/totals-cases.run.md}}

Here the loop counts up with `for (int i = 1; i <= t; i++)` instead of counting `t` down, because the counter itself is needed. Copy the label from the statement character by character: `Case #1:`, `Case 1:` and `Case #1 :` are three different outputs to a judge that compares exactly. [[CON-01.03]] has more on case labels and blank lines between test cases.

### Big arrays, and clearing them cheaply

Large arrays are often declared global, outside `solve`, because a large array inside a function can overflow the stack and crash the program ([[CON-01.04]] measured this). That brings back the reset problem of Example 1: a global array keeps its values between test cases.

The careless fix is to clear the whole array at the start of every test case. [[CON-01.04]] measured that too: with 100,000 test cases, clearing all 200,001 counters each time took 1.03 seconds, while clearing only the counters each test case had used took 0.000042 seconds. The rule is: **the work per test case must depend on that test case's size, not on the biggest size possible**. Reset only what you touched, or make a `vector` of exactly the size the test case needs inside `solve`. The vectors article (LNG-10) shows both.

> [!why] Why one function per test case
> A program that handles many test cases has one big risk: something left over from one test case changes the answer of the next. Putting each test case into `solve` makes the default safe. Every variable declared inside it is born fresh and dies at the end, so there is nothing to forget.
>
> What remains is easy to check by eye: the global variables at the top of the file. Each one is a question to ask: "Is this reset at the start of `solve`?" And `return` inside `solve` can only ever end one test case, never the whole run.

### Where the picture breaks

- A formatted read follows the next token even if it belongs to a different case. If the first case promises three values and you read only two, its last value can become the next case’s length. Test two consecutive cases with different sizes to catch that mistake.
- A real towel is visibly dirty. A global variable that was not reset looks exactly like a fresh one in the code; only the output shows the difference, and only from the second test case on.
- The hairdresser decides when to sweep. Nothing reminds the program to reset its globals. Unless you write the reset, it never happens.
- Closing the shop early is a decision a hairdresser would never make by accident. A stray `return 0;` in `main` does exactly that, silently, and the program still exits with code 0, which looks like success.

### Mistakes and misconceptions

> [!watch] A global variable that is never reset
> It works on the first test case and gives wrong answers from the second on (10 15 21 instead of 10 5 6 above). Declare it inside `solve`, or reset it at the start of `solve`.

> [!watch] Returning before the test case is fully read
> The unread numbers are read by the next test case as its own (YES NO YES instead of YES YES NO above). Read the whole test case, then decide.

> [!watch] `return 0;` inside the test-case loop in `main`
> It ends the program after the first test case that reaches it. Put the test case in `solve` and use `return;` there.

> [!watch] Keeping `cin >> t;` in a single-test problem
> The first number of the input becomes the number of test cases, and everything after it is read in the wrong place (11 0 0 instead of 15 above). Delete the line when the statement has no t.

> [!watch] Testing only with one test case
> All the bugs in this section are invisible when the input has one test case. Before submitting, run a test with at least three test cases, where the later ones differ from the first: smaller, larger, with a different answer.

> [!watch] Clearing a whole big array for every test case
> With up to 10^5 test cases, clearing 2·10^5 values each time is 2·10^10 steps. Clear only what this test case used.

> [!watch] Using `t` after the loop
> After `while (t--)` finishes, `t` is −1, not 0. If you need the number of test cases later, save it in another variable before the loop.

### Check yourself

**1. Predict the output.** A program uses the template, and `solve` reads n and prints n · 2. The input is `3` / `1` / `5` / `10` (four lines). What does it print?

<details class="answer">
<summary>Which number is t?</summary>

`2`, `10`, `20`, one per line. The first number, 3, is read by `cin >> t` as the number of test cases. The three calls of `solve` read 1, 5 and 10 in turn.

</details>

**2. Find the bug.** A solution counts the even numbers in each test case. It has a global `int evens = 0;` and `solve` does `evens++` for every even number, then prints `evens`. The sample has one test case and passes. What will the judge see?

<details class="answer">
<summary>Where does evens live?</summary>

Wrong answer from the second test case on: `evens` is never reset, so each answer includes the even numbers of all earlier test cases. Move `int evens = 0;` inside `solve`, or write `evens = 0;` as the first line of `solve`.

</details>

**3. True or false: stopping the loop as soon as the answer is known is always a good idea, because it saves time. Give a reason.**

<details class="answer">
<summary>What is left in the input?</summary>

False in multi-test problems. If the loop stops before all numbers of the test case are read, the leftover numbers are read by the next test case, and its answer is wrong. You may stop doing work early, but you must still read the whole test case. (In a problem with a single test case it does no harm, since nothing is read afterwards.)

</details>

**4. What changes if the problem's input has no t (a single test case) and you keep the template unchanged?**

<details class="answer">
<summary>Who reads the first number?</summary>

The first number of the input is read as t. Then `solve` runs that many times, starting its reading at the second number, so every value is read in the wrong place, and the input usually runs out. The output is nonsense, like `11 0 0` instead of `15` in the example. Delete `cin >> t;` and `t` stays 1.

</details>

**5. Your solution needs a counting array of size 10^6. Why might you make it global, and what must you then do in** `solve`**?**

<details class="answer">
<summary>Where does it live, and who cleans it?</summary>

A local array that big can overflow the stack and crash ([[CON-01.04]]), while a global one is stored elsewhere and is safe. But a global array keeps its values between test cases, so `solve` must reset it, and cheaply: only the entries this test case touched, not all 10^6, or the resets alone can take seconds when there are many test cases.

</details>

**6. Explain it back: in three sentences, why does Learn's template put each test case into a** `solve` **function?**

<details class="answer">
<summary>Fresh variables, and what return ends</summary>

Variables declared inside `solve` are created fresh for every test case, so nothing from one test case can leak into the next. `return` inside `solve` ends only the current test case, while in `main` it would end the whole program. The only things left to check by hand are the global variables, each of which must be reset at the start of `solve`.

</details>

### Change one thing

Take the early-return version and change only the **order** of the numbers in the first test case: `2 8 -5` instead of `-5 2 8`. Now it prints `YES`, `YES`, `NO`, which is completely right.

The bug is still there. The negative number happens to be the last one, so nothing is left unread. A sample with that order would let the program through. When you build your own test for a multi-test problem, put the interesting value **first**, and put another test case behind it. That one habit catches both bugs of this section: the early stop and the variable that was never reset.
