---
id: MTH-01.07
title: "lcm overflow"
level: L1
hard: false
prereqs: [MTH-01.06]
cues: ["lcm overflow", "a * b / g", "divide first", "__int128", "__builtin_mul_overflow", "too big", "lcm of an array", "signed overflow", "wrap around"]
---

### The formula that is right and the program that is wrong

You know the identity from the last section: `lcm(a, b) = a · b / gcd(a, b)`. Written exactly like that in C++, it is one of the most common causes of wrong answers on tests with big numbers. The formula is not wrong. The program is, because it multiplies `a` and `b` first, and the product may not fit in `long long` even when the final answer does.

A real run shows how it fails. Take `a = 5 000 000 000` and `b = 3 000 000 000`. Their gcd is `1 000 000 000`, so the true lcm is `15 000 000 000`, a perfectly ordinary number. Here is what two ways of computing it print on this machine.

{{code: MTH-01/lcm-naive.cpp}}

{{code: MTH-01/lcm-naive.run.md}}

The first line is negative even though both inputs are positive. The intermediate product `1.5 · 10^19` exceeds the signed 64-bit limit. Once that multiplication overflows, C++ guarantees no particular result. The second calculation divides out the common factor first. How can you check whether even that smaller product will fit?

> [!picture]
> **Everyday picture: cancelling before the calculator display runs out.** You multiply two big numbers on a calculator with a ten-digit display, and the answer needs sixteen digits. The calculator shows an error or the wrong digits. But if the problem is "multiply, then divide by `g`", you can divide one factor by `g` first, and the display never overflows.
>
> | The calculator | Maths and C++ |
> |---|---|
> | A ten-digit display | A fixed-size integer type, for example `long long` (about 19 digits) |
> | Typing the two big numbers | `a` and `b`, both fitting |
> | Pressing `×` first | `a * b`, an intermediate value that can overflow |
> | Cancelling a common factor first | `a / g`: exact, and smaller |
> | Pressing `×` second | `a / g * b`, which is the true lcm and fits whenever the answer fits |
> | The answer itself needs more digits than the display | The lcm is really too big, and no ordering of the steps will help |

![Computing a times b first reaches 1.5e19, past the 9.2e18 limit of long long, while dividing by the gcd first gives 1.5e10](img/lcm-overflow.svg)

### Where the picture breaks

A calculator shows an error light when it overflows. C++ shows nothing. A signed overflow is undefined behaviour: the program may wrap around, may produce a different value at a different optimisation level, or may be changed by the compiler in ways that assume it never happens. The wrapped value in the run above is only what this machine did at `-O0`.

The picture also suggests that cancelling always rescues you. It does not. If `a` and `b` are coprime, the gcd is `1`, nothing cancels, and `lcm = a · b` really is huge. Dividing first cannot make that number smaller. For such inputs the only question left is what the problem wants when the lcm is too big, and the answer is in the statement: print `-1`, cap at a limit, or use a wider type.

Finally, a ten-digit display has one kind of overflow. A program has several: `int` overflows at about `2.1 · 10^9`, `long long` at `9.2 · 10^18`, `unsigned long long` at `1.8 · 10^19`. The same mistake shows up at all of them, as the second demo below shows for `int`.

### The idea in plain words

The gcd always divides `a`, so `a / g` is a whole number and never bigger than `a`. Multiply *that* by `b`. You get the same value as `a · b / g`, but the largest number your program ever holds is the answer itself.

Whether the answer fits is a separate question. Check it *before* multiplying, without actually forming the product.

### The precise version

For positive `a` and `b`, let `g = gcd(a, b)`. Then `lcm(a, b) = (a / g) · b`.

1. Compute `g = std::gcd(a, b)`.
2. Compute `step = a / g`. It is exact and `step ≤ a`.
3. The product `step · b` is at most `L` exactly when `step ≤ L / b` (integer division). Test that, and only then multiply.

The test in step 3 uses division, which cannot overflow, to answer a question about a product, which can. It works because for positive integers, `step · b ≤ L` is equivalent to `step ≤ ⌊L / b⌋`.

{{code: MTH-01/snippets.cpp region=lcm-safe}}

The function returns `-1` when the lcm would exceed the limit. The limit can be `10^18`, or whatever the statement says, up to about `4 · 10^18` for a signed `long long`.

### Three safe tools

**Tool 1: divide first, and test with division.** The function above. It needs no special compiler features, and it works with any type.

**Tool 2: the compiler's overflow check.** GCC and Clang offer `__builtin_mul_overflow(x, y, &result)`. It multiplies and returns `true` if the real product did not fit in the result type.

{{code: MTH-01/snippets.cpp region=lcm-builtin}}

**Tool 3: a wider type.** `__int128` holds values up to about `1.7 · 10^38`. Multiply there, compare with the limit, then convert back.

{{code: MTH-01/snippets.cpp region=lcm-128}}

All three give the same answers. The test file runs the first and third on every pair up to `60`, and a stress suite below compares them with an independent `__int128` brute force on `1000` random pairs with values up to `10^18`.

> [!why]
> **Why** `a / g * b` **equals the true lcm and** `a / g` **is exact.** The gcd `g` divides `a`, so `a = g · s` for a whole number `s = a / g`. Also `b = g · t`. Because `s` and `t` have no common factor left (any common factor of `s` and `t` would multiply into `g`, making the gcd bigger), the smallest number divisible by both `a = g·s` and `b = g·t` is `g · s · t`. Now `g · s · t = s · b = (a / g) · b`. So the lcm is `(a / g) · b`. Check on `a = 5·10^9` and `b = 3·10^9`: `g = 10^9`, `s = 5`, `t = 3`, and the lcm is `10^9 · 5 · 3 = 1.5 · 10^10`, matching the run.

### The same mistake in `int`

The error is not special to `long long`. Here the numbers are `100 000` and `99 999`, which are coprime, so the true lcm is `9 999 900 000`, above the `int` limit of `2 147 483 647`.

{{code: MTH-01/lcm-int.cpp}}

{{code: MTH-01/lcm-int.run.md}}

The first line prints a wrong, plausible-looking number. It does not look like a crash. It looks like an answer. That is why this class of bug survives until the hidden tests. The second line shows the cure for this case: widen *before* the multiplication, `(long long)(a / g) * b`. Casting after the multiplication is too late, because the overflow has already happened.

### Worked example 1: an lcm that fits

Compute `lcm(10^9, 999 999 999)` with the limit `10^18`.

1. `g = gcd(10^9, 999 999 999)`. Since `10^9 − 999 999 999 = 1`, the gcd is `1`.
2. `step = a / g = 10^9`.
3. The test: `step ≤ L / b`, that is `10^9 ≤ 10^18 / 999 999 999`. The right side is `1 000 000 001` (integer division). So `10^9 ≤ 1 000 000 001`, true.
4. The lcm is `10^9 · 999 999 999 = 999 999 999 000 000 000`, about `10^18`, and it fits.

### Worked example 2: an lcm that does not fit

Compute `lcm(10^9, 1 000 000 001)` with the same limit.

1. The gcd is `1` again.
2. `step = 10^9`.
3. The test: `10^9 ≤ 10^18 / 1 000 000 001`. The right side is `999 999 999`. So `10^9 ≤ 999 999 999` is false.
4. The answer is "too big": the real value is `10^18 + 10^9`, a little above the limit.

This pair sits on a knife edge, and the stress suite includes both. A one-off error in the comparison (`<` for `≤`, or `L / a` for `L / b`) changes exactly one of the two answers, which is why edge pairs like these are worth keeping.

### The lcm of a whole array

Fold from the left, starting at `1`, and stop as soon as the running value passes the limit.

{{code: MTH-01/snippets.cpp region=lcm-array}}

Once the function returns `-1`, the whole lcm is too big, and no later element can bring it back down. The running lcm grows quickly. The lcm of `1 … 40` is `5 342 931 457 063 200`, already above `5 · 10^15`. Adding two large primes to that list pushes it past `10^18`, which the assertions in the test file confirm.

### Example problem: the lighthouse timetable

`n` lighthouses flash every `p₁, …, p_n` seconds. They all flash at second `0`. Print the next second at which they all flash together, or `TOO LATE` if it is later than `10^18`.

The answer is the lcm of all the periods. Fold with the capped lcm. The key observations are that the fold stops early (so the cost is at most `n` gcd calls, each `O(log)`) and that the result is exact whenever it is printed. For periods `4, 6, 10` the answer is `60`. For periods `1 000 000 007` and `998 244 353`, both prime, the lcm is their product, about `10^18`: `1 000 000 007 · 998 244 353 = 998 244 359 987 710 471`, which fits under the limit.

### What it costs

One gcd, one division, one comparison, one multiplication. That is `O(log min(a, b))` time with no extra memory. The `__int128` version is slightly slower than the others, but still negligible. If you fold over an array, it is `O(n log C)` for `n` numbers up to `C`.

### Common mistakes

> [!watch]
> **Writing** `a * b / g`. Symptom: wrong or negative answers only on large tests. Cause: the product overflows before the division. Fix: `a / g * b`.

> [!watch]
> **Casting after the multiplication.** Symptom: `(long long)(a * b)` with `int a, b` still overflows. Cause: the product is computed in `int` first. Fix: cast one operand before multiplying, `(long long)a * b`.

> [!watch]
> **Checking for overflow after the fact.** Symptom: a test such as `if (a / g * b < 0)` that sometimes passes silently. Cause: signed overflow is undefined, so the compiler may remove the test or the value may wrap to a positive number. Fix: test with a division before multiplying, or use `__builtin_mul_overflow`.

> [!watch]
> **Comparing with** `L / a` **instead of** `L / b`. Symptom: one of two mirror-image inputs gives the wrong answer. Cause: the roles are swapped. Fix: the factor you will multiply by is `b`, so divide the limit by `b`, and compare with `step`.

> [!watch]
> **Forgetting that** `lcm` **of an array can pass the limit mid-way.** Symptom: a correct-looking fold that prints garbage for long arrays. Cause: each step multiplies without a check. Fix: use the capped version at every step, and stop at `-1`.

> [!watch]
> **Printing an** `__int128` **with** `cout`. Symptom: a compile error such as "ambiguous overload for `operator<<`". Cause: the standard library has no output operator for `__int128`. Fix: convert to `long long` when it fits, or print the digits yourself.

> [!watch] **Reducing the lcm modulo a prime in the middle of the fold.** Symptom: the lcm of a long list modulo `10^9 + 7` is wrong. Cause: after the first remainder, `gcd(step, next)` works with a different number and finds other factors. For `lcm(6, 4) mod 5`: `6` becomes `1`, `gcd(1, 4) = 1`, and you get `4` instead of `12 mod 5 = 2`. Fix: keep the largest exponent of each prime, and multiply at the end.


### A bigger example: lcm under a modulus

Some problems ask for the lcm of many numbers *modulo* `998 244 353`. Here the true lcm is enormous, and you cannot cap it. The trick is to work with prime factorisations: for each prime, remember the highest exponent that appears in any number, then multiply the prime powers together under the modulus.

Why not reduce the running lcm modulo the prime and keep folding? Because the gcd step needs the true values. `gcd(l mod p, x)` is not `gcd(l, x)`. After a reduction the structure is lost. This is the lcm version of a rule you will see again: a modulus may be applied to the *answer*, but never to a number you still need to take a gcd of. The factorisation methods are developed in [[NT-02]] and [[NT-03]].

### Check yourself

**A limit you can check before multiplying** A machine accepts a common period of at most 60 seconds. Signals repeat every 12 and 15 seconds. Can you decide whether their first positive meeting fits without multiplying the periods?

<details class="answer">
<summary>Show the reasoning</summary>

Divide 12 by the gcd, 3, leaving 4. Compare 4 with 60 / 15 = 4. Equality fits. With a limit of 59 the quotient drops to 3, so reject. For positive periods and a nonnegative limit this comparison stays safe even when the product would overflow. Handle zero separately before dividing.

</details>

1. **Q1:** Compute `lcm(2 000 000 000, 3 000 000 000)` as `a / g * b` with `g = 1 000 000 000`. Does it fit in `long long`?

<details class="answer">
<summary>Show answer</summary>

`a / g = 2`, and `2 · 3 000 000 000 = 6 000 000 000`. It fits easily. The product `a · b = 6 · 10^18` also fits here, but with little room to spare: with `3 · 10^9` and `4 · 10^9` it would not.

</details>

2. **Q2:** Why is `step <= limit / b` a correct test for `step * b <= limit`?

<details class="answer">
<summary>Show answer</summary>

For positive integers, `step · b ≤ limit` holds exactly when `step ≤ limit / b` as a real number, and because `step` is an integer this is the same as `step ≤ ⌊limit / b⌋`. Integer division computes the floor, and it cannot overflow.

</details>

3. **Q3:** `a` and `b` are both about `4 · 10^9` and coprime. Can the lcm be held in `long long`?

<details class="answer">
<summary>Show answer</summary>

No. The lcm equals `a · b ≈ 1.6 · 10^19`, above `9.2 · 10^18`. It needs `unsigned long long` (limit `1.8 · 10^19`) or `__int128`.

</details>

4. **Q4:** What does the fold for the lcm of `[6, 10, 15]` give, and what are the intermediate values?

<details class="answer">
<summary>Show answer</summary>

Start `1`. `lcm(1, 6) = 6`. `lcm(6, 10) = 30`. `lcm(30, 15) = 30`. The answer is `30`.

</details>

5. **Q5:** A program prints `lcm in int: 1409965408` for inputs `100000` and `99999`. What is the real answer, and how do you get from it to the wrong one?

<details class="answer">
<summary>Show answer</summary>

The real lcm is `9 999 900 000`. The wrong value is that number minus `2 · 2^32 = 8 589 934 592`, which is `1 409 965 408`. The `int` kept only the low 32 bits, and the result happened to be positive.

</details>

### Variants and extensions

- **Unsigned arithmetic.** An `unsigned long long` wraps in a defined way, which makes overflow checks legal, but the answer is still wrong if it wraps. Use the division test for it too.
- **Fractions and rational sums.** Adding `a/b + c/d` uses the lcm of the denominators. Keep denominators reduced by the gcd after every step, or the numbers explode.
- **Periodic events.** "When do all `n` clocks align" is the lcm of the periods. "When do two align with an offset" is a congruence problem, solved with the Chinese remainder theorem ([[NT-05]]).
- **Divisibility counting.** To count numbers up to `N` divisible by `a` or `b`, you need `lcm(a, b)` for the overlap. If the lcm already exceeds `N`, the overlap is zero. That is exactly where the capped lcm is used, and it is the core of practice problem 4.
- **Big integers.** When even `__int128` is too small, use a big-integer library or a language with built-in big integers.

### What to practise next

- **Drill 1:** read `a` and `b` up to `10^18` and print their lcm, or `TOO BIG` if it exceeds `10^18`.
- **Drill 2:** read `n` periods and print the lcm of all of them, with the same cap.
- **Drill 3:** count the numbers in `1 … N` divisible by `a` or by `b`, with `N, a, b` up to `10^18`.
- **Try online:** `AtCoder ARC 165 A — Sum equals LCM` (linked in the Practice panel).

### Quick recap

- For positive inputs, `a / g * b` divides exactly before multiplying. When either input is zero, handle it first. Otherwise `limit / b` or `a / g` could divide by zero.
- To test whether `a / g * b` fits a limit `L`, check `a / g <= L / b` before multiplying.
- Alternatives: `__builtin_mul_overflow`, or multiply in `__int128` and compare.
- Cast to the wide type *before* the multiplication.
- If a modulus is involved, apply it to the final answer only; never reduce a number you still need to take a gcd of.
