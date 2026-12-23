---
id: LNG-04.04
title: "Whole division and decimal division"
level: L1
hard: false
prereqs: ["LNG-04.01"]
cues: ["integer division", "7 / 2 gives 3", "percentage is always 0", "remainder", "modulo", "negative remainder", "round to nearest integer", "floor and ceil", "double to int cuts", "average is wrong", "1.0 *", "division by zero", "seconds to hours and minutes"]
---

> [!story] The bar that never moves
> Your program copies 60 files and shows a progress bar. The formula is `done / total * 100`. After 15 files it says 0 percent. After 45 files it says 0 percent. After 59 files: still 0. Then the last file is copied, and it jumps to 100. What is wrong with the formula?

On paper, nothing. 45 / 60 is 0.75, and 0.75 · 100 is 75. But `done` and `total` are whole numbers, and in C++ a whole number divided by a whole number gives a whole number. The fraction is cut off. 45 / 60 is 0, and 0 · 100 stays 0.

So C++ has **two** divisions with the same sign `/`. Which one you get depends on the types of the two numbers. This section shows both, when you want which, and how to change from one to the other without losing anything.

### The picture

> [!picture] Eggs in boxes of six
> You have 23 eggs and boxes for six. You ask two different questions.
>
> | The eggs | The program |
> |---|---|
> | How many boxes are completely full? 3 | `23 / 6`, the whole division |
> | How many eggs are left over? 5 | `23 % 6`, the **remainder** |
> | Four boxes exactly full, nothing left | `24 / 6` is 4 and `24 % 6` is 0 |
> | Five eggs: no box is full | `5 / 6` is 0 and `5 % 6` is 5 |
> | Weighing: how much is 23 sixths? | `23.0 / 6`, the decimal division |

A box that is almost full doesn't count. That is why 59 / 60 is 0.

The two whole numbers belong together: full boxes times six, plus the rest, gives all the eggs. 3 · 6 + 5 = 23.

There is a third question: how many boxes do you need so that **all** eggs are packed? That is 4, one more than the full ones, because something is left over. This is called rounding up, or ceiling division. The article on operators (LNG-05) has a formula for it.

### Example 1 · Percent

The rule is the one from [[LNG-04.03]]. Only the two numbers next to the `/` decide.

- whole / whole: whole division
- as soon as one of them is a decimal: decimal division

Five ways to write the percentage:

> [!pause] Find the zeros
> done is 45 and total is 60. In which rows does the first step already give 0?

{{trace: LNG-04/order.trace.md}}

Row 1 cuts first and multiplies later. Row 2 multiplies first: 4500 / 60 is 75, and there is nothing to cut. Rows 3 and 4 use a decimal. Row 5 converts the result of the division, and that was 0 already.

**The task.** The first line has t (1 ≤ t ≤ 1,000). Each test case has `done` and `total` (0 ≤ done ≤ total ≤ 10^16, total ≥ 1). Print the percentage, rounded down to a whole number.

```input
4
45 60
1 3
999 1000
7 7
```

```output
75
33
99
100
```

{{code: LNG-04/progress.teach.cpp region=progress}}

999 of 1000 are 99.9 percent, and rounded down this is 99. Whole division gives exactly that.

Multiplying first has a price: the number gets larger before it gets smaller. 100 · 10^16 is 10^18, which fits into a `long long`. With `int` it goes wrong much earlier. For 30,000,000 of 40,000,000 I got −32 percent.

> [!why] Why multiplying first loses nothing
> Every cut throws away a part smaller than 1. If you cut first and then multiply by 100, the lost part is multiplied too, and the result can be wrong by almost 100. If you cut at the very end, the loss stays below 1. And this is the rounding that the task asks for.

So: **multiply first, divide last,** as long as the product fits.

### When you want the decimals

Make one of the two numbers a decimal, before the division:

| You write | Result for 7 and 2 |
|---|---|
| `a / b` | 3 |
| `1.0 * a / b` | 3.5 |
| `double(a) / b` | 3.5 |
| `a / 2.0` | 3.5 |
| `double x = a / b;` | x is 3 |

The last row is the stadium again. The box on the left is a `double`, but the division has no decimal next to it. The .5 was never calculated.

Watch formulas from the physics or maths book. `1 / 2 * g` is 0, and `4 / 3 * 3.0` is 3. Write `0.5 * g` and `4.0 / 3`.

### From a decimal back to a whole number

There are several ways, and they give different results:

{{trace: LNG-04/convert.trace.md}}

- `(int)x`, and also `int y = x;`, **cuts towards zero**. It removes everything after the point.
- `floor` goes down to the next whole number, `ceil` goes up. Below zero, "down" means further away from zero.
- `round` and `llround` go to the nearest whole number. A half goes away from zero. `llround` gives you a `long long` at once.

`int y = x;` happens without a message in the usual build. With `-Wconversion` the compiler says: "conversion from 'double' to 'int' may change value".

The value also has to fit. 3·10^9 from a `double` into an `int` gave me −2147483648.

Can you round to the nearest with whole numbers only? Yes: add half of the divisor before you divide. For positive numbers, `(a + b / 2) / b` does it. For 20, 21, 22, 23 eggs and boxes of six you get 3, 4, 4, 4. The 21 is exactly 3.5 boxes and goes up.

### Example 2 · The average frost

Below zero, whole division has a surprise.

> [!pause] −23 eggs
> 23 / 6 is 3, rest 5. What do you expect for −23 / 6? And what for −23 % 6?

{{trace: LNG-04/eggs.trace.md}}

−3.83 becomes −3. The cut goes **towards zero**, and that means upwards for negative numbers. The last column shows real rounding down. It differs whenever the number is negative and there is a rest.

![23 / 6 is cut from 3.83 to 3 and −23 / 6 from −3.83 to −3. Both cuts go towards zero. Rounding down would give −4.](img/cut.svg)

The remainder follows the first number: −23 % 6 is −5. The old rule still holds, −3 · 6 + (−5) = −23.

**The task.** n temperatures are given, whole numbers from −10^9 to 10^9 (1 ≤ n ≤ 2·10^5). Print their average, rounded **down**.

```input
2
-3 -4
```

```output
-4
```

The average is −3.5, and the next whole number below it is −4. Without care you get −3.

{{code: LNG-04/frost.teach.cpp region=frost}}

If the rest is negative, the cut went up by a part of 1, so take one away. For a positive sum, or with no rest, there is nothing to repair.

`floor(1.0 * sum / n)` gives the right answer here too. Decimals start to make mistakes when the numbers are very large, as you will see in [[LNG-04.05]]. The version with whole numbers is always exact.

The second solution repairs the rest and not the result:

{{code: LNG-04/frost.contest.cpp region=frost}}

### What the remainder is good for

`%` works with whole numbers only. Three uses come back all the time.

**Is it divisible?** `a % b == 0` means that nothing is left over.

**Splitting into units.** 7384 seconds are 2 hours, 3 minutes and 4 seconds:

{{code: LNG-04/snips.cpp region=seconds}}

**Going in a circle.** It is 3 o'clock, and you go back 5 hours. 3 − 5 = −2, and no clock shows −2.

{{code: LNG-04/hours.cpp region=hours}}

{{trace: LNG-04/hours.run.md}}

For positive `m`, take `r = x % m`. If `r < 0`, add `m` once [[book:CPH:17|(CPH, p. 7)]]. Check the remainder itself. For example, `-6 % 3` is already `0`. Adding three here would give `3`, outside the allowed range of `0, 1, 2`. The compact formula `(x % m + m) % m` gives the same answer when the addition fits.

The second line shows a classic trap. −7 is odd, but −7 % 2 is −1 and not 1. Test for odd with `x % 2 != 0`.

### Example 3 · Fair shares

23 chocolates for 6 children, as fairly as possible. Nobody should have two more than somebody else. How many children get how many?

Every child gets `23 / 6` = 3. Then 5 chocolates are left, and that is `23 % 6`. Give one more to each of the first 5 children. So 5 children have 4, and one has 3. Together: 5 · 4 + 1 · 3 = 23.

{{code: LNG-04/snips.cpp region=share}}

`i < n % k ? 1 : 0` means "1 if i is smaller than the rest, otherwise 0".

> [!pause] Fewer chocolates than children
> What does the program print for 4 chocolates and 6 children? Is it still fair?

`4 / 6` is 0 and the rest is 4, so it prints `1 1 1 1 0 0`. The formula needs no special case. Many tasks about splitting a list into equal parts, or work into equal days, are this one line.

The rest is never larger than k − 1. If it were k or more, every child could get another one. This is why `%` always gives a value below the divisor, and why it is the right tool for positions in a circle.

### Several cuts in one formula

Every `/` in a formula may cut something. Look at `x / 10 / 10` and `x / 100`. Is that the same?

For numbers from 0 upwards, yes. 1999 / 10 is 199, and 199 / 10 is 19. Directly, 1999 / 100 is 19 too. Filling boxes of ten and then packing ten boxes into a crate gives the same full crates.

With a plus or a minus between the cuts, it is not the same. `7 / 2 + 7 / 2` is 6, and `(7 + 7) / 2` is 7. Two halves were thrown away in the first one. So add everything up first, and divide once at the end.

### Dividing by zero

The two divisions differ here as well. The program first divides 10.0 by 0 and then 10 by 0:

{{trace: LNG-04/zero.run.md}}

The decimal division gave `inf`, which means infinity. The whole division stopped the program, and a judge calls that a runtime error. Before you divide, ask whether the divisor can be 0. An average of zero values is the usual case.

### Where the picture breaks

- There are no negative eggs. For negative numbers "full boxes" has no meaning, and you have to know the rule: the cut goes towards zero.
- With eggs, you see the rest on the table. After `a / b`, the rest is gone unless you ask for `a % b`.
- Nobody would mix up counting boxes and weighing. In code, both look like `/`.

### Seven small failures

> [!watch] A percentage with the division first
> 45 of 60 tasks are done. `done / total` is 0 in whole numbers, and `0 * 100` stays 0. The display jumps from 0 to 100 only at the very end. Multiply first: `done * 100 / total` gives 75.

> [!watch] The product that is too large
> `done * 100 / total` in `int` gave −32 for 30,000,000 of 40,000,000. Use `long long`.

> [!watch] A decimal box on the left
> `double average = sum / n;` is a whole number in a decimal box. Write `1.0 * sum / n`.

> [!watch] One half as `1 / 2`
> `1 / 2 * width * height` for the area of a triangle is always 0, because both 1 and 2 are whole numbers. Write `width * height / 2.0`, or `0.5 * width * height`.

> [!watch] Add 0.5 and cut
> Adding 0.5 to −2.7 gives −2.2, and converting that to `int` truncates toward zero to give −2. The nearest integer is −3. For a finite input whose rounded value fits in `long long`, use `llround(x)`. Halfway cases round away from zero, so `llround(-2.5)` gives −3.

> [!watch] Odd numbers below zero
> `-7 % 2` is −1 in C++, not 1. The test `x % 2 == 1` says "not odd" for −7 and for all other negative odd numbers. Ask for "not 0": `x % 2 != 0`.

> [!watch] The remainder of a decimal
> `7.5 % 2` is a compile error, since `%` exists only for whole numbers. `fmod(7.5, 2)` gives 1.5. Often it is better to count in a smaller unit, such as cents, and to stay with whole numbers.

### Check yourself

**1. What are** `17 / 5`**,** `17 % 5`**,** `-17 / 5` **and** `-17 % 5`**?**

<details class="answer">
<summary>Boxes of five, and the cut goes towards zero</summary>

3, 2, −3 and −2. C++ cuts towards zero, and the remainder has the sign of the first number.

</details>

**2. What does** `cout << 3 / 2 + 3 / 2.0;` **print?**

<details class="answer">
<summary>Two divisions with different neighbours</summary>

2.5. The first one is 1, the second one 1.5.

</details>

**3. A ticket costs p cents, and you get 15 percent off. How do you calculate the new price in whole cents, rounded down?**

<details class="answer">
<summary>What percentage is left to pay?</summary>

`p * 85 / 100`. `p / 100 * 85` would lose up to 99 cents before the multiplication. `p * (85 / 100)` is always 0.

</details>

**4. For which numbers do** `a / b` **and** `floor(1.0 * a / b)` **differ?**

<details class="answer">
<summary>Look at the last column of the egg table</summary>

When exactly one of a and b is negative and there is a rest. For very large numbers, the decimal version can be wrong as well.

</details>

**5. Day 0 is a Monday. Which day of the week is day d, and which one was it 10 days before day 0?**

<details class="answer">
<summary>A circle with seven places</summary>

Place `d % 7`, where 0 is Monday. For −10 use `(-10 % 7 + 7) % 7`, which is 4: a Friday.

</details>

**6. Explain why** `1.0 * a / b` **works and** `1.0 * (a / b)` **doesn't.**

<details class="answer">
<summary>Which operation comes first?</summary>

In the first one, `1.0 * a` is a decimal before the division starts. The brackets in the second one put the whole division first, and the fraction is lost before the 1.0 arrives.

</details>

### Change one thing

In the percentage program, the statement now asks for the percentage rounded **to the nearest** whole number, with halves going up. Change one line.

`cout << (done * 100 + total / 2) / total << "\n";` For 999 of 1000 you get 100 in place of 99, and 1 of 3 stays 33. For 2 of 3 it changes from 66 to 67.

Adding half of a box before counting means: a box that is at least half full counts as full. And the limit? 100 · 10^16 plus half of 10^16 still fits. Always repeat the range check when a formula grows.
