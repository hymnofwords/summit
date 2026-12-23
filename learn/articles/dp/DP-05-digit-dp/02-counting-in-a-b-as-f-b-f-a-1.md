---
id: DP-05.02
title: "Counting in [a, b] as f(b) − f(a − 1)"
level: L5
hard: false
prereqs: [DP-05.01]
cues: ["count numbers in a range a to b", "interval l to r digit property", "f(r) minus f(l minus 1)", "range [a, b] up to 10^18", "count values between two bounds"]
---

> [!story] The parking levels
> A garage labels its bays with consecutive numbers. The night manager wants to know how many bays from 70 to 79 carry exactly one 7. Another manager asks about bays 100 to 275. The bounds change every time.

The method of [[DP-05.01]] counts from 0 up to a limit. It has one ceiling and no floor. Adding a floor to the recursion means a second flag, a second set of cases and twice as many places to make a mistake. There is a shorter route.

### The picture: two odometer readings

> [!picture] Distance from two readings
> A car shows 12,000 at the start of a trip and 12,310 at the end. You do not count the kilometres one by one. You subtract the two readings.
>
> | In the car | In the count |
> |---|---|
> | reading at the end | `f(b)`, matches in `[0, b]` |
> | reading before the trip started | `f(a − 1)`, matches in `[0, a − 1]` |
> | distance driven | matches in `[a, b]` |
> | an odometer that starts at zero | the counter starts at 0 |

**Where the picture breaks.** A car's reading always rises by the same amount per kilometre. A count rises only when a matching number passes. It is still a running total, so subtraction works, but the total jumps irregularly. And the first reading is taken one step *before* the trip, not at its first number.

### The idea in plain words

Make one function `f(x)`: how many good numbers there are from 0 to x. Every good number in [a, b] is in [0, b] but not in [0, a − 1]. So subtract. The function needs no lower bound, so you write and test one routine only.

### A tiny example by hand

Use the rule "exactly one 7". Before reading on, guess the answer for bays 70 to 79.

Every number from 70 to 79 has a 7 in the tens place. Then 77 has two sevens, so 9 of them count. Now compute it as a difference: f(79) − f(69).

{{trace: DP-05/02.trace.md}}

For [70, 79], f(79) is 16 and f(69) is 7, leaving 9. The row for [0, 99] has no second term, because nothing lies below 0.

![A bar from zero to b, with the part below a removed, leaving the range from a to b.](img/02.svg)

> [!pause] Recap: count two prefixes and subtract
> Which two prefixes give the answer for [100, 275]?

<details class="answer">
<summary>Answer</summary>

f(275) and f(99). The trace gives 49 − 18 = 31.

</details>

### The precise version

Let $S$ be any set of good numbers, and let $f(x)$ be the number of members of $S$ in $[0, x]$, for $x \ge 0$. Set $f(-1) = 0$. Then for $0 \le a \le b$:

$$|S \cap [a, b]| = f(b) - f(a - 1).$$

In words: the good numbers in the range are those up to b, minus those strictly below a.

{{code: DP-05/range.main.cpp region=range}}

The one special case is `a = 0`. Then `a − 1` is −1, which the digit routine cannot read, since a minus sign is not a digit. Return 0 for it.

> [!booknote] Half-open form in the book
> The palindrome-free problem on [[book:PAPS:171|(p. 159 printed)]] asks for [a, b]. It computes two counts below a bound, [0, b + 1) and [0, a). The difference is the same answer. Its advantage is that `a = 0` needs no special case, but `b + 1` must not overflow.

The two styles differ only by one step at each end. Choose one, write it at the top of your function and never mix them.

**Very large bounds.** Some statements give bounds with a thousand digits. Then subtracting 1 is string work: walk from the right, turn each trailing 0 into 9, decrease the first non-zero digit, then drop a leading zero. Alternatively, count f(a) and subtract, then add back 1 if a is itself good. That avoids borrowing entirely.

### Why it works

> [!why] Disjoint pieces
> The range [0, b] splits into two disjoint pieces, [0, a − 1] and [a, b]. Counts of disjoint pieces add.

**What is being proved.** The formula above.

**Steps.** Since 0 ≤ a ≤ b, every integer of [0, b] is below a or at least a, never both. So $[0, b]$ is the disjoint union of $[0, a-1]$ and $[a, b]$. Counting members of S is additive over disjoint sets, so $f(b) = f(a - 1) + |S \cap [a, b]|$. Rearrange. When a = 0, the first piece is empty and its count is 0.

The same subtraction works for sums and for other quantities that add over disjoint pieces. It works for "how many", "total of the values" and "how many digits of each kind". It does **not** work for "the maximum value": knowing the maximum of [0, b] and of [0, a − 1] tells you nothing about [a, b].

**Check.** The trace row for [7, 7] has f(7) = 1 and f(6) = 0, so 1. A single number 7 has exactly one seven.

### What it costs

Two calls to `f` instead of one. With L = 19 that is a few thousand steps each, so the cost does not change in any practical way. If you have many queries with the same rule, build the free memo once and reuse it for every limit. The free values never mention the limit.

### Example problem E1 · The sevens on the doors

A hotel numbers its rooms from a to b. A brass digit is bought for every digit written on a door. How many brass sevens are needed? Bounds: 0 ≤ a ≤ b ≤ 10^15.

**Read the clue.** We are counting **digits**, not numbers. Room 777 needs three sevens.

**First attempt.** Count the rooms containing a 7 and multiply. It fails: rooms contain one, two or three sevens. For [1, 77] there are many more sevens than rooms with a seven.

**State.** Now a free block must report two things: how many numbers it contains and how many sevens they write. Keep the pair. When you put digit d in front of a block, the block's numbers stay the same count, and its sevens stay. If d is 7, each number in the block gains one more.

**Transition.**

$$\text{hits}_{new} = \sum_d \Big(\text{hits}_d + [d = 7] \cdot \text{numbers}_d\Big)$$

In words: add the hits from every branch, plus one hit per completion for the branch that starts with 7.

{{code: DP-05/written.hpp region=pair}}

The memo stores one pair per position. No extra data is needed, because the digit count never changes which choices are open.

**Worked values.** Take the rooms 0 to 29. The first digit branches into three blocks of ten. Each block writes one seven in its units, and none of the tens digits is 7.

{{trace: DP-05/02b.trace.md}}

The last lines show a range [65, 80] and the whole range up to 10^15. In a block of 10^15 numbers, each of the 15 positions holds a 7 exactly one tenth of the time. So the total is 15 × 10^14, which matches.

**Check the recipe.** Rooms 65 to 80 write 67, 70 to 76, 77 (two) and 78, 79. That is 1 + 7 + 2 + 2 = 12, the printed value.

> [!pause] Recap: a count of digits needs a pair, numbers and hits
> Which part do you multiply by when a 7 is put in front of a block?

<details class="answer">
<summary>Answer</summary>

The number of completions in the block. Each of those numbers gains one more 7.

</details>

### Choosing what to subtract

Before subtracting, check that your quantity really adds over disjoint pieces. A quick test is to split a small range in two and compare.

| Question about [a, b] | Subtract two prefixes? | Why |
|---|---|---|
| how many numbers are good | yes | counts add |
| total of the good numbers | yes | sums add |
| total digits written | yes | each number writes its own digits |
| how often each digit appears | yes, for every digit separately | each tally adds |
| the largest good number | no | a maximum does not subtract |
| the k-th good number in [a, b] | indirectly | find the k plus f(a − 1) th overall |

The last row is useful. The k-th good number at or after a is the (f(a − 1) + k)-th good number overall. You can then search for it with `f`, or with the block method of [[DP-05.05]].

**Test the subtraction separately.** Write a three-line loop that counts good numbers directly. Then compare it with your range function for every pair 0 ≤ a ≤ b ≤ 200. That is about 20,000 pairs and runs instantly. It catches the three usual faults at once: `a` in place of `a − 1`, a missing guard at 0, and a memo that leaked from the previous bound.

**A note on modular answers.** If `f` returns a remainder modulo MOD, the difference can be negative in C++. Write `(f(b) - f(a - 1) + MOD) % MOD`. The true difference is never negative, but its remainder form can look so.

### Worked example: a test in three lines

Range questions fail at the edges, and nearly always in the same places. So check your range program with `a = b`, with `a = 0`, and with a border at a power of ten. For "exactly one 7" that is `[7, 7]` with 1, `[0, 6]` with 0, and `[69, 70]` with 1. Then add up single numbers: the results for `[a, a]`, `[a+1, a+1]`, … must give the result for the whole range. This last test needs no second program.

### Where the picture breaks

The odometer only adds. Some questions are not additive over ranges. "The largest good number in [a, b]" cannot be found by subtracting two maxima. Use a search: ask `f` how many good numbers lie below a middle value and halve the range.

### Mistakes and misconceptions

> [!watch] Using f(b) − f(a)
> That drops a itself when a is good. For [7, 9] with one 7, it answers 0 instead of 1. The slip table in [[DP-05.01]] shows this.

> [!watch] Calling f(−1)
> With a = 0 the string of −1 begins with a minus sign. The digit loop then reads nonsense. Guard the case.

> [!watch] Bounds in the wrong order
> For `a = 9`, `b = 5` you compute `f(5) − f(8)`, a negative number. No range contains fewer than zero numbers. Read whether the statement guarantees `a ≤ b`. If not, exchange them or answer 0, whichever it asks for.

> [!watch] Overflow at `b + 1`
> In the half-open form you call `f(b + 1)`. For `b = 9223372036854775807` the addition overflows and gives the smallest number. Use the form `f(b) − f(a − 1)`, or keep the limit as a string.

> [!watch] A negative difference after the remainder
> `f(b) = 3` and `f(a − 1) = 10^9` can both be right as remainders, although the true `f(b)` is larger. The difference is negative, and C++ prints it like that. Compute `(f(b) - f(a - 1) + MOD) % MOD`.

> [!watch] Reusing values that touch the limit
> For the limit 345, "prefix 34, still tight" allows only the digits 0 to 5. With the next limit 349 it would be 0 to 9. If the tight value was stored, the second answer is too small. Store only states that are free.

> [!watch] Subtracting a maximum
> The largest digit sum up to 100 is 18, at 99. Up to 90 it is 17, at 89. For the range 91 to 100, `18 - 17 = 1` means nothing; the answer is 18. Only quantities that **add up** over separate parts can be subtracted. For a maximum, handle both limits in one digit DP.

### Check yourself

**1. Compute.** How many numbers in [8, 8] contain exactly one 7?

<details class="answer">
<summary>One number</summary>

0. The number 8 has no 7. f(8) − f(7) = 1 − 1.

</details>

**2. Predict.** What does the range program print for `0 100 1`?

<details class="answer">
<summary>Edge at the floor</summary>

18. The number 100 has no 7, so f(100) equals f(99) = 18. With a = 0 nothing is subtracted.

</details>

**3. Find the bug.** `ans = f(b) - f(a - 1);` crashes when `a = 0`. Why?

<details class="answer">
<summary>Minus sign</summary>

The routine turns −1 into the characters `-` and `1`, and `-` is not a digit. Guard with `a == 0 ? 0 : f(a - 1)`.

</details>

**4. Explain it back.** Why is it safe to reuse free memo entries for f(b) and f(a − 1)?

<details class="answer">
<summary>No limit inside</summary>

A free value counts completions with all digits allowed. It depends on the position and the extra data, not on b or a.

</details>

**5. True or false.** "The sum of the good numbers in [a, b] equals sum(b) − sum(a − 1)."

<details class="answer">
<summary>Additive</summary>

True. Sums over separate ranges add up, just like counts.

</details>

**6. Work it out.** You want the 3rd good number at or after a, and f(a − 1) = 10. Which overall rank is it?

<details class="answer">
<summary>Offset</summary>

The 13th: ten good numbers lie before `a`.

</details>

**Change one thing.** Make `below_a` call `count_sevens(a, k)` and run [7, 9] with k = 1. Predict first, then compare with the table above.
