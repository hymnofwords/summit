---
id: LNG-05.07
title: "And, or, not"
level: L1
hard: false
prereqs: ["LNG-05.06"]
cues: ["&& || !", "logical and or not", "and vs or mistake", "x == 1 || 2 always true", "short-circuit evaluation", "avoid division by zero in a condition", "order of conditions matters", "opposite of a condition", "De Morgan", "outside a range", "do two intervals overlap", "booking collision", "leap year condition", "ternary operator ? :", "condition ? a : b", "0 is false, everything else true", "!!x", "single & instead of &&"]
---

> [!story] Free entry for nobody
> A museum lets children under 6 and people over 65 in for free. The ticket machine has the rule `age < 6 && age > 65`. For a whole month, not a single visitor gets a free ticket. Grandparents complain. Children cry. The programmer tests it with ages 4, 30 and 70, and the machine says "pay" every time. What is wrong?

The sign says "children **and** people over 65", so the programmer typed "and". But no person is under 6 and over 65 at the same time. The sign meant: free if you are a child, **or** if you are over 65. In everyday speech "and" often lists two groups. In a condition it means "both at once".

This section shows the three logical operators, `&&`, `||` and `!`. It covers how to choose between them, how to turn a condition around, and the rule that decides which part of a condition is even looked at. That rule is what protects programs from dividing by zero.

### The picture

> [!picture] Two locks on one door, or two doors
> A door with two locks opens only when both locks are open. A building with two doors lets you in when at least one of them is open. Someone trying the locks starts with the first one and stops as soon as the answer is clear.
>
> | Locks and doors | Conditions |
> |---|---|
> | A lock that is open | A condition that is `true` |
> | One door with two locks | `a && b`: true only if both are true |
> | Two doors side by side | `a \|\| b`: true if at least one is true |
> | "The door is **not** locked" | `!a`: the opposite of a |
> | The first lock is stuck, so nobody tries the second | `&&` stops after a false first part |
> | The first door is open, so nobody walks to the second | `\|\|` stops after a true first part |

### The three operators

`&&` is "and", `||` is "or", `!` is "not". Each one gives `true` or `false`. The program printed all four combinations of two conditions a and b:

{{trace: LNG-05/truth.trace.md}}

- `a && b` is true in only one row: when both are true.
- `a || b` is false in only one row: when both are false. "Or" in C++ includes "both". The last column shows the other kind of "or", "exactly one of them", which is written `a != b` for two `bool` values.
- `!a` turns true into false and false into true.

C++ also accepts the words `and`, `or` and `not`, and `not_eq` for `!=`. They are rarely used, but you may meet them in other people's code [[book:MC:51|(MC, p. 39)]]. The program printed the same results with the words as with the signs.

The museum machine needed `age < 6 || age > 65`. For 4, 30 and 70 it printed 1, 0 and 1: two free tickets, one paid.

### Write the condition in words first

Most wrong conditions are right code for a wrong sentence. So before you type, write the condition in plain words, and read it back:

1. Write who passes. "A child under 6. Or a person over 65."
2. Underline each single test. "under 6", "over 65".
3. Decide between them: must **both** hold for one person, or is **one** enough? One is enough, so `||`.
4. Translate each single test with the table from [[LNG-05.06]]. Then test one value from every group: 4, 30 and 70.

### Any number can be a condition

A condition doesn't have to be a comparison. **Every number counts as a condition: 0 is false, and everything else is true** [[book:MC:51|(MC, p. 39)]]. So `if (x)` means `if (x != 0)`, and `if (!z)` means `if (z == 0)`.

`!!x` uses this to turn any number into 0 or 1. The first `!` gives false for every number except 0. The second turns it around. The program printed 1 for `!!7` and 0 for `!!0`. You will see `if (n)` and `while (t--)` a lot in contest code. They are short for "while it is not 0".

### Example 1 · Two bookings of one room

**The task.** A meeting room has two bookings. The first runs from time a to time b, the second from c to d. A booking from 9 to 12 ends at 12, and the room is free again at exactly 12. For each of t pairs of bookings, print COLLISION if they use the room at the same time, otherwise OK. (1 ≤ t ≤ 10^5, 0 ≤ a < b ≤ 10^18, 0 ≤ c < d ≤ 10^18)

```input
4
9 12 11 14
9 12 12 14
9 17 11 12
14 16 9 10
```

```output
COLLISION
OK
COLLISION
OK
```

![Four rows, each with two bars on a time line from 8 to 17. Row 1: 9 to 12 and 11 to 14 overlap, collision. Row 2: 9 to 12 and 12 to 14 only touch, fine. Row 3: 11 to 12 lies inside 9 to 17, collision. Row 4: 14 to 16 and 9 to 10 are far apart, fine.](img/bookings.svg)

Overlaps come in many shapes: partly, completely inside, the other way round. Trying to list all of them is a trap. The **opposite** is much easier. Two bookings don't collide when one of them is over before the other begins. Either the first ends before the second starts, b ≤ c, or the second ends before the first starts, d ≤ a. Either is enough, so `||`:

{{code: LNG-05/booking.teach.cpp region=booking}}

`apart ? "OK" : "COLLISION"` picks one of two texts. This is the operator with `?` and `:`, explained further down.

Row 2 shows why it is `b <= c` and not `b < c`. The first booking ends at 12 and the second starts at 12. They touch, and they don't collide.

The contest version asks the opposite question directly, "do they collide?":

{{code: LNG-05/booking.contest.cpp region=booking}}

> [!why] Why the two versions always agree
> The contest version uses `a < d && c < b`. That is exactly "not apart". "Not (b ≤ c or d ≤ a)" means both are false: b > c **and** d > a. Write those as c < b and a < d. Turning an "or" around gives an "and" of the opposites. The next part makes this a rule.

### Turning a condition around

The office is open from 9 to 17, both hours included: `h >= 9 && h <= 17`. When is it closed? The program checked three ways of writing it on five hours:

{{trace: LNG-05/opposite.trace.md}}

`!(h >= 9 && h <= 17)` and `h < 9 || h > 17` agree on every hour. The last column, `h < 9 && h > 17`, is false everywhere: no hour is both before 9 and after 17. This is the museum bug again.

The rule has a name, **De Morgan's rules**, after the mathematician Augustus De Morgan:

- "not (A **and** B)" is the same as "(not A) **or** (not B)".
- "not (A **or** B)" is the same as "(not A) **and** (not B)".

In words: to turn a condition around, turn every single test around (with the table of opposites in [[LNG-05.06]]) **and** swap `&&` with `||`. For the office: `h >= 9` becomes `h < 9`, `h <= 17` becomes `h > 17`, and `&&` becomes `||`.

### Which questions are asked at all

`&&` and `||` look at their left side first. If the left side already decides the answer, the right side is **never calculated**. This is called **short-circuit evaluation** [[book:MC:52|(MC, p. 40)]]. The program below printed which of the questions were asked:

{{trace: LNG-05/asked.trace.md}}

In the first row, the first answer is "no". With `&&` the result can only be false now, so the second question is never asked. In the third row, the first answer is "yes" with `||`, and the result is true whatever comes next. Only when the first answer leaves it open is the second question asked.

> [!pause] Twelve cakes
> A host has 12 cakes and wants to know whether every guest gets at least two. What happens with `cakes / guests >= 2` when no guest comes?

It divides by zero, and the program stops. Put a guard in front:

{{code: LNG-05/guard.cpp region=guard}}

{{trace: LNG-05/guard.run.md}}

For 0 guests, `guests != 0` is false, so `&&` never calculates `cakes / guests`. **The order matters.** With the two tests swapped, `cakes / guests >= 2 && guests != 0`, the division comes first, and the program stopped after printing "before". The guard has to stand on the left.

A single `&` is a different operator, for bits (BITS-01). It always calculates both sides. `guests != 0 & cakes / guests >= 2` also stopped with no answer. Two characters, `&&`, are needed for the short-circuit.

### The operator with ? and :

`condition ? x : y` gives x if the condition is true, otherwise y. It is like a tiny `if` that gives a value [[book:MC:52|(MC, p. 40)]]:

{{code: LNG-05/choose.cpp region=choose}}

{{trace: LNG-05/choose.run.md}}

Like `&&` and `||`, it calculates only the side it picks. That makes it another guard. `sqrt(x)` of a negative number gives `nan`, "not a number". `x >= 0 ? sqrt(x) : 0.0` never calls `sqrt` with a negative value: for −4 the program printed 0 instead of `nan`. Use `? :` for short choices between two values. For anything longer, an `if` is clearer. LNG-06, the next article, is about `if`. And put brackets around it inside `cout`, as [[LNG-05.03]] showed.

### Example 2 · Leap years

**The task.** Print the number of days in a given year. A year is a leap year, with 366 days, if it is divisible by 4, except for years divisible by 100, which are leap years only if they are divisible by 400. (1 ≤ year ≤ 10^9)

```input
1900
```

```output
365
```

Write it in words first. "Leap if (divisible by 4 and not by 100), or if divisible by 400."

{{code: LNG-05/leap.teach.cpp region=leap}}

1900 is divisible by 4 and by 100, so the first bracket is false. It is not divisible by 400, so the second is false too: 365 days. 2000 is divisible by 400, so it is a leap year. 2024 is divisible by 4 and not by 100: leap.

The brackets around the `&&` part are not needed by C++, since `&&` is stronger than `||` anyway. They are there for the reader, and `-Wall` asks for them ([[LNG-05.03]]). Without the right grouping, the meaning changes. `y % 4 == 0 || y % 400 == 0 && y % 100 != 0` made 1900 a leap year.

The contest version picks the divisor with `? :`. A full century needs 400, every other year needs 4:

{{code: LNG-05/leap.contest.cpp region=leap}}

The stress test compared both versions with the calendar that comes with C++ (`std::chrono`), on 1000 random years and six chosen ones. The calendar repeats every 400 years, so the check moves each year into the range 2000 to 2399 first.

### What it costs

A logical operator costs about as much as a comparison. Short-circuiting can save real time when the second test is expensive. Put the cheap and the protecting test first. The answer stays the same, as long as neither test changes anything.

### Where the picture breaks

- You can try the locks of a real door in any order. `&&` and `||` always start on the left, and the order can decide whether the program crashes.
- A door is open or closed. A number in a condition is "true" for every value except 0, even for −1.
- With two real doors you might walk to both. `||` never looks at the second door once the first is open, even if the second part of the condition would print something or change a variable.

### Seven small failures

> [!watch] "And" for two separate groups
> Children under 6 and people over 65 enter free. `age < 6 && age > 65` asks for somebody who is both, and nobody is. The spoken "and" joins two groups; the test for one person needs "or": `age < 6 || age > 65`.

> [!watch] Or with a bare number
> `x == 1 || 2` is always 1, because 2 alone counts as true. Write `x == 1 || x == 2`.

> [!watch] The guard on the wrong side
> `cakes / guests >= 2 && guests != 0` divides by zero first. Put `guests != 0` on the left.

> [!watch] A single `&` in a condition
> `&&` stops as soon as the left side is false. `&` always calculates both sides. For `guests != 0 & cakes / guests >= 2` and 0 guests, the program divides by 0 and is stopped. Write `&&`, with the protecting test on the left.

> [!watch] Turning around without swapping
> The opposite of `h >= 9 && h <= 17` is not `h < 9 && h > 17`, which is never true. Swap to `||`.

> [!watch] A leap year from the wrong grouping
> `y % 4 == 0 || y % 400 == 0 && y % 100 != 0` gives 1900 as a leap year. Group the exception with the rule it belongs to.

> [!watch] Touching bookings
> `a <= d && c <= b` marks 9–12 and 12–14 as a collision. With a booking that ends at 12, the room is free at 12, so use `<`.

Here is the "or with a bare number" mistake in a real run. Each value printed 1:

{{code: LNG-05/or-bug.cpp region=bug}}

{{trace: LNG-05/or-bug.run.md}}

### Check yourself

**1. Predict the value of** `(true || false) && !true`**.**

<details class="answer">
<summary>Work out the bracket first</summary>

false. The bracket is true, `!true` is false, and true && false is false.

</details>

**2. For n = 0, is** `n > 0 && 100 / n > 3` **safe? What does it give?**

<details class="answer">
<summary>Which side is asked first?</summary>

Safe, and it gives false. `n > 0` is false, so the division on the right is never calculated.

</details>

**3. Write a condition for "x lies outside the range from 1 to 100".**

<details class="answer">
<summary>Turn "inside" around</summary>

`x < 1 || x > 100`. Inside is `x >= 1 && x <= 100`. Turn both tests around and swap `&&` with `||`.

</details>

**4. Predict the output of** `cout << !!5 + !!0 + !0;`**.**

<details class="answer">
<summary>Turn each part into 0 or 1</summary>

It prints `2`. Logical negation binds more tightly than addition. The three terms are `!!5` (true), `!!0` (false) and `!0` (true). Addition promotes those Boolean values to integers, giving `1 + 0 + 1`.

</details>

**5. Is 2100 a leap year? Is 2000?**

<details class="answer">
<summary>Which part of the rule decides?</summary>

2100 is not: it is divisible by 100 and not by 400. 2000 is: it is divisible by 400. The program printed 0 for 2100 and 1 for 2000.

</details>

**6. Explain in three sentences why** `guests != 0` **must come first in the cake condition.**

<details class="answer">
<summary>What does && skip?</summary>

`&&` calculates its left side first. If the left side is false, the right side is never calculated. With `guests != 0` on the left, the division only happens when there is at least one guest, so it can never divide by zero.

</details>

### Change one thing

In Example 1 the room is now booked by whole **days**, and a booking from day 9 to day 12 includes day 12. Two bookings collide if they share at least one day. What changes?

9–12 and 12–14 now collide: both want day 12. The bookings are apart only if one ends **before** the other begins, with a day in between: b < c or d < a. So the collision test becomes `a <= d && c <= b`. That is the line that was a bug in the failures above. The code didn't change its meaning, the statement did. When the ends of a range are included, the comparisons at the edges include them too.
