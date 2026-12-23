## The 60-second version

**Give each function one job.** Decide what it needs, what it returns and which of the caller's values it may change. Those decisions guide the parameter types and give you a way to test the function on its own.

- Every non-`void` function must return a matching value along **every** path (`-Werror=return-type`); `void` performs actions, and prototypes let you declare helpers before defining them ([[LNG-09.01]]).
- Pass small built-ins (`int`, `long long`, `double`, `char`) by value, mutating targets by `T&`, and large read-only containers (`vector`, `string`) by `const T&` ([[LNG-09.02]]).
- Keep variables in the tightest scope: local inside `solve()` so test cases start fresh, never return a reference to a local variable, and keep `-Wshadow` on ([[LNG-09.03]]).
- Overloading shares one name across distinct parameter lists (never return type alone), resolves at compile time, and rejects ambiguous ties ([[LNG-09.04]]).
- Default arguments fill from the **rightmost** parameter only, appear once (on the prototype if split), and must not collide with a matching shorter overload ([[LNG-09.05]]).
- Build and `assert`-test pure helpers once (`isPrime`, `digitSum`, `myGcd` / `std::gcd`), using `d <= x / d` and `unsigned long long` magnitudes for negatives ([[LNG-09.06]]).

## Use this when

**You are on Ladder day 30.** Read [[LNG-09.01]] and [[LNG-09.02]], then solve tasks 01 and 02 below. Focus on clean return types, `void` printers, `T&` mutations, and `const vector<long long>&` reads.

**You are on Ladder day 31.** Read [[LNG-09.03]], [[LNG-09.04]], and [[LNG-09.05]], then solve task 03. Practise local scopes, overloading one shared meaning, and rightmost default arguments.

**You are on Ladder day 32.** Read [[LNG-09.06]], then solve task 04. Write `isPrime`, `digitSum`, and `myGcd`, test each one with `assert()`, and compose them inside `main()`.

**Test case 2 prints test case 1's answer plus test case 2's answer.** A mutable global variable was not reset inside `solve()` ([[LNG-09.03]]).

**A mutating helper or** `cin >> x` **range-for loop leaves everything unchanged.** Missing `&` turned it into a disposable local copy ([[LNG-09.02]]).

**Your program compiles slowly or hits TLE when calling a helper inside a loop.** Check whether a `vector` or `string` was passed by value instead of `const&` ([[LNG-09.02]]).

**GCC complains** `ambiguous`**,** `cannot bind non-const lvalue reference`**, or** `control reaches end of non-void function`. Check [[LNG-09.04]] / [[LNG-09.05]], [[LNG-09.02]], and [[LNG-09.01]] respectively.

**Not this article:**
- Full arrays, vectors, and frequency arrays: [[LNG-10]].
- User-defined `struct`s, pairs, and sorting comparators: `LNG-14` and `LNG-15`.
- Recursive functions and the call stack: `LNG-16`.
- Sieves and deeper number theory: `MTH-01` and `NT-02`.

## When you're stuck on a problem like this

Walk down these eight questions in order. Stop at the first one that exposes the bug.

1. **Does every branch of my non-**`void` **function hit a** `return`? Turn on `-Wall -Wextra -Werror=return-type` ([[LNG-09.01]]).
2. **Are my parameter and return types wide enough (**`long long`)? Remember `int * int` overflows *before* converting to a `long long` return type ([[LNG-09.01]]).
3. **Did I forget** `&` **on a mutating variable, or** `const&` **on a** `vector` **/** `string`? Check both helper headers and range-for loops ([[LNG-09.02]]).
4. **Is any test-case counter or vector still sitting in global scope?** Move it inside `solve()` or reset it at line 1 of `solve()` ([[LNG-09.03]]).
5. **Am I returning** `T&` **to a local variable created inside the function?** Return computed results by value ([[LNG-09.03]]).
6. **Do two overloads tie, or does a default collide with a shorter overload?** Check conversions (`int` vs `double` vs `long long`) and remove redundant short overloads ([[LNG-09.04]], [[LNG-09.05]]).
7. **Are all default arguments packed at the rightmost end, and written only once?** Put defaults on the forward declaration if split ([[LNG-09.05]]).
8. **Did I** `assert`**-test** `isPrime`**,** `digitSum`**, and** `myGcd` **on** `0`**,** `1`**,** `2`**,** `9`**,** `25`**, and large values?** Catch `x < 2`, `<` vs `<=`, and `d * d` overflow before combining them ([[LNG-09.06]]).

## Cheat card

**Picking the right parameter mode.**

| Data passed | Mode | Example |
|---|---|---|
| Small built-in, read-only | By value | `long long area(long long w, long long h)` |
| Variable the function must modify | Reference | `bool tryTransfer(long long& a, long long& b, long long amt)` |
| Large container or string, read-only | Const ref | `long long totalBalance(const vector<long long>& bal)` |
| Container the function intentionally edits | Reference | `void sortIt(vector<int>& a)` |

**Write it like this.**

| You want | You write |
|---|---|
| Forward declaration above `main()` | `int doubleIt(int x);` |
| Return early from a `void` helper | `if (bad) return;` |
| Read straight into a vector | `for (long long& x : bal) cin >> x;` |
| Safe magnitude including `LLONG_MIN` | `unsigned long long m = x < 0 ? 0ULL - (unsigned long long)x : (unsigned long long)x;` |
| Rightmost default argument | `string fmt(long long x, int w = 4, char fill = '0');` |
| Overflow-safe primality test | `for (long long d = 3; d <= x / d; d += 2)` after `x < 2`, `x == 2`, even checks |
| Iterative Euclidean GCD (any `a, b`) | `while (ub != 0) { auto r = ua % ub; ua = ub; ub = r; }` (or `std::gcd`) |
| Overflow-safe LCM | `(a / myGcd(a, b)) * b` (guard `a == 0 \|\| b == 0`) |

**Snippets:** all four helpers (`isPrime`, `digitSum`, `myGcd`, `formatScore`) are short enough to write from memory and verify with a 5-line `assert` check.

**The three most common bugs.** Leaving `&` off a mutating parameter or `for (x : a)` input loop (and leaving `const&` off a big `vector`). Leaving per-test-case sums or vectors in global scope across `solve()` calls. Forgetting `x < 2` or writing `d * d < x` inside `isPrime`.

### Practice assignment · Four problems

Each task asks for one complete C++20 program practising pure helpers and `void` printers (01), pass-by-reference mutation and `const&` reads (02), overloading with rightmost default arguments (03), and composing `isPrime`, `digitSum`, and `myGcd` (04). Plan about an hour for all four.

**Before you code each task:** write the helper signatures on paper first, decide value vs `&` vs `const&` for every parameter, and test each helper on `0`, `1`, negatives, and `10^9`+ inputs.

**Run your code locally.** Open `learn/work/LNG-09/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Boxed clamp & summary

Given `q` boxes and allowed side bounds `[lo, hi]`, clamp both sides `w` and `h` into `[lo, hi]`. If either clamped side is `<= 0`, its area is `0`; otherwise its area is `cw * ch`. Print `cw ch area` for each box.

**Input** — First line: `q`, `lo`, `hi` (`-10^9 <= lo <= hi <= 10^9`). Next `q` lines: `w h` (`-10^9 <= w, h <= 10^9`).

**Output** — `q` lines: `cw ch area`.

**Sample input**

```input
3 2 10
1 5
12 4
7 8
```

**Sample output**

```output
2 5 10
10 4 40
7 8 56
```

Clamping `[1, 5]` to `[2, 10]` gives `2 5` (area `10`); `[12, 4]` becomes `10 4` (area `40`); `[7, 8]` stays `7 8` (area `56`).

<details class="spoiler">
<summary>Hint for 01</summary>

Split into three tiny helpers: `long long clampVal(long long x, long long lo, long long hi)`, `long long boxArea(long long w, long long h)`, and `void printSummary(...)`. Keep every parameter and return type `long long` so `10^9 * 10^9` never overflows!

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Negative clamped sides give area `0`

```input
2 -5 5
-3 4
-10 -2
```

```output
-3 4 0
-5 -2 0
```

**Test 2** — `10^9 * 10^9 = 10^18` (needs `long long`)

```input
1 1 1000000000
1000000000 1000000000
```

```output
1000000000 1000000000 1000000000000000000
```

**Test 3** — Zero sides give area `0`

```input
2 0 10
0 5
5 0
```

```output
0 5 0
5 0 0
```

**Test 4** — Equal bounds `lo == hi == 3`

```input
1 3 3
1 9
```

```output
3 3 9
```

</details>

<details class="spoiler">
<summary>02 · Bank transfer & stats (open when ready)</summary>

Given `n` accounts (`0`-indexed) and `q` transfer queries `(u, v, amt)`, process each query in order: if `u != v` and `0 <= amt <= bal[u]`, move `amt` from `bal[u]` to `bal[v]`. Print the accepted transfer count, total balance, and maximum balance.

**Input** — First line: `n` (`1 <= n <= 10^5`) and `q` (`0 <= q <= 10^5`). Second line: `n` starting balances (`0 <= bal[i] <= 10^9`). Next `q` lines: `u v amt` (`-10 <= amt <= 10^9`).

**Output** — One line: `accepted total maxBalance`.

**Sample input**

```input
3 3
100 40 10
0 1 30
1 2 80
2 0 10
```

**Sample output**

```output
2 150 80
```

Query 1 (`0->1, 30`) succeeds: `[70, 70, 10]`. Query 2 (`1->2, 80`) fails (`80 > 70`). Query 3 (`2->0, 10`) succeeds: `[80, 70, 0]`. Total `150`, max `80`, accepted `2`.

<details class="spoiler">
<summary>Hint for 02</summary>

Write `bool tryTransfer(long long& from, long long& to, long long amt)` (pass by `&` to mutate), and `totalBalance` / `maxBalance` taking `const vector<long long>& bal` (zero copy, read-only). Read input using `for (long long& x : bal) cin >> x;`, and guard `u != v`!

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — `q = 0` (zero transfers)

```input
1 0
500
```

```output
0 500 500
```

**Test 2** — Self-transfer `u == v` and negative `amt`

```input
2 2
100 50
0 0 50
0 1 -5
```

```output
0 150 100
```

**Test 3** — Large `10^9` balances (`long long` total)

```input
3 2
1000000000 0 1000000000
0 1 500000000
2 1 1000000000
```

```output
2 2000000000 1500000000
```

**Test 4** — Exact drain leaving `0`

```input
2 2
50 50
0 1 50
0 1 1
```

```output
1 100 100
```

</details>

</details>

<details class="spoiler">
<summary>03 · Score formatter (open when ready)</summary>

Format integer scores using one overloaded name `formatScore` with rightmost defaults `width = 4` and `fill = '0'`.
- Mode `1 x`: call `formatScore(x)`.
- Mode `2 x w`: call `formatScore(x, w)`.
- Mode `3 x w ch`: call `formatScore(x, w, ch)`.
- Mode `4 label x w ch`: call `formatScore(label, x, w, ch)`, which returns `label + ":" + formatScore(x, w, ch)`.

Put padding **after** any leading `'-'` sign, and include `'-'` in the total width.

**Input** — First line: `q`, then `q` queries of mode `1..4`.

**Output** — `q` formatted strings, one per line.

**Sample input**

```input
4
1 7
2 42 6
3 -7 5 .
4 P1 12 5 _
```

**Sample output**

```output
0007
000042
-...7
P1:___12
```

<details class="spoiler">
<summary>Hint for 03</summary>

Define two overloads: `string formatScore(long long x, int width = 4, char fill = '0')` and `string formatScore(const string& label, long long x, int width = 4, char fill = '0')`. Convert negatives via `unsigned long long` so `LLONG_MIN` works safely!

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — `0`, `-7`, and value wider than `width`

```input
3
1 0
1 -7
2 12345 3
```

```output
0000
-007
12345
```

**Test 2** — `LLONG_MIN` and labelled `0`

```input
2
3 -9223372036854775808 22 .
4 Z 0 4 *
```

```output
-..9223372036854775808
Z:***0
```

**Test 3** — Negative padding and short width

```input
2
2 -5 5
3 99 2 #
```

```output
-0005
99
```

**Test 4** — Label with default-matching `0` fill

```input
2
4 MAX 7 4 0
1 1000
```

```output
MAX:0007
1000
```

</details>

</details>

<details class="spoiler">
<summary>04 · Prime-digit GCD filter (open when ready)</summary>

Given `q` non-negative integers `x` and a target `t`, count how many `x` satisfy **both**:
1. `digitSum(x)` is prime, and
2. `gcd(x, t) == 1`.

Print the count and the largest matching `x` (or `-1` if none match).

**Input** — First line: `q` and `t` (`0 <= t <= 10^12`). Second line: `q` integers `x` (`0 <= x <= 10^12`).

**Output** — One line: `count maxMatching`.

**Sample input**

```input
5 12
1 11 14 29 35
```

**Sample output**

```output
2 29
```

For `t = 12`: `1` (`ds=1`, not prime), `11` (`ds=2` prime, `gcd(11, 12)=1` **match**), `14` (`ds=5`, `gcd=2` no), `29` (`ds=11` prime, `gcd=1` **match**), `35` (`ds=8` not prime). Count `2`, max `29`.

<details class="spoiler">
<summary>Hint for 04</summary>

Compose the three helpers from [[LNG-09.06]]: `isPrime(long long)`, `digitSum(long long)`, and `myGcd(long long, long long)` (or `std::gcd`). Notice `gcd(0, 1) == 1` though `digitSum(0) = 0` is not prime, and `gcd(1, 0) == 1` though `digitSum(1) = 1` is not prime!

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — No matches (`0 -1`)

```input
4 10
10 20 27 40
```

```output
0 -1
```

**Test 2** — `t = 0` (`gcd(x, 0) == x`, so only `x == 1` has gcd 1, and `ds(1) = 1` is not prime!)

```input
4 0
1 2 11 100
```

```output
0 -1
```

**Test 3** — Large `10^12`-scale prime `999999999989`

```input
4 6
0 19 25 999999999989
```

```output
2 999999999989
```

**Test 4** — `t = 1` (every `x` is coprime with `1`)

```input
3 1
19 100 1000000000000
```

```output
0 -1
```

</details>

</details>

### Where to return if you get stuck

- **Problem 01** (pure helpers, `void` printer, `long long` return): [[LNG-09.01]].
- **Problem 02** (`&` mutation vs `const&` reads, aliasing guard `u != v`): [[LNG-09.02]].
- **Problem 03** (overloading & rightmost defaults): [[LNG-09.04]] and [[LNG-09.05]].
- **Problem 04** (`isPrime`, `digitSum`, `myGcd` & `assert` checks): [[LNG-09.06]].
- **Test case 2 leaking state:** [[LNG-09.03]].
