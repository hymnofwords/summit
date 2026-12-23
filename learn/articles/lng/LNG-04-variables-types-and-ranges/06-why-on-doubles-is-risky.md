---
id: LNG-04.06
title: "Comparing decimals"
level: L1
hard: false
prereqs: ["LNG-04.05"]
cues: ["0.1 + 0.2 == 0.3 is false", "comparing doubles", "epsilon", "eps 1e-9", "tolerance", "loop with double never ends", "floating point equality", "compare fractions", "cross multiplication", "0.29 * 100 is 28", "euros to cents", "nan != nan", "for loop with 0.1 steps"]
---

> [!story] Ten steps that never arrive
> A robot starts at 0 and walks 0.1 metres per step. It stops when it has walked exactly 1 metre: `while (x != 1.0) x += 0.1;`. Ten steps should do it. The robot walks on and on. Why doesn't it stop?

Because of the last section. 0.1 has no mark on the ruler, so every step is a tiny bit off. After ten steps the robot stands at a place that is *almost* 1. Almost is not equal.

{{trace: LNG-04/tenths.trace.md}}

Look at step 10. `cout` shows a 1. The comparison says false. With 20 places you can see why. At step 11 the robot is past the goal, and it will never come back. I stopped it after 1000 steps, when it was at 100.

So `==` and `!=` on decimals ask a question that you almost never mean. This section shows three better ones. Are the numbers close enough? Can I count in whole numbers? Can I compare without dividing?

### The picture

> [!picture] Two people measure a table
> Two people measure the same table with a tape. One says 120.0 cm, the other 119.9 cm. Is it the same table?
>
> | Measuring | The program |
> |---|---|
> | The true length | The result on paper |
> | Two slightly different readings | Two ways of calculating the same value |
> | "They differ, so it's another table" | `a == b` |
> | "They differ by a millimetre, so it's the same" | Comparing with a **tolerance** |
> | Counting the legs of the table | Calculating with whole numbers: nothing to argue about |

Nobody would compare two readings down to the last hair. A `double` result is such a reading. But if you count the legs, you don't need a tolerance, because 4 is 4. Keep both halves of this picture in mind. Half of the problems with decimals disappear when you find something to count.

### Pairs that are equal on paper

> [!pause] Guess before you look
> Which of these pairs are equal for the computer? Think of the marks: halves, quarters, eighths.

{{trace: LNG-04/pairs.trace.md}}

Only the pair with 0.25, 0.5 and 0.75 is equal, because all three have a mark. Row 4 is worth a second look. The same three numbers are added in another order, and the sums differ. So two correct formulas for the same value may give two different results.

CPH has another example: 0.3 · 3 + 0.1 comes out a bit below 1 [[book:CPH:17|(p. 7)]].

When is `==` fine? If nothing was ever rounded. A variable that got the value 0.5 and wasn't changed is equal to 0.5. Whole numbers up to 2^53 in a `double` are exact too, as long as you only add, subtract and multiply them. But why take the risk? Use whole-number types for whole numbers.

### Close enough

The usual repair is to look at the difference:

{{code: LNG-04/snips.cpp region=close}}

The small number `1e-9` is called the tolerance, or **epsilon** (`eps`). How small should it be? There are two sides.

- It must be **larger than your rounding errors**. Otherwise equal values look different.
- It must be **smaller than the smallest real difference**. Otherwise different values look equal.

![Rounding errors lie on the left, real differences on the right. The tolerance has to lie in the empty part between them.](img/tolerance.svg)

This is the whole art. First estimate the errors with the rule from [[LNG-04.05]]: steps · largest value · 10^−16. Then think about how close two different answers can be. If the data has three decimal places, two different sums differ by at least 0.001. A tolerance of 10^−9 lies well between. Lecomte explains this method in more detail for geometry [[book:LEC:10|(p. 9)]].

Sometimes the two sides touch, and then no tolerance works. You will see such a case in Example 2.

A fixed tolerance has a weakness. With values around 10^9 the errors can be larger than 10^−9. So let the tolerance grow with the numbers:

{{code: LNG-04/near.trace.cpp region=near}}

{{trace: LNG-04/near.trace.md}}

Row 2 is the reason. The sum of a million values is off by 0.016, and its first ten digits are still right. The function `same` accepts it. Row 4 shows the limit. Both tests say that 10^−12 and 2·10^−12 are equal. If such small values matter in your task, measure in a smaller unit.

Use the same tolerance for the other comparisons:

| You mean | You write |
|---|---|
| a equals b | `abs(a - b) < eps` |
| a is really smaller than b | `a < b - eps` |
| a is at most b | `a < b + eps` |

### Example 1 · Counting in whole steps

Back to the robot. The best repair isn't a tolerance. Count the steps in an `int`, and calculate the place from the count:

{{code: LNG-04/snips.cpp region=fresh}}

The loop runs exactly 11 times. The errors can't add up, because every x is calculated fresh. Each one is the nearest mark to its true value, and better than that is impossible. Here is what happens if you count with the decimal itself:

{{code: LNG-04/cents.cpp region=cents}}

{{trace: LNG-04/cents.run.md}}

The loop with `x < 1.0` ran 11 rounds, and you expected 10. After ten steps x is 0.99999999999999989, so one more round begins. The whole-number loop is right, and it stays right with any step size.

The first line of the output is the same problem with money. 0.29 · 100 is 28.999999999999996, and `(int)` cuts it to 28 cents. One cent is gone. `llround` goes to the nearest whole number and gives 29. Do this once, directly after reading, and then stay with cents. All sums, comparisons and differences are exact from there on.

### Example 2 · Who was faster?

**The task.** Two runners ran different distances. The first line has t (1 ≤ t ≤ 1,000). Each test case has m1, s1, m2 and s2: the metres and the seconds of both runners, whole numbers from 1 to 10^9. Print `FIRST` or `SECOND` for the higher average speed, or `SAME`.

```input
3
100 12 400 48
400 50 1500 190
999999999 1000000000 999999998 999999999
```

```output
SAME
FIRST
FIRST
```

The version with decimals divides twice and compares. It printed:

{{trace: LNG-04/faster-bug.run.md}}

The last answer is wrong. The two speeds are about 0.999999999 and 0.999999998999999999. They differ by 10^−18, and the gap of a `double` is 10^−16 there. Both land on the same mark. No tolerance can help, because the difference has disappeared before the comparison. This is the case where the two sides touch.

> [!pause] Compare without dividing
> Which is larger, 3/7 or 5/12? How did you do it at school, without a calculator?

Bring both to the same denominator. 3/7 = 36/84 and 5/12 = 35/84. So compare 3 · 12 with 5 · 7. Nothing was divided.

{{code: LNG-04/faster.teach.cpp region=faster}}

> [!why] Why the products may replace the fractions
> Multiply both speeds by s1 · s2. Both times are positive, so the larger one stays larger. m1 / s1 · s1 · s2 is m1 · s2, and m2 / s2 · s1 · s2 is m2 · s1. Both are whole numbers, so the comparison is exact, also for `SAME`.

The range check: 10^9 · 10^9 = 10^18 fits into a `long long`. With values up to 10^18 you would need [[LNG-04.07]].

Two warnings. If a divisor can be negative, the sign turns around. If it can be 0, treat that case first.

This is the strongest of the three repairs: **stay with whole numbers as long as you can.** Compare squares and not roots. Compare products and not fractions. Count cents and not euros.

### Example 3 · Does the money last?

No program this time, only the decision. You have n prices (n ≤ 10^5), each up to 10,000.00 with two decimals, and a budget. Is the total at most the budget?

**First idea: decimals with a tolerance.** Look at the two sides.

- Errors: up to 10^5 steps, and the sum can reach 10^9. The rule gives 10^5 · 10^9 · 10^−16 = 0.01.
- Smallest real difference: one cent, 0.01.

The two sides touch. The rule is careful, and the true error will be much smaller. But you can't be sure, so you would be hoping.

**Second idea: whole cents.** Turn each price into cents and add `long long` values. The largest total is 10^11. Then `total <= budget` is exact, without any tolerance.

| Question | If yes |
|---|---|
| Can I count in a smaller whole unit? | Do that, and use `==`, `<` and `<=` freely |
| Do I compare two fractions, or two roots? | Multiply across, or compare the squares |
| Neither? Real measurements, angles, roots that stay | A tolerance between the errors and the real differences |

Go through the rows from top to bottom. The tolerance is the last choice and not the first one.

### Other traps with equality

{{code: LNG-04/nan.cpp region=nan}}

{{trace: LNG-04/nan.run.md}}

- For a NaN, `x == x` is false and `x != x` is true. Ordered comparisons such as `x < 0` and `x >= 0` are both false. Use `std::isnan(x)` to test for it directly.
- There are two zeros. They are equal, and `-0` can appear in your output. Add `+ 0.0` before you print it, or test for 0.

**Cutting after a calculation.** (0.1 + 0.7) · 10 is 8 on paper. `floor` gave me 7. If you know that the true values are whole numbers or far away from them, `floor(x + 1e-9)` helps.

**Sorting and sets.** A `set<double>` with 0.3 and 0.1 + 0.2 has two members. Don't try to repair this with a tolerance in the comparison function. "Close enough" has no clean groups: a can be close to b and b close to c, while a and c are not close. Sorting functions rely on clean groups. Use whole numbers as keys.

**float and double mixed.** `float f = 0.1; f == 0.1` is false. The two types have different marks for 0.1.

### Where the picture breaks

- Two people agree on a tolerance by feeling. In a program you can calculate it, from the errors on one side and the smallest real difference on the other.
- A second measurement may be better than the first. A `double` calculation gives the same wrong digits every time.
- Real tables don't come in sizes that differ by a hair. Nobody sells one of 120.0 cm beside one of 120.0000001 cm. Judges do write tests like the third case of Example 2, on purpose.

### Seven small failures

> [!watch] A loop that waits for a decimal
> `while (x != 1.0)` with steps of 0.1 never ends. Count with whole numbers.

> [!watch] One round too many
> `for (double x = 0; x < 1.0; x += 0.1)` should run 10 times and runs 11 times. After ten additions x is 0.9999999999999999, and that is still below 1. Count with an `int` from 0 to 9, and calculate `x = i * 0.1` inside.

> [!watch] Tolerance too small
> I added 0.1 a million times and compared with 100,000. The sum was off by 0.0000013. A relative tolerance of 10^−9 accepted it, and 10^−12 did not.

> [!watch] Tolerance too large
> With 10^−3 as tolerance and data with three places, neighbours look equal. Compare with the smallest possible difference first.

> [!watch] Cutting euros to cents
> `(int)(0.29 * 100)` is 28. Use `llround`, or read the two parts as whole numbers.

> [!watch] Comparing two divisions
> With whole numbers, `1 / 2 == 1 / 3` is true, because both are 0. With decimals, `0.3 / 0.1` is 2.9999999999999996 and does not equal 3. Compare `a * d` with `c * b` in `long long`. That is exact, as long as the products fit.

> [!watch] A tolerance for whole numbers
> If both sides are `long long`, there is no rounding error. `abs(a - b) < 2` then accepts 7 and 8 as equal and hides a real mistake. Use `==`. A tolerance is only for numbers that went through a decimal calculation.

### Check yourself

**1. Why does the loop with steps of 0.25 reach 1.0 exactly?**

<details class="answer">
<summary>Does a quarter have a mark?</summary>

Yes, 0.25, 0.5, 0.75 and 1 can all be stored exactly. Nothing is rounded, so the fourth step is exactly 1.

</details>

**2. The input has distances with at most two decimals, up to 1000. You have to find out whether two sums of 100 distances are equal. How?**

<details class="answer">
<summary>Which unit has no decimals?</summary>

Read each distance, turn it into hundredths with `llround(x * 100)`, add them as `long long` and use `==`.

</details>

**3. You get the speeds only as two** `double` **values. They carry errors of about 10^−12, and different speeds differ by at least 10^−6. Choose a tolerance.**

<details class="answer">
<summary>Somewhere between the two sides, with room on both</summary>

10^−9 is a good choice: a thousand times the errors, and a thousandth of the real differences.

</details>

**4. Which point is farther from the origin, (3, 5) or (4, 4)? Do it without a root.**

<details class="answer">
<summary>Does the root change the order?</summary>

Compare the squares: 34 and 32, so (3, 5) is farther. A larger square means a larger distance, so the root isn't needed.

</details>

**5. Why is** `a <= b` **on decimals as risky as** `a == b`**?**

<details class="answer">
<summary>What if both are equal on paper?</summary>

Then the rounding decides. If a came out a tiny bit too large, `a <= b` is false. Write `a < b + eps` if the equal case matters.

</details>

**6. Explain why a tolerance can't save the third case of Example 2.**

<details class="answer">
<summary>What is left to compare?</summary>

Both speeds were rounded to the same mark. The difference between them is exactly 0. With any tolerance, or with none, they look the same. The information was lost in the division.

</details>

### Change one thing

In the robot loop, change the step from 0.1 to 0.25. Everything else stays, also the `!= 1.0`. Does the robot stop?

Yes, after 4 steps and exactly at 1. I ran it.

That isn't a reason to trust the loop. A quarter happens to have a mark. I tried other steps too. 0.2 and 0.5 stop, and 0.05, 0.02 and 0.01 run away. A program shouldn't depend on which numbers are lucky. With a whole-number counter, every step size works.
