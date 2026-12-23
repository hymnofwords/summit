---
id: LNG-19.06
title: "constexpr"
level: L3
hard: false
prereqs: [LNG-19.05]
cues: ["constexpr", "consteval", "constinit", "static_assert", "compile-time table", "constexpr function", "constexpr lambda", "const versus constexpr", "precompute a table at compile time", "constexpr sieve", "compile-time factorial", "constant expression", "array size from a constexpr", "constexpr leap year", "calendar table"]
---

> [!story] The timetable that was printed in advance
> A small bus company has two ways to tell passengers when the bus reaches the market. In the first, the driver does the sums at every stop: "I left at 8:00, each leg takes 7 minutes, I am at stop 9, so it is …". He does this on every trip, every day. In the second, someone does the sums **once**, before the buses ever leave the depot, and prints the answers on a card in the window. The driver reads the card.
>
> The answers are the same. The first way costs the driver a little work on every run. The second costs nothing on the road, and if the person printing the card makes a mistake, it is caught at the depot, before anyone is waiting at a stop.

`constexpr` is the second way. It tells the compiler: "this value, or this function's result, can be worked out **before the program runs**". The compiler does the sums while it compiles and writes the answer into the program. A table of squares, a prime sieve, a calendar of year starts: the program starts with them already filled. With `static_assert` the compiler can also check your claims about those values, so a wrong table fails to build instead of giving a wrong answer on the judge.

### The picture: a printed timetable

> [!picture] A printed timetable
> The depot prints the timetable. The driver reads it at the stops.
>
> | At the bus company | In C++ |
> |---|---|
> | the depot, before any bus leaves | compile time |
> | the road, with passengers | run time |
> | working out a time at a stop | an ordinary function call at run time |
> | the printed card in the window | a `constexpr` table, stored in the program |
> | reading a time from the card | `table[i]`: one array lookup |
> | the person checking the card against a known fact ("the 9:00 bus must reach the market by 9:42") | `static_assert` |
> | a timetable that needs today's traffic report | a value that depends on input: it cannot be `constexpr` |

![Top row: ordinary code redoes the sums on every run. Bottom row: the compiler builds the table, and the program reads one table entry. A static assert checks the table before you ever run it.](img/timetable.svg)

### The idea in plain words

There are four related words.

- `const` means "this variable is not changed after it is set". The value may still come from run time: `const int n = readInput();` is legal.
- `constexpr` means "this is known at compile time". A `constexpr` variable must be initialised from a **constant expression**: numbers, other `constexpr` values, and calls to `constexpr` functions. A `constexpr` **function** may be run by the compiler when all its arguments are constants. It may also be called at run time, with ordinary values, as a normal function.
- `consteval` (C++20) means "this function must be run at compile time". Any call that cannot be is an error.
- `constinit` (C++20) means "this global is set up before `main` starts, from a constant". It stays modifiable.

A `constexpr` function is allowed to have loops, local variables, `if`, and calls to other `constexpr` functions. It may not read input, print, or change variables outside itself. The language calls such a function **pure**: the answer depends only on the arguments [[book:TOUR:OEBPS/xhtml/ch01.xhtml|(Tour of C++, §1.6)]].

### A tiny example by hand

A program built these values while compiling and printed them.

{{trace: LNG-19/constexpr.trace.md}}

The squares row and the sieve row came straight out of tables that the compiler filled in. The factorial row shows the one thing to watch for: `20!` is 2432902008176640000, which fits in a `long long` (the limit is about 9.2·10^18), but `21!` would not. If a `constexpr` computation overflows, the compiler rejects the program instead of letting it wrap, which is a feature: the mistake appears at build time.

### The precise version

**A constexpr function.**

{{code: LNG-19/snippets.cpp region=ce-function}}

The two `static_assert` lines are checked while compiling: `factorial(10)` is 3628800 and `factorial(20)` is 2432902008176640000. If either were wrong, the program would not build.

**A table built at compile time.** The easiest way to fill an array is an immediately called `constexpr` lambda: a lambda with `[] { ... }()` and a `constexpr` variable in front.

{{code: LNG-19/snippets.cpp region=ce-table}}

Inside the lambda there is an ordinary loop that fills a local `array`. The lambda returns the array and the compiler stores it as constant data. At run time `squares[31]` is one memory read.

**A sieve at compile time.** The same pattern builds a prime table.

{{code: LNG-19/snippets.cpp region=ce-sieve}}

`isPrimeTable` marks each number below 1000 as prime or not, and `countPrimes()` counts them. `static_assert(countPrimes() == 168)` checks the known fact that there are 168 primes below 1000. If the sieve had a bug, the build would fail with that line.

**const against constexpr.**

{{code: LNG-19/snippets.cpp region=ce-const-vs-constexpr}}

`knownNow` is a constant expression, so it may be an array size. `fromInput` is a `const` but its value is computed by a call that the compiler does not have to treat as a constant, so using it as an array size would depend on the compiler. A `constexpr` variable is the safe choice for sizes and `static_assert`.

**consteval and constinit.**

{{code: LNG-19/snippets.cpp region=ce-consteval}}

`cube(5)` is forced to be computed at compile time, and `cubed` is a global set to 125 before `main` starts.

**Limits of the compile-time machine.** The compiler's evaluator is slower than compiled code, and it has a cap on the number of steps (GCC's default is about 33 million "operations" per constant expression, and a message tells you if you hit it). Tables of a few thousand to a few hundred thousand entries are fine. A table of 10^7 entries is a bad idea: it takes a long time to compile and makes the program file larger. Also, the size of `array` must be known at compile time, so you cannot build a table whose length depends on the input.

### Why it works

A `constexpr` variable requires an initialiser that can be evaluated as a constant expression. A signed overflow on the evaluated path prevents compilation. For example, a table entry computed as `100000 * 100000` overflows a 32-bit `int` before assignment to a wider type. Start with `100000LL` to widen the multiplication. This check covers the path used to construct the table. Other calls to the same function may follow different paths at run time.

For a `constexpr` function called with run-time values, the compiler produces ordinary machine code, as for any other function. The same code is used both ways, so you test one version.

**Check on the tiny example.** The `squares` table is made by running a loop 12 times (or 32, in the snippet) inside the compiler. The program file contains the numbers 0, 1, 4, 9, … as plain data. At run time nothing is computed, and a lookup is an array read.

### What it costs

| Question | Answer |
|---|---|
| Run-time cost of reading `table[i]` | one memory read |
| Run-time cost of building it | zero: it is already in the program |
| Compile-time cost | the interpreter runs the loop: roughly like running it, but 10–100 times slower |
| Size in the program | the whole table, as data |
| Typical safe size | up to about 10^5 or 10^6 entries |

Compare with building the same table at the start of `main`: that costs a loop at run time, which for a sieve below 10^7 is about 30–50 milliseconds. A table below 1000 is so cheap either way that `constexpr` is chosen for its **checking**, not its speed.

### Example problem E1: the calendar

> **Problem.** You get q dates in the Gregorian calendar, each between 1 January 1900 and 31 December 2100. For each, print the day of the week (`Mon`, `Tue`, …) and the number of the day within its year (1 January is day 1).
>
> 1 January 1900 was a Monday. A year is a leap year if it is divisible by 4, except years divisible by 100 that are not divisible by 400. Limits: q up to 10^5.

**Plan.**
1. Write `isLeap(y)` and `daysIn(y, m)` as `constexpr` functions.
2. Build, at compile time, a table `yearStart[i]` = number of days from 1 January 1900 to 1 January of year 1900 + i. One entry per year, 202 entries.
3. For a date, the number of days since 1 January 1900 is `yearStart[y − 1900] + dayOfYear − 1`. The weekday is that number modulo 7, with 0 meaning Monday.
4. Add `static_assert` lines for facts you know: 1900 is not a leap year, 1904 is, 2000 is, and 1 January 1900 is a Monday.

{{code: LNG-19/weekday.teach.cpp region=solve}}

Each query is now O(12): the months are added up, and the year part is one table lookup. The `static_assert` lines are the safety net: the three facts `yearStart[1] == 365` (1900 had 365 days), `yearStart[4] == 4·365` and `yearStart[5] == 4·365 + 366` (1904 had 366 days) check the table and the leap rule at compile time.

The program was checked against a brute-force program that adds the lengths of all years since 1900 for every date, on 1,000 random small inputs and 5 hand-made inputs. The random inputs mix arbitrary dates, the extreme years 1900 and 2100, leap years, and the days around 28 and 29 February. The hand-made inputs cover the first and the last allowed day, 28 February and 1 March 1900 (a non-leap century), 29 February 2000 (a leap century), 31 December of 1900 and 2000, and 29 February 2024 with 1 March 2100.

**Cost.** O(1) per query after the compile-time table; O(q · 12) in all.

**Contest version.** No table: a loop over the years before the one asked, with a leap-year lambda. It is slower per query (about 200 steps), but 10^5 · 200 = 2·10^7 steps is fine.

{{code: LNG-19/weekday.contest.cpp region=snippet}}

It passed the same tests. The table version is a good example of what `constexpr` offers; the loop version is the one you would write in a hurry, and it is fast enough here.

### When to reach for it in a contest

Three situations call for `constexpr`. The first is a small table that never changes: powers of ten, factorials up to 20, the days of each month, the eight neighbour offsets of a grid cell. The second is a number that several arrays depend on, such as `MAXN`, where a mistake in one copy of the number is a classic bug. The third is a check that you want the compiler to repeat on every build, so that an edit to the table cannot slip through unnoticed.

Do not reach for it when the table depends on the input, when it is very large, or when the same work takes ten lines at the start of `main`. Contest time is short, and a plain loop that you can read at once is better than a clever compile-time trick that fails with a long message.

### Where the picture breaks

- **A printed card cannot change.** A `constexpr` value cannot depend on the input. If the table depends on n, build it at run time.
- **Printing is cheap for the company.** The compiler's interpreter is slow and has a step limit. A very large table is not "free": it moves the cost into compilation.
- **The driver cannot print a new card.** A `constexpr` function can be called at run time too, and then it is an ordinary function. The picture makes the two roles look separate; in C++ they share one definition.
- **A card with a wrong time is caught by the printer.** Only if you wrote the check. `static_assert` is the person checking, and you must give them the facts.

### Mistakes and misconceptions

> [!watch] Thinking const means compile time
> `const int n = readInt();` cannot supply a compile-time bound because the input arrives at run time. In contrast, `const int n = 8;` can be an array bound. Write `constexpr int n = 8;` to make the compiler enforce that requirement at the declaration.

> [!watch] A constexpr table that depends on input
> A table whose size or content depends on `n` cannot be `constexpr`. Build it with a loop at run time.

> [!watch] Overflow in a constant expression
> `constexpr int big = 100000 * 100000;` does not compile: signed overflow is not a constant expression. Use `100000LL * 100000`.

> [!watch] A table so big the compiler gives up
> A `constexpr` sieve of 10^7 entries may hit the step limit or make the compile very slow. Keep compile-time tables small, or build large ones at run time.

> [!watch] Using a non-constexpr function in a constant expression
> A call to `strlen` of a variable, or to a function not marked `constexpr`, is not allowed in a constant expression. Mark your helper `constexpr` too.

> [!watch] Forgetting that constexpr functions run at run time as well
> `constexpr int f(int x)` called with a variable is a normal function. It is not computed in advance. To force compile time, assign the result to a `constexpr` variable, or use `consteval`.

> [!watch] Expecting `static_assert` to test the input
> `cin >> n; static_assert(n < 100);` does not compile, because `n` is known only while running. `static_assert` checks things such as `sizeof(int) == 4`. For the input use `assert(n < 100)`.

### Check yourself

**1. Predict the compiler's answer.**
`constexpr int f(int n) { return n * n; } static_assert(f(5) == 25);` Does this compile?

<details class="answer">
<summary>Show answer</summary>

Yes. `f(5)` is a constant expression, the compiler evaluates it to 25, and the `static_assert` holds.

</details>

**2. Find the bug.**
`int n; cin >> n; constexpr int sz = n * 2; int a[sz];`

<details class="answer">
<summary>Show answer</summary>

`n` is read at run time, so `n * 2` is not a constant expression and `constexpr` rejects it. Use `vector<int> a(2 * n);` or a fixed upper bound as `constexpr int MAXN = 200000;`.

</details>

**3. const or constexpr?**
You need an array size of 10^5 + 5. Which declaration is the safest?

<details class="answer">
<summary>Show answer</summary>

`constexpr int N = 100005;`. It is a true constant expression and may be used as an array bound, in `static_assert`, and in templates.

</details>

**4. What does this build?**
`constexpr auto t = [] { array<int, 5> a{}; for (int i = 0; i < 5; ++i) a[i] = 2 * i + 1; return a; }();` Write the contents of `t`.

<details class="answer">
<summary>Show answer</summary>

`{1, 3, 5, 7, 9}`: the first five odd numbers. The lambda is run once by the compiler and the array is stored as constant data.

</details>

**5. Cost.**
You need the primes below 10^7. Compare a `constexpr` sieve with one built at the start of `main`.

<details class="answer">
<summary>Show answer</summary>

The run-time sieve takes tens of milliseconds, and it is checked by testing. The `constexpr` version moves that work to compile time, where the interpreter is much slower and may hit its step limit; it also adds 10^7 entries to the program file. Build such a big sieve at run time.

</details>

**6. Why static_assert?**
Give one reason to add `static_assert(countPrimes() == 168)` after a `constexpr` sieve.

<details class="answer">
<summary>Show answer</summary>

It checks the sieve against a known fact at build time. If the sieve is wrong, the program does not compile, so a wrong table never reaches the judge.

</details>

### Variants and extensions

- `constexpr` **with** `std::array`. `array` works at compile time, `vector` mostly does not (C++20 allows `constexpr` vectors only if they are freed within the same evaluation).
- `if constexpr`. Chooses a branch by a compile-time condition: [[LNG-19.05]].
- **A table of factorials and inverse factorials.** A `constexpr` table of `n!` for n up to 20, or of powers of 10 up to 10^18, saves writing them by hand.
- `std::is_constant_evaluated()`. Tells a function whether it is being run by the compiler.
- `constinit` **for globals.** Guarantees the global has no start-up cost.

### What to practise next

- **Drill 1:** write a `constexpr` table of powers of ten up to 10^18, with a `static_assert` that the last entry is 1000000000000000000.
- **Drill 2:** write `constexpr bool isPrime(int n)` and use `static_assert` to confirm that 97 is prime and 91 is not.
- **Drill 3:** write a `constexpr` Fibonacci table up to the largest term that fits in a `long long` and check its length with `static_assert`.

### Quick recap

- `const` means unchanged. `constexpr` means known at compile time. `consteval` forces compile time.
- A `constexpr` function may also be called at run time, as a normal function.
- Build small lookup tables with a `constexpr` lambda: `constexpr auto t = [] { ...; return arr; }();`.
- `static_assert` checks facts at build time. Use it on every table you build.
- A constant expression cannot read run-time input or evaluate signed integer overflow. Unsigned modular arithmetic is defined and can be evaluated at compile time.
- Keep compile-time tables small. Large ones belong in `main`.
