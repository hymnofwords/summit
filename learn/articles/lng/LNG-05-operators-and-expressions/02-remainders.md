---
id: LNG-05.02
title: "Remainders and circles"
level: L1
hard: false
prereqs: ["LNG-05.01", "LNG-04.04"]
cues: ["modulo", "remainder operator %", "position in a circle", "wrap around", "after n steps in a cycle", "row and column from a number", "seat number to row and place", "number things from 0", "minus one then plus one", "seconds to hours minutes seconds", "last digit of a number", "clock arithmetic", "go backwards in a circle", "negative modulo in C++", "carousel", "repeating pattern"]
---

> [!story] Which horse stops at the gate?
> A small carousel has 5 horses, numbered 1 to 5. Every second it turns by exactly one horse. At second 0 horse 1 stands at the gate, at second 1 horse 2, and so on. After horse 5 comes horse 1 again. Your niece wants to ride horse 4. The operator says: "I stop the ride after 1000 seconds." Will horse 4 be at the gate?

You could count: 1, 2, 3, 4, 5, 1, 2, … a thousand times. Nobody does that. You notice that every 5 seconds the carousel is back where it started. So only the part that is left over after the full rounds matters. 1000 is exactly 200 rounds, nothing is left over, and horse 1 stands at the gate. Your niece has to wait.

That "left over" is what `%` gives you. In [[LNG-05.01]] you met it as the fifth bench. This section shows what it is really for: **anything that goes round in a circle**, and anything that is cut into equal pieces, like seats in rows or seconds in minutes.

### The picture

> [!picture] A carousel with numbered horses
> The horses go round and round. However long the ride is, only two things matter: how many full rounds were made, and how far into the next round the ride got.
>
> | The carousel | The program |
> |---|---|
> | k horses on the ring | The divisor `k` in `i % k` |
> | The number of seconds the ride ran | The number `i` |
> | Full rounds | `i / k` |
> | How many horses past the start of the last round | For `i ≥ 0` and `k > 0`, `i % k` lies between 0 and `k − 1` |
> | The horse at the gate, numbered from 1 | `i % k + 1` |
> | A ride that ends exactly after full rounds | `i % k == 0`: back at the start |

Here is the carousel with 5 horses, printed by a small program. Cover the right column and try to fill it in yourself.

{{trace: LNG-05/horses.trace.md}}

Look at the rows for 4, 5 and 6. At 4 the remainder is the largest it can be, 4. One more second and it does not become 5. It drops back to 0, and the full rounds go up by one. A remainder is like the seconds on a watch: it climbs, and at the top it falls back to zero while the next counter moves on.

### Two halves of one division

The rule from [[LNG-05.01]] says it in one line. For whole numbers i ≥ 0 and k > 0:

$$i = (i / k) \cdot k + i \,\%\, k$$

In words: the number is "so many full rounds" plus "the rest". For 13 and 5: 2 full rounds of 5 is 10, plus 3 left over. The quotient answers "how many times did it fit?" The remainder answers "where am I inside the current round?"

> [!why] Why the rest is always smaller than k
> Suppose the rest were k or more. Then one more full round would fit into it, and the division would have counted that round. So the rest is at most k − 1. It is also never negative when i is not negative, because you can't take away more than you have. That is the reason `i % k` lands on one of exactly k places, 0 to k − 1. It never falls off the ring.

This is the reason `%` is the tool for circles. Whatever number you put in, the result is a valid place on a ring of k places.

### Counting from 0, counting from 1

The remainder counts places from 0: the first place in a round is 0, the last is k − 1. People count from 1. Most mistakes with `%` come from mixing the two. There is a simple routine that always works:

1. **Shift down.** Subtract 1, so that the first thing has number 0.
2. **Split.** Use `/` for the round (or row, or hour) and `%` for the place inside it.
3. **Shift back.** Add 1 to every answer that should be counted from 1.

### Example 1 · The cinema seat

**The task.** A cinema numbers its seats 1, 2, 3, … row by row. Every row has k seats. Row 1 holds seats 1 to k, row 2 holds k + 1 to 2k, and so on. Given a seat number s, print its row and its place in the row, both counted from 1. (1 ≤ s, k ≤ 10^18)

```input
47 12
```

```output
4 11
```

![Four rows of 12 seats, numbered 1 to 48. Seat 47 is marked in row 4, place 11. Below: 47 minus 1 is 46 seats before it, 46 divided by 12 is 3 full rows, 46 modulo 12 is 10 places before it in its row. Add 1 to both.](img/seats.svg)

How many seats are in front of seat 47? 46. Rows 1 to 3 hold 36 of them, so 3 full rows. 10 more are in row 4 before our seat, so our seat is place 11 in row 4.

{{code: LNG-05/seat.teach.cpp region=seat}}

> [!pause] The last seat of a row
> Use the same program for seat 48. Then try the shorter idea without the shift: row `s / k + 1`, place `s % k`. What does each one print?

The program with the shift prints `4 12`, which is right: seat 48 is the last one in row 4. The version without the shift gets seat 47 right by luck and fails on 48:

{{code: LNG-05/seat-bug.cpp region=bug}}

{{trace: LNG-05/seat-bug.run.md}}

Row 5, place 0. There is no place 0, and seat 48 is not in row 5. The last seat of every row is exactly where "counting from 0" and "counting from 1" disagree. That is why the test with seat 47 alone was not enough. **Always test the last item of a row as well as one in the middle.**

The short version does the shift in the variable itself:

{{code: LNG-05/seat.contest.cpp region=seat}}

> [!why] Why the shift gives the right row and place
> Seat s has exactly s − 1 seats in front of it. Each full row in front holds k of them. So the number of full rows in front is (s − 1) / k, and our seat sits in the next row: (s − 1) / k + 1. The seats in front that are left after those full rows are all in our own row, to our left. There are (s − 1) % k of them, so our place is (s − 1) % k + 1. Check with 48 and 12: 47 seats in front, 47 / 12 is 3 full rows, so row 4. 47 % 12 is 11 seats to our left, so place 12.

### Splitting into units

Seconds into hours, minutes and seconds is the same idea twice over. An hour has 3600 seconds and a minute 60.

{{code: LNG-05/units.cpp region=units}}

{{trace: LNG-05/units.run.md}}

Read the middle part slowly. `seconds / 60` is 123: the number of whole minutes in the full time. But 120 of those minutes are already counted as the 2 hours. `% 60` keeps only the minutes that did not make a full hour: 3. The seconds work the same way: `seconds % 60` is 4.

Digits are units too. In base 10, the last digit of a number is `x % 10`, the second last is `x / 10 % 10`, and `x % 100` gives the last two together. Later, [[LNG-07.02]] repeats this in a loop to take a whole number apart, digit by digit. The program shows a small trap: `52907 % 100` is 7, not 07. A number has no leading zeros. If you have to print two digits, the output has to add the zero. `setw` and `setfill` from [[LNG-03.07]] do that.

### Clocks

Clocks are circles of 12 or 24 hours. 9 o'clock plus 7 hours: (9 + 7) % 12 = 4, so 4 o'clock. On a 24-hour clock, 5 hours after 22:00 is (22 + 5) % 24 = 3, so 03:00. The minutes on a clock are a circle of 60.

A 12-hour clock is a trap. It shows 12, never 0. 9 o'clock plus 3 hours gives (9 + 3) % 12 = 0. The clock face shows 12. This is the seat problem again: the dial counts from 1. Shift, split, shift back: (9 − 1 + 3) % 12 + 1 = 12.

### Example 2 · Backwards on the carousel

**The task.** A carousel has k horses, numbered 1 to k. You sit on horse h. The ride moves m places: forward if m is positive, backward if it is negative. Which horse is now where you were? (1 ≤ h ≤ k ≤ 10^18, |m| ≤ 10^18)

```input
5 2 -3
```

```output
4
```

Check it by hand: from horse 2, back one is 1, back two is 5, back three is 4.

Shift first: horse h becomes place h − 1, from 0 to k − 1. Add m and take `% k`. Forward, this is all you need. Backward brings in the trap from [[LNG-04.04]]: in C++ the remainder has the sign of the **first** number. For our sample, (2 − 1 − 3) % 5 is −2, and −2 + 1 would be horse −1.

The repair: a negative remainder lies between −(k − 1) and −1. Adding k once moves it onto the ring.

{{code: LNG-05/carousel.teach.cpp region=carousel}}

The teaching version takes `m % k` first. Whole rounds of the ride don't change anything, so it throws them away at once. What is left of m is less than k in size, and the sum stays small. The contest version does it in one line. It works for both directions without an `if`:

{{code: LNG-05/carousel.contest.cpp region=carousel}}

The inner `%` gives a value from −(k − 1) to k − 1. Adding k makes it 1 to 2k − 1, never negative. The outer `%` takes away the extra k if there is one. This is the formula `(x % m + m) % m` from [[LNG-04.04]], with the shift around it.

> [!booknote] Other languages disagree
> Python gives `-7 % 3 == 2`, always the place on the ring. C++ gives −1. Both are correct for their own rule, and both keep the pair rule from above, because Python also rounds `-7 // 3` down to −3 while C++ cuts `-7 / 3` towards zero to −2 [[book:PAPS:43|(PAPS, p. 31)]]. When you read a solution written in another language, check which rule it uses.

### What it costs

One division and one remainder take the same tiny time whether the ride is 13 seconds or 10^18 seconds. Walking horse by horse would take 10^18 steps. At about 10^9 simple steps per second, that is 10^9 seconds, more than 31 years. The stress test for this section does walk, but only for short rides. For long ones it first takes whole rounds away, the same idea as `%` itself.

**The sizes.** In Example 1, s − 1 is at most 10^18, which fits into a `long long`. In Example 2 the teaching version keeps h − 1 + m % k between −k and 2k, so at most 2·10^18. That still fits, because a `long long` goes to about 9.2·10^18 ([[LNG-04.02]]).

### Where the picture breaks

- A real carousel stops wherever it stops, and the next ride starts from there. `%` always measures from place 0. If a problem starts somewhere else, you add that start yourself, as in Example 2.
- A real carousel never runs backwards. In C++, `%` with a negative number gives a negative answer, and the picture says nothing about that. You need the repair from Example 2.
- A carousel has at least one horse. `% 0` has no ring at all, and the program crashes.

### Seven small failures

> [!watch] The last seat in a row
> Row `s / k + 1` and place `s % k` work for seat 47 and fail for seat 48 with 12 seats: row 5, place 0. Shift first: `(s - 1) / k + 1` and `(s - 1) % k + 1`.

> [!watch] Counting from 1 without the shift
> On 5 horses, horse 3 moved 2 forward: `(3 + 2) % 5` gives 0, and there is no horse 0. `(3 - 1 + 2) % 5 + 1` gives 5.

> [!watch] Backwards without the repair
> `(2 - 1 - 3) % 5` is −2 in C++. Add k if the result is negative, or use `(x % k + k) % k`.

> [!watch] Minutes above 59
> 7384 seconds are 2 hours, 3 minutes and 4 seconds. `seconds / 60` gives 123, all minutes since the start. The clock shows only what is left after full hours: `seconds / 60 % 60 = 3`.

> [!watch] A zero that disappears
> `52907 % 100` prints 7, not 07. If the output needs two digits, print the zero yourself.

> [!watch] A missing bracket
> `9 + 7 % 12` is 16, because `%` is done before `+`. Write `(9 + 7) % 12`, which is 4. [[LNG-05.03]] explains the order.

> [!watch] A ring with no places
> `17 % k` with k = 0 stops the program before it prints anything more. A judge reports a runtime error. If k can be 0, handle that case first.

### Check yourself

**1. A festival starts on a Monday, which is day 1. What weekday is day 1000?**

<details class="answer">
<summary>Which day is number 0 after the shift?</summary>

Shift: day 1000 is 999 days after day 1. 999 % 7 is 5, so five days after Monday: a Saturday. Without the shift you would compute 1000 % 7 = 6 and land on Sunday.

</details>

**2. On a carousel with 5 horses you sit on horse 1. The ride goes 7 places backwards. Which horse is now at your old place?**

<details class="answer">
<summary>Try going round by hand first</summary>

Horse 4. By hand: 5, 4, 3, 2, 1, 5, 4. With the formula: (1 − 1 − 7) % 5 is −2, plus 5 is 3, and % 5 is still 3. Shift back: horse 4.

</details>

**3. A film is 100000 seconds long (a very long film). Write it as hours, minutes and seconds. What changes if you also want days?**

<details class="answer">
<summary>Which division needs a % after it, and which doesn't?</summary>

100000 / 3600 = 27 hours, 100000 / 60 % 60 = 46 minutes and 100000 % 60 = 40 seconds: 27:46:40. The hours have no `%`, because nothing bigger takes them away. With days, the hours need one: 100000 / 86400 = 1 day and 100000 / 3600 % 24 = 3 hours.

</details>

**4. True or false: in C++,** `a % k` **is always between 0 and k − 1 when k > 0.**

<details class="answer">
<summary>Think of a negative a</summary>

False. It is true when a ≥ 0. For a = −7 and k = 5, `a % k` is −2. It is still smaller than k, but it is below 0. The rule that always holds: the result is between −(k − 1) and k − 1.

</details>

**5. Predict the output of** `cout << 52907 / 100 % 10;`**.**

<details class="answer">
<summary>What does / 100 do to the last two digits?</summary>

It prints 9. Integer division by 100 removes the tens and units digits, leaving 529. Taking the remainder modulo 10 extracts its last digit. More generally, for a non-negative number, divide by the place value first and then take the remainder modulo 10.

</details>

**6. Explain in three sentences why a cinema seat needs "minus one, then plus one".**

<details class="answer">
<summary>Who counts from 0?</summary>

`/` and `%` split a count that starts at 0. The seats are numbered from 1, so seat s has s − 1 seats in front of it, and that is the count to split. Rows and places are again counted from 1, so you add 1 to both results.

</details>

### Change one thing

In Example 1 you went from a seat number to row and place. Now the cinema prints tickets that show only **row r and place p**, and the cash register needs the seat number. Go the other way.

There are r − 1 full rows in front of the row, with k seats each, and then p seats up to and including yours. So the seat number is (r − 1) · k + p. For row 4, place 11 with 12 seats: 3 · 12 + 11 = 47, which is where Example 1 started. The two directions undo each other. Going from a seat to a row and place takes `/` and `%`. Going back takes `*` and `+`. When you write one direction, the other one makes a quick check.
