---
id: LNG-07.02
title: "Digit-by-digit loops"
level: L1
hard: false
prereqs: [LNG-07.01]
cues: ["last digit","digit sum","number of digits","divide by ten","leading zeros","alternating weights"]
---

> [!story] The smudged label
> A parcel has the number 40207. Next to it is a small box for a check digit. The box has been rubbed clean. The label printer starts on the right, gives the digits alternating weights of one and three, and adds the results. What goes in the box?

We will invent a precise printer rule and rebuild it. The spare digit goes in its own box. It is the smallest amount from zero through nine that makes the total a multiple of ten. We never move the original digits when we fill the box.

You could learn a separate trick for each possible length. That gets awkward when the number can have nineteen digits. There is a more useful skill here. If you can separate the final digit from everything to its left, you can repeat the same action until the number is gone.

### What integer division gives you

Take 47 counters. Make as many groups of ten as possible. Four complete groups use 40 counters and seven remain. In C++, with nonnegative integer inputs, `47 / 10` gives 4 and `47 % 10` gives 7. The percent sign here means **remainder**. Neither calculation changes 47.

Now try 40207. There are 4020 complete groups and seven left over. Putting them back gives `4020 * 10 + 7`. The ones place always holds the remainder because every other place contributes a multiple of ten. This gives us two operations on an integer variable called `x`.

- `x % 10` inspects the rightmost digit. Keep that digit if you will need it later.
- `x /= 10` replaces the number with its whole groups of ten. That removes the rightmost digit.

Use integers. If the divisor were `10.0`, division would produce a floating-point result. We need a whole count of groups. Keeping the calculation in integers also avoids losing low digits of a large number.

> [!picture] A roll of detachable number tabs
> Imagine five tabs in a row. Only the rightmost tab sticks out of the dispenser. Read it, record its contribution, then tear it off.
>
> | Dispenser | Integer loop |
> |---|---|
> | Printed tabs still inside | `remaining` |
> | Rightmost visible tab | `remaining % 10` |
> | Tear off one tab | `remaining /= 10` |
> | Mark the next tab light or heavy | Switch the weight |
> | Record what you have used | Update the total and length |

![The rightmost seven is taken from 40207. The next digit is zero and must still switch the weight.](img/peel.svg)

**Where the picture breaks.** A physical strip can distinguish 007 from 7. An integer variable holding seven cannot tell which spelling the user typed. If the task is about a fixed-width code, read characters and preserve every position. This section works with a nonnegative number written without extra leading zeros.

### Example 1 · Do the arithmetic before writing the loop

The first tab is 7. Its weight is one, so write down seven. The next tab is zero. Its weight is three. It adds nothing, yet we have used a position. The next weight goes back to one. The digit 2 contributes two. Another zero contributes nothing. The final 4 contributes four.

{{trace: LNG-07/label.trace.md}}

Run your finger down the last column. Each value there becomes the first value of the next row. In the second row, the number starts at 4020 and becomes 402. The zero has disappeared from the right and the left portion has stayed intact.

The final weighted total is 13. From 13 the next multiple of ten is 20, so the spare digit is 7. The result has two fields. The original length is 5 and the check is 7. If your method instead reports 3 as the length, it counted nonzero digits. The printer charges a position for every digit, including a zero.

> [!pause] An example that catches a surprisingly good wrong solution
> Suppose a program changes the weight only after a nonzero digit. Try 102. What does the hundreds digit weigh? Would the sample 40207 alone convince you the code handles every zero?

For 102 the rightmost 2 has weight one. The zero uses weight three. The 1 gets weight one. The total is 3. Skipping the weight change on the zero gives the 1 weight three and a total of 5. This is a useful three-digit test because the digit beyond the zero is nonzero.

### When zero is the entire number

Consider a loop that runs while `remaining > 0`. With input 0 it performs no work. That happens to give the right sum of digits. It gives the wrong digit count. A printed zero occupies one place.

The clean rule here is to process the current units digit once, then ask whether any higher places remain. A `do` loop puts those actions in the right order. On input 0, the remainder is zero, the length becomes one and the division leaves zero. The bottom test fails immediately. The weight changed, but no second digit uses it.

This also explains why you should decide what zero means from the problem. If zero is the signal to stop reading parcels, it is never a parcel. Put that decision in the outer input logic. For our single parcel, zero is a valid label.

### Write the machine's instructions

Input is one whole number from 0 through `1000000000000000000`. Output the number of decimal digits and the check digit separated by one space. Weights start at one on the right and alternate one, three, one, three. A total that is already a multiple of ten needs a check of zero.

```pseudo
start with zero positions used and zero total
set the current weight to one
repeat
    find the last digit
    add its weighted contribution
    count one position
    remove that digit from the number
    change the weight for the next position
until no higher digits remain
find the smallest extra digit that completes a multiple of ten
```

There are two small decisions in that last line. First find how far the total has gone past a multiple of ten. That is `total % 10`. Call it `r`. For a nonzero remainder we need `10 - r`. For zero we need zero. The expression `(10 - r) % 10` handles both. The outside remainder turns the otherwise illegal answer 10 into zero.

### Example 2 · Test a real pair of labels

```input
40207
```

```output
5 7
```

Now try the same rule on 17. Seven contributes 7, and the tens digit contributes 3. The total is 10. The answer is `2 0`. This second case is small enough to expose a missing final remainder, and its even length catches a reversed weighting direction.

{{code: LNG-07/label.teach.cpp}}

Read `remaining` into a `long long` because the input can exceed the range of a typical `int`. Keep the length and total in separate variables. One counts positions. The other measures their combined contribution. Start the weight at one because the first digit you inspect is the units digit.

The remainder always lies between zero and nine. Assigning it to an `int` is safe here. Add the product before switching the weight. Increment the length even when the product is zero. Divide the working copy, then compute `4 - weight`. If the old weight was one, this gives three. If it was three, it gives one. There are no other possibilities.

Notice the final semicolon after `while (remaining > 0)`. It completes the `do` statement. Compute the check after the loop, when every position has contributed. Output length first because that is what the contract requires.

### Why it works for any permitted length

> [!why] Separate what you have used from what you still owe
> At the start of each trip, the total accounts for exactly the removed rightmost digits. The length counts them. The current weight belongs to the next digit, and the remaining number contains the untouched higher places.

At the start the removed part is empty, so both counters are zero. The next place is the units place. Suppose the promise holds. Division with remainder splits the remaining number into ten times its higher places plus one digit. That digit is exactly the next one owed. Its contribution uses the current weight. We then count the position, discard the digit and prepare the other weight. All four parts of the promise hold again.

After the third trip on 40207, the processed suffix is the three characters 207. We have recorded total 9, length 3 and weight 3 for the next position. The untouched number is 40. Treating the suffix as a sequence of positions explains why its middle zero mattered.

For any positive remaining number, division by ten leaves a smaller nonnegative integer. The process must finish. A starting zero takes the single trip we already checked. At exit no higher place remains. The final remainder rule gives a number from zero to nine that completes a multiple of ten. No two different digits in that range can both work because their difference would have to be a nonzero multiple of ten.

### Cost and a second way to track the weight

A number with `d` decimal digits takes exactly `d` iterations, including the special one-digit spelling of zero. Time is `O(d)` and extra space is `O(1)`. The largest allowed input is a one followed by eighteen zeros. At most nineteen digits contribute at most 27 each, so the total cannot exceed 513. This loose bound is enough to choose the type.

{{code: LNG-07/label.contest.cpp}}

The short version uses the number of already processed digits to choose the weight. If that number is even, the next weight is one. Otherwise it is three. The conditional expression `test ? a : b` chooses `a` when the test succeeds and `b` otherwise. Increment the counter after using it. Incrementing first would start on weight three.

### Six ways a digit loop goes wrong

> [!watch] Remove the digit before reading it
> For the number 7, `x /= 10` leaves 0, and then `x % 10` reads 0. The seven was never seen. For 47 you record 4 and 0 instead of 7 and 4. The division throws the last digit away for good. First `digit = x % 10`, then `x /= 10`.

> [!watch] Stop when the last digit is zero
> The test `x % 10 != 0` fails immediately on 30. There is still a 3 to process. Test the number left after removing the current digit.

> [!watch] Read the wrong end first
> For 12, the required total is two plus three, or 5. Starting on the left gives one plus six, or 7. A palindrome can hide this mistake.

> [!watch] Confuse the check with the remainder
> For input 3 the remainder is 3. Adding another 3 gives 6. We need 7 to reach 10. Verify by adding the result back.

> [!watch] Forget the input width
> The code on a parcel is `0003`, four characters. After `int x; cin >> x;`, only 3 is left, and the length comes out as 1. An integer does not remember its leading zeros. If the statement says "a code of length four", read a `string` and walk through its characters.

> [!watch] Apply a nonnegative recipe to signed input
> In C++20, integer division truncates toward zero. For minus 12 the remainder on division by ten is minus two. Our proof assumes digits from zero to nine. If signs are allowed, handle the sign separately. Negating the smallest signed value in its own type can overflow.

> [!watch] Forget to switch the weight
> The weights change from digit to digit. If the weight always stays 1, the total for 12 is 3 instead of 5. For a number with one digit nothing looks wrong. Change the weight in every trip, also after a zero, and test with two digits.

### Check yourself

**One digit or no iterations?** Trace a digit counter that starts at zero and runs while n is positive. Try 10, 1 and 0. Which result describes the loop correctly but the written number incorrectly?

<details class="answer">
<summary>Show the reasoning</summary>

The loop runs twice, once and zero times. The written numeral 0 still has one digit. For nonnegative input, process a digit before testing whether any remain, or handle zero on entry. A digit sum can hide the same missed iteration because the skipped digit contributes zero.

</details>

**1. After two iterations on 1005, what has the program stored?**

<details class="answer">
<summary>Inspect the boundary between digits</summary>

The working number is 10. The digit count is two. The total is 5. The new weight is one. The zero next to the 5 consumed a position.

</details>

**2. What output does 90 produce?**

<details class="answer">
<summary>Keep the final zero</summary>

The zero uses weight one. Nine uses weight three. The total is 27, so the output is `2 3`.

</details>

**3. Can a zero starting value and an empty suffix be distinguished?**

<details class="answer">
<summary>Use the point in time</summary>

Yes. At entry the problem promises one printed digit even for zero. After processing a digit, a remaining zero says that no higher position exists. The bottom test makes this distinction.

</details>

**4. How would you find the ordinary digit sum?**

<details class="answer">
<summary>Keep the traversal</summary>

Add the remainder itself at every step. Remove the weight switch and the final check calculation. The rule for advancing to the next digit stays the same.

</details>

**5. Does a correct check digit prove that the parcel number was copied perfectly?**

<details class="answer">
<summary>Try two labels</summary>

No. For 13 and 20 the totals are both 6. Both accept a check digit of 4. The check can catch some mistakes, but different labels can share it.

</details>

### Change the base, keep the reasoning

A base tells you how many units make one group. In binary, two units make a group. Replacing ten with two in the extraction and division steps gives bits from right to left. For 13, the remainders are 1, 0, 1, 1. Read them backward to get the binary spelling 1101. A base must be at least two for positive values to shrink.

You can also build a reversed decimal number by multiplying an answer by ten and adding each extracted digit. Before trying that variant, check the answer's range separately. A small enough input does not automatically guarantee that every intermediate answer fits. The safest first exercise is to print the extracted digits one by one. That exposes their order without building a larger integer.
