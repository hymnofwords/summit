## The 60-second version

**When several conditions match, which one should win?** Put that case first in an `if / else if` chain. Test each boundary with a value below it, one on it and one above it.

- An `if / else if / else` chain runs the **first** branch whose condition is true and skips the rest. If one rule is an exception to another, test the exception first. Use braces to show exactly which lines belong to each branch ([[LNG-06.01]]).
- Nest a follow-up question inside the branch where it matters. Before combining two tests with `&&`, check which `if` owns each `else`. A guard clause can handle a special case and return early ([[LNG-06.02]]).
- `switch (x)` jumps straight to a matching integer or `char` constant label inside **one** shared block. Without `break;`, execution falls right into the next `case` (`-Wimplicit-fallthrough`); wrap any `case` that declares a variable in `{ ... }` ([[LNG-06.03]]).
- `cond ? a : b` chooses a **value** inside an expression, whereas `if / else` chooses **actions**. C++ converts `a` and `b` to one common type at compile time before choosing, and almost every operator binds tighter than `? :`, so wrap `(cond ? a : b)` in brackets ([[LNG-06.04]]).
- Turn messy word statements into cases on paper first: mark every cut point on a number line, draw the grid of axes, check that the cases are **complete** and **exclusive**, and separate independent rules into sequential `if`s ([[LNG-06.05]]).
- Sample inputs test format, not boundaries. Write a small test table from the statement **before** running: one input per branch, the border triple `(L - 1, L, L + 1)` at every cut point, and overlap inputs ([[LNG-06.06]]).
- Before submitting, test the four edge-case cards from the Constraints line: **zero**, **smallest size (**`n = 1`**)**, **ties (**`all equal` **and** `two equal` **in every order)**, and **maximum allowed inputs** where intermediate sums or products overflow ([[LNG-06.07]]).

## Use this when

**You are on Ladder day 16.** Read sections [[LNG-06.01]], [[LNG-06.02]] and [[LNG-06.06]], then solve tasks 01 and 02 below. Focus on ordering `else if` limits, bracing nested `if`s, and testing border triples `(L - 1, L, L + 1)` before submitting.

**You are on Ladder day 17.** Read sections [[LNG-06.03]], [[LNG-06.04]] and [[LNG-06.05]], then solve task 03. Draw the cut points and case table on paper before writing a single `if`, `switch` or `? :`.

**You are on Ladder day 18.** Read section [[LNG-06.07]] alongside [[LNG-06.06]], then solve task 04. Practise turning every Constraints line into the four edge-case cards (`0`, `n = 1`, ties, maximum values).

**Your program passes the samples and fails hidden test 2.** Check your cut points on `(L - 1, L, L + 1)` first ([[LNG-06.06]]), then try partial ties like `4 4 9` and `0` ([[LNG-06.07]]).

**One input prints two answers, or always prints the first branch's answer.** Either separate `if`s were used instead of `else if`, or a wide condition (`w <= 30000`) sits above a narrower one (`w <= 2000`): [[LNG-06.01]].

**An** `else` **runs when the outer** `if` **was supposed to be true (or false).** Check for a missing pair of outer braces (`-Wdangling-else`), or an `if` flattened into `&&` when `else` belonged only to the inner check: [[LNG-06.02]].

**Every input to a** `switch` **prints the bottom answer, or** `g++` **says** `crosses initialization`**.** A `break;` is missing, or a variable inside a `case` needs `{ ... }` around that case: [[LNG-06.03]].

**A ternary prints a huge** `1844674407370955...` **number, refuses to compile inside** `cout <<`**, or ignores** `+` **beside it.** Cast `.size()` to `(int)`, and put brackets around `(cond ? a : b)`: [[LNG-06.04]].

**Large inputs print negative numbers even though you used** `long long`**.** An intermediate sum (`a + b`) or product (`a * b`) overflowed before a later division or comparison: [[LNG-06.01]], [[LNG-06.07]], and [[LNG-04.03]].

**Not this article:**
- How comparison operators (`<`, `<=`, `==`) and logical operators (`&&`, `||`, `!`, short-circuit) work inside a condition: [[LNG-05.06]] and [[LNG-05.07]].
- Repeating a check many times (`for`, `while`, `do`, `break` and `continue` in loops): [[LNG-07]].
- Preprocessor conditionals (`#ifdef LOCAL`): [[LNG-02.06]].
- Automated random stress testing (`gen.cpp` + `brute.cpp`): the debugging and stress-testing articles (CON-03 and CON-08).

## When you're stuck on a problem like this

Walk down these eight questions in order. Stop at the first one that exposes a gap.

1. **Have I drawn every cut point on a number line?** Write each threshold down and circle which side owns the exact boundary (`<` vs `<=`): [[LNG-06.05]].
2. **Are these rules mutually exclusive, or independent?** "Exactly one tier" means `else if`. "Base fee, plus an optional surcharge" means two separate `if`s: [[LNG-06.01]] and [[LNG-06.05]].
3. **If two rules overlap, which one wins?** Put the winning (narrowest or cheapest) rule first, or combine independent rules with `min` / `max`: [[LNG-06.01]] and [[LNG-06.06]].
4. **What lands in my final** `else` **or** `default:`**?** Count all valid cases first. Make sure a forgotten case (like a tie `a == b` or `0`) is not hiding inside `else`: [[LNG-06.05]].
5. **Did every branch run on at least one test of my own?** Check with a 10-row paper test table — or `gcov` when hunting an unreached line: [[LNG-06.06]].
6. **Did I test** `L - 1`**,** `L` **and** `L + 1` **at every cut point, with expected answers computed from the statement?** Never compute expected test answers by tracing your own code: [[LNG-06.06]].
7. **Did I try** `0`**,** `n = 1`**, and partial ties (**`4 4 9`**,** `4 9 4`**,** `9 4 4`**)?** Permute partial ties so a buggy `else` cannot hold the right value by coincidence: [[LNG-06.07]].
8. **What happens at the maximum input on the Constraints line?** Plug the upper bound (`10^9`, `9 * 10^18`) into every intermediate `a + b`, `a * b`, and `hi - lo`: [[LNG-06.07]].

## Cheat card

**Picking the right construct.**

| Situation | Best tool | Key rule |
|---|---|---|
| Ranges or multi-variable rules, 1 winner | `if / else if / else` | Narrowest or highest-priority branch first ([[LNG-06.01]]) |
| Follow-up question inside one branch only | Nested `if` with `{ }` | Brace outer `if`s to prevent dangling `else` ([[LNG-06.02]]) |
| Bad / trivial cases before one main calculation | Guard clause + `return` | In `t`-case problems, `return;` from `solve()`, not `main` ([[LNG-06.02]]) |
| One integer or `char` vs 3+ fixed constants | `switch` | End cases with `break;`; brace cases that declare variables ([[LNG-06.03]]) |
| Choosing one value inside an expression | `(cond ? a : b)` | Wrap in `( )`; make both sides share a safe signed/common type ([[LNG-06.04]]) |
| Independent adjustments (base fee + add-on) | Sequential separate `if`s | Test combinations, up to $2^k$ paths ([[LNG-06.05]], [[LNG-06.06]]) |

**Write it like this.**

| You want | You write |
|---|---|
| Odd test that works for negatives too | `n % 2 != 0` (never `n % 2 == 1`) |
| Variable scoped only to one `if / else` | `if (int r = w % 1000; r != 0) { ... }` |
| Pack a date `(y, m, d)` for one comparison | `int k = y * 10000 + m * 100 + d;` |
| Stacked `switch` labels sharing one body | `case 4: case 6: case 9: case 11: days = 30; break;` |
| Intentional fall-through without `-Wextra` warning | `[[fallthrough]];` |
| Safe ternary next to `.size()` | `(missing ? -1 : (int)v.size())` |
| `max` on `int` and `long long` | `max<long long>(a, b)` |
| Singular/plural for `0, 1, 2+` | `(n == 0 ? "no" : to_string(n)) << " item" << (n == 1 ? "" : "s")` |
| Cyclic 3-way game (`0` draw, `1` win, `2` loss) | `int d = (x - y + 3) % 3;` |
| Middle (median) of three `long long` values | `max(min(a, b), min(max(a, b), c))` |
| $\lfloor (a + b) / 2 \rfloor$ for $0 \le a, b \le 9 \cdot 10^{18}$ | `min(a, b) + (max(a, b) - min(a, b)) / 2` |
| Coverage report on local tests | `g++ -std=c++20 -O0 --coverage a.cpp -o a.exe` then `gcov a-a.cpp` |

**Snippets:** these idioms are short enough to write from memory rather than store as separate library files.

**The three most common bugs.** Putting a wide `else if` condition above a narrower one (or `<` where `<=` belongs at a cut point). Leaving `break;` out of a `switch` (or omitting `{ }` on a nested outer `if`). Overflowing `(a + b) / 2` or missing ties (`4 4 9`) because only small distinct samples were tested.

### Practice assignment · Four problems

Each task asks for one complete, short C++20 program using only what you have learned up to `LNG-06` (no loops or arrays needed). Together they test ordered chains and border triples (01), `switch` with nested tie-breakers (02), turning a multi-rule word statement into independent steps with ternary output formatting (03), and overflow-safe edge cases at zero, ties and $9 \cdot 10^{18}$ (04). Plan about an hour for all four.

**Before you code each task:** mark its cut points on paper, check whether its rules are mutually exclusive or sequential, and write down two boundary tests of your own.

**Run your code locally.** Open `learn/work/LNG-06/Practice`, write your solution inside `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Library fine

A library lends a book for `allowed` days, and the borrower returns it after `held` days. Let `late = held - allowed` be the number of overdue days:
- If `late <= 0`, print `ON TIME`.
- For `1` to `7` late days, the fine is `20` cents per late day (no notice fee).
- For `8` to `30` late days, the library adds a one-off `200`-cent first-notice fee on top of the daily fine (`20` cents for each of the first 7 days, plus `50` cents for each late day after day 7).
- For `31` to `90` late days, the library adds a second `300`-cent notice fee (`500` cents in notices altogether) on top of the daily fine (`20` cents for days 1–7, `50` cents for days 8–30, plus `100` cents for each late day after day 30).
- Above `90` late days, the book is billed as lost: print `LOST BOOK`.

**Input** — One line with two integers `allowed` ($1 \le \text{allowed} \le 365$) and `held` ($0 \le \text{held} \le 10^9$).

**Output** — One line: the total fine in cents, `ON TIME`, or `LOST BOOK`.

**Sample input**

```input
14 24
```

**Sample output**

```output
490
```

The book is $24 - 14 = 10$ days late. That enters the 8-to-30 tier: `200` cents for the first notice, `140` cents for days 1–7 ($7 \times 20$), and `150` cents for days 8–10 ($3 \times 50$), totalling `490` cents.

<details class="spoiler">
<summary>Hint for 01</summary>

Compute `long long late = held - allowed;` first. Check the five ranges in ascending order (`<= 0`, `<= 7`, `<= 30`, `<= 90`, `else`). At day 7 the daily fine so far is $7 \times 20 = 140$; at day 30 the daily fine so far is $140 + 23 \times 50 = 1290$ (plus `200` or `500` in notice fees).

</details>

<details class="spoiler">
<summary>Check 01 against 9 more cases</summary>

Because the notice fees jump at days 8 (`+200`) and 31 (`+300`), `<` instead of `<=` fails immediately right on `late = 0`, `7`, `30` and `90`.

**Test 1**

```input
14 14
```

```output
ON TIME
```

Returned right on the due day (`late = 0`): `ON TIME`, not `0`.

**Test 2**

```input
14 0
```

```output
ON TIME
```

Returned on the day of borrowing (`held = 0`, `late = -14`): `ON TIME`.

**Test 3**

```input
10 17
```

```output
140
```

Exactly 7 days late: no notice fee yet ($7 \times 20 = 140$).

**Test 4**

```input
10 18
```

```output
390
```

8 days late: first notice (`200`) + `140` + `50` = `390`.

**Test 5**

```input
10 40
```

```output
1490
```

Exactly 30 days late: `200` + `140` + $23 \times 50$ = `1490`.

**Test 6**

```input
10 41
```

```output
1890
```

31 days late: second notice kicks in (`500` + `1290` + `100` = `1890`).

**Test 7**

```input
10 100
```

```output
7790
```

Exactly 90 days late: `500` + `1290` + $60 \times 100$ = `7790` (still a fine, not `LOST BOOK`).

**Test 8**

```input
10 101
```

```output
LOST BOOK
```

91 days late: crosses the cutoff into `LOST BOOK`.

**Test 9**

```input
365 1000000000
```

```output
LOST BOOK
```

Maximum `held = 10^9`: caught cleanly by `LOST BOOK`.

</details>

<details>
<summary>02 · Station router</summary>

A railway control board assigns an arriving train to a track from four values: a single-letter service `code`, the number of carriages `cars`, a flag `delayed` (`1` if late, `0` if on time), and a flag `peak` (`1` during rush hour, `0` otherwise). Uppercase and lowercase service letters mean the same service:
- **Freight (**`F` **or** `f`**):** `SIDING` if `cars > 12`, otherwise `PLATFORM 6`.
- **Night sleeper (**`N` **or** `n`**):** `PLATFORM 1` if `cars > 10`, otherwise `PLATFORM 2`.
- **Express (**`E` **or** `e`**):** during rush hour (`peak == 1`), delayed trains (`delayed == 1`) go to `PLATFORM 4` and on-time trains go to `PLATFORM 3`. Outside rush hour (`peak == 0`), all express trains go to `PLATFORM 3` (even if delayed).
- **Local (**`L` **or** `l`**):** trains with `cars > 8` go to `PLATFORM 4` during rush hour (`peak == 1`) and `PLATFORM 5` outside rush hour. Trains with `cars <= 8` always go to `PLATFORM 5`.
- **Any other character:** print `UNKNOWN SERVICE`.

**Input** — One line with `code` (a non-whitespace ASCII character), `cars` ($1 \le \text{cars} \le 20$), `delayed` (`0` or `1`), and `peak` (`0` or `1`).

**Output** — One line: the assigned track name, or `UNKNOWN SERVICE`.

**Sample input**

```input
E 6 1 1
```

**Sample output**

```output
PLATFORM 4
```

`'E'` is an express service arriving during rush hour (`peak = 1`) while late (`delayed = 1`), so it is routed to `PLATFORM 4`.

<details class="spoiler">
<summary>Hint for 02</summary>

Use `switch (code)` with stacked uppercase and lowercase labels (`case 'E': case 'e':`), end every branch with `break;`, and put `UNKNOWN SERVICE` in `default:`. Inside express and local, check `peak == 1` carefully before routing to `PLATFORM 4`.

</details>

<details class="spoiler">
<summary>Check 02 against 10 more cases</summary>

Watch two places: forgetting `break;` lets `'E'` fall into `'L'`, and testing `delayed == 1` without `peak == 1` misroutes off-peak delayed express trains.

**Test 1**

```input
e 6 1 0
```

```output
PLATFORM 3
```

Lowercase `'e'`, delayed outside rush hour: still `PLATFORM 3`.

**Test 2**

```input
E 6 0 1
```

```output
PLATFORM 3
```

On-time express during rush hour: `PLATFORM 3`.

**Test 3**

```input
L 8 0 1
```

```output
PLATFORM 5
```

Local with `cars = 8` at rush hour: `8` is not `> 8`, so `PLATFORM 5`.

**Test 4**

```input
l 9 0 1
```

```output
PLATFORM 4
```

Lowercase `'l'` with `cars = 9` at rush hour: `PLATFORM 4`.

**Test 5**

```input
L 9 1 0
```

```output
PLATFORM 5
```

Local with `cars = 9` outside rush hour: `PLATFORM 5`.

**Test 6**

```input
n 10 1 1
```

```output
PLATFORM 2
```

Lowercase `'n'` with `cars = 10`: boundary `<= 10` gives `PLATFORM 2`.

**Test 7**

```input
N 11 0 0
```

```output
PLATFORM 1
```

Night train with `cars = 11`: `PLATFORM 1`.

**Test 8**

```input
f 12 0 1
```

```output
PLATFORM 6
```

Lowercase `'f'` with `cars = 12`: boundary `<= 12` gives `PLATFORM 6`.

**Test 9**

```input
F 13 0 0
```

```output
SIDING
```

Freight with `cars = 13`: `SIDING`.

**Test 10**

```input
X 5 0 0
```

```output
UNKNOWN SERVICE
```

Unlisted code `'X'`: hits `default:` (`UNKNOWN SERVICE`).

</details>

</details>

<details>
<summary>03 · Parcel lockers</summary>

An automated locker wall prices a parcel booking from four numbers: parcel height `h` in millimetres, booking length `hrs` in hours, `fragile` (`1` or `0`), and `member` (`1` or `0`):
1. **Height fit:** `1..120` mm fits locker `S` (base `200` cents), `121..350` mm fits `M` (base `350` cents), and `351..600` mm fits `L` (base `550` cents). Any parcel with `h > 600` cannot fit: print `TOO TALL` and stop.
2. **Fragile upgrade:** small lockers sit on the top row, so a fragile parcel (`fragile == 1`) that would have used `S` is upgraded to locker `M` (and uses `M`'s `350`-cent base). Fragile `M` and `L` parcels keep their size.
3. **Member discount:** club members (`member == 1`) receive `100` cents off the base fee when the **final** locker size (after any fragile upgrade) is `M` or `L`. Locker `S` gets no discount.
4. **Extra-day surcharge:** the first `24` hours are included. Every started 24-hour block beyond `24` hours (`25..48` is 1 extra day, `49..72` is 2 extra days, and so on) adds `150` cents per extra day (never discounted).

For any parcel with `h <= 600`, print `<size> <total> (<note>)`, where `<note>` is `no extra days` when extra days is `0`, `1 extra day` when it is `1`, and `<k> extra days` when it is `k >= 2`.

**Input** — One line with four integers `h` ($1 \le h \le 1000$), `hrs` ($1 \le \text{hrs} \le 168$), `fragile` (`0` or `1`), and `member` (`0` or `1`).

**Output** — Either `TOO TALL`, or one line formatted like `M 400 (1 extra day)`.

**Sample input**

```input
100 30 1 1
```

**Sample output**

```output
M 400 (1 extra day)
```

`h = 100` starts as `S`, then upgrades to `M` (base `350`) because `fragile = 1`. Because the final size is `M`, `member = 1` subtracts `100` (`250`). `hrs = 30` uses `1` started 24-hour block past `24`, adding `150` for `400` cents and printing `(1 extra day)`.

<details class="spoiler">
<summary>Hint for 03</summary>

Keep the four steps separate in sequence: guard `h > 600` first; pick `sz` and apply the fragile `S -> M` upgrade **before** checking `member == 1 && sz != 'S'`; compute `extra = (hrs <= 24 ? 0 : (hrs - 1) / 24)`; and use two bracketed `? :` expressions for `"no"` vs `to_string(extra)` and `""` vs `"s"`.

</details>

<details class="spoiler">
<summary>Check 03 against 6 more cases</summary>

Check two interactions: a fragile `S` parcel owned by a member **does** get the `M` member discount, and `extra == 0` prints `no extra days` (plural `"s"`!).

**Test 1**

```input
120 24 0 1
```

```output
S 200 (no extra days)
```

`h = 120` non-fragile member for `24` hours: stays `S` (no member discount on `S`), `0` extra days (`no extra days`).

**Test 2**

```input
121 25 0 0
```

```output
M 500 (1 extra day)
```

`h = 121` (`M`) for `25` hours: `25` hours starts `1` extra day (`350 + 150 = 500`).

**Test 3**

```input
350 48 0 1
```

```output
M 400 (1 extra day)
```

`h = 350` (`M`), `hrs = 48` (still `1` extra day, since $24 + 24 = 48$), member (`350 - 100 + 150 = 400`).

**Test 4**

```input
351 49 1 0
```

```output
L 850 (2 extra days)
```

`h = 351` (`L`), `hrs = 49` (crosses into `2` extra days: `550 + 300 = 850`).

**Test 5**

```input
600 1 0 0
```

```output
L 550 (no extra days)
```

Upper height limit `h = 600`, `1` hour: `L 550 (no extra days)`.

**Test 6**

```input
601 10 0 1
```

```output
TOO TALL
```

`h = 601`: rejected immediately with `TOO TALL`.

</details>

</details>

<details>
<summary>04 · Sensor clamp</summary>

Two sensors report non-negative integer readings `a` and `b`, and a controller specifies a safe closed interval `[L, R]` ($0 \le L \le R \le 9 \cdot 10^{18}$). Compute `avg` = $\lfloor (a + b) / 2 \rfloor$, the average of `a` and `b` rounded down, and clamp `avg` into `[L, R]`:
- If `avg < L`, the clamped value is `L`, the status is `LOW`, and the adjustment distance is `L - avg`.
- If `avg > R`, the clamped value is `R`, the status is `HIGH`, and the adjustment distance is `avg - R`.
- Otherwise (`L <= avg <= R`), the clamped value is `avg`, the status is `INSIDE`, and the adjustment distance is `0`.

**Input** — One line with four integers `a`, `b`, `L`, `R` ($0 \le a, b \le 9 \cdot 10^{18}$ and $0 \le L \le R \le 9 \cdot 10^{18}$).

**Output** — One line with `<clamped> <STATUS> <distance>`.

**Sample input**

```input
10 25 20 50
```

**Sample output**

```output
20 LOW 3
```

$\lfloor (10 + 25) / 2 \rfloor = 17$, which sits `3` units below `L = 20`, printing `20 LOW 3`.

<details class="spoiler">
<summary>Hint for 04</summary>

Both `a` and `b` can reach $9 \cdot 10^{18}$, so `(a + b) / 2` overflows `long long`! Compute `avg` with `lo + (hi - lo) / 2` (or `a / 2 + b / 2 + (a % 2 + b % 2) / 2`), and check ties where `avg == L`, `avg == R`, or `L == R == avg` (`INSIDE 0`).

</details>

<details class="spoiler">
<summary>Check 04 against 7 more cases</summary>

Test all four edge-case cards: zero (`0 0 0 0`), single-point window (`L == R`), boundary hits (`avg == R` vs `avg == R + 1`), $9 \cdot 10^{18}$ overflow, and precision above $2^{53}$ where `double` rounds wrong.

**Test 1**

```input
0 0 0 0
```

```output
0 INSIDE 0
```

All zeros: `0 INSIDE 0`.

**Test 2**

```input
15 15 15 15
```

```output
15 INSIDE 0
```

Degenerate single-point window `L == R == avg == 15`: `INSIDE 0` (strict `<` fails here!).

**Test 3**

```input
40 41 10 40
```

```output
40 INSIDE 0
```

`40` and `41` average to `40`, touching the upper boundary `R = 40`: still `INSIDE 0`.

**Test 4**

```input
41 41 10 40
```

```output
40 HIGH 1
```

`41` and `41` average to `41`, one past `R = 40`: `40 HIGH 1`.

**Test 5**

```input
9000000000000000000 9000000000000000000 8999999999999999990 9000000000000000000
```

```output
9000000000000000000 INSIDE 0
```

Both readings at $9 \cdot 10^{18}$: `(a + b) / 2` overflows `long long`, whereas `lo + (hi - lo) / 2` prints `9000000000000000000 INSIDE 0`.

**Test 6**

```input
9000000000000000000 8999999999999999999 0 8999999999999999995
```

```output
8999999999999999995 HIGH 4
```

$9 \cdot 10^{18}$ and $9 \cdot 10^{18} - 1$ average to $9 \cdot 10^{18} - 1$, `4` above `R`: `HIGH 4`.

**Test 7**

```input
100000000000000001 100000000000000001 100000000000000001 100000000000000005
```

```output
100000000000000001 INSIDE 0
```

$10^{17} + 1$ exceeds `double`'s 53-bit mantissa precision: floating-point arithmetic loses the `+ 1` and reports `LOW 1` instead of `INSIDE 0`.

</details>

</details>

### Where to return if you get stuck

- **01** wrong on `14 14`, `10 17`, `10 40`, or `10 100`: chain ordering in [[LNG-06.01]] and border triples `(L - 1, L, L + 1)` in [[LNG-06.06]].
- **02** express trains landing on local tracks, or off-peak delayed trains sent to `PLATFORM 4`: missing `break;` in [[LNG-06.03]] and nested `if` vs `&&` in [[LNG-06.02]].
- **03** wrong fee on `100 30 1 1` or `"0 extra days"` / `"no extra day"` typo: factoring sequential steps in [[LNG-06.05]] and singular/plural ternaries in [[LNG-06.04]].
- **04** negative number on Test 5 or `HIGH`/`LOW` on Test 2: overflow-safe average and strict-inequality tie traps in [[LNG-06.07]].

Finishing all four tasks means you can order overlapping tiers, combine `switch` and nested choices cleanly, untangle multi-rule English statements into sequential code, and guard every boundary and $9 \cdot 10^{18}$ extreme before submitting. Move on to the catalog practice problems in the sidebar to test the same habits under judge verdicts.
