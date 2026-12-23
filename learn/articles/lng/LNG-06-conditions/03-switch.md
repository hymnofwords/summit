---
id: LNG-06.03
title: "Switch"
level: L1
hard: false
prereqs: ["LNG-06.02"]
cues: ["switch statement", "case label", "default label", "break in switch", "fall-through", "-Wimplicit-fallthrough", "[[fallthrough]]", "grouped case labels", "switch on char", "switch quantity not an integer", "duplicate case value", "crosses initialization", "case braces scope", "non-standard case range"]
---

> [!story] The calendar where February had 31 days
> A calendar helper reads a month `m` and a year `y` and prints how many days that month has. The author grouped the four 30-day months on one line, handled February next, and put 31 in `default` for the rest. Every month number sits in the right place. Still, for `2 2024` (February in a leap year) the program prints `31`. Why?
>
> {{code: LNG-06/month-bug.cpp region=bug}}

{{trace: LNG-06/month-bug.run.md}}

For `m = 2`, the program jumped straight to `case 2:` and set `days = 28;` (ignoring leap years for a moment). Then it did not stop. Nothing told it to leave the `switch`, so it kept walking down into `default:` and overwrote `days` with `31`. In fact, this program prints `31` for every month of the year.

When one whole-number or character variable is compared against a fixed list of constants, `switch` is cleaner than a long `if / else if` chain [[book:MC:42|(MC, p. 30)]]. It is also easier to scan at a glance. Still, it obeys a different execution rule from `if`. Once you see that `case` labels are signposts inside one shared block rather than walled rooms, both its power and its traps make complete sense.

### The picture

> [!picture] A vending machine with numbered slots
> You type slot number `2` into a vending machine. It does not test slot 1, then slot 2, then slot 3 one by one from the top. Instead, the mechanism jumps straight to slot `2` and releases the item there. Each slot has a latch at the bottom (`break`). That latch sends your item out to the tray and ends the cycle.
>
> | Vending machine | `switch` statement |
> |---|---|
> | The slot number you type in | The integer or `char` expression in `switch (...)` |
> | The numbered stickers on the slots | The `case` constant labels (`case 2:`, `case '+':`) |
> | Jumping straight to the matching slot | Jumping directly to the matching `case` label |
> | Several buttons wired to the same shelf | Stacked labels (`case 4: case 6: case 9: case 11:`) |
> | An "any other code" chute | `default:` when no `case` label matches |
> | The latch that ends the cycle | `break;` jumping past the closing brace of the `switch` |

![For m = 2 the switch jumps straight to the label case 2, runs its lines, and break leaves the switch. The other labels are not looked at one by one.](img/switch.svg)

In the calendar story, every latch was missing. Typing slot `4` dropped through slot `4`, then fell straight through slot `2`, and landed in the `default` chute at the bottom.

### Jump targets, not walled rooms

In an `if / else if` chain, each branch has its own braces. When one branch finishes, C++ jumps past the rest of the chain automatically.

A `switch` does **not** divide its body into separate blocks. Modern C states the rule directly. `switch (expression)` has **one** secondary block, and the `case` and `default` lines inside it are **jump targets** [[book:MC:43|(MC, p. 31)]]. Execution works in two steps:
1. C++ evaluates the expression in `switch (...)` once. If a `case` constant matches that value, execution jumps to that label. Otherwise, if a `default:` label exists, execution jumps to `default:`. What if there is no matching `case` and no `default:`? Then the entire `switch` is skipped, and no action is taken [[book:TOUR:ch01.xhtml|§1.8]].
2. Once inside the block, execution runs **line after line downward**. It passes right across any later `case` or `default` labels. It stops only when it hits `break;` (or `return`), or when it reaches the closing `}` of the `switch` [[book:MC:43|(MC, p. 31)]].

Here is what `month-bug.cpp` actually ran for all twelve months of a non-leap year. Compare it with the fixed version that includes `break;`:

{{trace: LNG-06/month.trace.md}}

Look at row 4 (April). With no `break`, `m = 4` ran `days = 30`. Next it walked past `case 2:` to run `days = 28`. Finally it walked past `default:` to run `days = 31`. The last assignment won every time.

Turn on `-Wextra`, which is part of your standard compile command from [[LNG-01.04]]. `g++` will flag every non-empty case that falls into the next label:

{{trace: LNG-06/month-bug.diag.md}}

### Example 1 · Days in a month

**The task.** Read a month `m` (`1 <= m <= 12`) and a year `y` (`1 <= y <= 9999`). Print the number of days in that month, using the Gregorian leap-year rule from [[LNG-05.07]] (divisible by 4 and not by 100, or divisible by 400).

Four months have 30 days. One month has 28 or 29. Seven months have 31. An empty `case` label has no statements of its own, so stacking `case 4: case 6: case 9: case 11:` makes all four jump targets share one body [[book:TOUR:ch01.xhtml|§1.8]]:

{{code: LNG-06/month.teach.cpp region=month}}

{{trace: LNG-06/month.run.md}}

Walk through the three parts:
- For `m` in `{4, 6, 9, 11}`, execution lands on the matching label and slides past any remaining labels on line 10. It sets `days = 30;`, then exits the `switch` at `break;` on line 12.
- For `m = 2`, an `if / else` inside `case 2:` checks the leap-year condition. On `2 2024`, `2024 % 4 == 0` and `2024 % 100 != 0`. So `days` becomes `29`, and `break;` on line 20 exits.
- Any other input `m` jumps to `default:`, which sets `days = 31;`. Because `default:` sits right before the closing `}`, execution leaves the `switch` right after it.

In contest code, you can make this shorter. Set the most common answer (`31`) **before** the `switch`, and leave `default:` out altogether:

{{code: LNG-06/month.contest.cpp region=month}}

> [!why] Why starting at `days = 31` with no `default` agrees on every valid month
> Every valid input `m` belongs to `1..12`. That range splits into three disjoint sets:
>
> - **30-day months** (`4, 6, 9, 11`): `days` starts at `31`. The first `case` group overwrites it with `30`, and `break` exits.
> - **February** (`2`): `leap` is a `bool`. Converting `leap` to `int` in `28 + leap` gives `0` in a common year and `1` in a leap year ([[LNG-05.06]]). `days` becomes `28` or `29`, and `break` exits.
> - **31-day months** (`1, 3, 5, 7, 8, 10, 12`): none of the five `case` labels matches, and there is no `default:`. By the `switch` rule, nothing inside the braces runs. `days` keeps its initial value `31`.
>
> Notice the precondition this shortcut relies on: `1 <= m <= 12`. If an invalid month such as `m = 13` appeared, omitting `default` would leave `days` at `31` too. ("Change one thing" at the end fixes that.) On valid months, both programs matched on 1,000 random `(m, y)` pairs and 10 boundary years (`1900`, `2000`, `2024`, `2100`).

### Falling through on purpose

Once in a rare while, falling from one `case` into the next is what you want. Modern C shows a decreasing bar counter where starting at 3 prints lines for 3, 2 and 1 in order [[book:MC:43|(MC, p. 31)]]. A launch countdown has the same shape. Starting from `2` should print `"two"`, `"one"`, `"go!"`. Starting from `0` should print only `"go!"`.

If you delete `break;` without saying anything, `-Wextra` complains with `-Wimplicit-fallthrough=`. With `-Werror`, your build refuses to compile. C++17 gives you an explicit attribute, `[[fallthrough]];`, placed where `break;` would normally stand:

{{code: LNG-06/countdown.cpp region=countdown}}

{{trace: LNG-06/countdown.run.md}}

`[[fallthrough]];` does nothing at run time. Its job is communication. It tells the compiler to silence the warning on that boundary because you meant to drop into the next label. It also warns human readers not to "fix" the code by adding `break;`. Notice that `case 0:` still ends with `break;`, so `0` does not fall into `default:`.

### Example 2 · A small calculator

**The task.** Read an integer `a`, an operator character `op`, and an integer `b` (`-10^9 <= a, b <= 10^9`). If `op` is `+`, `-`, `*`, `/` or `%`, print `a op b` using C++ integer arithmetic. If `op` is `/` or `%` and `b == 0`, print `DIVISION BY ZERO`. For any other character `op`, print `UNKNOWN OPERATOR`.

Characters such as `'+'` and `'/'` are small integer codes under the hood ([[LNG-04.01]]). Because of that, `switch (op)` works directly on a `char` [[book:TOUR:ch01.xhtml|§1.8]]. Two details deserve attention before we write a line:
1. **Types.** With `a` and `b` up to `10^9`, `a * b` reaches `10^18`. That overflows a 32-bit `int` ([[LNG-04.03]]). Store `a` and `b` in `long long`.
2. **Spaces in input.** The input line might say `7 / 2`, or it might say `7/2` with no spaces. Either way, `cin >> a >> op >> b` works cleanly. Reading `a` stops at the first non-digit character `'/'`, `cin >> op` reads `'/'`, and `cin >> b` reads `2` ([[LNG-03.01]]).

> [!pause] Grouping `/` and `%`
> Both `/` and `%` crash the program if `b == 0` ([[LNG-05.02]]). How would you share one zero-check between both operators inside the `switch`?

Stack `case '/':` and `case '%':` together, test `b == 0` once, and pick `/` or `%` in the safe branch:

{{code: LNG-06/calc.teach.cpp region=calc}}

On `7 % 0`:

{{trace: LNG-06/calc.run.md}}

The contest version uses a guard clause from [[LNG-06.02]] instead. It catches division or remainder by zero **before** entering `switch (op)`, so every `case` inside the `switch` fits on one clean line:

{{code: LNG-06/calc.contest.cpp region=calc}}

Both versions passed 1,000 random expressions and 11 boundary tests, including `7/2` (`3`), `-7 % 2` (`-1`), `1000000000 * -1000000000` (`-1000000000000000000`), `5 / 0` (`DIVISION BY ZERO`), and `2 ^ 3` (`UNKNOWN OPERATOR`).

### Five rules the compiler enforces

A `switch` trades generality for structure. When you break one of its structural rules, `g++` refuses to compile the file. Seeing all five error messages once saves confusion later.

#### 1. The `switch` value must be an integer or character

You can `switch` on `int`, `long long`, `char`, `bool` or an `enum`. You **cannot** `switch` on a `double` or a `string`:

{{trace: LNG-06/switch-string.diag.md}}

When the input is a word like `"sat"` or `"ADD"`, either use `if / else if` on the `string`, or — if every word starts with a distinct letter — switch on `word[0]`.

#### 2. Every `case` label must be a compile-time constant

A case label needs a converted constant expression. For example, `constexpr int limit = 5;` can supply `case limit:`. A value read from input cannot, even if the program never changes it afterwards. The following example uses a run-time value [[book:MC:43|(MC, p. 31, Takeaway 3.3 #1)]].

{{trace: LNG-06/case-var.diag.md}}

Literals (`case 4:`, `case '+':`) and compile-time constants (`constexpr int LIMIT = 10;`) are allowed. For anything read from `cin`, use `if (x == limit)`.

#### 3. Every `case` value in one `switch` must be unique

Two labels with the same constant would make the jump target ambiguous [[book:MC:43|(MC, p. 31, Takeaway 3.3 #2)]]:

{{trace: LNG-06/case-twice.diag.md}}

Watch out for disguised duplicates too: `'A'` has ASCII code `65`, so `case 'A':` and `case 65:` in the same `switch` trigger the exact same `duplicate case value` error.

#### 4. A jump to a later label must not cross a variable's initialisation

Suppose you create a local variable `long long sum = a + b;` directly inside `case '+':` without braces, and another label `case '*':` sits below it [[book:MC:43|(MC, p. 31, Takeaway 3.3 #3)]]. In C++, that does not compile:

{{trace: LNG-06/case-jump.diag.md}}

Wrap `case '+':` in its own pair of braces `{ ... }`, and the error disappears:

{{code: LNG-06/case-jump-fixed.cpp region=fixed}}

{{trace: LNG-06/case-jump-fixed.run.md}}

> [!why] Why braces inside a `case` make the jump legal
> Remember that the outer braces of `switch (op) { ... }` form **one** shared scope.
>
> - Without inner braces, `long long sum = a + b;` declares `sum` from line 9 down to the closing `}` of the `switch`. That scope includes `case '*':`. If `op` is `'*'`, jumping straight to `case '*':` skips line 9. Then `sum` would be in scope without ever having been initialised. C++ forbids any jump that enters a variable's scope past its initialisation.
> - Adding `{ ... }` around `case '+':` limits `sum`'s scope to lines 8–11 ([[LNG-06.01]]). At `case '*':`, `sum` does not exist at all. Jumping to `case '*':` never crosses into `sum`'s lifetime.

#### 5. A label cannot sit bare before `}` in C++20

In Modern C's C23 triangle example, the last line of the `switch` is an empty `case 0:` right before `}` [[book:MC:43|(MC, p. 31)]]. Both C23 and C++23 relaxed the grammar to allow a label before `}`. **C++20 still requires a statement after every label**:

{{trace: LNG-06/label-end.diag.md}}

Always write `break;` (or an empty statement `;`) after the last label if it does nothing.

> [!booknote] Non-standard `case` ranges, and Modern C's chapter challenges
> GNU `g++` supports an extension `case 9 ... 10:` for integer intervals (notice the spaces around `...`). Standard C++ has no range syntax in `switch`. `-Wpedantic` warns about it:
>
> {{trace: LNG-06/case-range.diag.md}}
>
> Avoid `case a ... b:` if your code might meet another compiler. An `if / else if` on ranges (`score >= 90`) is standard everywhere. Also note Modern C's three Challenges around §3.3: testing whether an array is sorted, numerical derivatives, and digits of $\pi$ [[book:MC:42|(MC, pp. 30–32)]]. Those tasks need loops, arrays and floating-point analysis, so Learn covers them in the sorting and numerical articles.

### When to pick `switch`, and what it costs

Use `switch` when **all three** of these hold:
1. You are inspecting **one** integer or `char` value (a menu code, an operator symbol, a direction `'N'/'S'/'E'/'W'`, or a remainder `x % 4`).
2. Every test compares that value for exact equality against **compile-time constants**.
3. There are at least three or four cases. For two cases, `if / else` is shorter.

Use `if / else if` instead whenever you test ranges (`w <= 2000`), compare two variables (`y1 != y2`), combine separate variables (`student && weekend`), or inspect strings and decimals.

**Cost.** Suppose the `case` constants sit in a compact range, such as months `1..12` or ASCII operators. Under `-O2`, the compiler typically turns `switch` into a **jump table**: one bounds check and one indexed jump in $O(1)$ time. Earlier cases are not tested at all. When the constants are sparse, the compiler uses a small binary tree of comparisons in $O(\log k)$ steps for $k$ labels. Either way, one `switch` takes a few nanoseconds and zero extra data memory.

### Where the picture breaks

- **A real vending machine stops after dropping one snack;** `switch` **keeps falling unless** `break;` **stops it.** That is the number-one `switch` bug in C and C++.
- **Machine buttons can sit in any layout, including** `default:` **at the top — and falling through still follows file order.** If someone writes `default:` first without a `break;`, an unmatched value runs `default:` and then falls straight into the first `case` below it! Always put `default:` last.
- **You cannot wire a slot to a changing number.** Every `case` sticker is welded on when the machine is built (compile time).

### Seven small failures

> [!watch] Missing `break;`
> In `month-bug.cpp`, leaving out `break;` made `2 2024` fall through `case 2:` into `default:` and print `31` for every month of the year. End every non-empty case with `break;` (or `return`), and keep `-Wextra` on so `-Wimplicit-fallthrough=` catches slips.

> [!watch] Putting `default:` above a `case` without `break;`
> In `switch (x) { default: cout << "other "; case 1: cout << "one "; break; }`, `x = 9` jumped to `default:` and fell into `case 1:`, printing `other one`. Keep `default:` at the bottom, and end it with `break;` too.

> [!watch] Declaring a variable inside a `case` without braces
> `case '+': long long sum = a + b;` failed to compile with `crosses initialization of 'long long int sum'` because `case '*':` sat below it in the same block. Wrap any `case` that defines variables in `{ ... }`.

> [!watch] Using a runtime variable in `case`
> `case limit:` failed to compile (`'limit' is not usable in a constant expression`). Put variables in `switch (...)` or use `if (x == limit)`.

> [!watch] Switching on a `string`
> `switch (day)` where `day` is a `string` failed with `switch quantity not an integer`. Switch on a `char` (such as `day[0]` when first letters are distinct) or use `if / else if`.

> [!watch] Disguised duplicate `case` values
> `case 'A':` and `case 65:` in one `switch` failed with `duplicate case value`, because `'A'` is the integer `65` in ASCII. Keep all labels of a `char` switch written as character literals.

> [!watch] Assuming an omitted `default:` rejects bad inputs
> In `month.contest.cpp`, starting `days = 31` with no `default:` printed `31` for `m = 13` because an unmatched value skips the `switch` and leaves `days` unchanged. Only omit `default:` when the input is guaranteed valid and pre-initialised to the fallback answer.

### Check yourself

**1. What does** `month.contest.cpp` **print for** `2 1900`**,** `2 2000`**,** `9 2025`**, and** `13 2025`**?**

<details class="answer">
<summary>Check the leap-year century rule, and what happens when no `case` matches</summary>

`28`, `29`, `30`, and `31`. `1900` is divisible by 100 and not 400 (`leap = false`, `28 + 0 = 28`); `2000` is divisible by 400 (`leap = true`, `28 + 1 = 29`); `9` matches `case 9:` (`30`); and `13` matches no `case` when there is no `default`, leaving `days` at its starting value `31`.

</details>

**2. What does** `countdown.cpp` **print for** `3`**, for** `0`**, for** `5`**, and for** `-1`**?**

<details class="answer">
<summary>Follow `[[fallthrough]]` down to the first `break;`</summary>

For `3`: `three`, `two`, `one`, `go!` on four lines. For `0`: `go!` only (`case 0:` hits `break;` before `default:`). For both `5` and `-1`: `start at 3 or less` via `default:`.

</details>

**3. What does** `calc.contest.cpp` **print for** `7/2` **(no spaces),** `-7 % 2`**,** `0 / 0`**, and** `2 ^ 3`**?**

<details class="answer">
<summary>Check token reading, sign of `%`, the guard clause, and `default:`</summary>

`3`, `-1`, `DIVISION BY ZERO`, and `UNKNOWN OPERATOR`. `>>` splits `7/2` into `7`, `'/'`, `2`; `-7 % 2` keeps the dividend's sign (`-1`); `b == 0` with `'/'` hits the guard before the `switch`; and `'^'` lands in `default:`.

</details>

**4. A grid walker runs this** `switch` **(notice line 3 has no** `break;`**) with** `dx = 0, dy = 0` **at the start:**
```text
switch (c) {
    case 'N': case 'n': dy = 1; break;
    case 'E': case 'e': dx = 1;
    case 'S': case 's': dy = -1; break;
}
```
**What is** `(dx, dy)` **after** `c = 'n'`, `c = 'E'`, `c = 'S'`, **and** `c = 'x'`?

<details class="answer">
<summary>Trace `'E'` after `dx = 1;` runs</summary>

`'n'` gives `(0, 1)`. `'E'` sets `dx = 1`, then falls through `case 'S':` and sets `dy = -1` too, giving `(1, -1)` (a diagonal move instead of East!). `'S'` gives `(0, -1)`. `'x'` matches nothing and there is no `default`, so `(dx, dy)` stays `(0, 0)`.

</details>

**5. Does** `switch (c) { case 'A': cout << 1; break; case 65: cout << 2; break; }` **compile? Why or why not?**

<details class="answer">
<summary>What integer value does `'A'` have?</summary>

On the ASCII-compatible system used here, the compiler rejects the duplicate case. The character literal `'A'` has value 65, so both labels select the same value after conversion. The compiler compares those values even when the labels are written differently.

</details>

**6. Why does** `case '+': { long long sum = a + b; cout << sum << "\n"; break; }` **compile when** `case '*':` **follows below it, whereas removing the inner** `{ }` **fails?**

<details class="answer">
<summary>Where does `sum` stay in scope in each version?</summary>

Without `{ }`, `sum`'s scope reaches the end of the entire `switch` block, so jumping to `case '*':` enters `sum`'s scope while skipping its initialisation. With `{ }`, `sum` lives and dies inside `case '+':`, so `case '*':` is completely outside `sum`'s lifetime.

</details>

### Change one thing

Suppose the month input `m` is **not** guaranteed to lie in `1..12`. Now the task asks you to print `-1` whenever `m` is outside `1..12`. How must `month.teach.cpp` and `month.contest.cpp` change?

Neither version can leave the seven 31-day months to `default:` or to pre-initialisation any more. `default:` now has to separate valid 31-day months from bad inputs like `0` or `15`. List the seven 31-day months on their own stacked line: `case 1: case 3: case 5: case 7: case 8: case 10: case 12: days = 31; break;`. Keep `case 4: case 6: case 9: case 11:` and `case 2:`, and set `default: days = -1;`. Tested on months `0, 2, 11, 12, 15` in year `2024`, the updated `switch` printed `-1, 29, 30, 31, -1`.
