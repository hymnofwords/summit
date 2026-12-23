---
id: MTH-01.02
title: "Remainders of negatives"
level: L1
hard: false
prereqs: [MTH-01.01]
cues: ["negative modulo", "% of negative", "floor division", "floorMod", "wrap around", "(a % m + m) % m", "answer modulo p", "circular index"]
---

### A remainder that is not a remainder

Here is a program that every beginner writes at some point. A row of `n` lockers stands in a circle. You are at locker `i` and take one step back. The next locker is `(i - 1) % n`. For `i = 3` and `n = 5` that gives `2`, which is correct. For `i = 0` it gives `-1 % 5`, and the answer is not `4`. It is `-1`.

The program then reads `lockers[-1]`. Nothing warns you. The judge shows a runtime error or a wrong answer on a test you never saw. The mistake is not in your idea. It is in what you believed `%` does for negative numbers.

This section fixes that belief. You will learn exactly what C++ computes, why it was designed that way, and the one-line recipe that gives the answer a mathematician would give. You will also meet the places where it matters most: wrap-around positions, days of the week, and answers "modulo `p`" that are built with a subtraction.

> [!picture]
> **Everyday picture: milestones along a road, with home at kilometre 0.** Milestones stand every `m` kilometres, both forwards (`m, 2m, 3m…`) and backwards (`−m, −2m…`). You stand at position `a`. The *remainder* is how far you are past a milestone. The question is which milestone you measure from.
>
> | The road | Division in C++ and in maths |
> |---|---|
> | Your position `a` | The number being divided |
> | Distance between milestones | `m` |
> | Walk back to the nearest milestone behind you (the lower one) | Floor division: `floorDiv(a, m)`; remainder is always `0 … m − 1` |
> | Walk towards home (kilometre 0) until you meet a milestone | C++ division: `a / m` rounds towards zero |
> | Distance you walked | The remainder: `a % m` in C++ has the sign of `a` |
> | At a milestone exactly | Remainder `0` in both conventions |

![A number line with milestones every 3. For -7, floor division walks down to -9 and leaves remainder 2, while C++ walks up to -6 and leaves remainder -1](img/negative-mod.svg)

### Where the picture breaks

On a road, walking towards home from a position behind home means walking forwards, which is a natural thing to do. In arithmetic, this is exactly what C++ does, and it surprises people. For positive `a` the two conventions agree, because "towards home" and "the lower milestone" are the same direction. Once `a` is negative they point opposite ways.

The picture also suggests the remainder is a distance, so it should never be negative. In C++ it can be, and that is not a bug in the compiler. It is a rule of the language: the remainder carries the sign of the dividend. A real road never has a negative distance, so you must remember this part without help from the picture.

Finally, the road has one fixed milestone spacing. If the divisor `m` is itself negative, both conventions become less intuitive. Contest statements almost always give `m ≥ 1`, and we will assume that unless we say otherwise.

### The idea in plain words

C++ throws away the fractional part of the quotient, so `-7 / 2` is `-3`, not `-4`. It then picks the remainder that makes the identity `a = (a / m) · m + a % m` hold. For `-7` and `2`: `-3 · 2 = -6`, and `-7 − (−6) = −1`. So `-7 % 2` is `-1`.

For `m > 0`, start with `r = a % m`. If `r` is already in `0 … m − 1`, you are home. If it is negative, move forward by one whole lap. Adding `m` changes the sign without changing the locker.

### The precise version

Since C++11 the rules are fixed by the language.

1. `a / m` rounds towards zero. So `7 / 2 = 3` and `-7 / 2 = -3`.
2. `a % m` is defined so that `(a / m) * m + a % m == a`.
3. As a result `a % m` is zero or has the same sign as `a`, and `|a % m| < |m|`.
4. For `m > 0`, the *floor remainder* is `r < 0 ? r + m : r`, where `r = a % m`. It lies in `0 … m − 1`.
5. The *floor quotient* is `a / m` when `a % m` is zero or `a` is non-negative, and `a / m − 1` otherwise.
6. Dividing by zero, or computing `INT_MIN / -1` or `INT_MIN % -1`, is undefined behaviour.

Look at what C++ prints for a few cases, from a real run:

{{code: MTH-01/modneg-demo.run.md}}

Rows three and four show the whole story. `-1 % 5` is `-1`, not `4`. Adding `5` and taking `% 5` again turns it into `4`. The last two rows show that the sign of `m` can matter too, but the sign of the *dividend* decides the sign of the answer.

### A tiny example by hand

Divide by `3` and watch every integer from `7` down to `−7`. Both conventions are shown side by side, produced by a program rather than typed by hand.

{{trace: MTH-01/negmod.trace.md}}

Three things stand out.

- From `7` down to `0` both columns agree.
- Below `0` the C++ remainder runs `0, −1, −2, 0, −1, −2…`, while the floor remainder runs `0, 2, 1, 0, 2, 1…`, the same pattern as for positive numbers, only shifted.
- The two quotients differ exactly when the C++ remainder is not zero. A multiple of `3` such as `−6` gives the same answer in both.

### The check in code

Here are the two helpers that you will copy into your template.

{{code: MTH-01/snippets.cpp region=floor-div-mod}}

Why is one correction enough? The most negative possible remainder is `−(m − 1)`. Add `m` and you reach `1`. At the other end, `−1` becomes `m − 1`. Every negative remainder lands inside the row of lockers, and zero stays zero.

You may also see `((a % m) + m) % m`. The maths works, but the addition can overflow. Try `a = 1` and `m = LLONG_MAX`. The answer is already `1`. Adding the largest possible `long long` to it is one step too far. Testing the sign first avoids that addition.

> [!why]
> **Why floor remainders are the natural ones.** With the floor convention, `a` and `a + m` always have the same remainder. Walking one full lap of a clock face changes nothing. This is the property that makes "`i` steps from `0` on a ring of `n`" mean the same thing for positive and negative `i`. With the C++ convention the pattern breaks at zero. Counting down from `2` you would see `2, 1, 0, −1, −2`, so the values `1` and `−1` do not live on the same lap. A proof of the floor formula: write `r = a % m`, so `−m < r < m`. If `r ≥ 0` the formula gives `r`, which is already in range. If `r < 0` then `r + m` is in `1 … m − 1`, and the final `% m` leaves it alone. Either way the result is in `0 … m − 1` and differs from `a` by a multiple of `m`.

### Remainders and sums, differences and products

The rule you need most in counting problems is the same one that works for positive numbers.

- `(a + b) mod m = ((a mod m) + (b mod m)) mod m`
- `(a − b) mod m = ((a mod m) − (b mod m)) mod m`
- `(a · b) mod m = ((a mod m) · (b mod m)) mod m`

First reduce both numbers into `0 … m − 1`. Their difference lies between `−(m − 1)` and `m − 1`, so it fits even for a very large positive modulus. Apply `floorMod` to the difference to bring it back into range.

{{code: MTH-01/snippets.cpp region=sub-mod}}

To add reduced values `x` and `y`, ask how far `y` is from the next lap. If `x` reaches that distance, subtract `m − y` from `x`. With `m = 10`, `x = 8` and `y = 7`, the distance is `3`, so you land at `8 − 3 = 5`. Otherwise `x + y` is below `m` and safe to form.

For multiplication the largest possible product is `(m − 1)²`. At `m = 10^9 + 7` this is slightly **above** `10^18` and still fits in `long long`. Use the product helper below for `m ≤ 3 · 10^9`. For larger moduli widen the first factor to `__int128` before multiplying ([[LNG-04]]).

{{code: MTH-01/snippets.cpp region=mod-sum-trick}}

### Wrapping around a ring

On a ring of `n > 0` places, `floorMod(i + shift, n)` gives the new position as long as the addition fits. If `shift` might already be near the type limit, use `addMod(i, shift, n)` instead.

{{code: MTH-01/snippets.cpp region=wrap-index}}

Test it on the circle of lockers from the beginning. `wrapIndex(0, -1, 5)` is `4`, which is the last locker, exactly as we wanted.

### Worked example 1: the day of the week

Number the days `Sun = 0, Mon = 1, …, Sat = 6`. Today is Wednesday, which is `3`. What day was it `100` days ago?

1. Compute `3 − 100 = −97`.
2. The C++ remainder of `−97` by `7`: since `97 = 13 · 7 + 6`, `−97 % 7 = −6`.
3. The floor remainder is `−6 + 7 = 1`.
4. Day `1` is Monday.

Check by common sense. `100 = 14 · 7 + 2`, so one hundred days ago is fourteen full weeks and two days. Two days before Wednesday is Monday. The two routes agree. If you had used the C++ remainder `−6` as an index into a table of day names, the program would have read memory before the table.

### Worked example 2: a subtraction in an answer modulo p

A problem asks for `A − B` modulo `p = 1 000 000 007`. You have already reduced both: `A mod p = 5` and `B mod p = 1 000 000 000`.

1. In C++, `(5 − 1 000 000 000) % p` is `−999 999 995`. This is negative, and it will be printed with a minus sign.
2. Add `p`: `−999 999 995 + 1 000 000 007 = 12`.
3. The answer is `12`.

Check by walking forwards from the second number. From `1 000 000 000` it takes seven steps to reach `p`, which wraps to zero. Five more steps take you to `5`. That is `7 + 5 = 12` steps, the same answer.

### Example problem: rotating by a huge amount

You are given a string of length `n` and an integer `k` with `|k| ≤ 10^18`. Rotate the string `k` places to the right if `k` is positive and `|k|` places to the left if `k` is negative. Print the result.

The rotated string has, at position `i`, the character that used to be at position `floorMod(i − k, n)`. The two cases fall out of one formula. Test it on the string `abcde` with `k = 7`. The effective shift is `7 mod 5 = 2`, so you get `deabc`. For `k = −1` the effective shift is `−1 mod 5 = 4`, which is the same as rotating right by `4`, giving `bcdea`. Rotating right by `4` and left by `1` are the same movement.

Cost: one pass over the string, so `O(n)`, and the remainder step is constant time per character. Because `k` goes up to `10^18`, `i − k` still fits in `long long` (it stays below `9.3 · 10^18` in size). The mistake to avoid is a loop that rotates one place `k` times.

### What it costs

One remainder, one sign check and at most one addition. The work stays constant whether the move takes you back one locker or a billion laps.

### Common mistakes

> [!watch]
> **Using the C++ remainder as an array index.** Symptom: a crash or garbage on `i = 0` when stepping backwards. Cause: `(i − 1) % n` is `−1` when `i = 0`. Fix: write `(i − 1 + n) % n`, or `floorMod(i − 1, n)`.

> [!watch]
> **Adding a lap to every answer.** Symptom: on a five-locker ring, a move of exactly five from zero lands on locker `5`. Cause: the remainder was already `0`. Fix: add `m` only when `r < 0`.

> [!watch]
> **Printing a negative difference.** Symptom: subtracting `4` from `1` on a five-place ring gives `−3`. Fix: add `5` to that negative result to get `2`. Leave a non-negative difference alone.

> [!watch]
> **Using** `abs(a) % m` **as a floor remainder.** Symptom: `abs(−7) % 3` is `1`, but the floor remainder of `−7` is `2`. Cause: taking the absolute value mirrors the number, and mirrors the remainders with it. Fix: use `floorMod`.

> [!watch]
> **Overflowing the product of two remainders.** Symptom: a correct-looking formula gives wrong values only on large tests. Cause: `m` above about `3 · 10^9` makes `(a % m) * (b % m)` overflow `long long`. Fix: use `__int128` for the multiplication, or a modular multiplication routine.

> [!watch]
> **Trusting** `INT_MIN`. Symptom: `abs(INT_MIN)` returns a negative number, and `INT_MIN % −1` crashes. Cause: the true result does not fit in `int`. Fix: read the input as `long long` when values can reach `−2^31`.

> [!watch] **Mixing up the two kinds of quotient.** Symptom: position `−1` lands in block `0` instead of block `−1`. Cause: `−1 / 10` is `0` in C++, because division cuts towards zero, while the correct block of ten is `−10 … −1`. Fix: use a floor division: `q = a / m; if (a % m < 0) --q;` for `m > 0`.


### A bigger example: where everything meets

A clock-tower problem: a tower strikes a bell every `m` minutes. A schedule lists `n` events, each given as a signed offset in minutes from midnight (negative means the evening before). For each event, report which bell strike counts since midnight it falls after, and how many minutes after the previous strike.

The first answer is `floorDiv(offset, m)` and the second is `floorMod(offset, m)`. An event at `−7` with `m = 3` falls after strike `−3` (the one at minute `−9`), `2` minutes later. A program using plain `/` and `%` would say strike `−2` and `−1` minutes, which is a statement about the strike *after* the event, with a negative distance. Both descriptions are internally consistent; only one matches "after the previous strike". Decide which is wanted *before* you write the code, and test with a negative sample.

### Check yourself

1. **Q1:** What does C++ print for `−13 / 4` and `−13 % 4`?

<details class="answer">
<summary>Show answer</summary>

C++ truncates `−13 / 4` towards zero, giving `−3`. The remainder is whatever restores the dividend, so `−13 − (−3 · 4) = −1`. The two outputs are `−3` and `−1`.

</details>

2. **Q2:** What are the floor quotient and floor remainder of `−13` by `4`?

<details class="answer">
<summary>Show answer</summary>

The floor of `−3.25` is `−4`. Dropping the quotient by one adds one divisor to the remainder, changing `−1` to `3`. Check both conditions, `−4 · 4 + 3 = −13` and `0 ≤ 3 < 4`.

</details>

3. **Q3:** What is `((−10 % 5) + 5) % 5`? Why is the answer not `5`?

<details class="answer">
<summary>Show answer</summary>

`0`. The first remainder is `0`, adding `5` gives `5`, and the last `% 5` folds it back to `0`. Without the second `%` you would get the out-of-range value `5`.

</details>

4. **Q4:** Today is day `2` of a 7-day week. What is the day number `1000` days from now, and `1000` days ago?

<details class="answer">
<summary>Show answer</summary>

`1000 = 142 · 7 + 6`. Forwards: `(2 + 6) % 7 = 1`. Backwards: floor remainder of `2 − 1000 = −998`; `998 = 142 · 7 + 4`, so `−998 % 7 = −4`, and the day is `−4 + 7 = 3`.

</details>

5. **Q5:** A modular answer is `(a − b) % p` with `a = 3`, `b = 10`, `p = 7`. What does C++ print, and what should you print?

<details class="answer">
<summary>Show answer</summary>

For `(3 − 10) % 7` the answer is zero because the difference is exactly one lap. That test misses the bug. Take `a = 3` and `b = 5` instead. C++ gives `−2`, so add `7` once to get `5`.

</details>

6. **Q6:** Blocks have length `10`: block `0` holds `0 … 9`, block `−1` holds `−10 … −1`. In which block is `−10`, and what does plain C++ division say for `−3`?

<details class="answer">
<summary>Answer</summary>

`−10` is in block `−1`, since `−10 / 10 = −1` exactly. For `−3`, plain division gives `0`, which is wrong. The floor quotient is `−1`.

</details>

### Variants and extensions

- **Shifts are floor divisions.** For negative `x`, `x >> 1` is `floorDiv(x, 2)`, and `−7 >> 1` is `−4`. In C++20 the shift of a negative number is defined as arithmetic shift, so this is reliable. It rounds down, not towards zero.
- **Floating-point remainder.** `fmod(−7.0, 3.0)` is `−1.0`, with the sign of the dividend, like integer `%`. If you need a floor remainder for doubles, use `x − m · floor(x / m)`.
- **Other languages.** Python's `%` and Java's `Math.floorMod` give floor remainders. If you port code from Python, check every `%`.
- **Negative moduli.** If `m < 0`, `floorDiv` above still works because it checks the signs, but contest tasks almost never need this.
- **Modular inverse and powers.** Division modulo a prime and fast powers rest on the remainder habits of this section. You will meet them in the number theory articles.

### What to practise next

- **Drill 1:** a dial has `m` positions numbered `0 … m − 1`. Start at `p`, apply `n` signed rotations, print the final position.
- **Drill 2:** for each of `q` queries `(a, m)`, print the floor quotient and floor remainder.
- **Drill 3:** compute `(a − b · c) mod p` for `a, b, c` up to `10^18`, taking care with each step.
- **Try online:** `AtCoder ABC 266 B — Modulo Number` (linked in the Practice panel).

### Quick recap

- C++ `/` rounds towards zero, and `%` takes the sign of the dividend.
- For `m > 0`, take `r = a % m`. If `r < 0`, add `m` once.
- Reduce both operands before subtracting, then correct a negative difference.
- On a ring of `n` places, `addMod(i, shift, n)` avoids forming a possibly oversized sum.
- Test every modular program on a negative sample.
