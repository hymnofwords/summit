---
id: LNG-04.05
title: "What a double can hold"
level: L1
hard: false
prereqs: ["LNG-04.02", "LNG-03.07"]
cues: ["how exact is a double", "float or double", "long double", "0.1 is not exact", "2^53", "9007199254740993", "how many digits to print", "setprecision(20)", "sqrt of a large number is off by one", "rounding errors add up", "subtracting nearly equal numbers", "inf and nan", "precision loss"]
---

> [!story] The wrong customer
> A shop has customer numbers with 16 digits. A program reads them into a `double` and prints them again with `fixed << setprecision(0)`. It does nothing else. Customer 9007199254740993 comes out as 9007199254740992, and that is another customer. Who changed the last digit?

{{code: LNG-04/ids.cpp region=ids}}

Here are four numbers that went in: 9007199254740991, …992, …993 and …995. And this came out:

{{trace: LNG-04/ids.run.md}}

Two are right and two are not. The printing is correct this time, with all digits. The numbers were changed when they were **stored**.

A `double` can hold 10^308 and 0.000001, and still it has only 64 wheels, as many as a `long long`. Something has to give. This section shows what: how many digits are true, when that is enough, and how many you should print.

### The picture

> [!picture] A ruler with a limited number of marks
> You measure with a strange ruler. Near 1 its marks are very close together. The further you go, the wider they are apart. A length between two marks has to be moved to the nearest mark.
>
> | The ruler | A `double` |
> |---|---|
> | A mark | A number that can be stored exactly |
> | Moving to the nearest mark | **Rounding**, at every store and every operation |
> | Marks get wider apart as you go | Fixed number of digits, not a fixed number of decimal places |
> | Between 1 and 2 as many marks as between 2 and 4 | 53 binary digits for every size |
> | The end of the ruler | About 1.8·10^308 |

Here is a toy version with three binary digits:

![Between 1 and 2 the marks are 0.25 apart, between 2 and 4 they are 0.5 apart, and between 4 and 8 they are 1 apart. 2.7 has no mark, so 2.5 is stored.](img/ruler.svg)

From one power of two to the next there is always the same number of marks. So each time the numbers double, the distance between the marks doubles too.

### How wide are the gaps?

> [!pause] From which size on do the cents get lost?
> Look for the row in which the gap of a `double` is larger than 0.01. And where is it larger than 1?

{{trace: LNG-04/gaps.trace.md}}

Read the last column like this. Near 1 the next number is 0.00000000000000022 away. Near 10^9 you still have about six good places after the point. Near 10^15 you can't store cents any more. Near 10^16 the gap is 2, so even odd whole numbers are missing. That is what happened to the customer.

**Whole numbers up to 2^53 = 9,007,199,254,740,992 are exact in a** `double`**.** That is about 9·10^15. Behind it there are gaps. If your whole numbers can be larger, keep them in a `long long`.

In digits: a `double` gives you about 15 to 16 good digits in total, wherever the point is. A `float` gives you about 7. Near 10^9 a `float` jumps in steps of 64! Don't use `float` in contests. It saves memory and costs you answers.

`long double` has about 18 to 19 digits with GNU C++. It is a bit slower, and it holds every `long long` exactly. Some compilers treat it like a `double`.

### Why 0.1 is not 0.1

The marks of the ruler are fractions with a power of two below the line: halves, quarters, eighths and so on. 0.5 is one half, and 2.75 is eleven quarters. These have a mark. One tenth has none. In base two it goes on forever, as one third does in our system: 0.3333…

{{trace: LNG-04/stored.trace.md}}

So `double x = 0.1;` stores the nearest mark. It is off by about 5·10^−18, which is nothing in real life. The same happens when you read 0.1 with `cin`.

The standard for decimals, IEEE 754, promises two things. A number that you write or read becomes the **nearest** mark. And `+`, `-`, `*`, `/` and `sqrt` give the mark that is nearest to the exact result of the two stored numbers [[book:LEC:13|(Lecomte, p. 12)]]. So every single step is as good as it can be. The errors come from doing many steps, and from a few dangerous ones.

### Example 1 · Many small errors

A program added 0.1 again and again and compared the sum with the true value:

{{trace: LNG-04/adding.trace.md}}

With ten million additions, the `double` is off by 0.00016. For a sum of a million this is very good. The `float` is off by 88,000. After some time the sum has become so large that the gaps of the `float` are wider than 0.1. Then most of what you add is rounded away.

A rough rule helps you to judge: the error after n operations is at most about

n · (largest value on the way) · 10^−16.

For the last row: 10^7 · 10^6 · 10^−16 = 0.001. The real error was smaller, as usual. If the checker allows 10^−6, this rough value is a warning. Look for a formula with fewer steps, here `0.1 * n`.

> [!why] Why the order of adding matters
> A small number added to a large one loses its last digits, because the result has to land on the wide marks of the large one. In the extreme case nothing is left: 10^16 + 1 gives 10^16. If you add the small numbers first, they can grow together before they meet the large ones. I added 1, 1/2, 1/3 … up to 1/10,000,000 as `float`. From small to large the result was 16.686, from large to small 15.404. The true value is 16.695.

### Example 2 · The largest square floor

**The task.** You have x square tiles (0 ≤ x ≤ 10^18). How long is the side of the largest square floor you can lay? The first line has t, the number of cases, up to 1,000.

```input
4
10
16
999999999999999999
1000000000000000000
```

```output
3
4
999999999
1000000000
```

With 10 tiles a 3 by 3 floor works, and 4 by 4 doesn't. So the answer is the square root, cut off. `sqrt` calculates roots. The short version gave this:

{{trace: LNG-04/tiles-bug.run.md}}

The third line is wrong. A floor of 10^9 by 10^9 needs one tile more than you have. `sqrt` works with a `double`. On the way into the `double`, x was moved to the nearest mark, and near 10^18 the marks are 128 apart. The nearest mark was 10^18 itself. The root of that is exactly 10^9.

So take the root as a guess and repair it with whole numbers:

{{code: LNG-04/tiles.teach.cpp region=tiles}}

The guess is off by 1 at most, so the two loops do almost nothing. But they make the result certain, because `side * side` in a `long long` is exact. (10^9 + 1)² is a bit more than 10^18 and fits.

How large must x be before the short version fails? I searched. The first failure is at 4,503,599,761,588,224, about 4.5·10^15. All small tests pass. That makes this bug so nasty.

With `long double`, the root is exact enough for this range:

{{code: LNG-04/tiles.contest.cpp region=tiles}}

The same care is needed with `pow`. It calculates with decimals. For whole powers, multiply in a loop.

### The dangerous subtraction

Two numbers are nearly equal, and you subtract them. The good digits at the front cancel, and only the uncertain ones at the end are left.

{{trace: LNG-04/cancel.trace.md}}

Both formulas are equal on paper. The left one gets worse and worse. At 10^15 it has one good digit, and at 10^16 it says 0. The right one has no subtraction and stays exact.

The absolute error is still small, about 10^−8 here. The **relative** error, compared with the tiny result, is enormous. If the checker asks for an absolute error of 10^−6, you are fine. If your program multiplies this result by 10^9 afterwards, you are not.

The trick with the fraction works for roots. In general: look for a form without the subtraction, or do the subtraction with whole numbers before you go to decimals.

### How many digits should you print?

[[LNG-03.07]] shows how `fixed` and `setprecision` work. Now you know what the digits are worth:

| Setting | What you see for 0.1 + 0.2 |
|---|---|
| `setprecision(15)` | `0.3` |
| `setprecision(17)` | `0.30000000000000004` |

- 15 digits in total are always true for a value that was stored once.
- 17 digits are enough to tell every `double` from its neighbours. Use them for debugging.
- More digits are exact digits of the stored mark. They don't tell you anything about your number.

For an answer with an allowed error of 10^−6, `fixed << setprecision(9)` is right. Twenty places don't make the answer any better. If the last digits are wrong, they were wrong before printing.

### The ends of the ruler

{{code: LNG-04/edges.cpp region=edges}}

{{trace: LNG-04/edges.run.md}}

In the sample floating-point environment, `inf` denotes infinity and `nan` denotes an invalid numerical result. If either appears, inspect the operands of divisions and square roots. A tiny negative input to `sqrt` can be a rounding error or a real negative value. Use `sqrt(max(0.0, x))` only when the mathematics guarantees a non-negative argument and the discrepancy is within the expected rounding error.

`numeric_limits<double>::min()` has a misleading name. It is the smallest positive number with full precision and not the most negative one. That would be `-max()`.

If you ever need to see a `double` without any rounding, print it with `cout << hexfloat`. For 0.1 you get `0x1.999999999999ap-4`: digits in base 16, then a power of two. You can also write such numbers in code. You won't need this in a contest.

### Where the picture breaks

- You can look closer at a ruler and estimate a value between two marks. A `double` can't. Between the marks there is nothing.
- A ruler has an end a few centimetres away. The end of a `double` is so far off that you will hardly ever see it. The marks in between are the problem.
- On a ruler you read once. A program rounds at every step, and the steps add up.

### Seven small failures

> [!watch] Reading large whole numbers into a `double`
> Beyond 2^53 a `double` no longer has room for every whole number. 9007199254740993 becomes 9007199254740992, without a warning. An id or a product is then off by one. Use `long long` for whole numbers.

> [!watch] Using `float`
> A `float` has about seven digits. 16777217 became 16777216 here, and that is not even a large number. The saved memory is almost never needed. Take `double`, unless a library asks for `float`.

> [!watch] A root that is cut directly
> For `x = 10^18 − 1`, the root is 999,999,999.99…, so the whole part is 999,999,999. But `(long long)sqrt(x)` gives 1,000,000,000, because the `double` was rounded up. Repair it with whole numbers: while `r * r > x`, lower `r`, and while `(r + 1) * (r + 1) <= x`, raise it.

> [!watch] long long times a decimal
> `big / 1.0` turned 9007199254740993 into …992. One decimal in a formula is enough to lose digits.

> [!watch] Adding something tiny to something large
> 10^16 + 1 is 10^16. A loop that adds tiny steps to a large value may never move.

> [!watch] Rounding in the middle
> A cake costs 100 and is cut into 3 pieces. You round one piece to 33.33, multiply by 3, and get 99.99. The missing cent does not come from the `double`, but from your own rounding. Keep the full value in all calculations, and round only when you print.

> [!watch] Believing 20 digits
> `setprecision(20)` shows the stored mark very exactly. Your true value may already differ in digit 12.

### Check yourself

**1. Which of these can a** `double` **hold exactly: 0.75, 0.3, 12345678901234, 10^17 + 1, 0.0625?**

<details class="answer">
<summary>Halves, quarters, eighths … and whole numbers up to 2^53</summary>

0.75, 12345678901234 and 0.0625 (one sixteenth). 0.3 has no mark. Near 10^17 the gap is 16, so 10^17 + 1 has none either.

</details>

**2. How far apart are the marks near 5·10^15, and near 2·10^16?**

<details class="answer">
<summary>The gap is 1 from 2^52 to 2^53</summary>

For binary64, adjacent values from `2^e` up to the next power of two are spaced `2^(e − 52)` apart. At `5 · 10^15` the exponent is 52, so the gap is 1. At `2 · 10^16` it is 54, so the gap is 4. Adding one there can leave the stored number unchanged.

</details>

**3. A program does 10^5 additions with values up to 10^9. Is an allowed error of 10^−4 safe by the rough rule?**

<details class="answer">
<summary>n · largest value · 10^−16</summary>

10^5 · 10^9 · 10^−16 = 0.01. The rule can't promise it. The real error is often smaller, but you should look for a better way, for example whole numbers.

</details>

**4. Why does the first failing x of the short root program lie just below a square number?**

<details class="answer">
<summary>What is lost when x is moved to the nearest mark?</summary>

Only there can a tiny change reach the next whole number. For x = r² − 1 the true root is a hair smaller than r. If the rounding lifts it to r, the cut gives r and not r − 1.

</details>

**5. Your output contains** `nan`**. Name three suspects.**

<details class="answer">
<summary>Operations without a sensible result</summary>

0 / 0 in decimals, the root of a negative number, and `inf - inf`. Print the values before each of them to `cerr`.

</details>

**6. Explain the difference between "15 digits" and "15 places after the point".**

<details class="answer">
<summary>Where does the ruler start counting?</summary>

Digits count from the first digit that isn't zero. 123456789.123456789 has nine digits before the point, so only six or seven good places are left behind it. For 0.000123 the zeros don't use up any digits.

</details>

### Change one thing

In the tile program, delete the two repair loops and write `sqrtl` in place of `sqrt`, but keep the answer in a `double` before you cut it: `double side = sqrtl(x);`. Does it work for 999999999999999999?

No. `sqrtl` gives 999999999.9999999995, which is right. Then it is stored in a `double`. Near 10^9 the gap is 0.00000012, so it lands on 1000000000. The good result was ruined by a box that is too small, as with the stadium in [[LNG-04.03]]. The larger type has to be kept until the cut.
