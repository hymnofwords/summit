---
id: DS-05.03
title: "Prefix sums modulo m"
level: L3
hard: false
prereqs: [DS-05.02]
cues: ["prefix sums modulo m", "subarray sum divisible by m", "equal remainders", "negative remainder in C++", "positive modulo", "pigeonhole principle on prefix sums", "n numbers always hide a multiple of n", "longest stretch with sum multiple of m", "remainder as a key", "clock arithmetic", "first occurrence of a remainder", "((x % m) + m) % m", "modular prefix", "whole laps", "array of size m or a map"]
---

> [!story] Whole laps
> Zoe jogs on a circular track that is **m** metres long. Her watch records each stretch she covers as a number of metres: positive when she runs forward, negative when she turns round and walks back. After a day she has `n` numbers. She asks: "Over which run of **consecutive** stretches did I end up exactly where I began, a whole number of laps away?" The total distance does not have to be zero. It only has to be a multiple of `m`, because a whole lap leaves her at the same spot on the track.

Zoe's question is the quiet-stretch question of [[DS-05.02]] with one change: "equal balances" becomes "balances at the same spot on a circle". Two balances are at the same spot when they differ by a multiple of `m`. That is the idea of a **remainder**, and this article is about using it with prefix sums, and about the trap that waits for negative numbers.

### The picture: a clock with m marks

> [!picture] A clock face for the balance
> Picture a clock with `m` marks, numbered `0` to `m - 1`. Each balance is a position of Zoe along the whole route, but on the track she can only be at one of the `m` marks. Going forward by `d` metres moves her `d` marks round the clock, wrapping past `m - 1` back to `0`. Walking back moves her the other way. After each entry we put a chip on the mark where she stands. Two chips on the same mark mean that, between those two moments, she went a whole number of laps.
>
> | On the clock | In a program |
> |---|---|
> | the `m` marks | the remainders `0, 1, ..., m - 1` |
> | where Zoe stands after entry `i` | `P[i] mod m`, in `0..m-1` |
> | going round the clock past the last mark | the wrap-around of the remainder |
> | walking backwards past mark 0 | a negative balance, which must still land on a mark |
> | two chips on one mark | two moments with the same remainder |
> | the entries between the chips | a stretch whose sum is a multiple of `m` |
> | a list of "first chip on each mark" | a map or array of first moments by remainder |

![A clock with five marks, 0 to 4. Moment 0 sits on mark 0, moment 4 on mark 1, moments 1 and 5 on mark 3, and moments 2 and 3 on mark 4 with balances -1 and 4. A note says that the plain remainder of -1 is -1 in C++, so it misses the pair.](img/clock.svg)

The trace shows the clock for `m = 5` and the entries `3 -4 5 -3 2`. The balance after entry 2 is `-1`. In C++ the remainder `-1 % 5` is `-1`, but the track position is mark 4. The third column shows what C++ gives, and the fourth shows what we need.

{{trace: DS-05/mod.trace.md}}

### The idea in plain words

**Same remainder, multiple of** `m`. If `P[i]` and `P[j]` leave the same remainder when divided by `m`, their difference is a multiple of `m`. The difference is the sum of the stretch between them. So a stretch has a sum that is a multiple of `m` exactly when its two end moments have the same remainder.

**So the program is the same as before.** Replace each prefix sum by its remainder and look for equal values with the same map. The longest stretch uses the first moment of each remainder. The map has at most `m` keys, which might be a lot fewer than `n + 1`.

**The negative-number trap.** C++ and many other languages give a remainder with the sign of the dividend: `-7 % 3` is `-1`, not `2`. Two balances that are the same spot on the clock, such as `-1` and `4` with `m = 5`, then get different keys. The cure is one line: add `m` and take the remainder again.

> `((x % m) + m) % m`

The inner remainder is between `-(m - 1)` and `m - 1`. Adding `m` makes it non-negative, and the outer remainder brings the top case (`m` itself) back to 0.

**When the map is not needed.** If `m` is small, say up to a million, an array `first[0..m-1]` is faster than a map. If `m` is huge (up to `10^9` or more), use a map or sort the remainders.

**A guarantee.** A book with `n >= m` entries *always* has a stretch whose sum is a multiple of `m`. The prefix remainders are `n + 1` values, and only `m` marks are available. By the pigeonhole principle two of them share a mark. This is not true for `n < m`: three entries `1 1 1` with `m = 4` give sums 1, 2, 3 and no multiple of 4.

### A tiny example by hand

With `m = 5` and the entries `3 -4 5 -3 2`:

- Balances: 0, 3, -1, 4, 1, 3.
- Remainders on the clock: 0, 3, 4, 4, 1, 3.
- Moment 3 has remainder 4, as moment 2 did. The stretch is entry 3 alone: the number 5.
- Moment 5 has remainder 3, as moment 1 did. The stretch is entries 2 to 5: `-4 + 5 - 3 + 2 = 0`, a multiple of 5.

The longest stretch has length 4. If we had used C++'s plain `%`, the remainders would be 0, 3, -1, 4, 1, 3. The pair of moments 2 and 3 (remainders `-1` and `4`) would have been missed, and the answer 1 for the stretch "5" would be lost. In this array the longest stretch (4) is still found, but the program would be wrong on other inputs.

### The precise version

The one function that makes the whole topic safe:

{{code: DS-05/snippets.cpp region=mod-positive}}

The longest-stretch program with remainders:

{{code: DS-05/modlong.teach.cpp region=solve}}

The program keeps the balance as a remainder all the time. After each entry it computes `modPositive(r + a[i], m)`. The sum `r + a[i]` stays small: `r` is below `m` and `|a[i]|` is at most `10^9`, so the sum is far below the `long long` limit when `m <= 10^9`.

How often does the missing fix matter? The next program runs the same search with the plain C++ remainder and with the fixed one, on 20,000 random inputs in three ranges of values, and counts the wrong answers.

{{code: DS-05/negmod.run.md}}

With non-negative numbers the plain remainder is fine. With a single negative value allowed it was wrong in about one input in 46, and with values from -9 to 9 it was wrong in about one input in 12. The fixed version was never wrong.

### Why it works

**In one breath.** Two prefix sums at the same spot on the clock differ by whole laps, and the stretch between them is exactly that difference.

**The full argument.** Define `r(x) = ((x % m) + m) % m`, the remainder in `0..m-1`.

*Claim 1: `r(x) = r(y)` if and only if `m` divides `x - y`.* Write `x = qm + r(x)` and `y = q'm + r(y)` with both remainders in `0..m-1`. The difference is `(q - q')m + (r(x) - r(y))`. The first part is a multiple of `m`. The second is between `-(m-1)` and `m-1`, and a multiple of `m` in that range can only be 0. So `m` divides `x - y` exactly when the remainders are equal.

*Claim 2: the stretch from moment `j` to moment `i` has a sum divisible by `m` if and only if `r(P[i]) = r(P[j])`.* Its sum is `P[i] - P[j]`, so this is Claim 1 with `x = P[i]` and `y = P[j]`.

*Claim 3 (the pigeonhole guarantee): if `n >= m`, some stretch is divisible.* There are `n + 1 > m` moments and `m` possible remainders. Two moments share a remainder, and Claim 2 gives the stretch. The snippet file checks this on 2,000 random inputs.

**Check on the tiny example.** Moments 1 and 5 have balances 3 and 3. Their difference is 0, a multiple of 5. Moments 2 and 3 have balances -1 and 4. Their difference is 5, a multiple of 5, although the plain remainders `-1` and `4` look different.

### What it costs

Reading the input and forming the remainders costs `O(n)`. A `std::map` over remainders costs `O(log n)` per step. An array over `0..m-1` costs `O(1)` per step but `O(m)` memory, which is fine for `m` up to a few million and impossible for `m = 10^9`. The program in the contest file sorts the remainders instead (`O(n log n)`, no map).

### Example problem E1: the longest run of whole laps

> **Problem.** You are given `n` integers `a_1, ..., a_n` (they may be negative) and a number `m`. Print the length of the longest block of consecutive numbers whose sum is a multiple of `m`, or `0` if there is none.
>
> Limits: `1 <= n <= 2 · 10^5`, `1 <= m <= 10^9`, each number between `-10^9` and `10^9`.
>
> Sample input: `5 5` and `3 -4 5 -3 2`. Sample output: `4`.

**Plan.**
1. **Remainders.** Keep the balance as a remainder in `0..m-1`, using `modPositive`.
2. **First moments.** A map from remainder to the first moment it appeared, with remainder 0 at moment 0.
3. **Sweep.** For every moment, compare it with the first moment of the same remainder.
4. **Answer.** The best length, `0` if no remainder repeats.

{{code: DS-05/modlong.teach.cpp region=solve}}

The sample gives 4 (entries 2 to 5), as in the trace.

The program was compared with a brute-force program that adds up every stretch and tests whether the sum is divisible, using the C++ test `s % m == 0`, which is correct for any sign. The 1,000 random inputs have 1 to 12 numbers, with `m` up to 4, up to 12, or up to `10^9`, and with values between -20 and 20 or around `10^9`. The hand-made inputs include `m = 1` (every sum counts), a single number that is a multiple, a single number that is not, a row `1 2 3 4` with `m = 5` (the whole row), all-negative numbers, three numbers around `10^9` with `m = 10^9`, a row of four 5s with `m = 6`, and a mixed row of positive and negative numbers.

**Cost.** `O(n log n)` with a map and `O(n)` memory.

**Contest version.** Sort the moments by remainder, keeping the index order inside a group, and take the largest index minus the smallest in each group. It uses no map and passed the same tests.

{{code: DS-05/modlong.contest.cpp region=snippet}}

### Where the picture breaks

- **A clock repeats after** `m` **marks.** The picture hides how many entries the walk needs before a repeat is certain. It is at most `m` entries, and that guarantee (`n >= m`) is the pigeonhole argument above. Beyond it, the picture does not say where the repeat is.
- **A track has only forward and backward.** The picture suggests that an entry moves a small distance. A single entry can be thousands of laps. Only its remainder matters, and the program should not care how large it is.
- **A clock shows** `0` **to** `m - 1` **by itself.** A program's `%` does not. The sign of the remainder is the one thing a clock never shows and a computer does.
- **Chips on marks tell you which moments match, not what the stretch looks like.** To report the stretch itself you must store the moment numbers, not only the remainders.

### Mistakes and misconceptions

> [!watch] Using C++'s `%` on a negative number
> `-7 % 3` is `-1` in C++, so `-1` and `2` land in different buckets although they mean the same mark. Always write `((x % m) + m) % m`. The mistake is invisible while the numbers are non-negative, and it appears as soon as one balance is below zero.

> [!watch] Forgetting remainder 0 at moment 0
> The balance before the first entry is 0, and its remainder is 0. If you start with an empty map, a stretch that begins at entry 1 and has a sum that is a multiple of `m` is missed. For `1 2 3 4` with `m = 5`, the answer 4 is lost and the program prints 2.

> [!watch] Reducing the entries instead of the balances
> Checking `a[i] % m == 0` finds single numbers that are multiples, nothing else. The remainders to compare are those of the **prefix sums**, not the entries.

> [!watch] Making an array of size `m` when `m` is huge
> `vector<int> first(m, -1)` with `m = 10^9` needs four gigabytes. Use an array only when `m` is small, and a map or sort when it is not.

> [!watch] Mixing up first and last
> For the longest stretch keep the first moment of each remainder. If you overwrite it, the program reports the shortest stretches instead. For the shortest stretch, keep the last moment and take a minimum.

> [!watch] Letting the balance overflow
> If the entries can be as large as `10^18`, summing them gives overflow. Reduce each entry modulo `m` before adding and keep the balance below `m`. Then `r + a` stays below `2m`.

> [!watch] Assuming a stretch exists
> The pigeonhole guarantee needs `n >= m`. For a small book with a large `m`, the answer can be 0, and the program must print 0 and not a guess.

### Check yourself

**The missing prefix** Count subarrays with sum divisible by 3 in [3, −1, 1]. If you record a remainder only after reading a value, which answers disappear?

<details class="answer">
<summary>Show the reasoning</summary>

The prefix sums, including the empty prefix, are 0, 3, 2, 3. Remainder zero occurs three times. Pairing those positions gives [3], [−1, 1] and the whole array. Without the initial zero you count only the final two values −1 and 1. Seed the frequency of remainder zero with one before scanning.

</details>

**1. Predict.**
In the trace, what stretch is found at moment 3, and why?

<details class="answer">
<summary>Show answer</summary>

At moment 3 the balance is 4 and its remainder is 4. The first moment with remainder 4 was moment 2, whose balance was -1. The stretch is entry 3 alone, the number 5. Its sum 5 is a multiple of 5, and `4 - (-1) = 5` is the same fact.

</details>

**2. Find the bug.**
A program uses `bal % m` without the fix and reads the entries `3 -4 5` with `m = 5`. What does it print, and what should it print?

<details class="answer">
<summary>Show answer</summary>

The balances are 0, 3, -1, 4. The plain remainders are 0, 3, -1, 4: no two are equal, so it prints 0. The right answer is 1, because the entry 5 alone is a multiple of 5. With the fix the remainders are 0, 3, 4, 4, and moments 2 and 3 share the mark 4.

</details>

**3. When is a stretch guaranteed?**
Give an input with `n = 3` and `m = 4` that has no stretch with a sum divisible by 4. Why can this not happen with `n = 4`?

<details class="answer">
<summary>Show answer</summary>

The entries `1 1 1` have stretch sums 1, 2, 3, 2, 3 and 3: none is a multiple of 4. With `n = 4` there are five moments and only four marks, so two moments share a mark, and the stretch between them has a sum that is a multiple of 4. This is the pigeonhole principle.

</details>

**4. Memory.**
For `m = 10^9` and `n = 2 · 10^5`, why is an array of size `m` a bad idea, and what do you use?

<details class="answer">
<summary>Show answer</summary>

An array of `10^9` integers needs about 4 gigabytes. Only `n + 1` remainders ever appear, so use a `std::map` (or a hash map, or sort the remainders). The memory is then `O(n)`, regardless of `m`.

</details>

**5. Huge entries.**
The entries can be as large as `10^18` and `m` up to `10^18`. How do you keep the balance from overflowing?

<details class="answer">
<summary>Show answer</summary>

Reduce each entry first: `x = modPositive(a[i], m)`, which is in `0..m-1`. Keep the balance as a remainder `r` below `m`. Then `r + x < 2m <= 2 · 10^18`, which fits in a signed 64-bit integer (about `9.2 · 10^18`). Take the remainder again after each addition.

</details>

**6. Shortest instead of longest.**
What do you change to find the **shortest** block with a sum that is a multiple of `m`, and what does the trace give for the sample?

<details class="answer">
<summary>Show answer</summary>

Keep the **last** moment of each remainder and take the minimum of `i - last[r]` over all `i` before updating `last[r]`. In the sample, moments 2 and 3 share remainder 4, so the shortest block has length 1 (the entry 5).

</details>

### Variants and extensions

- **Other questions about equal remainders.** Anything that [[DS-05.02]] asks about equal balances can be asked about equal remainders. The one new thing is the positive remainder.
- **Divisible by** `m` **and long enough.** Keep the first moment of each remainder and compare lengths with a minimum length.
- **Equal remainders of two different moduli.** Use a pair `(r mod m1, r mod m2)` as the key.
- **Sums that leave a given remainder** `t`. Ask which earlier remainder would make the difference leave `t`, and look that one up. This is the same method with a partner value that is not equal.
- **Powers of two and bit tricks.** For `m = 2^k` the remainder is a mask: `x & (m - 1)` is already non-negative for two's complement numbers.
- **Parity.** For `m = 2` the remainders are 0 and 1, and the marks say whether the balance is even or odd. A block has an even sum when the parities at its ends agree.

### What to practise next

- **Drill 1:** write `modPositive` and test it on every `x` from -20 to 20 and every `m` from 1 to 7 against a loop that subtracts or adds `m` until the value is in range.
- **Drill 2:** write the pigeonhole checker: for random `n >= m` check that a stretch always exists.
- **Drill 3:** change E1 to the shortest block with a sum that is a multiple of `m` and a block length of at least 2.

### Quick recap

- A stretch's sum is a multiple of `m` exactly when its two end prefix sums have the same remainder.
- Keep the remainders in `0..m-1`. In C++ use `((x % m) + m) % m` because `%` keeps the sign of the dividend.
- Longest stretch: first moment of each remainder, with remainder 0 at moment 0.
- The map has at most `m` keys: use an array when `m` is small and a map or sort when it is large.
- If `n >= m`, some stretch always has a sum that is a multiple of `m` (pigeonhole).
- Reduce each entry modulo `m` when entries can be huge.
- The negative-remainder bug is silent on non-negative inputs and wrong on one input in a dozen when negative numbers appear.
