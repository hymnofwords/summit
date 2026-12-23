---
id: LNG-06.02
title: "Nesting"
level: L1
hard: false
prereqs: ["LNG-06.01"]
cues: ["nested if", "if inside if", "decision tree", "dangling else", "-Wdangling-else", "nested if vs &&", "flattening nested ifs", "early return", "guard clauses", "return 0 early exit", "comparing dates", "year month day tie-breaking", "yyyymmdd packing"]
---

> [!story] The thermostat that turned the heating on
> A room thermostat runs one rule. If the heating is on and the room is warmer than 22 degrees, turn the heating off. If the heating is off, turn it on. At 19 degrees, with the heating already running, nothing should happen. Look at the code below and predict what it prints.
>
> {{code: LNG-06/dangling.cpp region=bug}}

It prints `turn the heating on`, even though `heating` is `true`:

{{trace: LNG-06/dangling.run.md}}

The `else` sits under `if (heating)` on the page, so your eyes pair them together. The compiler ignores the spaces at the start of each line. It pairs `else` with the nearest `if` that does not yet have one, which is `if (temp > 22)`. Because 19 is not above 22, that inner `if` takes its `else` and asks for the heating to come on again.

Putting one `if` inside another is called **nesting**. You need it whenever a second question only makes sense after the first answer is known. This section shows how a tree of questions works, and how braces keep every `else` on the right branch. It also shows when `&&` can flatten the tree, when `&&` changes the meaning, and how early exits stop deep code from drifting across the page.

### The picture

> [!picture] Railway junctions
> A main railway track reaches a set of points and splits into two branches. Further down the left branch sits a second set of points that splits that track again. A train sent down the right branch never reaches the second junction. It stays on its own track all the way to the buffer stop.
>
> | Railway junctions | Nested `if` statements |
> |---|---|
> | The first set of points | The outer `if` condition |
> | The left branch and the right branch | The outer `if` block and the outer `else` block |
> | A second set of points built on the left branch | An inner `if` placed inside the outer block |
> | A train on the right branch never meets the second junction | When the outer condition is false, the inner condition is never asked |
> | Each buffer stop at the end of a siding | One leaf of the tree: one final action or answer |

In [[LNG-06.01]] the questions formed one straight chain, like holes along a single track. Nesting builds a **tree** of questions. Each branch can ask follow-up questions that no other branch cares about.

### Who owns the `else`?

Any statement can sit inside the braces of an `if` or an `else`, including another `if`. Trouble starts only when the outer braces are left out, as in the thermostat story.

C++ uses one fixed rule: **an unbraced** `else` **always belongs to the closest unmatched** `if` **above it.** That mistake is old enough to have its own name, the **dangling** `else`. `-Wall` warns you the moment indentation and braces disagree:

{{trace: LNG-06/dangling.diag.md}}

Wrap the outer branch in braces, and the inner `if` is sealed inside its own box. Now the `else` cannot attach to `if (temp > 22)`, because that `if` ended at the closing brace above it:

{{code: LNG-06/dangling-fixed.cpp region=fixed}}

{{trace: LNG-06/dangling-fixed.run.md}}

At 19 degrees with the heating on, the outer condition is true. The inner condition `19 > 22` is false, and the inner `if` has no `else` of its own. Nothing is printed. Always put braces around an outer `if` whenever anything nested sits inside it.

### Example 1 · The museum ticket

**The task.** Read three whole numbers: `age` (0 ≤ `age` ≤ 120), `student` (1 if the visitor holds a student card, 0 otherwise), and `day` (1 for Monday through 7 for Sunday). Print the ticket price in euros from these rules:
- Children under 6 enter free (`0`).
- Young visitors from 6 to 17 pay `4` on every day of the week.
- Adults (18 and over) with a student card pay `5` on weekdays and `7` at weekends (`day` 6 or 7).
- Other adults aged 65 or over pay `7` on every day.
- All remaining adults pay `10` on weekdays and `13` at weekends.

Notice how the questions depend on each other. Nobody asks a four-year-old for a student card. Nobody asks a 15-year-old whether today is Saturday. Those follow-up questions exist only on the adult branch. Writing the outer split by age and nesting the adult rules inside `else` mirrors the ticket board directly:

{{code: LNG-06/museum.teach.cpp region=museum}}

![The museum price. Questions down the left: age under 6, age under 18, student, age 65 or more. Student and the last case each ask about the weekend. The path of a 30-year-old student on a Saturday is marked and ends at 7.](img/tree.svg)

Walk through how the code is organised. First `bool weekend = day >= 6;` turns the day number into a readable yes-or-no flag before any branch begins. Next, the outer `if / else if / else` divides visitors into under-6, under-18 and adults. Only inside the adult `else` do the follow-up branches appear: `student == 1` splits into weekend (`7`) and weekday (`5`), `age >= 65` gives `7` regardless of day, and the remaining adults split into weekend (`13`) and weekday (`10`).

Count the end boxes in the drawing. There are seven leaves, so there are seven distinct ways a visitor can get a price. Six different numbers appear (`0`, `4`, `5`, `7`, `10` and `13`), with `7` reached on two separate paths.

> [!pause] Trace two visitors before looking
> Follow the code for a 30-year-old student on Saturday (`30 1 6`), and then for a 70-year-old who also holds a student card on Tuesday (`70 1 2`). Which questions get asked for each, and what price comes out?

Here is the exact path taken for one visitor in each leaf, plus that 70-year-old student on the last row:

{{trace: LNG-06/museum.trace.md}}

And on the sample input `30 1 6`:

{{trace: LNG-06/museum.run.md}}

Look at the last row of the table. A 70-year-old with a student card on Tuesday pays `5`, not the senior price `7`. Inside the adult block, `if (student == 1)` is asked before `else if (age >= 65)`. On a weekday the student card is the better deal (`5` beats `7`). At a weekend both rules cost `7`. Putting `student == 1` first gives the visitor the cheaper ticket on every day of the week.

Can you write the same rules without nesting? Yes. Walk from the root of the tree to each leaf and join the conditions along that branch with `&&`:

{{code: LNG-06/museum.contest.cpp region=museum}}

> [!why] Why the flattened chain agrees with the tree on every visitor
> In the tree, a visitor reaches a leaf by answering every question on the path from the root in one exact way. They answer "no" to each earlier outer branch, then "yes" or "no" at each inner junction.
>
> - Take the leaf that pays `7` for a weekend student. In the tree, the visitor answered: not `age < 6`, not `age < 18`, `student == 1`, and `weekend`.
> - In the flat chain, lines 10 and 11 rule out `age < 6` and `age < 18`. Line 12 then tests `student && weekend`. Those are the exact same four conditions.
> - Line 13 next tests `else if (student)`. Because line 12 was false, we already know `!(student && weekend)`. If `student` is true on line 13, `weekend` has to be false. So line 13 catches weekday students and nobody else.
> - Continuing down the list, each `else if` inherits every "no" above it. It peels off one leaf of the tree from left to right. Weekday ordinary adults land at the bottom in `else price = 10`.
>
> Every visitor lands in one leaf of the tree and in the matching line of the chain. Both programs ran on 1,000 random visitors and 13 boundary cases. They printed the same price every time.

### Nested `if` versus `&&`

Looking at `museum.contest.cpp`, it is tempting to memorise a shortcut: "two nested `if`s are the same as one `if` with `&&`."

Without an `else`, that shortcut holds. `if (A) { if (B) { work(); } }` runs `work()` when both `A` and `B` are true. It skips `B` when `A` is false. `if (A && B) { work(); }` does the exact same thing by short-circuit evaluation ([[LNG-05.07]]).

Add an `else`, and the two programs split apart:

{{code: LNG-06/nest-and.cpp region=nest}}

{{trace: LNG-06/nest-and.trace.md}}

Look at row 3 (`member = 0`, `total = 6000`). The shop only wants to print `"gift"` or `"no gift"` for members. Non-members should see no member banner at all.
- In the **nested** version, `else` belongs to `if (total >= 5000)`, inside the member block. A non-member fails the outer check and skips both `"gift"` and `"no gift"`.
- In the `&&` version, `member == 1 && total >= 5000` is one combined test. When it is false, `else` runs. It runs when `total` was too small, **and** it runs when the shopper was not a member at all.

Keep the tree nested in three situations:
1. An inner `if` has an `else` that must **not** run when the outer condition is false.
2. Several inner branches share setup work that you compute after the outer `if` succeeds.
3. The problem itself is a hierarchy of tie-breakers, like the dates in the next example.

### Example 2 · Which date comes earlier?

**The task.** Read two valid calendar dates `d1 m1 y1` and `d2 m2 y2` (`1 <= d <= 31`, `1 <= m <= 12`, `1 <= y <= 9999`). Print `earlier` if the first date comes before the second, `later` if it comes after, or `same` if both dates are equal.

Beginners often try to join all three fields with `&&`, such as `y1 <= y2 && m1 <= m2 && d1 <= d2`. Try that on `31 12 2024` and `1 1 2025`. December (`12`) is bigger than January (`1`), and `31` is bigger than `1`. Because `m1 <= m2` fails, the test claims New Year's Eve 2024 is not earlier than New Year's Day 2025.

A calendar compares fields in **tie-break order**: year first, month second, day third. If the years differ, the year settles the answer on the spot. The months and days do not matter. You look at the month only when `y1 == y2`, and at the day only when `m1 == m2` as well:

{{code: LNG-06/dates.teach.cpp region=dates}}

> [!pause] Four pairs of dates
> Before looking at the table, trace how many `!=` checks run for `31.12.2024` vs `1.1.2025`, and how many run for `7.7.2025` vs `7.7.2025`.

{{trace: LNG-06/dates.trace.md}}

And on the sample input (`31 12 2024` and `1 1 2025`):

{{trace: LNG-06/dates.run.md}}

Notice the shape of `dates.teach.cpp`. Each outer branch checks `field1 != field2`. Inside it, a tiny `if / else` decides `<` versus `>`. Only an exact tie falls through to the next smaller unit. You will meet this same tie-breaking order again when comparing strings character by character and `pair` values in the structs and sorting articles (LNG-14 and LNG-15).

When the fields are small non-negative integers with fixed ceilings, a neat contest version packs all three fields into one eight-digit number `yyyymmdd`:

{{code: LNG-06/dates.contest.cpp region=dates}}

For `31 12 2024` and `1 1 2025`, `k1` is `20241231` and `k2` is `20250101`, so one `<` gives `earlier`.

> [!why] Why packing into `y * 10000 + m * 100 + d` never lets a day outweigh a month
> We want `k1 < k2` to hold if and only if the first date comes earlier on the calendar.
>
> - Look at the tail `100 * m + d`. Because `1 <= m <= 12` and `1 <= d <= 31`, the smallest tail is `100 * 1 + 1 = 101`. The largest tail is `100 * 12 + 31 = 1231`.
> - Take two dates in different years, say `y1 < y2`, so `y2 - y1 >= 1`. Even if date 1 has `1231` and date 2 has `101`, `k2 - k1 >= 10000 * 1 + (101 - 1231) = 8870 > 0`. A bigger year always makes `k` bigger.
> - Now suppose `y1 == y2` and `m1 < m2`, so `m2 - m1 >= 1`. The year parts cancel. Even if `d1 = 31` and `d2 = 1`, `k2 - k1 >= 100 * 1 + (1 - 31) = 70 > 0`. A bigger month always wins when the years match.
> - Finally, suppose `y1 == y2` and `m1 == m2`. Both the year and month parts cancel, leaving `k2 - k1 = d2 - d1`.
>
> Check the size too. For `y <= 9999`, the largest packed value is `99991231`, under `10^8`. That fits comfortably in a 32-bit `int` (up to `2.1 * 10^9`, [[LNG-04.02]]). Both versions agreed on all 1,000 random tests and 6 boundary pairs.

### Keeping nesting shallow: early exit

Sometimes a task has two or three awkward cases — zero people, a negative total, an impossible size — and one normal calculation when everything is valid. Wrapping each check in `if (...) { ... } else { ... }` pushes the normal calculation three or four levels deep to the right side of your screen.

Flip the checks around. Handle each bad or special case at the top, print its message, and leave `main` right away with `return 0;`:

{{code: LNG-06/early.cpp region=early}}

{{trace: LNG-06/early.run.md}}

These top-of-function checks are often called **guard clauses**. Once execution passes line 11, you know `people != 0` without opening an `else` block. Once it passes line 15, you also know `total >= 0`. Line 17 can divide `total / people` at the outer margin, completely flat and safe from division by zero.

One rule matters whenever you use `return 0;` as an early exit: `return 0;` **inside** `main` **stops the whole program.** That is right when the file has one test case. When an input holds `t` test cases in a loop ([[LNG-03.03]]), returning from `main` on test case 1 abandons test cases 2 through `t`. That is why [[LNG-02.03]] puts one test case inside a helper function `solve()`. Inside `solve()`, `return;` finishes only the current test case, and `main` moves on to the next one.

### What it costs

Call the depth $d$ the largest number of junctions on any single track from top to bottom. One run asks at most $d$ questions. `museum.teach.cpp` has depth 4, and `dates.teach.cpp` asks at most 3 `!=` checks plus one `<` check. Time and memory are both tiny: a handful of integer operations and a few variables on the stack.

The real cost grows with the **leaves**, not the depth. A binary tree of depth 3 can have up to $2^3 = 8$ leaves, and depth 4 up to 16. Every leaf is a separate code path where a wrong price or typo can hide until an input reaches that exact combination of answers. Before moving on from a nested `if`, count its leaves. Make sure you can name one test input for each ([[LNG-06.06]]).

### Where the picture breaks

- **Real rails show where every junction leads; indentation can lie.** On paper, lining `else` up with the outer `if` looks unambiguous. Without braces, the compiler wires that `else` to the inner junction instead.
- **Railway sidings stay separate; flattened branches can merge.** In `museum.contest.cpp`, two different tracks end at the same price (`7` for weekend students and `7` for seniors). Once earlier cases are ruled out, branches with equal answers can be merged with `||`, whereas physical tracks never overlap for free.
- **A train cannot vanish mid-track.** `return 0;` jumps straight out of `main` without running anything below it. That keeps guard clauses flat, but it cuts off later test cases if you use it directly inside a multi-case `main`.

### Seven small failures

> [!watch] The dangling `else`
> Without braces on `if (heating)`, the `else` attached to `if (temp > 22)` and printed `turn the heating on` at 19 degrees while the heating was already running. Always brace an outer `if`, and heed `-Wdangling-else` under `-Wall`.

> [!watch] Flattening `if` into `&&` when there is an `else`
> `if (member == 1 && total >= 5000)` sent non-members (`member = 0`, `total = 6000`) into `"no gift"`, whereas the nested `if` printed nothing for non-members. `&&` matches nested `if` only when there is no `else` (or when `else` truly applies to everyone who failed either half).

> [!watch] Comparing every field with `&&` instead of breaking ties
> Testing `y1 <= y2 && m1 <= m2 && d1 <= d2` claimed `31.12.2024` was not earlier than `1.1.2025`, because `12 <= 1` is false. Later fields may be compared only when all earlier fields are tied.

> [!watch] Packing fields with multipliers that are too small
> Using `y * 100 + m * 10 + d` gave `202421` for `1.2.2024` and `202425` for `15.1.2024`, claiming 1 February came before 15 January because `d = 15` spilled into the tens column of `m`. Multiply by `100` for two-digit fields (`y * 10000 + m * 100 + d`).

> [!watch] Asking a follow-up question before the outer filter
> Putting `if (student == 1)` above `if (age < 6)` charged `7` instead of `0` to a 4-year-old on Saturday when `student` was `1`. Check outer rules that apply regardless of card status first.

> [!watch] Leaving one leaf of the tree without an assignment
> Starting `int price = 0;` and writing `if (weekend) price = 13;` with no `else` for weekdays quietly gave a 40-year-old weekday adult a free ticket (`0`) instead of `10`. Trace every leaf and verify each one assigns the answer.

> [!watch] A guard block that forgets `return 0;`
> Printing `"nobody to share with"` for `100 0` without `return 0;` fell straight into `total / people` on the next line and crashed on division by zero. A guard only guards what is below it if it actually exits.

### Check yourself

**1. In** `museum.teach.cpp`**, what price is printed for a 70-year-old who holds a student card on Tuesday (**`70 1 2`**), and on Sunday (**`70 1 7`**)?**

<details class="answer">
<summary>Look at the order inside the adult branch</summary>

`5` on Tuesday and `7` on Sunday. Both visitors pass `age < 6` (no) and `age < 18` (no) and enter the adult `else`. Inside it, `if (student == 1)` comes before `else if (age >= 65)`, so the student branch runs both times: `5` on a weekday and `7` at the weekend.

</details>

**2. What does this unbraced snippet print for** `a = -1, b = 5`**, and for** `a = 1, b = -1`**?**
`if (a > 0) if (b > 0) cout << "both"; else cout << "a not positive";`

<details class="answer">
<summary>Which `if` owns the `else`?</summary>

For `a = -1, b = 5` it prints **nothing**. For `a = 1, b = -1` it prints `a not positive` — the exact opposite of what the message claims! The `else` belongs to `if (b > 0)`, so it runs only when `a > 0` is true and `b > 0` is false.

</details>

**3. In** `dates.contest.cpp`**, what are** `k1` **and** `k2` **for** `5 11 2024` **and** `30 10 2024`**, and what does the program print?**

<details class="answer">
<summary>Compute `y * 10000 + m * 100 + d` for each</summary>

The program prints `later`. The year contributes the same amount to both keys. November adds 100 more than October, while day 5 contributes 25 less than day 30. The net difference is 75, so `20241105 > 20241030`. Comparing days first would reverse the result.

</details>

**4. What does** `early.cpp` **print for** `-50 4`**, for** `7 0`**, and for** `-50 0`**? What changes on** `-50 0` **if you swap the two guard blocks?**

<details class="answer">
<summary>Which guard sits at the top?</summary>

It prints `a debt, not a share`, then `nobody to share with`, and for `-50 0` also `nobody to share with`. On `-50 0`, `people == 0` is checked first and returns immediately. If you swap the two guard blocks, `-50 0` hits `total < 0` first and prints `a debt, not a share` instead. Either order still returns before `total / people` can divide by zero.

</details>

**5. A small tree runs** `if (a) { if (b) cout << "X"; else cout << "Y"; } else { if (c) cout << "Z"; else cout << "-"; }`**. How many leaves does it have, and which variable's value never matters when** `a` **is** `1`**?**

<details class="answer">
<summary>Follow the `a == 1` branch</summary>

It has **4** leaves (`X`, `Y`, `Z` and `-`). When `a` is `1`, the program never enters the outer `else`, so `c` is never tested: `(1, 0, 0)` and `(1, 0, 1)` both print `Y`, and `(1, 1, 0)` and `(1, 1, 1)` both print `X`. Symmetrically, when `a` is `0`, `b` never matters.

</details>

**6. In** `museum.contest.cpp`**, line 12 tests** `else if (student && weekend)` **and line 13 tests** `else if (student)`**. Why doesn't line 13 need** `&& !weekend` **written out?**

<details class="answer">
<summary>What must be false if execution reaches line 13?</summary>

Line 13 is only reached when line 12 (`student && weekend`) was false. If `student` is true on line 13, the only way `student && weekend` could have been false is that `weekend` was false. The inherited "no" from line 12 supplies `!weekend` automatically.

</details>

### Change one thing

The museum changes its youth ticket: visitors aged 6 to 17 still pay `4` on weekdays, but now pay `5` at weekends. Where does that change go in both versions?

In the nested tree (`museum.teach.cpp`), only the `else if (age < 18)` branch changes. Instead of `price = 4;`, it grows an inner `if (weekend) price = 5; else price = 4;`. That splits one leaf into two, giving eight leaves in all, while every adult and under-6 branch stays untouched. In the flat chain (`museum.contest.cpp`), `else if (age < 18)` splits into two adjacent lines in narrowest-first order: `else if (age < 18 && weekend) price = 5;` followed by `else if (age < 18) price = 4;`. Tested on `(10, 0, 6)`, `(10, 0, 2)`, `(5, 0, 6)` and `(18, 0, 6)`, the updated rule printed `5`, `4`, `0` and `13`.
