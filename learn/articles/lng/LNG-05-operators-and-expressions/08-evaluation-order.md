---
id: LNG-05.08
title: "Evaluation order"
level: L1
hard: false
prereqs: ["LNG-05.05", "LNG-05.07"]
cues: ["order of evaluation", "function arguments order", "f(read(), read()) wrong order", "undefined behaviour", "i++ + i++", "operation may be undefined warning", "-Wsequence-point", "sequence point", "comma operator", "a[i, j]", "update two variables at the same time", "use the old value", "simultaneous update", "swap two variables bug", "LLONG_MIN / -1", "shift count too large", "side effects"]
---

> [!story] 10 minus 3 is −7
> A friend wrote a program that reads pairs of numbers and prints the first minus the second. To keep it short, they wrote a tiny function `read()` that reads one number, and then a single line: `difference(read(), read())`. On the input `10 3` the program prints −7. They swear it printed 7 on the school computer last week. Both computers did nothing wrong. How can that be?

The line reads two numbers, but C++ never promised **which** of the two `read()` calls happens first. This compiler called the right one first. It got 10, and the left one got 3. So it computed 3 − 10. Another compiler may do it the other way round, and both follow the rules.

Precedence ([[LNG-05.03]]) decides how a line is grouped. This section is about something different: the **order in time** in which the parts of one line are calculated. Most of the time it doesn't matter. It matters as soon as one part of a line changes something that another part of the same line reads.

### The picture

> [!picture] Two people writing on one whiteboard
> Two people stand at a whiteboard that holds some numbers. Each has a job: "replace this number by a new one". If one of them wipes a number and writes a new one before the other has read it, the second person works with the new number, not the old one. Nobody has said who goes first.
>
> | At the whiteboard | In the program |
> |---|---|
> | The numbers on the board | The variables |
> | One person's job | One part of a line, or one line |
> | Wiping a number and writing a new one | Changing a variable |
> | Reading a number that was already changed | Using the new value when you wanted the old one |
> | Nobody has said who goes first | C++ does not promise an order |
> | A photo of the board before anyone writes | Saving the old values into extra variables first |

### Lines go in order, parts of a line often don't

Separate statements, separate lines ending in `;`, always run from top to bottom. Inside one line, C++ keeps much more freedom. The program below records in which order this compiler called three small functions A, B and C:

{{trace: LNG-05/order.trace.md}}

- `A() + B() * C()`: the multiplication is grouped first, but the compiler still called A first. Grouping is not timing.
- `both(A(), B())`: this compiler calculated the second argument first. That is the friend's bug.
- `max(A(), B())`: the same, B before A. `max` is a function too.
- `cout << A() << B()`: A first. Since C++17 the chain `<<` is promised to go from left to right. So is `cin >> a >> b`.
- `A() && B()`: only A, because A was false and `&&` stops ([[LNG-05.07]]). `&&`, `||` and `? :` always calculate their first part first.

In C++17 and later, assignment evaluates the right operand before the left. Built-in `&&`, `||` and the comma operator evaluate the left operand first. A comma separating function arguments is different. In `both(A(), B())`, either argument can go first, but one finishes before the other begins. By contrast, built-in `+` and `*` do not sequence their operands. This difference matters when both operands access the same variable [[book:TOUR:ch01.xhtml|§1.4.1]].

> [!why] Why C++ leaves the order open
> Not promising an order lets the compiler choose the fastest one for each machine. A Tour of C++ names two reasons in one line: history, and optimisation. For programs where no part changes anything, any order gives the same answer, so nothing is lost. The cost is only for lines with side effects, and the fix is to keep side effects out of them.

### Example 1 · Two reads in one call

**The task.** Read t, then t pairs of numbers. For each pair print the first minus the second. (1 ≤ t ≤ 10^5, all numbers between −10^9 and 10^9)

```input
2
10 3
4 9
```

```output
7
-5
```

Here is the friend's version. `read()` is a small function that reads one number and gives it back. Functions get their own article, LNG-09. For now, read `read()` as "the next number of the input":

{{code: LNG-05/gap-bug.cpp region=bug}}

{{trace: LNG-05/gap-bug.run.md}}

> [!pause] Before you fix it
> In the second pair, which number did the left argument receive? Use the first pair to decide.

The left argument received 9 and the right one received 4, so 9 − 4 = 5. The compiler read the right argument first every time. The fix is to give each read its own line. Separate statements always run in order:

{{code: LNG-05/gap.teach.cpp region=gap}}

The contest version doesn't need the function at all. `cin >> a >> b` is a chain of `>>`, which goes from left to right:

{{code: LNG-05/gap.contest.cpp region=gap}}

**The lesson is wider than input.** Any function that changes something, prints, or reads input is a side effect. Modern C says: functions that are called inside an expression should not have side effects [[book:MC:53|(MC, p. 41)]]. Then the order can't matter.

### One variable changed twice

In `int x = i++ + i++;`, both operands modify `i` and the built-in `+` imposes no order between those modifications. They are **unsequenced**, so the behaviour is undefined. Moving the second operand onto another physical line would change nothing. Here is the warning from the sample build with `-Wall`.

{{trace: LNG-05/twice.diag.md}}

On this machine it printed `11 7`. That number is not an answer you can learn. It is what this compiler happened to do. Undefined behaviour means the program may give a different result with other flags, another compiler version, or just after an unrelated change elsewhere. You can't test your way out of it, because a passing test proves nothing about the next run.

The rule of thumb from Modern C: **change at most one variable in a line, and if you change it, don't read it anywhere else in that line** [[book:MC:50|(MC, p. 38)]]. `i++;` alone is fine. `x = i + 1;` is fine. `a = i++ * i;` is not.

Since C++17, `cout << x << x++` evaluates the insertions from left to right. With `x = 3` it prints `33` and leaves `x = 4`. The compiler used here still issues a warning. Writing `cout << x << x;` followed by `++x;` makes the timing explicit.

### Example 2 · Two tanks swap water

**The task.** Two water tanks hold a and b litres. Every hour, both tanks pour half of their water, rounded down, into the other tank, at the same moment. How much is in each tank after the given number of hours? (0 ≤ a, b ≤ 10^18, 0 ≤ hours ≤ 50)

```input
10 4 1
```

```output
7 7
```

By hand: tank A gives 5 and keeps 5, tank B gives 2 and keeps 2. Then A has 5 + 2 = 7 and B has 2 + 5 = 7. 14 litres before, 14 after.

> [!pause] Two lines, one after the other
> Someone writes `a = a - a / 2 + b / 2;` and then `b = b - b / 2 + a / 2;`. What does it print for the sample?

{{code: LNG-05/tanks-bug.cpp region=bug}}

{{trace: LNG-05/tanks-bug.run.md}}

7 and 5. Two litres vanished. The lines run in the right order, and that is exactly the problem. When the second line reads `a / 2`, a is already the new 7, so it adds 3 instead of 5. The person at the whiteboard wiped the 10 before the other person read it.

![Two lanes. Top, correct: from a = 10 and b = 4, both halves 5 and 2 are saved first, and both tanks end with 7, 14 litres, nothing lost. Bottom, wrong: the first line makes a = 7 and the old 10 is gone. The second line computes b = 4 - 2 + 3 and gives 5: two litres vanished.](img/tanks.svg)

The fix is the photo of the whiteboard: save what you need from the old values before you change anything.

{{code: LNG-05/tanks.teach.cpp region=tanks}}

> [!why] Why no water can get lost now
> A changes by fromB − fromA, and B changes by fromA − fromB. These two changes add up to exactly 0. So a + b stays the same every hour, whatever the values. In the buggy version the second change was computed from a new value, and the two changes no longer cancelled. A quantity that never changes, like the total water here, is called an **invariant**. Checking it is a quick test for any "at the same time" update: print a + b before and after.

The contest version calculates both new values from the old ones into a `pair`, two values held together, and then copies both back at once with `tie`. Pairs come in LNG-14. Here, read the two lines as "work out both, then store both":

{{code: LNG-05/tanks.contest.cpp region=tanks}}

**The sizes.** The total never changes, and it is at most 2·10^18. That fits into a `long long`.

### The comma operator

A comma between two expressions is an operator too. It calculates the left side, throws it away, and gives the right side [[book:MC:52|(MC, p. 40)]]:

{{trace: LNG-05/comma.diag.md}}

`int x = (3, 8);` stores 8. The trap is a grid written like in maths: `grid[i, j]` is not row i, column j. It is `grid[j]`. With a vector of 10, 20 and 30, `v[0, 2]` printed 30. Since C++20 the compiler at least warns: "top-level comma expression in array subscript is deprecated". Commas in a function call or in a declaration like `int a, b;` are not the operator. They only separate things. Grids come in LNG-12, with the right syntax `grid[i][j]`.

### More undefined behaviour

The double change is not the only line that C++ gives no promise for. These are the ones that beginners meet:

| What happens | Example | Seen here |
|---|---|---|
| A variable changed twice, or changed and read | `i++ + i++` | printed `11 7`, with a warning |
| Division or remainder by 0 | `17 % k` with k = 0 | the program stopped ([[LNG-05.02]]) |
| The smallest number divided by −1 | `LLONG_MIN / -1` | the program stopped |
| A shift by the width of the type or more | `one << 40` for an `int` | printed 0, with a warning |
| A whole-number overflow | `INT_MAX + 1` | see [[LNG-04.03]] |

The checking build from [[LNG-01.05]] stops the program with "Illegal instruction" for the division and the shift as well as for overflow. That is why every stress test in Learn runs with it.

### What it costs

Saving old values in extra variables costs nothing you can measure. Two plain lines are never slower than one clever line. The cost of the clever line is a bug that may only appear on the judge.

### Where the picture breaks

- People at a whiteboard see each other and can wait. Inside one line, the compiler gives no promise at all, and two runs may even differ.
- At a whiteboard, a clash gives a wrong number. Undefined behaviour can do worse: the compiler is allowed to assume it never happens, and to build the rest of the program on that assumption.
- Lines in a program are not people working at the same time. They take turns, top to bottom. The tanks bug happened because they took turns.

### Seven small failures

> [!watch] Two reads in one call
> `difference(read(), read())` printed −7 for `10 3`. Read into named variables on separate lines.

> [!watch] The second line sees the new value
> Two tanks with 10 and 4 ended with 7 and 5. Save `a / 2` and `b / 2` before changing either.

> [!watch] A swap in two lines
> `a = b; b = a;` with 1 and 2 gives 2 and 2. Use a third variable, or `swap(a, b)`.

> [!watch] Changing a variable twice in one line
> `i++ + i++` has no fixed meaning in C++. It printed `11 7` here, and another compiler may print something else. Such a line can be right on your computer and wrong on the judge. Use one change per line.

> [!watch] A comma in the square brackets
> On paper you write (0, 2) for row 0, column 2. `v[0, 2]` calculates 0, throws it away and takes `v[2]`, a complete row. From C++23 on it means something else again. For a grid, write `v[0][2]`.

> [!watch] The smallest number by −1
> `LLONG_MIN / -1` would be 9,223,372,036,854,775,808, one more than the largest `long long`. There is no wrong number to see: the program stopped. The same happens with `%`. Such a pair can come only from extreme inputs. Test for the divisor −1 separately, and compute `-a` only if `a` is not the smallest value.

> [!watch] Shifting further than the box is wide
> An `int` has 32 bits. `one << 40` with an `int` has no fixed result and printed 0 here. It does not help to store the result in a `long long` afterwards. The **left** number must be wide: `1LL << 40` gives 1099511627776.

### Check yourself

**1. Is the order of** `f() + g()` **promised? And of** `f() && g()`**?**

<details class="answer">
<summary>Which operators are on the short list?</summary>

`f() + g()`: no, either may be called first. `f() && g()`: yes, f first, and g only if f was true.

</details>

**2. Find the bug:** `a = b; b = a;` **should swap a = 1 and b = 2.**

<details class="answer">
<summary>What is in a when the second line runs?</summary>

The first line wipes the 1, so both end as 2: the program printed `22`. Save one value first: `int old = a; a = b; b = old;`, or write `swap(a, b);`.

</details>

**3. True or false:** `p && q++` **always adds 1 to q.**

<details class="answer">
<summary>Is the right side always calculated?</summary>

False. If p is false, `&&` never calculates `q++`. For p = false the program printed q = 0 afterwards. A side effect inside `&&` or `||` may or may not happen, which is one more reason to keep it out.

</details>

**4. Which of these lines are fine?** (a) `i = i + 1;` (b) `x = i++ * i;` (c) `total += price;` (d) `cout << x << ++x;`

<details class="answer">
<summary>Does one line change a variable that it also reads elsewhere?</summary>

Assuming the arithmetic fits, (a) and (c) are defined. In (b), the multiplication leaves the modification of `i` unsequenced relative to the other operand’s read of `i`. That is undefined behaviour. In (d), C++17 sequences the first insertion before the increment. Starting at 3, it prints `34` and leaves `x = 4`.

</details>

**5. What does** `int x = (5, 9);` **store?**

<details class="answer">
<summary>What does the comma operator give?</summary>

9. The left side 5 is calculated and thrown away. The compiler warns that it has no effect.

</details>

**6. Explain in three sentences why the two tanks need the old values.**

<details class="answer">
<summary>When does the second tank look at the first?</summary>

Both tanks pour at the same moment, so both amounts must come from the water before the hour. If you change a first, the line for b sees the new a. Saving both halves first is like taking a photo of the board before anyone writes.

</details>

### Change one thing

In Example 2 there are now **three** tanks in a ring. Every hour, each tank pours half of its water into the next one: A into B, B into C, C into A, all at the same moment. For 9, 4 and 6 litres, what is in each after one hour?

The same fix works: take the photo first. Save `g1 = a / 2`, `g2 = b / 2` and `g3 = c / 2`, then change all three: a gets g3 and loses g1, and so on. The program printed 8, 6 and 5. The total is 19, as before the hour. However many tanks there are, the rule stays the same: first read everything that the update needs, then write.
