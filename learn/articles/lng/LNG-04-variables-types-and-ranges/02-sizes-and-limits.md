---
id: LNG-04.02
title: "Sizes and limits"
level: L1
hard: false
prereqs: ["LNG-04.01"]
cues: ["int range", "long long range", "2147483647", "9223372036854775807", "INT_MAX", "sizeof", "do I need long long", "LL suffix", "unsigned int", "int64_t", "1e9 in code", "hexadecimal and binary numbers", "read the constraints choose the type"]
---

> [!story] One line of the statement decides
> "You are given n numbers (1 ≤ n ≤ 2·10^5). Each of them is between 1 and 10^9. Print their sum." You know how to add numbers in a loop. Before you write a single line, one question has to be answered: is an `int` large enough for the answer?

You don't have to guess. Take the worst case that the statement allows: 2·10^5 numbers, all of them 10^9. The sum is 2·10^14. The largest `int` is about 2·10^9. So the sum doesn't fit, and you need a `long long`.

This little calculation takes ten seconds, and you will do it for every problem from now on. Most people who skip it find out on a hidden test, where they can't see the numbers. This section gives you the two numbers you need for it, and the places where people forget to look.

### The picture

> [!picture] A counter with wheels
> Think of an old kilometre counter in a car. It has a fixed number of wheels. With three wheels it can show 000 to 999 and nothing else. One more wheel gives ten times as many numbers.
>
> | The counter | The computer |
> |---|---|
> | A wheel with the digits 0 to 9 | A **bit**, a wheel with only 0 and 1 |
> | Number of wheels, fixed in the factory | Size of the type |
> | One more wheel: ten times as many settings | One more bit: **twice** as many settings |
> | A group of wheels in one housing | A **byte**: 8 bits |
> | One wheel used for + and − | One bit for the sign |

With k wheels of two digits there are 2 · 2 · … · 2 = 2^k settings. A program printed some of them:

{{trace: LNG-04/powers.trace.md}}

One row is worth learning by heart: **10 wheels are about a thousand.** Then 20 are about a million, 30 about 10^9, and 60 about 10^18. You never need a table again.

### What each type can hold

These are the sizes on my computer, printed by a program with `sizeof` and `numeric_limits`:

{{trace: LNG-04/sizes.trace.md}}

An `int` has 4 bytes, which are 32 wheels. One of them is used for the sign, and 31 are left. 2^31 is 2,147,483,648. The largest `int` is one less, because 0 needs a setting too. That is where the strange number comes from.

A `long long` has 64 wheels, one for the sign, and goes up to 2^63 − 1.

You don't have to remember ten digits. Remember two numbers:

| Type | Safe up to about |
|---|---|
| `int` | **2·10^9** |
| `long long` | **9·10^18** |

![A scale with one step for each power of ten. int ends a little above 2·10^9, long long a little above 9·10^18. A sum of 2·10^5 values of 10^9 lies far behind the end of int.](img/reach.svg)

> [!why] Why there is one more negative number
> Half of all settings have the sign wheel on 0, and half on 1. The half with 1 holds the negative numbers: −1 down to −2^31. The other half has to hold the zero as well, so it ends at 2^31 − 1. So the smallest `int` is −2147483648, and 2147483648 does not exist as an `int`. [[LNG-04.03]] has a bug that comes from this.

In code, the largest values have names: `INT_MAX` and `LLONG_MAX`, and for the smallest ones `INT_MIN` and `LLONG_MIN`.

The C++ standard itself promises only smallest sizes, not exact ones. On the judges and computers you will meet, the table above is right, with one exception. A plain `long` has 4 bytes on Windows and 8 on Linux. Never use it, write `long long`.

### How large can it get?

This is the method for every problem:

1. Find the limits in the statement.
2. Put the **largest** allowed values into your formula. Also look at values in the middle of the calculation.
3. Compare with 2·10^9 and 9·10^18.

| You calculate | Limits | Largest value | Type |
|---|---|---:|---|
| A sum of n values | n ≤ 2·10^5, values ≤ 10^9 | 2·10^14 | `long long` |
| A sum of n values | n ≤ 1,000, values ≤ 1,000 | 10^6 | `int` |
| A product of two values | both ≤ 10^9 | 10^18 | `long long` |
| A product of two values | both ≤ 10^18 | 10^36 | neither, see [[LNG-04.07]] |
| The number of pairs, n(n − 1)/2 | n ≤ 2·10^5 | 2·10^10 | `long long` |
| A position in a list | n ≤ 2·10^5 | 2·10^5 | `int` |

The fifth row surprises many people. n is small, every value is small, and the **count** is too large for an `int`. Counting pairs, steps or ways is a usual suspect.

### Example 1 · The pond

**The task.** A water plant covers `area` square metres of a pond. Every day its area doubles. The pond has `pond` square metres. Both numbers are between 1 and 10^18. After how many days is the pond covered?

```input
3 100
```

```output
6
```

3, 6, 12, 24, 48, 96, 192: after six days it is done.

Is a `long long` enough? The input fits. But the area grows beyond the pond in the last step. How far?

> [!pause] The worst last step
> Before the last doubling, the area is smaller than the pond. So what is the largest value it can have after the doubling?

Less than 2·10^18. That is below 9·10^18, so everything fits.

{{code: LNG-04/pond.teach.cpp region=pond}}

`while` repeats the block as long as its condition is true. [[LNG-07]] explains it in detail.

How many rounds can there be? From 1 to 10^18 it takes 60 doublings, because 60 wheels are about 10^18. So `days` can be an `int`, and the program is finished at once.

Now suppose you had written `int area, pond;`, with a pond of 2·10^9. This still fits into an `int`. The area goes 1, 2, 4 … up to 1,073,741,824. The next doubling would be 2,147,483,648, one more than the largest `int`. I ran this version with 1 and 2000000000 and stopped it after five seconds. It was still running.

Here is a second way, which never creates a value above the input. It lets the pond shrink instead:

{{code: LNG-04/pond.contest.cpp region=pond}}

`pond -= pond / 2` takes half away and keeps the larger half. Remember the trick. When growing numbers are a problem, try to shrink the other side.

### Example 2 · A calculation with steps

Only the estimate this time, without a program. Two points have coordinates from −10^9 to 10^9. You want the square of their distance, dx · dx + dy · dy, where dx and dy are the differences of the coordinates.

| Step | Largest value | Fits into |
|---|---:|---|
| One coordinate | 10^9 | `int` |
| dx = x2 − x1 | 2·10^9, from −10^9 to 10^9 | `int`, with very little room left |
| dx · dx | 4·10^18 | `long long` |
| dx · dx + dy · dy | 8·10^18 | `long long`, close to the end |

> [!pause] One more factor
> The task changes and asks for 4 · (dx · dx + dy · dy). What now?

3.2·10^19 is too large for a `long long`. You would have to avoid the factor, for example by comparing without it.

Write such a table on paper whenever a formula has more than one step. The line with the largest number decides. It isn't always the last one.

When you multiply powers of ten, add the exponents: 10^5 · 10^9 = 10^14. When you square, double the exponent. Factors such as 2 or 8 matter only near the end of the range, as in this table.

### Writing numbers in code

A number that stands in the code is a **literal**, and it has a type too.

{{code: LNG-04/literals.cpp region=literals}}

{{trace: LNG-04/literals.run.md}}

- **Line 1.** A whole number gets the first type that is large enough. 2147483647 needs 4 bytes, and 2147483648 gets 8. A plain 5 is an `int`. With `LL` behind it you order a `long long`.
- **Line 2.** The same kind of number in other notations: `0b1011` in base 2, `0x1F` in base 16, and `017` in base 8. Base 8 is a trap. A zero in front changes the value, so 017 is 15.
- **Line 3.** `1e9` means 1 · 10^9. It looks like a whole number, and it is a `double`. `(long long)1e18` turns it into a whole number.
- **Line 4.** The names of the largest values.

For `const int MOD = 1e9 + 7;` the result is right, because 1000000007 fits into a `double` exactly. With `1e18 + 1` it is not: I got 1000000000000000000, and the 1 was gone. [[LNG-04.05]] explains it. For large limits write `1'000'000'000'000'000'000` or `1000000000000000000LL`.

All these spellings give plain values. `0x1F`, `0b11111` and `31` are the same number, and the box doesn't remember how you wrote it. Think in values. How the wheels stand is the computer's business until you work with single bits.

One more curious thing. A literal never has a minus. In `-2147483648` the compiler first sees 2147483648, which is a `long long`, and then turns it around. For you the result is the same.

### Do I always take long long?

Many contestants do, and it is a reasonable habit. What does it cost? I measured 10^8 additions, multiplications and divisions:

| | `int` | `long long` |
|---|---:|---:|
| Add | 0.16 s | 0.16 s |
| Multiply | 0.12 s | 0.13 s |
| Rest of a division | 0.45 s | 0.46 s |
| Adding up a list of 5·10^7 values | 0.018 s | 0.032 s |

For single values there is no difference on a modern computer. The last row is different. A list of `long long` needs twice the memory, so twice as much has to be fetched. PAPS gives speed as the reason not to use `long long` everywhere [[book:PAPS:39|(p. 27)]]. In practice, memory is the stronger reason: 10^7 values are 40 MB as `int` and 80 MB as `long long`.

So: single values and sums as `long long` whenever you doubt. Very long lists as `int`, if the values fit. Positions and counters as `int`.

### The other whole-number types

You will read these in other people's code:

| Type | What to know |
|---|---|
| `unsigned int` | No negative numbers, so 32 wheels for the value: up to about 4·10^9. Useful for work with single bits. Don't use it to say "this is never negative", see [[LNG-04.03]] |
| `unsigned long long` | Up to about 1.8·10^19 |
| `short` | 2 bytes, up to 32,767. Only to save memory in huge lists |
| `int32_t`, `int64_t` | Names with the size in them. Here they are the same as `int` and `long long` |
| `size_t` | The type of `v.size()`. Unsigned, 8 bytes here |

C books often recommend unsigned types for everything that can't be negative [[book:MC:62|(Modern C, p. 50)]]. In contests this advice causes trouble, because differences become negative very easily. Stay with `int` and `long long`.

`char` and `short` are small, and C++ never calculates with them directly. They are turned into `int` first. The sum of two `char` is an `int`.

### Where the picture breaks

- On a real counter you see the wheels. In a program you only see the result, and nothing tells you that the counter was too small.
- A car needs years to use up its wheels. A multiplication does it in one step.
- For decimals the wheels are used in another way: some for the digits and some for the size. A `double` also has 64 wheels and holds numbers up to 10^308, but not all the digits. See [[LNG-04.05]].

### Seven small failures

> [!watch] A large number into an int
> `int x = 3000000000;` compiled without a message in my usual build, and x was −1294967296.

> [!watch] The inputs fit, the sum doesn't
> n values up to 10^9 fit into `int` one by one. The variable for the sum has to be a `long long`.

> [!watch] Counting pairs in an `int`
> n = 100,000 looks small, and an `int` holds it easily. But there are 4,999,950,000 pairs, more than twice what an `int` can hold. Ask how large the **answer** can be, not only the input. Use `long long`.

> [!watch] A zero in front
> `cout << 0100;` prints 64. `int m = 08;` doesn't even compile: "invalid digit '8' in octal constant". Numbers from the input are not affected; `cin` reads 08 as 8.

> [!watch] 1e18 in exact calculations
> `1e18` is a `double` literal. In binary64 the spacing near that value is 128, so adding 1 rounds back to the original value under round-to-nearest. For an exact integer result, write `1'000'000'000'000'000'000LL + 1`. Casting the rounded sum afterwards cannot restore the missing unit.

> [!watch] Reading only the first limit
> "The sum of all n is at most 2·10^5" is about n. The values may have their own limit in the next line.

> [!watch] A list that is too large for the memory
> 10^8 values of type `int` are 400 MB. Most problems allow 256 MB. Multiply the number of values by the bytes before you create the list.

### Check yourself

**1. n ≤ 10^6, values up to 10^6. Which type for the sum?**

<details class="answer">
<summary>All values at their maximum</summary>

`long long`: the sum can reach 10^6 · 10^6 = 10^12.

</details>

**2. A rectangle has sides up to 40,000. Does its area fit into an** `int`**? And with sides up to 50,000?**

<details class="answer">
<summary>Compare with 2.147·10^9</summary>

40,000² = 1.6·10^9 fits. 50,000² = 2.5·10^9 does not, because an `int` ends at about 2.1·10^9.

</details>

**3. How many doublings take you from 1 to more than 10^9? Use the rule with the ten wheels.**

<details class="answer">
<summary>Three times ten</summary>

About 30. Exactly: 2^29 is 536,870,912 and 2^30 is 1,073,741,824, so 30 doublings.

</details>

**4. What is the difference between** `5`**,** `5LL`**,** `5.0` **and** `'5'`**?**

<details class="answer">
<summary>Four different boxes</summary>

An `int`, a `long long`, a `double` and a `char`. The first three have the value 5. The last one has the code 53.

</details>

**5. A type with 16 wheels, one of them for the sign: what is its largest value?**

<details class="answer">
<summary>How many wheels are left for the value?</summary>

32,767, that is 2^15 − 1. Fifteen wheels are left for the number. The type is `short`.

</details>

**6. The statement says n ≤ 10^18, and you only have to print n + 1. Is anything dangerous?**

<details class="answer">
<summary>Two places: reading and printing</summary>

Not with `long long`: 10^18 + 1 is far below 9·10^18. With `int n` the read fails, and n becomes 2147483647. [[LNG-03.01]] shows that effect.

</details>

### Change one thing

Back to the sum from the beginning. The values may now be negative as well, from −10^9 to 10^9. Does anything change in your choice of the type?

The final sum may be small, even 0. But the values can come in a bad order: first all the positive ones, then all the negative ones. After half of them, the sum stands at 10^5 · 10^9 = 10^14. So you still need a `long long`.

The answer alone doesn't decide the type. **The largest value on the way does.** The next section shows what happens if you overlook it.
