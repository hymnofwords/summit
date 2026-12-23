---
id: LNG-05.03
title: "Precedence"
level: L1
hard: false
prereqs: ["LNG-05.01"]
cues: ["operator precedence", "which operator first", "order of operations C++", "brackets parentheses", "a + b / 2 wrong average", "a / b * c", "left to right", "right to left assignment", "suggest parentheses warning", "1 << n - 1", "n & 1 == 0", "cout << a < b error", "&& before ||", "two taps fill a bath", "formula gives wrong answer"]
---

> [!story] The bath that fills too slowly
> Tap A fills a bath in 12 minutes. Tap B, a smaller one, needs 6 minutes. With both open, the bath is full in 4 minutes. You checked it on paper with the formula a · b / (a + b). Then you type `a * b / a + b`, and the program says 12 minutes. That is slower than tap B alone. What did C++ do with your formula?

C++ did exactly what you typed, and you typed something else. Without the brackets, it computed `a * b / a`, which is 6, and **then** added b. On paper the long fraction bar groups `a + b` for you. In one line of code nothing groups it, unless you write the brackets.

Every expression with more than one operator raises the question: which bench works first? C++ answers it with fixed rules. This section shows the rules, the few you need every day, and the places where they surprise people.

### The picture

> [!picture] An emergency room
> Patients are not treated in the order they come in. A nurse decides how urgent each case is. The most urgent are treated first. Among cases that are equally urgent, the one who came first goes first.
>
> | The emergency room | An expression |
> |---|---|
> | The urgency of a case | The **precedence** (rank) of an operator |
> | `*`, `/`, `%` are more urgent than `+`, `-` | They are done first |
> | Equally urgent cases, in order of arrival | Equal ranks are done from left to right |
> | A patient brought straight in by the chief doctor | Brackets: done before everything around them |
> | The discharge desk at the very end | Assignment `=`: the result is stored last |

### How C++ reads a line

Here is one set of values, a = 20, b = 2 and c = 5, and several ways to combine them. The middle column shows where C++ puts the invisible brackets. The program printed the values.

{{trace: LNG-05/readings.trace.md}}

Go through it row by row.

- `a + b * c` **is 30.** Times is more urgent than plus, so 2 · 5 is done first. If you want the sum first, write `(a + b) * c`, which is 110.
- `a / b * c` **is 50, not 2.** `/` and `*` have the same rank, so they go from left to right: 20 / 2 is 10, then times 5. If you mean "a divided by the product", you need `a / (b * c)`.
- `a - b - c` **is 13.** Left to right again: (20 − 2) − 5. It is not 20 − (2 − 5), which would be 23.
- `a % c + b` **is 2.** `%` has the rank of times and divide. 20 % 5 is 0, then plus 2.
- `-a % 3` **is −2.** A minus in front of one number is more urgent than anything with two numbers. So it is (−20) % 3, and the remainder takes the sign of −20 ([[LNG-04.04]]).

### The ranks you need

![Seven ranks from top to bottom: brackets; operators on one value such as !x, -x and ++x; times, divided and rest; plus and minus; comparisons; and then or; and last the assignments and the operator with ? and :. Inside one rank the order is left to right, assignments go right to left.](img/ranks.svg)

The full C++ table has about 17 ranks, and nobody learns it by heart. These seven cover almost every line you will write in a contest:

1. **Brackets** first, always.
2. **One-value operators**: `-x`, `!x`, `++x`. They stick to the value next to them.
3. **Times, divided and rest**: `*`, `/`, `%`, from left to right.
4. **Plus and minus**: `+`, `-`, from left to right.
5. **Comparisons**: `<`, `<=`, `>`, `>=`, then `==` and `!=`. All arithmetic is done before any comparison, so `a + 1 < b * 2` compares two finished sums.
6. **And, then or**: `&&` before `||`. "And" binds more strongly than "or" ([[LNG-05.07]]).
7. **Storing the result**: `=`, `+=` and the other assignments, and `? :`. They come last, and they go **from right to left**. That is why `x = y = 5;` stores 5 in y first and then in x.

> [!booknote] Where the full tables are
> Modern C sorts all operators into three tables, by what they work on: values, objects such as variables, and types [[book:MC:47|(MC, pp. 35–36)]]. A Tour of C++ lists the arithmetic, comparison and logical operators in one place, section 1.4.1. For the complete rank list, cppreference.com has a page called "C++ Operator Precedence". Bits operators like `&`, `|`, `^` and `<<` have ranks of their own. BITS-01 covers them.

### Example 1 · Two taps

**The task.** Tap A alone fills a bath in a minutes, tap B alone in b minutes. Both are opened at the same time. After how many whole minutes is the bath full? Round down. (1 ≤ a, b ≤ 10^9)

```input
12 6
```

```output
4
```

**Where the formula comes from.** In one minute, tap A fills 1/a of the bath and tap B fills 1/b. In t minutes together they fill t/a + t/b. The bath is full when that reaches 1. Multiply both sides by a · b: t · b + t · a = a · b. So t = a · b / (a + b).

For 12 and 6: 72 / 18 = 4. Check: in 4 minutes tap A fills 4/12, a third, and tap B fills 4/6, two thirds. Together that is the whole bath.

> [!pause] Three ways to type it
> Predict the values of `a * b / (a + b)`, `a * b / a + b` and `a * b / a * b` for a = 12 and b = 6.

4, 12 and 36. Only the first is the formula. The second divides by a alone and adds b afterwards. The third works strictly from left to right: 72 / 12 = 6, then 6 · 6.

{{code: LNG-05/taps.teach.cpp region=taps}}

The brackets around `a + b` are the long fraction bar from paper. Here is the same with the bracket missing:

{{code: LNG-05/taps-bug.cpp region=bug}}

{{trace: LNG-05/taps-bug.run.md}}

**Why multiply first.** Whole division cuts the fraction off. If you divided first, a / (a + b) would always be 0, because a is smaller than a + b. So: multiply, then divide once, at the end ([[LNG-04.04]]).

**The sizes.** a · b can be 10^18. That fits into a `long long`, but not into an `int`. a + b is at most 2·10^9, which also needs the `long long`.

The contest version splits the work into two lines. The second one is a compound division:

{{code: LNG-05/taps.contest.cpp region=taps}}

`minutes /= a + b` divides by the whole sum. An assignment has the lowest rank of all, so everything on its right is finished first. `x /= a + b` always means `x = x / (a + b)`. [[LNG-05.05]] has more on these operators.

> [!why] Why the rounded-down answer is right
> We want the largest whole t for which the bath is not yet overfull: t/a + t/b ≤ 1, which is the same as t · (a + b) ≤ a · b. Whole division a · b / (a + b) gives exactly the largest t with t · (a + b) ≤ a · b. That is what "how many times does a + b fit into a · b" means. The stress test checks this against a different method: a search for the largest t that still fits, with 128-bit products so that nothing can overflow.

### The traps

Most precedence mistakes come from four places.

**Mixing bits and arithmetic.** `1 << n - 1` looks like "2 to the n, minus 1". Shifts are weaker than minus, so C++ computes n − 1 first:

{{code: LNG-05/shift.cpp region=shift}}

{{trace: LNG-05/shift.run.md}}

For n = 5 the first is 1 << 4, which is 16. The second is 31. When you mix `<<`, `>>`, `&`, `|` or `^` with anything else, use brackets. Always.

**Bits and comparisons.** `n & 1 == 0` was meant as "n is even". `==` is stronger than `&`, so it is `n & (1 == 0)`, which is `n & 0`, which is always 0. The compiler warns you, if you ask for warnings with `-Wall`:

{{trace: LNG-05/mixed.diag.md}}

The same program has a second warning. `weekend || holiday && rain` reads as `weekend || (holiday && rain)`, because `&&` is stronger. If you meant "(weekend or holiday) and it rains", you need the brackets. For a weekend with no rain, the two readings give 1 and 0. The warning "suggest parentheses" never means that your code is wrong. It means the compiler is not sure that you know the rule. Add the brackets, even when the code is right. The next reader is not sure either.

**Printing a comparison.** `<<` for output is the same operator as the bit shift, with the same rank. It is stronger than `<`. So `cout << a < b` is read as `(cout << a) < b`, which makes no sense. These are the first lines of what the compiler printed:

```text
shown.cpp:7:15: error: no match for 'operator<' (operand types are
    'std::basic_ostream<char>' and 'int')
    7 |     cout << a < b;
      |     ~~~~~~~~~ ^ ~
shown.cpp:7:15: note: there are 59 candidates
```

The whole message is 467 lines long, a list of every `<` the compiler tried. Only the first line matters: it tried to compare the output stream with b. Write `cout << (a < b)`. The same goes for `cout << (x & 1)` and for the operator with `?` and `:`.

**Long formulas without names.** `a + b / 2` is not the average of a and b. It is a plus half of b. When a formula has more than two operators, either add brackets or give the middle results their own names, as in [[LNG-05.01]].

### When brackets help, and when they don't

Brackets cost nothing at run time. The compiler turns `(a * b) + c` and `a * b + c` into the same machine code. So the rule is simple: **if you have to stop and think about the order, add brackets.**

Some brackets are pure noise. `(a * b) + c` adds nothing a reader would miss, because everybody knows times before plus. `((a + b))` is noise twice. A good habit sits in between:

- No brackets for `*` and `/` before `+` and `-`.
- Brackets for every mix of `&&` and `||`.
- Brackets for every bit operator.
- Brackets around a comparison inside `cout`, and around a formula in a division, as in `/ (a + b)`.

### What it costs

Nothing at run time: precedence is decided when the program is compiled. It only changes what is computed. A wrong order doesn't make a program slower. It makes it wrong, and often only for some inputs, as with the average of a and b when b is odd. That is why the stress test for Example 1 compares against a second method on 1000 random inputs.

### Where the picture breaks

- A real nurse can change their mind when a patient gets worse. The rank table is fixed. C++ never looks at the values to decide the order.
- In an emergency room, arrival order is always the tie-break. Assignments break the rule: `x = y = 5` goes from right to left.
- Precedence decides how a line is **grouped**. It does not always decide which part is **calculated** first. In `f() + g() * h()`, the multiplication is grouped first, but C++ may still call `f()` first. [[LNG-05.08]] is about that.

### Seven small failures

> [!watch] The fraction bar forgotten
> `a * b / a + b` for 12 and 6 gives 12. Write `a * b / (a + b)`, which gives 4.

> [!watch] Dividing by a product without brackets
> You want 20 divided by `2 · 5`, that is 2. `20 / 2 * 5` goes from left to right: first 10, then 50. On paper everything below the fraction bar belongs together. In code, only brackets say that: `20 / (2 * 5)`.

> [!watch] The average of two
> `a + b / 2` with 3 and 5 is 5. Write `(a + b) / 2`, which is 4.

> [!watch] A shift together with a minus
> For n = 5 you want `2^5 − 1 = 31`. But minus is calculated before `<<`, so `1 << n - 1` is `1 << 4`, which is 16. Put the shift into brackets: `(1 << n) - 1`.

> [!watch] Testing "even" with a single `&`
> `==` is calculated before `&`. So `n & 1 == 0` means `n & (1 == 0)`, that is `n & 0`, and this is always 0, "false". No number is ever even. Write `(n & 1) == 0` or `n % 2 == 0`.

> [!watch] And with or
> `weekend || holiday && rain` means `weekend || (holiday && rain)`. For weekend true and rain false it gives 1, while `(weekend || holiday) && rain` gives 0.

> [!watch] A comparison directly in `cout`
> `cout << a < b;` first prints `a` and then tries to compare `cout` with `b`. The compiler answers with a long error message about `operator<`. Brackets help: `cout << (a < b);` prints 1 or 0.

### Check yourself

**1. Predict the output of** `cout << 2 + 3 * 4 - 6 / 2;`**.**

<details class="answer">
<summary>Which two operations happen before any plus or minus?</summary>

It prints 11. The expression groups as `(2 + (3 * 4)) - (6 / 2)`, giving `14 − 3`. Precedence determines the grouping. The result does not depend on whether the multiplication or the division is evaluated first.

</details>

**2. Where does C++ put the brackets in** `10 - 4 + 3`**? What is the value?**

<details class="answer">
<summary>Same rank, so which direction?</summary>

`(10 - 4) + 3`, which is 9. Minus and plus have the same rank and go from left to right. 10 − (4 + 3) would be 3.

</details>

**3. Find the bug:** `int average = a + b + c / 3;` **for a = 4, b = 7, c = 9.**

<details class="answer">
<summary>Which number is divided?</summary>

Only c is divided: 4 + 7 + 3 = 14. The average is `(a + b + c) / 3`, which is 20 / 3 = 6 with whole numbers.

</details>

**4. True or false:** `a * b / c` **and** `a * (b / c)` **always give the same result for whole numbers.**

<details class="answer">
<summary>Try 3, 5 and 2</summary>

False. `3 * 5 / 2` is 15 / 2 = 7. `3 * (5 / 2)` is 3 · 2 = 6, because 5 / 2 already lost its half. With decimals the two would agree, up to tiny rounding. With whole numbers, the position of the division matters.

</details>

**5. What does** `cout << (!x == 0);` **print for x = 3?**

<details class="answer">
<summary>Which operator touches x first?</summary>

1. `!` is a one-value operator, so it goes first: `!3` is false, which is 0. Then `0 == 0` is true, printed as 1. You probably meant `!(x == 0)`, which here is also 1, but for a different reason. For x = 0 the two still agree. The line is confusing, not wrong. Write `x != 0` instead.

</details>

**6. Explain in three sentences why** `minutes /= a + b;` **divides by the whole sum.**

<details class="answer">
<summary>Where does /= stand in the ranks?</summary>

`/=` is an assignment, and assignments have the lowest rank. So everything on the right, `a + b`, is finished before the assignment works. The line means `minutes = minutes / (a + b)`.

</details>

### Change one thing

In Example 1, a third tap joins, which needs c minutes alone. In t minutes the three taps fill t/a + t/b + t/c. Multiply everything by a · b · c, and the time becomes a · b · c / (a · b + b · c + c · a).

For 12, 6 and 4 that is 288 / 144 = 2 minutes. Now look at the sizes. With a, b and c up to 10^9, the product a · b · c can be 10^27, and that is far past the 9.2·10^18 of a `long long`. With limits up to 10^6, it is at most 10^18 and fits. The formula hardly changed, but the type it needs did. Every time a formula grows, check the largest middle value again ([[LNG-04.03]]).
