---
id: LNG-06.04
title: "Ternary"
level: L1
hard: false
prereqs: ["LNG-06.03", "LNG-05.07"]
cues: ["ternary operator", "? :", "conditional operator", "value vs statement", "common type in ternary", "signed unsigned ternary bug", "v.size() -1 ternary", "brackets around ternary in cout", "precedence of ? :", "chained ternary", "max conflicting types int long long", "const initialization with ternary"]
---

> [!story] Minus one turns into eighteen quintillion
> A search looks for a target in a vector `v` of three numbers. A flag `yes` records that the target is missing, so the program tries to print `-1` when `yes` is `true` and `v.size()` when `yes` is `false`. Even with `-Wall -Wextra` turned on, the compiler prints no warning at all. Look at the three lines below and predict all three outputs.
>
> {{code: LNG-06/types.cpp region=types}}

{{trace: LNG-06/types.run.md}}

Look at the second and third lines. In both lines `yes` is `true`, so the right-hand side after `:` is **not** chosen. Still, the mere presence of `0.5` on the right changed `7 / 2` from `3` to `3.5`. And the mere presence of `v.size()` on the right turned `-1` into `18446744073709551615` ($2^{64} - 1$), with zero warnings:

{{trace: LNG-06/types.diag.md}}

[[LNG-05.07]] introduced `condition ? x : y` as a short operator that evaluates only the side it picks [[book:MC:52|(MC, p. 40)]]. Here we answer the design question behind it: **do I need an action, or do I need a value?** Whenever you choose a value inside an expression, `? :` is the right tool. You only need to know two rules first: C++ gives the whole expression **one single type** before running it, and brackets around `? :` are almost mandatory.

### The picture

> [!picture] A stamp with two faces
> Imagine a rubber stamp with two faces on a hinge — say `"AM"` on one side and `"PM"` on the other — hovering above one box on a printed paper form. Checking the hour flips the hinge to one face and presses that value straight into the box. Because there is only one box on the form, both faces must fit the exact same box format before the stamp is pressed.
>
> | Two-faced stamp | Conditional operator `cond ? a : b` |
> |---|---|
> | Checking which way to flip the hinge | Evaluating `cond` as `true` or `false` |
> | The two faces on the stamp | The two value expressions `a` and `b` |
> | Only one face touches the ink pad and paper | Only the chosen side (`a` or `b`) is evaluated at run time |
> | The single box on the form where the print lands | The surrounding expression (`cout << ...`, `int x = ...`, `return ...`) |
> | Making both faces fit one box format beforehand | Converting `a` and `b` to one common C++ type at compile time |

![yes ? 7 : 0.5 turns 7 into the double 7.0, so dividing by 2 gives 3.5. yes ? -1 : v.size() turns -1 into an unsigned number, 18446744073709551615.](img/types.svg)

An `if / else` statement chooses **which block of actions to run**. It has no value of its own: you cannot write `cout << if (n == 1) "" else "s";`. The ternary operator `cond ? a : b` is an **expression**. It produces one value, so it can sit inside `cout <<`, on the right-hand side of `=`, inside an arithmetic sum, or in the initialiser of a `const` variable.

### Why both sides become one type first

Every expression in C++ has one fixed type known at compile time ([[LNG-04.01]]). The compiler cannot wait until run time to decide whether `(yes ? 7 : 0.5)` is an `int` or a `double`. The division `/ 2` right outside the brackets has to be compiled as either integer division or floating-point division **now**.

> [!why] Why the unchosen side still changes the result's type
> Before generating machine instructions for `cond ? a : b`, the compiler inspects the types of `a` and `b` and finds their **common type** using the usual conversion rules from [[LNG-04.03]] and [[LNG-04.05]]:
>
> - `int` **and** `int` (`7` and `1`): the common type is `int`. When `yes` is `true`, the result is the `int` `7`, and `7 / 2` performs integer division to give `3`.
> - `int` **and** `double` (`7` and `0.5`): `int` widens to `double`, so the common type of the ternary is `double`. Even when `yes` is `true` and `0.5` is never touched at run time, `7` is converted to `7.0`, and `7.0 / 2` gives `3.5`.
> - **Signed** `int` **and unsigned** `size_t` (`-1` and `v.size()`): `v.size()` has type `size_t`, a 64-bit unsigned integer ([[LNG-04.02]]). Mixing signed `int` with 64-bit unsigned `size_t` converts **both** sides to unsigned `size_t`! When `yes` is `true`, `-1` wraps modulo $2^{64}$ into `18446744073709551615`.
> - **Incompatible types** (`"no"` and `n`, where `n` is `int`): a string literal (`const char*`) and an `int` have no common type at all. `g++` stops with `error: operands to '?:' have different types 'const char*' and 'int'`.
>
> Notice the clean split between compile time and run time. **Compile time** looks at both sides to pick one common type. **Run time** evaluates `cond`, evaluates only the chosen side, and converts that value to the common type.

To keep signed sentinel values like `-1` safe next to `.size()`, convert `.size()` to a signed integer explicitly: `yes ? -1 : (int)v.size()` (or `(long long)v.size()`). Then both sides are signed, the common type is signed, and `-1` stays `-1`.

### Only the chosen side runs — and why brackets matter

Because run time evaluates only the chosen branch, `? :` acts as a safe inline guard, much like `&&` and `||` ([[LNG-05.07]]):

{{code: LNG-06/guard.cpp region=guard}}

{{trace: LNG-06/guard.run.md}}

When `people` is `0`, `people == 0` is `true`. That chooses `0`, and `total / people` is **never executed**. Compare that with a normal helper function `pick(people == 0, 0, total / people)`. C++ evaluates every function argument before calling the function, so `total / 0` would crash first.

Now look at operator precedence ([[LNG-05.03]]). Almost every arithmetic, shift, comparison and logical operator in C++ binds **tighter** than `? :`. Only `=` (and compound assignments like `+=`) and the comma operator `,` bind looser.

Forget brackets inside `cout <<`, and the program does not even compile. In `cout << n << " new message" << n == 1 ? "" : "s";`, the output operator `<<` has higher rank than `==` and `? :`. C++ reads the left side as `(cout << n << " new message" << n) == 1`, trying to compare `cout` with `1`:

```text
cout-ternary.cpp:6:38: error: no match for 'operator==' (operand types are
    'std::basic_ostream<char>' and 'int')
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ ^~ ~
cout-ternary.cpp:6:38: note: there are 63 candidates
```

(The full compiler output runs for 63 candidate overloads; line 1 tells the whole story.) Even worse is forgetting brackets next to `+`, because **that compiles without warning and computes the wrong number**:
- Suppose `member` is `true`, and you write `int fee = 800 + member ? 0 : 495;`, hoping for `800 + 0 = 800`.
- `+` runs before `? :`, so C++ groups it as `(800 + member) ? 0 : 495`.
- `800 + true` equals `801`, which is non-zero (`true`), so the expression picks `0` instead of `800`!
- Adding brackets — `800 + (member ? 0 : 495)` — gives `800`.

Make one habit automatic: **whenever** `? :` **sits inside a larger expression (**`cout <<`**,** `+`**,** `*`**, return formulas), wrap the entire** `(cond ? a : b)` **in brackets.**

### Example 1 · Singular and plural messages

**The task.** Read a non-negative integer `n` (`0 <= n <= 10^9`). Print `no new messages` when `n == 0`, `1 new message` when `n == 1`, and `<n> new messages` for every `n >= 2`.

Notice why a naive two-way `if` gets repetitive. The phrase `" new message"` appears in every output. Meanwhile, the count in front (`"no"` vs `n`) and the plural ending (`""` vs `"s"`) each pick between two short values.

The teaching version keeps `n == 0` as a clear outer `if`, and uses `(n == 1 ? "" : "s")` for the ending on `n >= 1`:

{{code: LNG-06/messages.teach.cpp region=messages}}

On `n = 1`:

{{trace: LNG-06/messages.run.md}}

Can one line handle `n == 0` as well? Look closely at the two things that change across `n = 0, 1, 2`:
1. The word at the front is `"no"` when `n == 0`, and the digits of `n` otherwise. Because `"no"` is text and `n` is an `int`, `to_string(n)` turns `n` into a `string` first so both sides share the common type `string`.
2. The suffix at the end is `""` when `n == 1`, and `"s"` for **both** `n == 0` (`"no new messages"`) and `n >= 2` (`"2 new messages"`). Testing `n == 1` gets `0`, `1` and `2+` right in one stroke!

{{code: LNG-06/messages.contest.cpp region=messages}}

Both versions passed 1,000 random counts and all 5 edge cases (`0`, `1`, `2`, `11`, `1000000000`).

### Example 2 · 24-hour clock to 12-hour AM/PM

**The task.** Read two integers `h` (`0 <= h <= 23`) and `m` (`0 <= m <= 59`) representing a 24-hour clock time. Print the 12-hour time as `H:MM AM` or `H:MM PM`, where `00:00` is `12:00 AM` (midnight) and `12:00` is `12:00 PM` (noon).

Many wrong submissions on clock problems tangle the displayed hour `1..12` with the `AM/PM` half of the day. Separate them into **three independent value choices**:
1. **Displayed hour** `h12`**.** Taking `h % 12` folds the 24 hours into two 12-hour cycles `0..11`. Hours `1..11` and `13..23` already give `1..11`. The only value that displays differently is remainder `0`. That happens at midnight (`h = 0`) and at noon (`h = 12`), and both display as `12`. So write `int h12 = h % 12 == 0 ? 12 : h % 12;`.
2. **Half of the day (**`AM` **vs** `PM`**).** Morning runs from `h = 0` through `h = 11`. Afternoon and evening run from `h = 12` through `h = 23`. That test is `h < 12 ? "AM" : "PM"` — tested on the original 24-hour `h`, **never** on `h12`!
3. **Two-digit minutes.** Minutes `0..9` need a leading `"0"` (`05`), while `10..59` need nothing (`""`): `(m < 10 ? "0" : "") << m`.

{{code: LNG-06/clock.teach.cpp region=clock}}

> [!pause] Midnight and noon
> Before looking at the table, trace `h % 12`, `h12`, and `h < 12` for `0 5` (five past midnight) and `12 30` (half past noon).

{{trace: LNG-06/clock.trace.md}}

And on `0 5`:

{{trace: LNG-06/clock.run.md}}

The contest version uses `h % 12 ? h % 12 : 12` (since any non-zero remainder is truthy, [[LNG-06.01]]) and `<iomanip>`'s `setw(2) << setfill('0')` to pad the minutes to width 2:

{{code: LNG-06/clock.contest.cpp region=clock}}

Both versions agreed on 1,000 random times and every boundary minute (`0 0`, `0 5`, `11 59`, `12 0`, `12 30`, `13 7`, `23 59`) against a 24-entry lookup table.

### `max`, mixed types, and ternary chains

When you want the larger of two numbers `a` and `b`, `max(a, b)` from `<algorithm>` is clearer than `a > b ? a : b` — until `a` is an `int` and `b` is a `long long`. Try `max(a, b)` on mixed types, and `g++` refuses to compile:

```text
max-types.cpp:7:16: error: no matching function for call to 'max(int&, long long int&)'
    7 |     cout << max(a, b) << "\n";
      |             ~~~^~~~~~
max-types.cpp:7:16: note:   deduced conflicting types for parameter 'const _Tp'
    ('int' and 'long long int')
```

`std::max` is a function template declared with **one** type parameter `_Tp` for both arguments. Given `int` and `long long`, it refuses to guess. You have two clean fixes for `max`: name the type in angle brackets `max<long long>(a, b)`, or cast `a` with `max((long long)a, b)`. By contrast, `a > b ? a : b` promotes `int` to `long long` automatically by the common-type rule. Here are those idioms side by side, together with `abs(x)` and a three-way ternary chain:

{{code: LNG-06/choose.cpp region=choose}}

{{trace: LNG-06/choose.run.md}}

Look at the last line of `choose.cpp`: `p < q ? -1 : p > q ? 1 : 0`. Unlike arithmetic operators, `? :` **groups from right to left**. C++ reads that chain as:

`p < q ? -1 : (p > q ? 1 : 0)`

That mirrors `if (p < q) ... else if (p > q) ... else ...` in one expression! Keep chained ternaries to **at most three short outcomes** (`-1, 0, 1` or `"low" / "mid" / "high"`). Beyond three outcomes, write a real `if / else if / else` or a small helper function. Then you can read and test each branch without squinting.

One more place where `? :` shines is making a variable `const`. You cannot declare `const int limit;` and fill it inside an `if / else` afterwards. A `const` variable must receive its value at the moment it is created. Writing `const int limit = (fast ? 100 : 20);` computes the right value on the declaration line and locks `limit` against accidental edits.

### What it costs

At run time, `cond ? a : b` costs the exact same one comparison (and branch or conditional move instruction, `cmov` on x86-64) as `if (cond) x = a; else x = b;`. Neither is faster than the other under `-O2`. Pick between them purely for **clarity**:
- Need a **value** inside a declaration, `const` initialiser, `return`, or `cout` piece, with two short expressions of matching type? Use `? :`.
- Need **actions** (updating two variables, reading more input, early `return`, loops, or multi-line logic)? Use `if / else`.

### Where the picture breaks

- **One expression has one static type.** In `ok ? 5 : 2.5` the result type is `double` whichever branch runs. In `ok ? "no" : 5` the two alternatives have incompatible types. For a text result, write `ok ? "no" : to_string(5)`. Only the selected branch runs.
- **Pressing a physical stamp cannot quietly alter the ink on the face you chose.** In C++, an unchosen `0.5` or `v.size()` on the other face still converts your chosen `int` into a `double` or an unsigned `size_t`!
- **You can stack three or four hinged stamps in a row (**`a ? b : c ? d : e`**).** No real desk stamp works like that. Beyond three outcomes, the chain is much harder to read than a plain `if / else if` list.

### Seven small failures

> [!watch] Missing brackets around `? :` inside `cout <<`
> `cout << n << " new message" << n == 1 ? "" : "s";` failed to compile because `<<` binds tighter than `==` and `? :`, comparing `cout` against `1`. Always write `cout << (n == 1 ? "" : "s")`.

> [!watch] Missing brackets around `? :` next to `+` or `*`
> `800 + member ? 0 : 495` with `member = true` grouped as `(800 + 1) ? 0 : 495` and evaluated to `0` instead of `800` — with no compiler warning! Wrap `(member ? 0 : 495)` in brackets whenever arithmetic sits beside it.

> [!watch] Mixing signed `-1` with unsigned `.size()`
> `yes ? -1 : v.size()` converted both sides to unsigned `size_t`, turning `-1` into `18446744073709551615` even when `yes` was `true`. Cast the size first: `yes ? -1 : (int)v.size()`.

> [!watch] Mixing `"no"` (`const char*`) and `n` (`int`)
> `n == 0 ? "no" : n` failed with `operands to '?:' have different types 'const char*' and 'int'`. Convert the integer to text first: `n == 0 ? "no" : to_string(n)`.

> [!watch] Testing `AM/PM` on the 12-hour value `h12` instead of `h`
> After computing `h12 = (h % 12 == 0 ? 12 : h % 12)`, testing `h12 < 12 ? "AM" : "PM"` called midnight (`h = 0 -> h12 = 12`) `"12 PM"` and 15:00 (`h = 15 -> h12 = 3`) `"3 AM"`. Test `h < 12` on the original 24-hour input `h`.

> [!watch] Calling `max(a, b)` on `int` and `long long`
> `max(5, 3000000000LL)` failed to compile (`deduced conflicting types for parameter 'const _Tp'`). Write `max<long long>(a, b)` or `max((long long)a, b)`.

> [!watch] Putting `"s"` on `n > 1` and forgetting `n == 0`
> English uses the plural form for zero (`"0 new messages"`, `"no new messages"`), so `n > 1 ? "s" : ""` prints `"no new message"` for `0`. Test `n == 1 ? "" : "s"` instead.

### Check yourself

**1. What does** `messages.contest.cpp` **print for** `n = 0`**,** `1`**,** `2`**, and** `11`**?**

<details class="answer">
<summary>Check both ternaries on `0` and `11`</summary>

`no new messages`, `1 new message`, `2 new messages`, and `11 new messages`. Notice `11` ends in digit `1` but `11 == 1` is false, so it rightly gets `"s"`; and `0 == 1` is false, so `0` also gets `"s"`.

</details>

**2. What does** `clock.teach.cpp` **print for** `0 0`**,** `12 0`**,** `12 5`**, and** `15 9`**?**

<details class="answer">
<summary>Check `h % 12` and `h < 12` separately for each</summary>

`12:00 AM`, `12:00 PM`, `12:05 PM`, and `3:09 PM`. Both `0` and `12` have `h % 12 == 0` (`h12 = 12`), while `h < 12` separates `0` (`AM`) from `12` (`PM`), and `m < 10` adds `"0"` to `0`, `5` and `9`.

</details>

**3. Predict both numbers printed by** `cout << (false ? 0.0 : 5) / 2 << " " << (true ? -3 : 2ULL);`**.**

<details class="answer">
<summary>What is the common type of each ternary before `/ 2` or `cout` runs?</summary>

`2.5` and `18446744073709551613`. In the first, `0.0` (`double`) and `5` (`int`) have common type `double`, so `5` becomes `5.0` and `5.0 / 2` is `2.5`. In the second, `-3` (`int`) and `2ULL` (`unsigned long long`) have common type `unsigned long long`, so `-3` wraps to $2^{64} - 3 = 18446744073709551613$.

</details>

**4. After** `int a = 10, b = 10; int r = (a > 5 ? ++a : ++b);`**, what are** `r`**,** `a`**, and** `b`**?**

<details class="answer">
<summary>Does the unchosen branch execute?</summary>

`r = 11`, `a = 11`, and `b = 10`. Because `a > 5` is `true`, only `++a` executes; `++b` is skipped completely, leaving `b` at `10`. (As [[LNG-05.05]] advises, keeping `++` on its own line is cleaner still, while this confirms `? :` evaluates only one branch.)

</details>

**5. How does C++ group** `x < 0 ? -1 : x > 0 ? 1 : 0`**, and what does it evaluate to for** `x = -9`**,** `0`**, and** `7`**?**

<details class="answer">
<summary>Remember right-to-left grouping</summary>

It groups as `x < 0 ? -1 : (x > 0 ? 1 : 0)`. For `-9` the first condition is true (`-1`). For `0` both conditions are false (`0`). For `7` the first is false and the second is true (`1`).

</details>

**6. What does** `int base = 100; bool vip = true; cout << base + vip ? 20 : 50;` **print, and why?**

<details class="answer">
<summary>Which operator has higher precedence: `+` or `? :`?</summary>

It prints `20`, not `120`! `+` binds tighter than `? :`, so C++ evaluates `(base + vip) ? 20 : 50` = `101 ? 20 : 50` = `20`. To add `20` or `50` onto `base`, write `base + (vip ? 20 : 50)`, which prints `120`.

</details>

### Change one thing

Suppose Example 1 has to print an irregular plural noun — `"no children"`, `"1 child"`, `"4 children"` — where the singular and plural do not share a stem plus `"s"`, and you want the chosen noun stored in a `const string` variable first.

Choose the whole word in one ternary initialiser: `const string word = (n == 1 ? "child" : "children");`, and then print `(n == 0 ? "no" : to_string(n)) << " " << word << "\n"`. Tested on `n = 0, 1, 4`, it printed `no children`, `1 child` and `4 children`. Whenever adding `"s"` does not fit the language rule, pick between the two complete words instead of stitching fragments together.
