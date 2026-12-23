---
id: LNG-04.03
title: "Overflow"
level: L1
hard: false
prereqs: ["LNG-04.02"]
cues: ["integer overflow", "negative result from positive numbers", "long long still wrong", "int times int", "-2147483648", "cast to long long", "1LL *", "undefined behaviour", "unsigned minus", "v.size() - 1", "middle without overflow", "multiply and compare with a limit", "answer wrong only for large inputs"]
---

> [!story] A hall with minus 1.8 billion seats
> A stadium has 50,000 rows with 50,000 seats each. Your program calculates the number of seats and stores it in a `long long`, exactly as the last section told you. It prints −1794967296. The box was large enough. So who made the mistake?

{{code: LNG-04/hall.cpp region=hall}}

{{trace: LNG-04/hall.run.md}}

Look at the line with the multiplication and not at the type of `total`. `rows` and `seats` are both `int`. So the computer multiplies them **as** `int`. The result, 2,500,000,000, doesn't fit, and it is ruined at this moment. Only then it is copied into the large box on the left.

A value that leaves the range of its type is called an **overflow**. There is no error message. This section shows where overflows hide, and four ways to get rid of them.

### The picture

> [!picture] A small jug on the way to a big bucket
> You mix two liquids in a jug and then pour the jug into a bucket. If the jug is too small, it spills while you are mixing. A bigger bucket doesn't help.
>
> | In the kitchen | In the program |
> |---|---|
> | The two liquids | The two numbers |
> | The jug | The type in which the operation is **calculated** |
> | The bucket | The variable on the left of `=` |
> | Spilling while you mix | Overflow in the middle |
> | Taking a bigger jug | Converting one number **before** the operation |

Who chooses the jug? Only the two numbers next to the operator:

- `int` with `int`: calculated as `int`.
- If one of them is a `long long`, the other one is converted, and the operation is done as `long long`.
- If one of them is a `double`, it is done as `double`.

Nobody looks at the variable on the left.

![Two int values are multiplied as int and overflow before they reach the long long. If one value is converted first, the multiplication is done as long long.](img/jug.svg)

### Example 1 · Where to convert

`(long long)rows` gives you the value of rows as a `long long`. Such a conversion is called a **cast**. Five ways to write the same formula:

> [!pause] Which ones are right?
> Cover the last column. For each row, find the first multiplication and the types of its two numbers.

{{trace: LNG-04/where.trace.md}}

Rows 3 and 4 are right. In row 3 a number is converted first. In row 4 the calculation goes from left to right: `1LL * rows` is a `long long`, and then everything after it is one too.

Row 2 converts the finished product. It is already broken. Row 5 has the `1LL` at the end, which is too late for the same reason.

Remember it as: **convert first, then calculate.** The easiest solution of all is to read the numbers into `long long` variables from the beginning. Then there is nothing to convert.

### What really happens

On most computers the wheels of the counter go on turning. After 2,147,483,647 comes −2,147,483,648. The result is off by 2^32 or a multiple of it: 2,500,000,000 − 4,294,967,296 = −1,794,967,296.

But you can't rely on it. The C++ rules say that an overflow of a signed number is **undefined behaviour**. The program may do anything. This is not a theory. The compiler uses the rule to make programs faster: it assumes that an overflow never happens.

{{code: LNG-04/endless.cpp region=endless}}

The idea: i doubles until the counter jumps into the negative numbers, and then the loop ends. I compiled it twice. Without optimisation it printed 31. With `-O2`, the setting that judges use, it never ended. The compiler saw that i starts at 1 and only doubles. "A positive number stays positive", it concluded, and removed the test.

[[book:MC:82|Modern C (p. 70)]] shows the same effect with a loop that counts up.

Your checking build from [[LNG-01.05]] finds such places. The same stadium program, compiled with the checks, stops at the line with the multiplication. It prints nothing, and the exit code is not 0:

{{trace: LNG-04/hall.checking.run.md}}

When a solution is wrong only on large tests, run the checking build with the largest input that the statement allows.

### Example 2 · Enough money?

Sometimes even a `long long` is too small for the product. Then don't calculate the product.

**The task.** The first line has t (1 ≤ t ≤ 1,000). Each test case has n, p and k, all from 1 to 10^18. Can you pay for n tickets at p coins each if you have k coins?

```input
3
4 250 1000
4 250 999
4294967296 4294967296 5
```

```output
YES
NO
NO
```

The obvious test is `n * p <= k`. In the last case the product is about 1.8·10^19. I ran the obvious version:

{{trace: LNG-04/afford-bug.run.md}}

Five coins are enough for four billion tickets, it says. 4294967296 is 2^32, and the product 2^64 turns all the wheels back to 0.

So ask the question the other way round: how many tickets can you get for k coins?

{{code: LNG-04/afford.teach.cpp region=afford}}

A division of positive whole numbers never makes a number larger. So nothing can overflow here.

> [!why] Why the division gives the same answer
> `k / p` is the largest whole number q with q · p ≤ k. You can pay for n tickets exactly when n is not larger than this q. If n ≤ q, then n · p ≤ q · p ≤ k. If n is larger than q, then n · p is more than k, because q was the largest one that still works.

GNU C++ also has a function that multiplies and reports whether the result was too large:

{{code: LNG-04/afford.contest.cpp region=afford}}

### Example 3 · The last nine digits

Many statements say: "The answer can be very large. Print its remainder when divided by 10^9 + 7." The trick behind it fits into one line. Here it is with a divisor that shows you what is going on. The remainder of a division by 10^9 is the last nine digits.

**The task.** n numbers from 1 to 10^9 are given (1 ≤ n ≤ 2·10^5). Print the last nine digits of their product, without zeros in front.

```input
4
123456789 987654321 1000003 7
```

The complete product has more than a million digits in the worst case. But the last nine digits of a product depend only on the last nine digits of the two factors. You know this from multiplying on paper. So throw the rest away after **every** step:

{{code: LNG-04/lastnine.teach.cpp region=lastnine}}

{{trace: LNG-04/lastnine.run.md}}

Check the range as in the last section. Before the multiplication, `result` is at most 999,999,999, and x is at most 10^9. The product stays below 10^18. Then the `%` makes it small again.

If you multiply everything first and use `%` only at the end, the number has been ruined long before. For the sample, that version printed another number. `%` at the end can't repair an overflow.

### Four ways out

| The situation | What you do |
|---|---|
| The result fits into a `long long`, the numbers are `int` | Read them as `long long`, or convert one of them first |
| You only compare a product with a limit | Divide the limit (Example 2) |
| The statement asks for a remainder | Take the remainder after every step (Example 3) |
| The formula has a division in it | Look for an order in which nothing large appears, as with the middle below |

If none of them helps, and the product itself is needed, there is a larger type for the middle of the calculation: [[LNG-04.07]]. Ask in this order. The first row is enough in most problems. The second and the third are worth practising, because they change the calculation and not only a type.

### Small places where overflows hide

**The middle of two numbers.** `(left + right) / 2` is the usual formula. The sum can be too large, although the middle isn't:

{{trace: LNG-04/middle.trace.md}}

`left + (right - left) / 2` walks from left half of the way to the right. Nothing on the way is larger than `right`. C++20 has it ready-made as `midpoint`. You will need this in [[SRC-03|binary search]].

**The absolute value of the smallest number.** `abs(x)` removes the minus. For −2147483648 there is no positive partner in `int`:

{{code: LNG-04/mirror.cpp region=mirror}}

{{trace: LNG-04/mirror.run.md}}

Convert first, and the result is right.

**Types smaller than** `int`**.** A `short` or a `char` is turned into an `int` before every calculation. So 200 · 200 with two `short` gives 40000, and nothing is lost. But put the result back into a `short`, and it becomes −25536.

**Differences.** From −2·10^9 to 2·10^9 is a distance of 4·10^9. Both ends fit into an `int`, and the distance doesn't.

**A counter that is squared.** Loops like `for (int i = 2; i * i <= n; i++)` are common. The square grows much faster than i. For n up to 10^18, i reaches 10^9, and `i * i` is an `int` product that broke at 46,341 already. Make i a `long long`, even if i itself would fit.

**A large start value.** For "the smallest so far" you need a start value that is larger than everything else. `LLONG_MAX` is a bad choice if you add something to it later: I added 5 and got −9223372036854775804. Use `4e18` or `1e18`, which leave some room.

### Unsigned numbers turn around at zero

An unsigned type has no negative numbers. Below 0 it continues at the other end. Here this is allowed and well defined, and it is still rarely what you want:

{{code: LNG-04/unsigned.cpp region=unsigned}}

{{trace: LNG-04/unsigned.run.md}}

- 3 − 5 became 4294967294.
- `v.size()` is unsigned. For an empty list, `size() - 1` is a gigantic number. A loop up to this number runs far outside the list.
- −1 < 0 is suddenly false, because −1 was converted into the largest unsigned number. The compiler warns about this comparison.
- `ssize(v)` gives the size as a signed number, and then −1 is −1. `(int)v.size() - 1` does the same.

### Where the picture breaks

- Spilled water makes the amount a bit smaller. An overflow doesn't make the result a bit smaller. It gives a completely different number, often a negative one.
- You see water on the table. The program says nothing.
- A jug that is too small spills every time. An overflow appears only for large inputs. The samples are small, so they pass.

### Seven small failures

> [!watch] The large box on the left
> `long long total = rows * seats;` with two `int`. Convert a number on the right side.

> [!watch] The cast around the whole product
> `(long long)(a * b)` first multiplies two `int` values, and that already goes wrong. Then the ruined result is converted. For 100,000 times 100,000 you see 1410065408. Convert one factor **before** the multiplication: `(long long)a * b`.

> [!watch] A literal calculation
> `long long x = 1000000 * 1000000;` gives −727379968. At least the compiler warns: both numbers are `int`. Write `1000000LL * 1000000`.

> [!watch] The sum in an `int`
> Each number fits, so the sum gets the same type out of habit. Three times 1,000,000,000 printed −1294967296 here. The type of the sum depends on how **many** numbers there are. Use `long long total = 0;`.

> [!watch] Factorials
> 12! fits into an `int`, and 13! doesn't. 20! fits into a `long long`, and 21! doesn't.

> [!watch] The loop up to size minus one
> `for (int i = 0; i < v.size() - 1; i++)` goes wild for an empty list. Write `i + 1 < (int)v.size()`.

> [!watch] Multiply first, then divide
> `a * b / c` can overflow although the answer is small. Think about the size of `a * b`, also if you never print it.

### Check yourself

**Where does the extra width begin?** On a machine with 32-bit int, let a and b both be int values of 50,000. Does assigning `a * b` to a long long make the calculation safe?

<details class="answer">
<summary>Show the reasoning</summary>

The product is 2,500,000,000. The two int operands make the multiplication happen in int before assignment, so signed overflow gives undefined behaviour. Write `1LL * a * b` to widen the first multiplication. Putting the 1LL last still leaves `a * b` as the first operation.

</details>

**1. a, b and c are** `int`**. Which of these are calculated as** `long long` **from the first step?** `1LL * a * b * c`**,** `a * b * 1LL * c`**,** `a + 1LL * b * c`

<details class="answer">
<summary>Find the first operation and its two neighbours</summary>

The first and the third. In the second one, `a * b` comes first with two `int`. In the third one the multiplication comes first, with `1LL` at its start, and the sum then has a `long long` too.

</details>

**2. A program prints 2 for small inputs and −1294967296 for large ones. What do you look for?**

<details class="answer">
<summary>Positive numbers with a negative result</summary>

A sum or a product in an `int`. Add 2^32 to the number and you get 3,000,000,000, which was probably the true value.

</details>

**3. How do you test** `a * a <= x` **for a up to 10^10 and x up to 10^18?**

<details class="answer">
<summary>Which side can you divide?</summary>

`a <= x / a` (for a ≥ 1). a · a would be 10^20.

</details>

**4. Why does a wrong program often pass the samples?**

<details class="answer">
<summary>Compare the sizes of sample and limits</summary>

Samples are small enough to follow by hand. The overflow needs values near the limits. So write one test with the largest allowed values yourself.

</details>

**5. In Example 3, what goes wrong if the divisor is 10^12 in place of 10^9?**

<details class="answer">
<summary>Calculate the largest product again</summary>

`result` can be almost 10^12 and x 10^9. The product is 10^21, too large for a `long long`. You need [[LNG-04.07]] then.

</details>

**6. Explain the sentence "the compiler assumes that overflow never happens", and why that is dangerous.**

<details class="answer">
<summary>Think of the loop that doubles</summary>

It may remove tests that could only matter after an overflow. Then the program doesn't even behave like a counter that jumps. Two builds of the same code can give different results.

</details>

### Change one thing

In the stadium program, change only the first line: `long long rows, seats;`. What happens to the multiplication?

Both numbers are `long long` now, so the jug is large, and the result is 2500000000. No cast is needed anywhere.

That is the cheapest protection in contests. If a value takes part in multiplications, make it a `long long` from the start. Casts are for places where you can't change the type, such as `v.size()` or a list of `int`.
