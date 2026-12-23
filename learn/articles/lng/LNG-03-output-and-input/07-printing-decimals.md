---
id: LNG-03.07
title: "Printing decimals"
level: L1
hard: false
prereqs: ["LNG-03.01"]
cues: ["printing decimals", "setprecision", "fixed", "print 2 decimal places", "cout prints 1e+06", "scientific notation in output", "absolute or relative error 10^-6", "print money with two decimals", "leading zero", "setw setfill", "rounding when printing", "cout prints 6 digits"]
---

> [!story] The distance that turned into a riddle
> Your program calculates a distance in metres and prints `1.23457e+06`. The expected answer is 1234567.891. Your calculation was perfect, and the judge says "Wrong answer". What happened to the other digits?

They are still in the variable. Only the **printing** left them out. `cout` shows six digits of a decimal number, if you don't say anything else. Six digits of 1234567.891 are 1, 2, 3, 4, 5 and 7, and the rest of the size goes into `e+06`, which means "times 10^6".

So there are two questions in this section. How do you tell `cout` how many digits you want? And what exactly does the statement ask for?

### What cout does by itself

A decimal number is stored in a `double`. Watch what happens when nothing is set:

{{code: LNG-03/defaults.cpp region=defaults}}

> [!pause] Where are the zeros?
> Two of these lines lose zeros that stand in the code, and two switch to the form with an `e`. Which ones?

{{trace: LNG-03/defaults.run.md}}

| Rule | Example |
|---|---|
| At most 6 digits that count, rounded | 3.14159265358979 becomes `3.14159` |
| Very large and very small numbers get an `e` | 1234567.891 becomes `1.23457e+06` |
| Zeros at the end are left out, and so is a useless point | 2.50 becomes `2.5`, and 2.0 becomes `2` |
| Even a round number can change its form | 1000000.0 becomes `1e+06`, but 999999.0 stays `999999` |

The last row of the output is a reminder. `10.0 / 4` is 2.5, and `10 / 4` is 2, because two whole numbers divide to a whole number. No setting brings back a half that was never calculated.

### The picture

> [!picture] A price display with a fixed number of places
> A shop window has a display with a few places for digits. Somebody has to decide how to use them.
>
> | The display | Printing a decimal |
> |---|---|
> | The real price in the books | The value in the `double`, which never changes |
> | "Show the first six digits, wherever the point is" | `cout` without any setting |
> | "Show the first p digits" | `setprecision(p)` alone |
> | "Show all digits before the point and exactly p behind it" | `fixed << setprecision(p)` |
> | The setting stays until somebody turns the knob | `fixed` and `setprecision` stay switched on |

### Total digits, or digits after the point

There are two settings, and they work together.

- `setprecision(p)` sets a **number of digits**.
- `fixed` decides **where the counting starts**. Without it, counting starts at the first digit that isn't zero. With it, counting starts at the decimal point.

A program printed six numbers in five ways:

{{trace: LNG-03/digits.trace.md}}

![setprecision(3) alone keeps the digits 1, 2, 3 and prints 1.23e+03. With fixed it keeps three digits after the point and prints 1234.568.](img/digits.svg)

Compare the third and the fifth column. `setprecision(3)` alone makes 1.23e+03 out of 1234.5678. That is three digits in total, and most of your answer is gone. With `fixed` you get 1234.568.

One row shows the weakness of `fixed`. 0.00012345 becomes 0.000. All three places behind the point are used up by zeros. When answers can be very small, you need more places.

`scientific` in the last column always uses the form with an `e`. You will rarely need it.

> [!booknote] One sentence to read differently
> PAPS says that the default precision of `cout` is 10^−6 and that `setprecision(10)` sets it to 10^−10 [[book:PAPS:79|(p. 67)]]. On the next page it explains that this means the total number of digits. The second statement is the exact one: without `fixed`, the number counts digits and not decimal places. For 1234567.891 the default is off by more than 2, not by a millionth.

### What the statement asks for

Most problems with decimal answers have a sentence such as: "Your answer is accepted if its absolute or relative error is at most 10^−6." It means that the checker allows a small difference. You don't have to hit the same digits. [[CON-01.02]] explains the sentence. Here is what it means for your printing:

- Print **more** digits than needed. Nine or ten places after the point are a good standard. Nobody takes points away for extra digits here.
- Use `fixed`, so that no `e` appears and no digit before the point gets lost.

Some statements ask for an exact form instead: "Print the answer with exactly two decimal places." Then you print exactly that, with `fixed << setprecision(2)`, and rounding matters. Example 2 is about the case where even that isn't good enough.

### Example 1 · Average speed

**The task.** The first line has t (1 ≤ t ≤ 1,000). Each test case has two whole numbers, the length of a trip in metres and its duration in seconds, both from 1 to 10^9. Print the average speed in kilometres per hour. An absolute or relative error of at most 10^−6 is allowed.

A metre per second is 3.6 kilometres per hour, because an hour has 3600 seconds and a kilometre has 1000 metres.

```input
3
5000 1200
42195 7377
1 3
```

```output
15.000000000
20.591297275
1.200000000
```

{{code: LNG-03/share.teach.cpp region=share}}

The settings stand once at the top, before the first decimal is printed. They stay switched on for the whole program.

The line with the calculation is short and has a trap in it. `3.6 * metres / seconds` is calculated from left to right. 3.6 is a decimal number, so `3.6 * metres` is one too, and so is the division. No digits are cut off.

> [!pause] Same formula, other order
> What does `metres / seconds * 3.6` give for 5000 and 1200?

`metres / seconds` comes first now, with two whole numbers: 5000 / 1200 is 4. Then 4 · 3.6 = 14.4. I ran this version, and the three answers were 14.4, 18.0 and 0.0. The output has nine beautiful decimal places, and the digits are wrong. The setting only shows what the calculation has kept.

**Is a double exact enough?** It holds about 15 to 16 digits. The answers here are at most 3.6·10^9, so ten digits stand before the point and some are left behind it. The checker wants six good digits. That is easily enough. Use `double` and not `float`. A `float` has only about 7 good digits:

{{trace: LNG-03/floatdouble.run.md}}

The first line is one third as a `float`, the second as a `double`. In the first one the digits are wrong from the eighth place on. The article on types (LNG-04) looks at this more closely.

With `printf`, the setting is part of the pattern. `%.9f` means "a decimal with nine places":

{{code: LNG-03/share.contest.cpp region=share}}

### Example 2 · Money without decimals

**The task.** Each line has an amount in cents, from 0 to 2·10^17. Print it in euros with exactly two decimals.

```input
1999
5
123456789012345678
```

```output
19.99
0.05
1234567890123456.78
```

The quick idea is to divide by 100.0 and to print two decimals. I tried it, together with a second quick idea that prints `cents / 100`, a point, and `cents % 100`. (`%` gives the rest of a division.)

{{trace: LNG-03/price-bug.run.md}}

Both have a hole. The `double` is wrong in the last line: `.75` instead of `.78`. The amount has 18 digits, and a `double` keeps only about 16. The second idea prints `0.5` for five cents, because the rest is 5 and nobody prints the zero in front.

So: stay with whole numbers, and fill the cents up to two digits.

{{code: LNG-03/price.teach.cpp region=price}}

`setw(2)` means "use at least two places for the next thing", and `setfill('0')` says what to put into the empty places. With `printf`, the same is `%02lld`:

{{code: LNG-03/price.contest.cpp region=price}}

> [!why] Why this is exact
> `cents = 100 · euros + rest`, with a rest from 0 to 99. Both parts are whole numbers, and whole numbers in a `long long` have no rounding at all. Two digits are enough for every rest, and the zero in front keeps 5 and 50 apart.

Use this idea wherever a statement wants an exact number of decimals and the value is a whole number of small units: cents, minutes, tenths of a degree.

### Printing rounds, it doesn't cut

`cout` rounds to the nearest value it can show. 1234.5678 with three places becomes 1234.568. What about numbers that are exactly in the middle?

{{code: LNG-03/rounding.cpp region=rounding}}

{{trace: LNG-03/rounding.run.md}}

- 0.125 lies exactly in the middle between 0.12 and 0.13. It became 0.12, and 0.375 became 0.38. In an exact tie the last digit becomes the **even** one.
- 2.675 looks like a tie, and it isn't. The last line shows what is really stored: 2.67499999… A little less than the middle, so it becomes 2.67. Most decimal fractions can't be stored exactly.
- −0.001 with two places becomes `-0.00`. Some checkers accept it. If yours compares text, turn a result that is nearly zero into 0 before you print it.

You learned at school to round 2.675 up. If a statement really demands that, don't trust the printing. Calculate with whole numbers, as in Example 2.

### Which settings stay switched on

{{code: LNG-03/sticky.cpp region=sticky}}

{{trace: LNG-03/sticky.run.md}}

| Setting | How long | Notes |
|---|---|---|
| `fixed`, `setprecision` | Until you change them | They don't touch whole numbers: 42 stays 42 |
| `defaultfloat` | Until you change it | Takes `fixed` back |
| `setw` | **Only for the next thing** | Repeat it before every value |
| `setfill` | Until you change it | Does nothing without `setw` |
| `hex`, `oct`, `dec` | Until you change them | Whole numbers in base 16, 8 or 10. Go back with `dec` |
| `boolalpha` | Until `noboolalpha` | Prints `true` in place of 1 |

`setw` is also useful for tables, because it puts spaces in front and lines numbers up on the right.

C++20 has a newer way that doesn't leave a setting behind. `format` gets a pattern with braces, and each pair of braces describes one value:

{{code: LNG-03/fmt.cpp region=fmt}}

{{trace: LNG-03/fmt.run.md}}

`{:.3f}` means three places after the point, `{:02}` fills up with zeros to two places, and `{0:x}` prints value number 0 in base 16. The pattern belongs to this one print and changes nothing for the next. Some judges have older compilers without `format`, so know the other way as well. Stroustrup shows both [[book:TOUR:OEBPS/xhtml/ch11.xhtml|(ch. 11)]].

### Where the picture breaks

- A display that is too small cuts digits off. `cout` rounds, so even the last digit that you see may differ from the stored one.
- On a display you can see that places are missing. The output `3.14159` doesn't tell you that there is more behind it.
- A display shows exactly what the shop has in its books. A `double` often holds a value that is already a tiny bit wrong before it is printed. More digits show you this error, they don't repair it.

### Seven small failures

> [!watch] No setting at all
> 1234567.891 is printed as `1.23457e+06`, an error of more than 2. The sample passes if its numbers are small. Test with a large answer.

> [!watch] setprecision without fixed
> `setprecision(2)` makes 46 out of 45.678, and `1.2e+03` out of 1234.5. You wanted `fixed` with it.

> [!watch] `fixed` without `setprecision`
> You get six decimal places. For 0.0000001234 the output is `0.000000`, and the judge compares with 10^-9. Write `fixed << setprecision(10)`, or as many as the statement demands.

> [!watch] Dividing whole numbers first
> `metres / seconds * 3.6` for 100 metres in 12 seconds: `100 / 12` is 8, and the result 28.8 instead of 30. The decimal part is already lost. Begin with the decimal number: `3.6 * metres / seconds`.

> [!watch] Rounding in the middle of the calculation
> Round only when you print. A value that was rounded to two places and then multiplied by 1000 can be wrong by 5.

> [!watch] Expecting `setw` to last
> `cout << setw(5) << a << b;` gives only `a` five places; `b` follows directly behind it. In a table the second column slips. Write `setw(5)` before **each** value. `fixed` and `setprecision`, in contrast, stay switched on.

> [!watch] Negative amounts in cents
> For −5 the program of Example 2 prints `0.-5`. If amounts can be negative, print the minus sign first and go on with the positive number.

### Check yourself

**1. What does** `cout << 1.0 * 7 / 2 << " " << 7 / 2 * 1.0;` **print?**

<details class="answer">
<summary>Which operation comes first?</summary>

`3.5 3`. On the left the 7 becomes a decimal before the division. On the right the division comes first and gives 3, and 3.0 is printed without its point.

</details>

**2. The answer is 0.0000004, and an absolute error of 10^−6 is allowed. You print 0.000000. Right or wrong?**

<details class="answer">
<summary>How big is the difference?</summary>

Right. The difference is 4·10^−7, which is less than 10^−6. With a **relative** error alone it would be wrong, because you are off by the whole value. Print more digits and you never have to think about it.

</details>

**3. You want 7 minutes and 5 seconds to look like 07:05. What do you write?**

<details class="answer">
<summary>How long does setw last?</summary>

Use `cout << setfill('0') << setw(2) << 7 << ":" << setw(2) << 5;`. The fill character persists. Inserting 7 uses up the first width setting, so set the width again immediately before 5. Omitting the second width would print `07:5`.

</details>

**4. Why can the form with** `fixed` **be worse than the normal one for 0.00012345?**

<details class="answer">
<summary>Who uses up the places?</summary>

With three places the zeros behind the point take all of them, and you see 0.000. Without `fixed` the counting starts at the 1, and you see 0.000123.

</details>

**5. The statement says "print exactly two decimals", and the value is a whole number of cents up to 10^18. Why not a** `double`**?**

<details class="answer">
<summary>Count the digits</summary>

Such a value has up to 19 digits, and a `double` keeps about 16. The cents would be the first to go wrong. Whole numbers with `/ 100` and `% 100` are exact.

</details>

**6. Explain the difference between a wrong calculation and a wrong printout. How do you find out which one you have?**

<details class="answer">
<summary>Show more digits</summary>

Print the same value with `fixed` and 15 places. If the digits are right there, the calculation was fine and only the setting was missing. If they are wrong, look for a division of whole numbers or a type that is too small.

</details>

### Change one thing

In Example 1, delete the word `fixed` and keep `setprecision(9)`. What happens to the three answers?

They become `15`, `20.5912973` and `1.2`. Nine digits in total are still enough for an error of 10^−6, so this version would be accepted for these inputs. And for a speed of 3,600,000,000, from a trip of 10^9 metres in one second? You get `3.6e+09`. Most checkers can read that form. A checker that compares text can't.

So the version without `fixed` is often accepted and never safer. One word in the template line saves you the thought.

### You have the whole toolbox

Reading fixed values, many test cases, an open end, whole lines, a million numbers, and answers with a point: every input and output in your first hundred problems is a mix of these. The assignment at the end of the article mixes them for you.
