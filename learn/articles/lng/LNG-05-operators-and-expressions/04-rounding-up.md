---
id: LNG-05.04
title: "Rounding up a division"
level: L1
hard: false
prereqs: ["LNG-05.02", "LNG-04.04"]
cues: ["ceiling division", "round up integer division", "(a + b - 1) / b", "how many boxes needed", "how many buses", "ceil gives wrong answer", "ceil of a big number", "next multiple of k", "round up to a multiple", "waiting time until next bus", "count multiples in a range", "how many numbers divisible by k from l to r", "r / k - (l - 1) / k", "round away from zero"]
---

> [!story] Seven children at the school gate
> A class of 31 children goes on a trip. The minibuses have 8 seats each. You divide: 31 / 8 = 3, and book three buses. On the morning of the trip, three full buses drive away, and seven children are still standing at the school gate with their packed lunches. What went wrong?

The division answered "how many buses can be **filled**". The trip needed "how many buses are **needed**". Whole division cuts the fraction off, and here the fraction was seven children. Whenever something left over still needs a whole unit, you have to round **up**.

This happens all the time: boxes for eggs, pages for lines, rounds for players, trips for a lift. This section shows the standard way to round up with whole numbers, why it works, and why `ceil` is a trap.

### The picture

> [!picture] Minibuses for a school trip
> Children fill the buses one seat after the other. When a bus is full, the next one starts. The last bus may be only partly full, but it still drives.
>
> | The trip | The program |
> |---|---|
> | n children | The number to divide, `n` |
> | k seats per bus | The divisor `k` |
> | Full buses | `n / k` |
> | Children left after the full buses | `n % k` |
> | One more bus, if anyone is left | `+ 1` only when `n % k` is not 0 |
> | Buses needed | `(n + k - 1) / k` |

![Four buses with 8 seats each. Three are full with 24 children, the fourth holds the last 7 children and has one empty seat. Below: 31 / 8 = 3 would leave seven children at school; (31 + 7) / 8 = 4. Any rest from 1 to 7 reaches the next bus, rest 0 does not.](img/buses.svg)

### Two ways to say "one more if anything is left"

**The direct way.** Count the full buses, and add one if someone is left:

`n / k + (n % k != 0)`

The comparison `n % k != 0` is true or false, which in arithmetic is 1 or 0 ([[LNG-05.06]] shows more of this). So it adds exactly one bus when children are left.

**The short way.** Add k − 1 before dividing:

`(n + k - 1) / k`

Here is the short way for buses with 4 seats, printed by a program. Look at the rows for 4 and 5:

{{trace: LNG-05/up.trace.md}}

With 4 children, adding 3 gives 7, which is not enough for a second bus. With 5 children, adding 3 gives 8, which reaches the second bus exactly. The extra k − 1 is "almost a full bus". It pushes any rest of 1 or more over the edge, and a rest of 0 stays below it.

> [!why] Why adding k − 1 always works
> Write n as q full buses plus a rest r: n = q · k + r, with r between 0 and k − 1.
>
> - **If r = 0**, nobody is left, and we need q buses. n + k − 1 = q · k + (k − 1). The extra k − 1 is less than one full bus, so the division gives q.
> - **If r is 1 or more**, we need q + 1 buses. n + k − 1 = (q + 1) · k + (r − 1). Now r − 1 is between 0 and k − 2, still less than a bus, so the division gives q + 1.
>
> Both cases give the right answer. Check with 31 and 8: q = 3, r = 7, and 31 + 7 = 38 = 4 · 8 + 6. The division gives 4.

### Example 1 · Minibuses

**The task.** n children (0 ≤ n ≤ 10^18) and buses with k seats (1 ≤ k ≤ 10^18). Print how many buses are needed, and how many seats stay free in total.

```input
31 8
```

```output
4 1
```

> [!pause] Before you look
> How many free seats are there with 32 children? And with 0 children?

{{code: LNG-05/buses.teach.cpp region=buses}}

The free seats are all the seats of the booked buses minus the children: 4 · 8 − 31 = 1. With 32 children it is 4 buses and 0 free seats. With 0 children it is 0 buses and 0 free seats, which is right too: no children, no trip.

The contest version uses the direct way. It gives the same results, and it can never overflow, because it never adds anything to n:

{{code: LNG-05/buses.contest.cpp region=buses}}

**The sizes.** In the short way, n + k − 1 can be almost 2·10^18. That still fits into a `long long`. With `int` and n close to 2·10^9, the sum would overflow ([[LNG-04.03]]). The checking build stopped such a program with "Illegal instruction" before it printed the answer.

### Example 2 · The next ferry

**The task.** A ferry leaves at minute 0, k, 2k, 3k and so on. You arrive at minute t. When does the first ferry leave that you can still catch, and how long do you wait? A ferry that leaves at minute t is caught. (0 ≤ t ≤ 10^18, 1 ≤ k ≤ 10^18)

```input
50 20
```

```output
60 10
```

This is rounding up again, but now to a **multiple** of k. "How many intervals of k until I can leave" is t / k rounded up. Multiply by k to get back to minutes:

{{code: LNG-05/ferry.teach.cpp region=ferry}}

(50 + 19) / 20 is 3, and 3 · 20 = 60. For t = 60 it gives (60 + 19) / 20 = 3 again, so the ferry at 60 itself, with no wait.

The contest version computes the wait first. `t % k` is how far you are past the last ferry. `k - t % k` is how far you are from the next one:

{{code: LNG-05/ferry.contest.cpp region=ferry}}

> [!pause] The outer % 
> Why does the wait need a second `% k` at the end? Try t = 60.

60 % 20 is 0, and k − 0 is 20: without the outer `%`, you would wait for the **next** ferry, at 80, while one is leaving right now. The outer `% k` turns a full 20 into 0. Every other wait, from 1 to 19, is unchanged.

### Example 3 · Lamps on a street

**The task.** The lamps on a street are numbered from l to r. Every lamp whose number is divisible by k is a red one. How many red lamps are there? (1 ≤ l ≤ r ≤ 10^18, 1 ≤ k ≤ 10^18)

```input
10 30 7
```

```output
3
```

They are 14, 21 and 28. In [[LNG-05.01]] you counted even pages with "up to the end, minus before the start". The same works for every k. From 1 to r there are r / k multiples of k. From 1 to l − 1 there are (l − 1) / k. The difference counts the ones from l to r:

{{code: LNG-05/lamps.teach.cpp region=lamps}}

30 / 7 is 4 (7, 14, 21, 28), and 9 / 7 is 1 (just 7). 4 − 1 = 3.

The contest version counts in another way. The first multiple at or after l is number (l + k − 1) / k in the list of multiples: rounding up. The last one at or before r is number r / k: rounding down. Count from the first to the last, both included:

{{code: LNG-05/lamps.contest.cpp region=lamps}}

For the sample, the first is (10 + 6) / 7 = 2, which is 14, and the last is 30 / 7 = 4, which is 28. So 4 − 2 + 1 = 3. Two different methods with the same answer, and the stress test compared both against a program that walks along the street.

### Why ceil is a trap

C++ has a function `ceil` that rounds a decimal up. It is tempting to use it, and it goes wrong in two ways:

{{code: LNG-05/ceil-bug.cpp region=bug}}

{{trace: LNG-05/ceil-bug.run.md}}

**First line, first number: 3.** `n / seats` is a division of two whole numbers, so the result is already 3 before `ceil` sees it. Rounding 3 up gives 3.

**First line, second number: 4.** `1.0 * n` makes it a decimal division, 3.875, and `ceil` gives 4. Correct, for small numbers.

**Second line: off by one.** For n = 10^17 + 1 and 10 seats, the answer is 10^16 + 1. A `double` keeps only about 15 to 16 true digits ([[LNG-04.05]]). 10^17 + 1 has 18 digits, and the + 1 is lost when it turns into a `double`. `ceil` then rounds a number that is already exactly 10^16. The whole-number formula gives the right answer.

The rule: **for whole numbers, round up with whole numbers.** `ceil` is for real decimals, like a length of 3.2 metres.

### Rounding away from zero, and negative numbers

For positive numbers, rounding up is the same as rounding away from zero. For negative numbers the two differ, and C++ division already rounds them up: −7 / 3 is −2, and the exact value −2.33 lies below −2. So the formula `(n + k - 1) / k` is wrong for negative n. It gives −1 for −7 and −2 for −9 by 3, where the correct results are −2 and −3.

If n can be negative, use `n / k + (n % k > 0)`. The remainder is positive only for positive n with something left over, and only then is one added. On −9, −8 and −7 by 3 it gave −3, −2 and −2, the same as `ceil` on the exact value. For counts of buses, boxes and pages, n is never negative, and the short formula is fine.

### What it costs

One addition and one division, whatever the numbers. The stress tests check every formula against a slow program that does the work by hand: filling bus after bus, looking at every minute, walking from lamp to lamp. For huge inputs those programs first jump over whole blocks, or they would run for years.

### Where the picture breaks

- You can't book a bus for −3 children. The formula with k − 1 only works for n ≥ 0. For negative n, see the previous part.
- A real bus company might have buses of different sizes. The formula needs one k for every bus.
- Children can see a half-full bus. A whole division can't: the rest is gone unless you ask for it with `%`.

### Seven small failures

> [!watch] Rounded down
> `31 / 8` is 3 buses, and seven children stay behind. Use `(31 + 8 - 1) / 8`, which is 4.

> [!watch] k instead of k − 1
> `(n + k) / k` gives 5 buses for 32 children and 8 seats. One bus drives empty. Add k − 1, not k.

> [!watch] ceil after the division
> `ceil(n / seats)` is 3 for 31 and 8, because `n / seats` already cut the fraction off.

> [!watch] ceil on a big number
> `ceil(1.0 * n / 10)` for n = 10^17 + 1 gives 10^16, one too few.

> [!watch] The ferry that is leaving now
> `k - t % k` for t = 60 and k = 20 is a wait of 20. Write `(k - t % k) % k`, which is 0.

> [!watch] The first lamp forgotten
> `r / k - l / k` for 7, 7, 7 gives 0, but lamp 7 is red. Use `(l - 1) / k`.

> [!watch] A negative number
> `(n + k - 1) / k` for −9 and 3 gives −2. Use `n / k + (n % k > 0)`, which gives −3.

### Check yourself

**A ceiling that does not overflow** You need boxes of capacity 10. For 20 items and 21 items, what information does integer division throw away?

<details class="answer">
<summary>Show the reasoning</summary>

Both quotients are 2. The remainders are 0 and 1, so only the second order needs an extra box. For a nonnegative count n and positive capacity d, use `n / d + (n % d != 0)`. This also returns zero for an empty order and never needs to form n + d − 1.

</details>

**1. A farm packs 100 eggs into boxes of 12. How many boxes are needed, and how many places stay empty?**

<details class="answer">
<summary>Is anything left after the full boxes?</summary>

(100 + 11) / 12 = 9 boxes. 9 · 12 = 108 places, so 8 stay empty. Check: 8 full boxes hold 96, the ninth holds the last 4.

</details>

**2. What does** `(n + 3) / 4` **give for n = 0? Is that right for buses with 4 seats?**

<details class="answer">
<summary>How many buses for nobody?</summary>

0, because 3 / 4 is 0. Right: nobody needs no bus. The extra 3 never reaches a whole bus on its own.

</details>

**3. A printer prints on both sides of a sheet. How many sheets does a text of 7 pages need?**

<details class="answer">
<summary>Two pages fit on a sheet</summary>

(7 + 1) / 2 = 4. Three sheets hold 6 pages, and the seventh needs a fourth sheet, printed on one side.

</details>

**4. Buses leave every 15 minutes, starting at minute 0. You arrive at minute 47. When does your bus leave, and how long do you wait?**

<details class="answer">
<summary>Round 47 up to a multiple of 15</summary>

(47 + 14) / 15 = 4, and 4 · 15 = 60. You wait 13 minutes. The other way: 47 % 15 is 2, and (15 − 2) % 15 is 13.

</details>

**5. How many numbers from 10 to 20 are divisible by 3?**

<details class="answer">
<summary>Up to 20, minus up to 9</summary>

20 / 3 − 9 / 3 = 6 − 3 = 3. They are 12, 15 and 18.

</details>

**6. True or false:** `(n + k - 1) / k` **is the same as** `n / k + 1`**.**

<details class="answer">
<summary>Try n = 8 and k = 4</summary>

False. For 8 and 4 the first gives 11 / 4 = 2 and the second gives 3. They differ exactly when nothing is left over, n % k == 0. The first rounds up. The second always adds a bus.

</details>

### Change one thing

In Example 1, every bus now needs one teacher on board. A bus with k seats takes only k − 1 children. The formula stays the same, with k − 1 in place of k: buses = (n + (k − 1) − 1) / (k − 1).

For 31 children and 8 seats: 7 children per bus, and (31 + 6) / 7 = 5 buses. The free seats are 5 · 7 − 31 = 4. Five teachers travel too. Watch the new edge: with k = 1, every seat is taken by a teacher, and k − 1 is 0. The division by 0 would stop the program, and the trip can't happen at all. A changed rule can make a safe formula unsafe, so check the divisor again.
