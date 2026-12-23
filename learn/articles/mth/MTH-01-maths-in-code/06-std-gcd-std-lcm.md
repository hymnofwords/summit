---
id: MTH-01.06
title: "std::gcd and std::lcm"
level: L1
hard: false
prereqs: [MTH-01.05]
cues: ["gcd", "lcm", "greatest common divisor", "least common multiple", "Euclid's algorithm", "std::gcd", "std::lcm", "coprime", "reduce a fraction", "gcd of an array"]
---

### Two numbers that share a size

A teacher has `48` boys and `36` girls and wants to make teams that all look the same: the same number of boys and the same number of girls in each, with nobody left out. How many teams can she make at most? Two lighthouses flash every `12` and every `18` seconds, and both flashed together at noon. When do they next flash together? A recipe needs the fraction `36/48` written in its simplest form.

Three questions, two ideas. The first and third ask for the **greatest common divisor** (gcd): the biggest number that divides both. The second asks for the **least common multiple** (lcm): the smallest positive number that both divide. Here the teacher can make `gcd(48, 36) = 12` teams. The lighthouses meet again after `lcm(12, 18) = 36` seconds. The fraction `36/48` reduces by `12` to `3/4`.

This section shows Euclid's algorithm, one of the oldest algorithms still in daily use, proves why it works, and then hands you the library versions `std::gcd` and `std::lcm`. It also covers the traps: zero, negative numbers, arrays, and the one trap big enough to get its own section ([[MTH-01.07]]).

> [!picture]
> **Everyday picture: cutting squares off a tiled floor.** A floor measures `a` by `b`. You want to cover it exactly with equal square tiles, as big as possible. Cut the biggest square you can off one end. What is left is a smaller rectangle. Repeat, until the leftover has no remainder. The side of the last square is the gcd.
>
> | The tiled floor | Maths and C++ |
> |---|---|
> | Floor of `a` by `b`, with `a ≥ b` | The pair `(a, b)` |
> | Cutting off squares of side `b` | `a / b` squares fit; the strip left over is `a % b` wide |
> | The leftover rectangle `b` by `a % b` | The next pair: `gcd(b, a % b)` |
> | No strip left over | `b == 0`, and `a` is the answer |
> | The side of the final square | The gcd |
> | Number of such squares covering the floor | `(a / g) · (b / g)` |
> | Two bus routes, every `a` and every `b` minutes, meeting at the depot at time `0` | They meet again at the lcm |

![A 252 by 105 floor is cut into two 105 squares, leaving 42 by 105, then into squares of side 42, leaving 21, and the last squares of side 21 fit exactly](img/euclid.svg)

### Where the picture breaks

A tiled floor has positive sides. In code, one side may be `0`. A floor of width zero has no tiles, and the picture says nothing, but the convention is clear: `gcd(a, 0) = a`, because every number divides `0`, so the biggest common divisor of `a` and `0` is `a` itself. And `gcd(0, 0)` is `0`, because there is no biggest number that divides `0`.

The picture also hides the lcm. Tiles tell you about the gcd. For the lcm you need the buses: the lcm is not a tile size but a *time*, and it can be huge. Two numbers of size `10^9` can have an lcm near `10^18`, and a program that multiplies them first may overflow. The floor does not warn you about that.

Finally, a signed input can be negative even if a floor length cannot. For `std::gcd(-12, 18)` the answer is 6. Check that the common type can represent both absolute values. On a 32-bit int, `std::gcd(INT_MIN, 2)` violates that requirement even though the answer 2 would fit. Use `std::gcd(static_cast<long long>(INT_MIN), 2LL)` to widen first.

### The idea in plain words

Any number that divides both `a` and `b` also divides `a % b`, because `a % b` is `a` minus some copies of `b`. And any number that divides both `b` and `a % b` divides `a`, because `a` is `a % b` plus some copies of `b`. So the pairs `(a, b)` and `(b, a % b)` have *exactly the same common divisors*, and so the same gcd. The second pair is smaller, so repeat until the second number is zero.

### The precise version

For non-negative integers:

1. `gcd(a, 0) = a`.
2. `gcd(a, b) = gcd(b, a % b)` for `b > 0`.
3. `lcm(a, b) = a / gcd(a, b) · b` for `a, b > 0`, and `0` if either is `0`.
4. `gcd(a, b) · lcm(a, b) = a · b`.
5. `a` and `b` are *coprime* when `gcd(a, b) = 1`. Then `lcm(a, b) = a · b`.

The iterative form of rule 2 needs no recursion.

{{code: MTH-01/snippets.cpp region=euclid}}

The recursive form is one line shorter and says the same thing.

{{code: MTH-01/snippets.cpp region=euclid-recursive}}

### A tiny example by hand

Run the algorithm on `(252, 105)`. The table is produced by a program that records every step.

{{trace: MTH-01/euclid.trace.md}}

Read the rows as the floor picture. A `252 × 105` floor holds two squares of side `105`, because `252 = 2 · 105 + 42`, and a strip of width `42` is left. The next floor is `105 × 42`, with two squares and a strip of `21`. The next is `42 × 21`, which is tiled exactly by two squares of side `21`. So `gcd(252, 105) = 21`, and `lcm(252, 105) = 252 / 21 · 105 = 12 · 105 = 1260`.

> [!why]
> **Why Euclid's algorithm is correct.** Write `a = q · b + r` with `r = a % b`. Let `d` divide both `a` and `b`. Then `d` divides `a − q · b = r`, so `d` is a common divisor of `b` and `r`. Conversely, let `d` divide both `b` and `r`. Then `d` divides `q · b + r = a`, so `d` is a common divisor of `a` and `b`. So the two pairs share exactly the same set of common divisors, and so the same greatest one. The remainder `r` is always smaller than `b`, so the second number strictly decreases and must reach `0`. At that point the first number is the gcd. Check with `(252, 105)`: `252 = 2 · 105 + 42`, and `21` divides `252`, `105` and `42`, as it should.

### What it costs

Each step replaces `(a, b)` by `(b, a % b)`, and the second number at least halves every two steps. So the loop runs `O(log min(a, b))` times. The worst case is two consecutive Fibonacci numbers, such as `gcd(13, 8) → (8, 5) → (5, 3) → (3, 2) → (2, 1) → (1, 0)`, which takes the most steps for its size. In practice, the gcd of two numbers near `10^18` takes under a hundred steps. You can call it millions of times.

### The library versions

Since C++17, `<numeric>` provides both functions.

{{code: MTH-01/snippets.cpp region=std-gcd-lcm}}

Facts about them that matter in contests:

- Use integer arguments other than bool. Both magnitudes must fit in their common type, and for lcm the result must fit too. With those conditions met, `std::gcd(-12, 18)` is 6 and `std::lcm(-4, 6)` is 12.
- `std::gcd(0, 0)` is `0`, and `std::gcd(0, x)` is `|x|`.
- `std::lcm(0, x)` is `0`.
- If the true lcm does not fit in the result type, the behaviour is undefined. The library does **not** check for you.
- When the two arguments have different types, the result has the common type. `std::gcd(int, long long)` returns a `long long`.
- The older `__gcd` is a GNU extension. It compiles, but it needs both arguments to be the *same* type, so `__gcd(1, 2LL)` fails.

Remember `#include <numeric>`, or use `<bits/stdc++.h>`.

### The gcd of a whole array

The gcd is associative. You can combine the entries from the left, starting at zero because `gcd(0, x)` gives the magnitude of x. Try the list 12, 18. Starting at 0 gives 12 and then 6. Starting at 1 gives 1 and then 1, so you lose every common factor on the very first step.

{{code: MTH-01/snippets.cpp region=gcd-of-array}}

Starting from `1` is a famous mistake, because `gcd(1, x) = 1` for every `x`. The answer would be `1` whatever the array holds. A second useful fact: the gcd of an array also equals the gcd of the first element and all the *differences* between neighbours, since `gcd(a, b) = gcd(a, b − a)`.

### Reducing a fraction

Divide the numerator and denominator by their gcd. Keep the sign on the top.

{{code: MTH-01/snippets.cpp region=reduce-fraction}}

For `36/48`, `gcd = 12`, so the fraction becomes `3/4`. For `6/−8`, the gcd is `2` and the signs are moved, giving `−3/4`. Zero reduces to `0/1`, since `gcd(0, 5) = 5`.

### Worked example 1: the numbers from the Handbook

The classic example: `gcd(24, 36) = 12` and `lcm(24, 36) = 72`. Run Euclid: `(24, 36) → (36, 24) → (24, 12) → (12, 0)`. The first step swaps, because `24 % 36 = 24`. The gcd is `12`. Then `lcm = 24 / 12 · 36 = 2 · 36 = 72`. Check the identity `gcd · lcm = a · b`: `12 · 72 = 864 = 24 · 36`.

### Worked example 2: a bigger Euclid run

Find `gcd(1071, 462)`.

1. `1071 = 2 · 462 + 147`, so continue with `(462, 147)`.
2. `462 = 3 · 147 + 21`, so continue with `(147, 21)`.
3. `147 = 7 · 21 + 0`. Stop. The gcd is `21`.

Check by factorising: `1071 = 3² · 7 · 17` and `462 = 2 · 3 · 7 · 11`. The shared part is `3 · 7 = 21`. Two completely different methods agree. Only three steps were needed, although the numbers are in the thousands.

### Example problem: the lighthouses

Two lighthouses flash every `a` and `b` seconds, and they flash together at time `0`. Print when they next flash together. The answer is `lcm(a, b)`. For `a = 12` and `b = 18`: the first lighthouse flashes at `12, 24, 36`, the second at `18, 36`. They meet at `36`, which is `12 / 6 · 18`, since `gcd = 6`.

The size of the answer is the real story. If `a` and `b` are each up to `10^18`, the lcm can be as large as `10^36`, which does not fit in any built-in type. A problem that asks for the meeting time has to say what to do: print `-1`, cap the answer, or use big integers. That is the topic of the next section.

### Common divisors, and counting them

Every common divisor of `a` and `b` divides `gcd(a, b)`, and every divisor of the gcd is a common divisor. So the common divisors of `a` and `b` are exactly the divisors of their gcd. To list them, compute the gcd and use the `O(√g)` loop of [[MTH-01.05]]. For `a = 48` and `b = 36`, the gcd is `12`, and the common divisors are `1, 2, 3, 4, 6, 12`: six of them.

### Common mistakes

> [!watch]
> **Starting the gcd of an array at** `1`. Symptom: the answer is always `1`. Cause: `gcd(1, x) = 1`. Fix: start at `0`, because `gcd(0, x) = x`.

> [!watch]
> **Computing the lcm as** `a * b / g` **with big inputs.** Symptom: wrong answers, or negative lcms, on tests with large values. Cause: `a * b` overflows before the division. Fix: divide first, `a / g * b`, and test the size ([[MTH-01.07]]).

> [!watch]
> **Mixing types in** `__gcd`. Symptom: "no matching function" for `__gcd(x, y)` where one is `int` and the other `long long`. Cause: the GNU template needs both arguments to have one type. Fix: use `std::gcd`, or cast.

> [!watch]
> **Forgetting** `#include <numeric>`. Symptom: "`gcd` is not a member of `std`", especially with a hand-written header list. Cause: `std::gcd` and `std::lcm` live in `<numeric>`. Fix: include it, or use `<bits/stdc++.h>`.

> [!watch]
> **Treating** `lcm(0, x)` **as** `x`. Symptom: a zero in the input silently gives a wrong lcm. Cause: the convention is `lcm(0, x) = 0`. Fix: read the statement. If zeros can occur, handle them before calling the library.

> [!watch]
> **Using a floating-point gcd.** Symptom: the answer for `0.5` and `0.75` is not `0.25`. Cause: `%` is not defined for `double`, and rounding breaks exactness. Fix: scale to integers first (multiply by `100`), or use `fmod` with a tolerance.

> [!watch] **Taking the gcd of the pairs for the gcd of all.** Symptom: for `6, 10, 15` somebody answers `2`, `3` or `5`. Cause: each pair shares a factor, but no factor is common to all three. Fix: fold: `gcd(gcd(6, 10), 15) = gcd(2, 15) = 1`. In the other direction, "gcd of all is `1`" does not mean that each pair is coprime.


### A bigger example: grouping an array

You have `n` numbers and may divide every number by one common integer `g ≥ 1`, as long as all of them stay whole. The largest such `g` is the array's gcd. After dividing, all the numbers are as small as they can get, and their gcd is `1`.

For `[12, 18, 30, 42]`, fold: `gcd(0, 12) = 12`, `gcd(12, 18) = 6`, `gcd(6, 30) = 6`, `gcd(6, 42) = 6`. So `g = 6`, and the reduced array is `[2, 3, 5, 7]`. The same fold, run once over the numbers, answers many problems: "can this target be built from multiples of these numbers" (only if the gcd divides it), "what is the smallest step size", and "how many equal groups".

### Check yourself

1. **Q1:** Compute `gcd(84, 36)` and `lcm(84, 36)`.

<details class="answer">
<summary>Show answer</summary>

`84 = 2 · 36 + 12`, `36 = 3 · 12 + 0`, so the gcd is `12`. The lcm is `84 / 12 · 36 = 7 · 36 = 252`. Check: `12 · 252 = 3024 = 84 · 36`.

</details>

2. **Q2:** What are `std::gcd(0, 0)`, `std::gcd(0, 9)` and `std::lcm(0, 9)`?

<details class="answer">
<summary>Show answer</summary>

`0`, `9` and `0`. Every number divides 0, so the gcd of 0 and 9 is 9; for (0, 0) the standard fixes 0. The smallest common multiple with 0 is 0.

</details>

3. **Q3:** Two numbers are coprime. What is their lcm?

<details class="answer">
<summary>Show answer</summary>

Their product, since `gcd = 1` and `lcm = a / 1 · b`.

</details>

4. **Q4:** What is the gcd of `n` and `n + 1`, for any positive `n`?

<details class="answer">
<summary>Show answer</summary>

`1`. Any common divisor of both also divides their difference, which is `1`.

</details>

5. **Q5:** The gcd of an array of `10^5` numbers up to `10^9` is computed by folding. About how many remainder operations does it cost at most?

<details class="answer">
<summary>Show answer</summary>

Each call costs about `log` steps, at most around `45` for values up to `10^9`, so under `5 · 10^6` operations in total. In practice it is far fewer, because the running gcd becomes small quickly.

</details>

6. **Q6:** What is `gcd(1071, 462)`? Write down the pairs.

<details class="answer">
<summary>Answer</summary>

`(1071, 462)`, `(462, 147)`, `(147, 21)`, `(21, 0)`. So the gcd is `21`. Each second number is the remainder of the pair before.

</details>

### Variants and extensions

- **Binary gcd.** Replace the `%` with shifts and subtraction. It is faster on some machines, but `std::gcd` is fast enough for contests.
- **Extended Euclid.** The same steps, run backwards, find integers `x, y` with `a·x + b·y = gcd(a, b)`. That unlocks modular inverses for non-prime moduli and linear Diophantine equations ([[NT-04]]).
- **gcd and lcm of ranges.** For a segment of an array, a segment tree or a sparse table stores the gcd. The fold is associative, so it fits ([[DS-08]]).
- **lcm of** `1 … n`. It grows fast: `lcm(1 … 40)` is already above `5 · 10^15`. Contest problems that need it work modulo a prime, or stop after a few dozen terms.
- **Counting coprime pairs.** Counting pairs with `gcd = 1` is a standard application of inclusion–exclusion over divisors.

### What to practise next

- **Drill 1:** read `n` numbers and print their gcd and their lcm (print `-1` if the lcm exceeds `10^18`).
- **Drill 2:** reduce `p/q` for `t` fractions, with `p` and `q` up to `10^18` in size.
- **Drill 3:** given two numbers up to `10^12`, print how many positive integers divide both of them.
- **Try online:** `AtCoder ABC 182 B — Almost GCD` and `AtCoder ABC 162 C — Sum of gcd of Tuples (Easy)` (linked in the Practice panel).

### Quick recap

- `gcd(a, b) = gcd(b, a % b)`, stop when `b = 0`. It costs `O(log min(a, b))`.
- For positive inputs, divide by the gcd before multiplying. If either input is zero, return zero before dividing. With signed inputs the product of the gcd and lcm equals the magnitude of the product.
- With `<numeric>`, check that both magnitudes fit the common type and that the lcm fits before asking for it.
- Start a running gcd at 0 and a running lcm at 1. Choosing the other starting value forces the gcd to 1 or the lcm to 0.
- Common divisors of `a` and `b` are the divisors of `gcd(a, b)`.
