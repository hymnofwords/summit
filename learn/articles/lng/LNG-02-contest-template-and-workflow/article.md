## The 60-second version

**Start every solution from a short, tested template, keep every file in a fixed place, and let two tiny scripts do the repetitive work.** Here is Learn's whole template:

{{code: LNG-02/template.cpp region=template}}

- `#include <bits/stdc++.h>` brings in many headers at once. It comes with GNU's standard library and can slow compilation. Other setups may need individual headers ([[LNG-02.01]]).
- `using namespace std;` lets you write `cout` for `std::cout`. Global names like `count` or `size` can then clash with library names ([[LNG-02.01]]).
- The fast I/O line made a million numbers in and out go from 2.9 seconds to 0.14. After it, never mix `printf` with `cout`, use `"\n"` instead of `endl`, and flush after every question in interactive problems ([[LNG-02.02]]).
- `solve()` handles one test case and `while (t--) solve();` runs it t times. Variables inside `solve` start fresh; globals must be reset; every test case must read all of its input. Delete `cin >> t;` when the input has a single test case ([[LNG-02.03]]).

Keep your work in `~/cp/<site>/<contest>/A.cpp`, with tests `A-1.in` and `A-1.out` next to it. `new A B C` copies the template; `t A` compiles and checks every test; `t A check` does the same with the checking build ([[LNG-02.04]]). Code that only some solutions need goes in `~/cp/snippets`, one tested file per snippet, with a comment saying what inputs it is safe for ([[LNG-02.05]]). And leave shortcut macros out: they replace text before the compiler reads it, and `AREA(2 + 3, 4)` printed 14 instead of 20. The one preprocessor habit worth keeping is `#ifdef LOCAL` for debugging lines ([[LNG-02.06]]).

## Use this when

**It is day 5 of the Ladder and you are setting up.** Work through the sections in order. Type the template, compile it with both lines of LNG-01 and see no output ([[LNG-02.01]]). Build the folder and the two scripts ([[LNG-02.04]]). Then solve one easy multi-test problem from the practice list with the full routine.

**Your answer is right for the first test case and wrong after it.** A global variable is not reset, or a test case stopped reading early, or a `return` in `main` ended everything ([[LNG-02.03]]).

**Your correct solution gets Time limit exceeded on a big input.** Check that the fast I/O line is the first thing in `main`, and that no `endl` sits inside a loop ([[LNG-02.02]]). If both are fine, the algorithm is too slow ([[CON-01.04]]).

**Lines of your output come out in the wrong order.** You mixed `printf` and `cout` after the fast I/O line ([[LNG-02.02]]).

**An interactive problem gets Idleness limit exceeded.** Your question is waiting in the output buffer. Flush after every question ([[LNG-02.02]]).

**g++ says "reference to 'something' is ambiguous".** A global variable has the same name as something in the standard library. Rename it or move it inside a function ([[LNG-02.01]]).

**g++ says "'::main' must return 'int'" with no line number, or "expected unqualified-id before '\xa'".** A macro such as `#define int long long` or `#define endl '\n'` is rewriting your code ([[LNG-02.06]]).

**You are reading someone else's solution full of** `REP`**,** `F`**,** `PB` **and** `all`**.** The table at the end of [[LNG-02.06]] says what each one turns into. Check whether their loop macro includes the last value or stops before it.

**You cannot find last week's solution.** Set up the folder of [[LNG-02.04]] and name contest folders by the number in the problem's web address.

**A library function gives a strange negative number for big inputs.** Check what it is safe for. `lcm` of two numbers near 10^18 overflowed silently in the release build ([[LNG-02.05]]).

**Compiling feels slow.** A precompiled header cut the template's compile from 1.4 s to 0.6 s, as long as it was built with the same flags ([[LNG-02.05]]).

**Not this article:**
- What `cin`, `cout`, `getline` and reading until the end of input do in detail: LNG-03.
- `long long`, overflow and the other types: LNG-04.
- Debug printing, `assert` and stress testing scripts: CON-03.
- How to practise, keep a log and plan review days: CON-02.
- Building the full snippet library and the routine during a contest: CON-07.
- The three input layouts, case numbers and blank lines: [[CON-01.03]].

## When you're stuck on a problem like this

Ask these in order. Stop at the first one that gives you something to do.

1. **Does the template compile with no output** in both builds? If not, fix the template first, then the solution ([[LNG-02.01]]).
2. **Does the statement have a t?** If not, did you delete `cin >> t;`? ([[LNG-02.03]])
3. **Does each test case read all of its input**, even when the answer is known early? ([[LNG-02.03]])
4. **Is every global variable reset at the start of** `solve`**?** Look at the top of the file, one global at a time ([[LNG-02.03]]).
5. **Is there a** `return` **inside the test-case loop in** `main`**?** Move the test case into `solve` ([[LNG-02.03]]).
6. **Did you test with several test cases that differ?** Every bug in questions 3 to 5 hides when the input has one test case ([[LNG-02.03]]).
7. **Is there any** `printf` **or** `scanf` **next to** `cout` **and** `cin`**?** Use one style only ([[LNG-02.02]]).
8. **Is there an** `endl` **inside a loop?** Replace it with `"\n"`, unless the problem is interactive ([[LNG-02.02]]).
9. **Is the problem interactive?** Flush after every question ([[LNG-02.02]]).
10. **Did a crash hide your output?** Lines still in the buffer are lost when the program crashes. Use `cerr` notes to find where it stops ([[LNG-02.02]]).
11. **Is a macro involved?** Look at the code after the preprocessor with `g++ -E -P file.cpp`, or replace the macro with a function or `constexpr` ([[LNG-02.06]]).
12. **Did you paste a snippet?** Read its "Needs" line again and compare it with this problem's limits ([[LNG-02.05]]).
13. **Did** `t A` **say** `ok` **while the judge says Wrong answer?** The samples are not enough. Add the smallest case, several differing test cases and the largest case ([[LNG-02.04]]).

## Cheat card

**The template.** `#include <bits/stdc++.h>` · `using namespace std;` · `using ll = long long;` · `void solve() { … }` · in `main`: `ios::sync_with_stdio(false); cin.tie(nullptr); int t = 1; cin >> t; while (t--) solve();`. Delete `cin >> t;` for a single test case. Compile it clean in both builds.

**The folder.**

| Path | Holds |
|---|---|
| `~/cp/template.cpp` | The template |
| `~/cp/bin/new`, `~/cp/bin/t` | The two scripts (on the PATH through `~/.bashrc`) |
| `~/cp/snippets/` | One tested file per snippet, with a header comment |
| `~/cp/<site>/<contest>/A.cpp` | One file per problem |
| `A-1.in`, `A-1.out`, … | Its tests, next to it |

**The routine.** `new A B C` · save the samples as `A-1.in` / `A-1.out` · write `solve` · `t A` until all `ok` · add your own tests · `t A check` · submit the tested file · keep the folder.

**Fast I/O rules.** Fast I/O line first in `main` · `"\n"`, not `endl` · never mix `printf`/`scanf` with `cout`/`cin` · flush every question in interactive problems · `cerr` for debugging notes.

**Measured here.** Compile: 0.41 s with `<iostream>`, 1.44 s with `<bits/stdc++.h>`, 0.61 s with a precompiled header. A million numbers in and out: 2.9 s plain, 0.14 s with the fast I/O line, 2.0 s with the fast I/O line and `endl`, 0.50 s with `scanf`/`printf`.

**Macros.** Use `using` for type names, `constexpr` for constants, functions for calculations, `#ifdef LOCAL` for home-only lines. Avoid `#define int long long`, `#define endl '\n'`, calculation macros and `#define N 1e5 + 5`.

**Most common bugs.** A global variable not reset between test cases. A test case that stops reading early. `cin >> t;` left in a single-test problem. `endl` in a loop. A global named `count`. A snippet used outside its "Needs".

### Practice assignment · Four tasks

The first task sets up your own files. The second is a full problem with many test cases. The third is detective work on macros. The fourth needs a snippet, the template and a careful look at the limits, all at once. Plan about an hour.

**Do the sample by hand before you run anything.** Then invent one input that could break your program. Only after that, open the extra tests.

**Run your code.** Open `learn/work/LNG-02/Practice`, write your solution in the matching file and run `node check.mjs 02` from that folder. Or use your own `new` and `t`, which is even better practice.

#### 01 · Your template, from memory

Close the article. Type the whole template into `01.cpp` from memory, with a clock running. Aim for under a minute, and repeat until you get there.

Then compile it with the release line and with the checking line of [[LNG-01.05]], adding `-Werror` to both. Neither may print anything. Run it with the input `2`. It must print nothing and end with exit code 0.

When it passes, save it as `~/cp/template.cpp`, and type the two scripts `new` and `t` from [[LNG-02.04]] into `~/cp/bin`.

<details class="spoiler">
<summary>Hint for 01</summary>

There are five parts. One include, one `using namespace`, one short name, one function, and `main`. Inside `main` there are two lines for speed and then the loop over the test cases.

</details>

<details class="spoiler">
<summary>Check 01</summary>

Compare with the template in [[LNG-02.01]]. Every difference must be one you can explain. The three most common ones: `cin >> t;` is missing, `int t;` has no starting value, or the two speed lines stand after the first read.

</details>

<details>
<summary>02 · Refunds at the till</summary>

Each test case is one day at a shop till. A positive amount is a sale and a negative amount is a refund. For each day, print the total of all amounts, and the number of the first refund, counting the amounts from 1. If the day has no refund, print −1 as the second number.

**Input** — The first line holds t (1 ≤ t ≤ 10^4). Each day has a line with n (1 ≤ n ≤ 2·10^5), then a line with n amounts, each from −10^9 to 10^9. The sum of n over all days is at most 2·10^5.

**Output** — For each day, two integers on one line.

**Sample input**

```input
3
4
50 -20 30 -5
3
10 5 5
2
-4 -6
```

**Sample output**

```output
55 2
20 -1
-10 1
```

Use the program "Daily totals" from [[LNG-02.03]] as your starting point. You need one more variable and one more `if`.

<details class="spoiler">
<summary>Hint for 02</summary>

Two variables, two questions. Where must each of them be declared so that it starts fresh every day? And what happens to the rest of the day's amounts once you have found the first refund?

</details>

<details class="spoiler">
<summary>Check 02 against 3 more cases</summary>

First, read your sample output. If you got `55 2`, `75 -1`, `65 1`, the total is declared outside `solve`. If you got `30 2`, `-5 1`, `20 -1`, you stopped reading at the first refund.

**Test 1**

```input
1
1
-1000000000
```

```output
-1000000000 1
```

**Test 2**

```input
2
3
1000000000 1000000000 1000000000
1
0
```

```output
3000000000 -1
0 -1
```

The first total does not fit in an `int`. Zero is neither a sale nor a refund.

**Test 3**

```input
3
2
7 -7
2
7 -7
1
7
```

```output
0 2
0 2
7 -1
```

</details>

</details>

<details>
<summary>03 · Macro detective</summary>

This program was meant to print 8, then 7, then 600021:

{{code: LNG-02/detective.cpp region=detective}}

1. Without running it, write down what it really prints. Show the pasted text for each line.
2. Run it and compare.
3. Rewrite it without macros, with functions and a `constexpr` constant, until it prints the three intended lines.

<details class="spoiler">
<summary>Hint for 03</summary>

Paste first, compute second. If you want to see the pasted text, ask for it with `g++ -E -P 03.cpp` and read the last lines.

</details>

<details class="spoiler">
<summary>Check 03</summary>

The macro version printed this:

{{trace: LNG-02/detective.run.md}}

| Written | Pasted | Value |
|---|---|---|
| `CUBE(1 + 1)` | `1 + 1 * 1 + 1 * 1 + 1` | 4 |
| `10 - MINUS(4, 1)` | `10 - 4 - 1` | 5 |
| `3 * LIMIT` | `3 * 2e5 + 7` | 600007 |

Your version prints 8, 7 and 600021. If your constant is written as `2e5 + 7`, check its type: `constexpr int LIMIT = 200007;` is a whole number, and the compiler will hold you to it.

</details>

</details>

<details>
<summary>04 · Buses in a time window</summary>

Bus A leaves at minutes a, 2a, 3a, and so on. Bus B leaves at minutes b, 2b, 3b, and so on. In how many of the minutes from l to r, both included, do the two buses leave together?

**Input** — The first line holds t (1 ≤ t ≤ 10^4). Each of the next t lines holds a, b, l and r (1 ≤ a, b ≤ 10^18, 1 ≤ l ≤ r ≤ 10^18).

**Output** — For each test case, one integer.

**Sample input**

```input
3
4 6 10 40
5 5 5 5
1000000000000000000 999999999999999999 1 1000000000000000000
```

**Sample output**

```output
3
1
0
```

In the first case both leave every 12 minutes. From 10 to 40 that is minutes 12, 24 and 36.

<details class="spoiler">
<summary>Hint for 04</summary>

Counting from 1 to r is the problem you already solved in [[LNG-02.05]]. How many shared minutes lie **before** l? Then look at the snippet. Which cap do you give it, and does that value satisfy its "Needs" line?

</details>

<details class="spoiler">
<summary>Check 04 against 3 more cases</summary>

The answer is the count up to r minus the count up to l − 1. With the cap r, a common multiple beyond r comes back as r + 1, and both counts are 0.

**Test 1**

```input
2
2 3 7 11
1 1 1 1000000000000000000
```

```output
0
1000000000000000000
```

**Test 2**

```input
1
3 1000000000000000000 1 1000000000000000000
```

```output
0
```

The lcm here is 3·10^18. It fits in a `long long`, but it is larger than r.

**Test 3**

```input
2
4 6 12 12
4 6 13 23
```

```output
1
0
```

A window of one minute, and a window that just misses both shared minutes. If the first one prints 0, you subtracted the count up to l instead of l − 1.

</details>

</details>

#### Where to return if you get stuck

- **01** · [[LNG-02.01|The template file]] and [[LNG-02.04|One folder per site]].
- **02** · [[LNG-02.03|The layout of main]]. Both classic bugs are measured there.
- **03** · [[LNG-02.06|Which macros to use and which to avoid]].
- **04** · [[LNG-02.05|The snippet folder]], the Blinking lights problem.
