---
id: NT-01.04
title: "gcd/lcm facts"
level: L2
hard: false
prereqs: [NT-01.03]
cues: ["gcd", "lcm", "greatest common divisor", "least common multiple", "gcd * lcm = a * b", "euclid", "coprime", "reduce a fraction", "same remainder", "gcd of differences", "which amounts can be measured", "bezout", "reachable positions", "lcm overflow", "gcd of an array", "prefix gcd", "period of two cycles"]
---

### What can two measuring sticks measure?

You have two sticks, 12 cm and 18 cm long. You may lay them end to end, forwards or backwards, on a long line. Which distances can you mark? Try some: 12, 18, 6 (18 − 12), 24, 30, 36, 0, −6. Every distance you find is a multiple of 6. And every multiple of 6 can be reached. The number 6 is the **greatest common divisor** of 12 and 18.

The same number answers a second question. Two strips of teeth with 4 and 6 teeth run side by side, one tooth per step. After how many steps does the starting pair meet again? After 12 steps. The number 12 is the **least common multiple** of 4 and 6.

These two functions, gcd and lcm, come in nearly every number problem. This section collects the facts you should know without looking them up, shows why they hold, and applies them to four typical tasks. You already know how to compute them ([[MTH-01.06]]) and how lcm overflows ([[MTH-01.07]]). Here the focus is on **what is true** and **what to use it for**.

> [!picture]
> **Everyday picture: two toothed strips side by side.** Strip A repeats a pattern of `a` teeth, strip B repeats a pattern of `b` teeth. At step `t`, tooth `t mod a` of A faces tooth `t mod b` of B. The pair of facing teeth repeats when both patterns are back at the start together. That is the **lcm**. Tooth 0 of A only ever faces some teeth of B, namely those whose number is a multiple of `g`, the **gcd**.
>
> | With the strips | In the program |
> |---|---|
> | teeth on strip A | `a` |
> | teeth on strip B | `b` |
> | step `t` | the time or the counter |
> | facing pair `(t mod a, t mod b)` | the pair of remainders |
> | the pattern repeats | after `lcm(a, b)` steps |
> | teeth of B that one tooth of A can meet | `b / gcd(a, b)` of them |
> | pairs that never meet | `a · b − lcm(a, b)` |

![Two rows of numbered cells for steps zero to twelve. The top row repeats tooth numbers zero to three and the bottom row repeats zero to five. Step twelve repeats step zero. Notes say the meeting pattern repeats after lcm of 4 and 6, which is 12, that tooth 0 of strip A meets only teeth 0, 2 and 4 of strip B because the gcd is 2, and that there are 12 distinct meeting pairs and 12 pairs that never meet.](img/gears.svg)

### The idea in plain words

The **gcd** of `a` and `b` is the largest whole number that divides both. The **lcm** is the smallest positive whole number that both divide. A pair with gcd 1 is called **coprime**: they share no divisor other than 1.

Here are the facts, each of which the demo program checks for every pair up to 120.

1. **The product rule.** `gcd(a, b) · lcm(a, b) = a · b`. This is why lcm is computed from the gcd.
2. **Euclid's step.** `gcd(a, b) = gcd(b, a mod b)`. More generally, `gcd(a, b) = gcd(a, b + k·a)` for any whole `k`, because adding a multiple of `a` does not change which numbers divide both.
3. **Scaling.** `gcd(k·a, k·b) = k · gcd(a, b)`. Dividing both numbers by their gcd leaves a coprime pair.
4. **Neighbours are coprime.** `gcd(a, a + 1) = 1`. More generally, `gcd(a, a + k)` divides `k`.
5. **Combinations.** The gcd divides every number `x·a + y·b`, for any whole `x` and `y`, positive or negative. And the other way round: every multiple of the gcd **can** be written as such a combination. The multiples of `g` are exactly the distances the two sticks can mark.
6. **Zero.** `gcd(0, x) = x`, so folding a list with gcd starts at 0.
7. **Lists only shrink.** The gcd of a longer list divides the gcd of a shorter prefix. When a new number changes the running gcd, the new value is at most half the old one, so the running gcd changes at most about 60 times in a list of 64-bit numbers.
8. **lcm only grows.** The lcm of a longer list is a multiple of the lcm of a shorter prefix. It grows fast: `lcm(1, 2, …, 43)` already passes 10¹⁸.

Euclid's algorithm is fast, because each pair of steps at least halves the larger number. The slowest inputs are neighbouring Fibonacci numbers. The trace shows 78 division steps for neighbouring Fibonacci numbers near 2 · 10¹⁶. For random pairs up to 10¹⁸, the worst out of 20,000 was 53 steps.

### The precise version

Euclid's loop, counting its steps:

{{code: NT-01/gcdlcm.cpp region=euclid-steps}}

Each pass replaces `(a, b)` by `(b, a mod b)`, and the loop ends when `b` is 0. The gcd is the last `a`. The standard library has `std::gcd` and `std::lcm` in `<numeric>`, which this book uses outside of the demos.

The gcd of a list is a fold that starts at 0:

{{code: NT-01/snippets.cpp region=gcd-of-array}}

The lcm of two numbers is `a / g * b`. Dividing first keeps the intermediate value as small as possible. If a limit applies, check before multiplying:

{{code: NT-01/gcdlcm.cpp region=lcm-capped}}

The test `x > limit / b` means "x times b would pass the limit", and it is evaluated without overflow. For a whole list the same check runs at each step:

{{code: NT-01/snippets.cpp region=lcm-with-cap}}

The following trace shows the Euclid step counts, the sticks, the same-remainder question, the jug rule, and lcm of 1 to `n`:

{{trace: NT-01/gcdlcm.trace.md}}

### Example 1 · What can two jugs measure?

You have a jug of 3 litres and one of 5 litres, with no marks, and a tap. You may fill a jug, empty it, or pour one into the other. Can you measure 4 litres?

The amounts you can measure in either jug are exactly the multiples of `gcd(3, 5) = 1` that are at most `max(3, 5) = 5`. So yes: 4 is possible. With jugs of 2 and 6, only even amounts can appear: 5 is out, since `gcd(2, 6) = 2` does not divide 5. With jugs of 4 and 6, you can get 2 but never 3.

{{code: NT-01/gcdlcm.cpp region=jugs}}

The rule is `z % gcd(a, b) == 0 && z <= max(a, b)`. The program checks the rule against a full search over all jug states, for every pair of jugs up to 9 and every target up to 9. They agree in every case.

Why the divisor condition? Every pour or fill changes the amounts by multiples of `a` or `b`, so every reachable amount is a combination `x·a + y·b`, and the gcd divides it. The converse, that every multiple of the gcd does appear, is the combination fact, and the sticks table in the trace shows it for 12 and 18 on a range near 0.

### Example 2 · The same remainder

Given the numbers 17, 29 and 41, find the largest `m` such that all three leave the same remainder when divided by `m`.

If `x` and `y` leave the same remainder modulo `m`, then `m` divides their difference. Conversely, if `m` divides the difference, the remainders match. So `m` must divide `29 − 17 = 12` and `41 − 17 = 24`. The largest such `m` is `gcd(12, 24) = 12`. The common remainder is `17 mod 12 = 5`: indeed 17, 29 and 41 are all 5 more than a multiple of 12.

The code is a fold of gcd over the differences from the first number:

{{code: NT-01/gcdlcm.cpp region=gcd-differences}}

Look at the last two lines of the trace table. For `5, 5, 5` every difference is 0, the gcd stays 0, and the answer is "any `m`" (the code returns 0 to signal this). For `7, 22` the answer is 15 with remainder 7. Always handle the all-equal case explicitly.

### Example 3 · Reducing a fraction and finding a common time

**A fraction.** To reduce `p/q` to lowest terms, divide both by `g = gcd(|p|, |q|)`. Then fix the sign so the denominator is positive.

{{code: NT-01/gcdlcm.cpp region=reduce-fraction}}

Fractions are useful as keys. The ratio 6/8 and the ratio 9/12 are the same, and after reduction both read 3/4. Storing reduced pairs in a `map` groups equal ratios without any floating point. The trace shows `-6/8` and `6/-8` both reduce to `-3/4`.

**A common time.** Three clocks chime every 4, 6 and 10 minutes. When do they chime together for the first time? The lcm of the list: `lcm(4, 6) = 12`, then `lcm(12, 10) = 60`. After 60 minutes.

The running lcm for positive inputs can only stay the same or grow. If it would pass the limit, return −1 before multiplying. There is one exception when the input can include zero. With a cap of 5 and periods 4, 6, 0, the first two give 12, yet the lcm of the whole list is 0 by convention. Check for zero before taking an early exit. For positive periods 1000000007 and 1000000009 the lcm is 1000000016000000063, which exceeds 10¹⁸.

How big can the lcm of many numbers be? The trace lists `lcm(1..n)`: it reaches 232,792,560 at `n = 20` and passes 10¹⁸ at `n = 43`. If a problem lets you choose any 43 numbers, an lcm over 10¹⁸ is easy to build. This is why contest statements often say "print −1 if it is larger than 10¹⁸".

> [!why]
> **Why** `gcd(a, b) = gcd(b, a mod b)`. Write `a = q·b + r`. Any number that divides both `a` and `b` divides `a − q·b = r`. So it divides `b` and `r`. In the other direction, any number that divides `b` and `r` divides `q·b + r = a`. The two pairs have exactly the same common divisors, so they have the same largest one. Each step shrinks the pair, and the loop stops when the second number is 0, where the answer is the first. The loop makes progress because `r < b`.

### What it costs

| Task | Time | Notes |
|---|---|---|
| gcd of two numbers up to `M` | about `log M` steps | at most about 90 steps for 64-bit values |
| gcd of a list of `n` numbers | `n` plus a few extra steps in total | the running gcd changes at most 60 times |
| lcm of two numbers | one gcd | divide first, then multiply |
| lcm of a list with a cap | `n` gcd calls | stop early when over the cap |
| all pairs' gcd of `n` numbers | `n²` gcd calls | usually avoided with counting by divisor |

The most common failure in practice is not speed but size. The lcm of two 10⁹ numbers is up to 10¹⁸, which still fits in `long long`. The lcm of three numbers can be 10²⁷ and does not fit, so a cap or `__int128` is needed ([[LNG-04.07]]).

### Where the picture breaks

- **Strips with teeth are positive.** Negative numbers and zero need rules. `std::gcd` returns a non-negative value, `gcd(0, 0)` is 0, and `lcm(0, x)` is 0.
- **Strips start together.** The picture assumes both patterns begin at step 0. If they start at different times, the question becomes a system of congruences, which is more advanced.
- **The picture shows two strips.** With three or more, the combined period is the lcm of all, but a given pair of strips can meet earlier or later than the whole group.
- **No sign of the combinations.** Teeth do not show how to reach a given multiple of `g` as `x·a + y·b`. Finding such `x` and `y` needs the extended Euclid algorithm, which comes later.
- **Everything is exact.** The facts are for whole numbers. With floating point, gcd has no meaning.

### Common mistakes

> [!watch]
> **Computing the lcm as** `a * b / gcd(a, b)`. Symptom: wrong answers for large inputs, though small tests pass. Cause: `a * b` overflows before the division. Fix: write `a / gcd(a, b) * b`.

> [!watch]
> **Starting the gcd fold at 1 instead of 0.** Symptom: the answer is always 1. Cause: `gcd(1, x) = 1`. Fix: start from 0.

> [!watch]
> **Dividing by** `gcd(0, 0)`. Symptom: a crash or division by zero when both numbers are 0. Cause: the gcd is 0. Fix: check for the all-zero case first.

> [!watch]
> **Forgetting the absolute value of a difference.** Symptom: a negative gcd or a wrong result. Cause: `a[i] − a[0]` may be negative. Fix: take `llabs` or use `std::gcd`, which ignores signs.

> [!watch]
> **Using** `int` **for values up to 10¹⁸.** Symptom: wrong results from overflow. Cause: the type is too small. Fix: use `long long` for the values, the gcd and the lcm.

> [!watch]
> **Testing all pairs for a pair problem with** `n = 2·10⁵`. Symptom: time limit exceeded. Cause: `n²` gcd calls. Fix: count by divisor or reduce the problem first, using the facts above.

> [!watch]
> **Taking the gcd where the lcm is asked.** Symptom: two lamps blink every 4 and every 6 seconds, and your program says that they meet after 2 seconds. Cause: "common" suggests the gcd. Fix: a moment that both reach is a **multiple** of both, so it is the lcm: 12 seconds. The gcd is for cutting into equal parts.

### Check yourself

1. **Q1:** What are `gcd(84, 36)` and `lcm(84, 36)`?

<details class="answer">
<summary>Show answer</summary>

Euclid: `gcd(84, 36) = gcd(36, 12) = gcd(12, 0) = 12`. The product rule gives `lcm = 84 · 36 / 12 = 252`.

</details>

2. **Q2:** With jugs of 6 and 15 litres, which of 3, 4, 9 and 12 can be measured?

<details class="answer">
<summary>Show answer</summary>

`gcd(6, 15) = 3`, and the target must not exceed 15. So 3, 9 and 12 can be measured, because they are multiples of 3. The amount 4 cannot.

</details>

3. **Q3:** What is the largest `m` such that 14, 38 and 62 all leave the same remainder when divided by `m`?

<details class="answer">
<summary>Show answer</summary>

The differences from the first number are 24 and 48. `gcd(24, 48) = 24`. The common remainder is `14 mod 24 = 14`.

</details>

4. **Q4:** Why is `gcd(n, n + 1)` always 1?

<details class="answer">
<summary>Show answer</summary>

A common divisor of `n` and `n + 1` divides their difference, which is 1. Only 1 divides 1, so the gcd is 1.

</details>

5. **Q5:** The running gcd of a list of numbers up to 10¹⁸ changes at most about how many times?

<details class="answer">
<summary>Show answer</summary>

Each change at least halves it, because the new gcd is a proper divisor of the old one, so at most half of it. Starting at about 10¹⁸ (below 2⁶⁰) it can halve at most 60 times, which is the bound.

</details>

6. **Q6:** 48 apples and 36 pears go into baskets that are all the same. What is the largest number of baskets?

<details class="answer">
<summary>Answer</summary>

12, the gcd of 48 and 36. Each basket gets 4 apples and 3 pears.

</details>

### Variants and extensions

- **Extended Euclid.** Finding whole numbers `x` and `y` with `x·a + y·b = gcd(a, b)` makes modular inverses possible.
- **Gcd by prime exponents.** The gcd takes the smaller exponent of each prime, and the lcm takes the larger.
- **Counting by gcd.** Many counting problems group numbers by their gcd with something and add up the groups.
- **Gcd of a range.** A sparse table or segment tree gives the gcd of any range in logarithmic time.
- **Equal division.** Cutting a rectangle into equal squares uses the gcd of its sides ([[MTH-01.06]]).
- **Congruences.** Two clocks with different starting times lead to the Chinese remainder theorem.

### What to practise next

- **Drill 1:** by hand, run Euclid on `(1071, 462)` and write each division line. Count the steps and compare with the code.
- **Drill 2:** write `sameRemainderModulus` and test it against a search over all `m` for 500 random lists ([[CON-03.07]]).
- **Drill 3:** find the first `n` where `lcm(1..n)` exceeds 10⁹ using the capped lcm, and then check it by hand for the `n` before it.

### Quick recap

- For nonnegative a and b, `gcd · lcm = a · b`. Apply `gcd(a, b) = gcd(b, a mod b)` while b is positive.
- With integer coefficients, `x·a + y·b` reaches every multiple of `gcd(a, b)`. Coins usually require non-negative counts. With coins worth 3 and 5, you can write `1 = 2 · 3 − 5`, but you cannot pay 1.
- Common remainders mean every difference is divisible by `m`. Take the gcd of the differences. If it is zero, all the values are equal and every positive `m` works.
- Fold a list with gcd from 0, and with lcm from 1, using a cap to stop overflow.
- `lcm(1..n)` passes 10¹⁸ at `n = 43`.
- For positive inputs divide first, then check the product against the cap. If either input is zero the lcm is zero.
