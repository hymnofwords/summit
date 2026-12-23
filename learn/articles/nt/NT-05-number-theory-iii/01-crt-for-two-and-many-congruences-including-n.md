---
id: NT-05.01
title: "CRT for two and many congruences (including non-coprime moduli)"
level: L5
hard: false
prereqs: [GR-03]
cues: ["Chinese remainder theorem", "system of congruences", "x mod a and x mod b", "non-coprime moduli", "smallest number with given remainders", "when do cycles line up", "merge congruences"]
---

> [!story] The three lighthouses
> Three lighthouses flash on their own rhythms. The first flashes at times that leave remainder 2 when divided by 3, the second remainder 3 by 5, the third remainder 2 by 7. A ship's captain wants the first moment when all three flash together.
>
> Waiting and watching works for small rhythms. With rhythms of a billion seconds, the captain needs arithmetic.

A **congruence** `x = r (mod m)` says that `x` leaves remainder `r` when divided by `m`. The **Chinese remainder theorem** says when several congruences have a common solution and how to build it.

### The picture: rhythms that meet

> [!picture] Marks on a long ruler
> Each congruence paints evenly spaced marks on a ruler. A solution is a point painted by all of them. The pattern of shared points repeats with period equal to the least common multiple.
>
> | On the ruler | In the maths |
> |---|---|
> | a set of marks every `m` steps | `x = r (mod m)` |
> | the first mark at `r` | the remainder |
> | a point with all colours | a solution |
> | repetition of that pattern | period `lcm` |
> | colours that never meet | no solution |

![Three rows of marks for the three congruences, all passing through 23.](img/crt.svg)

### The idea in plain words

**Combine two at a time.** Two congruences either contradict each other or merge into a single congruence with modulus `lcm(m, n)`. Keep merging until one is left.

**Step through candidates.** The numbers satisfying the first are `r, r+m, r+2m, ...`. Among these, find one that fits the next. Doing this by trial works for small moduli. The extended Euclidean algorithm does it at once.

### A tiny example by hand

The lighthouses: `2 mod 3`, `3 mod 5`, `2 mod 7`.

> [!pause] Before the table: predict
> After merging the first two, what is the modulus? Which numbers satisfy both?

{{trace: NT-05/crt.trace.md}}

The first condition gives `2, 5, 8, ...`. The first of these that leaves 3 modulo 5 is `8`. Now numbers `8 + 15t` satisfy both; the first that leaves 2 modulo 7 is `23`. The answer repeats every `105`.

### The precise version

To merge `x = r (mod m)` and `x = s (mod n)`:

1. Let `g = gcd(m, n)` and find `p` with `m p = g (mod n)` by extended Euclid.
2. If `(s - r)` is not divisible by `g`, stop: no solution.
3. Let `k = ((s - r) / g) p mod (n / g)`.
4. The new remainder is `r + m k` and the new modulus is `m n / g`.

{{code: NT-05/crt.teach.cpp region=solve}}

Rules to remember:

1. **The consistency test is** `g` **divides** `s - r`**.** With coprime moduli it always passes.
2. **Multiply moduli as** `m * (n / g)`**,** never `m * n / g`.
3. **Use** `__int128` for products near `10^18`.
4. **Normalise** the result into `[0, lcm)`.

### Why it works

**In one breath.** Writing `x = r + m k` turns the second congruence into a linear congruence for `k`, which extended Euclid solves.

**Proof.** `x = r + m k` satisfies the first condition for every integer `k`. The second requires `m k = s - r (mod n)`. A linear congruence `a k = b (mod n)` has a solution exactly when `gcd(a, n)` divides `b`, here `g` divides `s - r`. Dividing by `g` gives `(m/g) k = (s-r)/g (mod n/g)`, where `m/g` and `n/g` are coprime, so `m/g` has an inverse. Since `m p + n q = g`, dividing by `g` shows `(m/g) p = 1 (mod n/g)`, so `p` is that inverse. Then `k = (s-r)/g * p` modulo `n/g`, and `k` is unique modulo `n/g`. Hence `x` is unique modulo `m n / g = lcm(m, n)`.

**Check on the tiny example.** Merge `8 mod 15` with `2 mod 7`: `g = 1`, `15 p = 1 (mod 7)` gives `p = 1`, `k = (2 - 8) mod 7 = 1`, so `x = 8 + 15 = 23`. ✓

### What it costs

Each merge is one extended Euclid, `O(log(min(m, n)))`. For `k` congruences, `O(k log M)`. The limit is the size of the final modulus: if the lcm exceeds about `9 * 10^18`, 64-bit integers cannot hold it.

| approach | cost | range |
|:---|:---|:---|
| try every number | `O(lcm)` | tiny moduli |
| step by the current modulus | `O(sum of moduli)` | moderate |
| extended Euclid merge | `O(k log M)` | up to `10^18` |

The middle row is often the simplest correct code: with moduli up to `10^4` it needs no inverses at all.

### Example problem E1: the lighthouses

> **Problem.** Given `k` congruences, print the smallest non-negative solution and the period, or `-1`.
>
> Limits: `1 ≤ k ≤ 10`, the lcm of the moduli at most `10^18`.
>
> Example: `1 mod 4` and `3 mod 6` give `9 12`; `1 mod 4` and `2 mod 6` give `-1`.

**Plan.** Start with `0 mod 1`, which every number satisfies, and merge each condition in turn.

**Testing.** The program was compared with a search over every number up to the lcm, including contradictory pairs.

**Contest version.**

{{code: NT-05/crt.contest.cpp region=snippet}}

**Start value.** `0 mod 1` is the neutral element, so the first merge needs no special case.

### Contradictions, spotted early

With `x = 1 (mod 4)` and `x = 2 (mod 6)`: the first says `x` is odd, the second says it is even. The gcd is 2 and `2 - 1 = 1` is not divisible by 2. The test catches it.

A useful habit is to check all pairs when debugging: a system is solvable exactly when every **pair** is compatible. That follows from applying the theorem prime by prime: conflicts always come from two conditions disagreeing on a prime power.

### Worked example: a calendar problem

A machine needs service every 6 days, last done on day 4; another every 10 days, last done on day 8. When do the two services first fall on the same day after that? The conditions are `x = 4 (mod 6)` and `x = 8 (mod 10)`. `g = 2` and `8 - 4 = 4` is divisible by 2. Stepping: `4, 10, 16, 22, 28`; `28 mod 10 = 8`. So day 28, repeating every 30 days.

Because the question asks for the first day **after** day 8, check that 28 satisfies it. It does.

### Splitting a modulus

Run the theorem backwards. Arithmetic modulo `105` is the same as keeping three separate remainders modulo `3`, `5` and `7`. Addition and multiplication work separately on each, and the result can be recombined. That is how a problem with a composite modulus such as `999999 = 27 x 7 x 11 x 13 x 37` is solved prime power by prime power, as in Lucas-style binomials in [[NT-05.02]].

For example, `4 * 26 mod 105`: separately, `(1, 4, 4) * (2, 1, 5) = (2, 4, 6)`, and the number with these remainders is `104`. Directly, `104 mod 105`. ✓

### Worked example: moduli that share a factor

Merge `x = 3 (mod 8)` with `x = 7 (mod 12)`. The moduli share the factor `g = 4`.

- **Test:** the remainders differ by `7 - 3 = 4`, and 4 is divisible by 4. So there is a solution.
- Write `x = 3 + 8k`. Then `8k = 4 (mod 12)`.
- Divide everything by 4, the modulus too: `2k = 1 (mod 3)`. So `k = 2`.
- `x = 3 + 16 = 19`, and the new modulus is the lcm, `24`.

Check: `19 = 2·8 + 3` ✓ and `19 = 12 + 7` ✓. If the second condition had been `x = 6 (mod 12)`, the difference would be 3. An odd number cannot be even at the same time, so there is no solution.

### Worked example: counting the solutions of an equation

How many `x` from 0 to 104 satisfy `x² = 1 (mod 105)`? Split `105 = 3 · 5 · 7`. Modulo each prime there are exactly two solutions, 1 and -1. Every combination of signs gives one `x` modulo 105. So there are `2 · 2 · 2 = 8` solutions.

Build one of them: `+1` modulo 3 and 5, `-1` modulo 7. The first two give `x = 1 (mod 15)`: candidates `1, 16, 31, 46, 61, 76`. The remainder 6 modulo 7 has 76. And `76² = 5776 = 55 · 105 + 1`. ✓

This is the theorem's second gift. It not only finds numbers, it lets you **count** modulo each prime power and multiply.

### Where the picture breaks

> [!picture] Where the marks stop lining up
> The ruler assumes exact rhythms.
>
> | The picture says | What to remember |
> |---|---|
> | marks are evenly spaced | conditions such as `x mod m in a set` need separate merges per choice |
> | a shared point exists | only when every pair agrees on shared factors |
> | the period is the lcm | not the product, unless the moduli are coprime |
> | numbers stay small | the lcm can overflow quickly |

### Mistakes and misconceptions

> [!watch] Using the product as the new modulus
> `x = 1 mod 4` and `x = 1 mod 6` are solved by 1, 13, 25, … With the modulus 24 you miss 13, and "how many solutions up to 100?" is wrong. The period is the least common multiple, 12.

> [!watch] Skipping the gcd test
> `x = 1 mod 4` says odd, `x = 2 mod 6` says even: no solution. The formula still returns a number that fits only one condition. Test `(s - r) % g == 0` and report the contradiction. Or check the final number against all conditions.

> [!watch] Overflow in `m · k`
> With merged moduli near 10^12 and `k` up to 10^12, the product has 24 digits. Reduce `k` modulo `n / g` first, which makes the result smaller than the lcm, and compute the product in `__int128`.

> [!watch] Negative remainders
> From `r = 5` to `s = 2` the difference is -3. In C++ `k` and the result may stay negative, and `-7 mod 15` is printed instead of 8. Finish each merge with `x = (x % l + l) % l`.

> [!watch] A remainder that is not below its modulus
> Some inputs say "7 modulo 5". As a condition that is the same as 2. But a loop that looks for `x % 5 == 7` never ends, and the difference `s - r` becomes needlessly large. Reduce while reading: `s %= n`.

> [!watch] Inverting `m` modulo `n` directly
> For 4 and 6 there is no inverse: `4 · k mod 6` is only 0, 2 or 4. Divide everything by the gcd 2 first. Then 2 has the inverse 2 modulo 3, since `2 · 2 = 4 = 1`.

> [!watch] Printing 0 when a positive number is wanted
> "Remainder 0 by 3 and by 5" gives `x = 0`. If the statement asks for the smallest **positive** number of soldiers, the answer is 15. Read the allowed range, and add the period if the result is too small.

### Check yourself

**1. Predict.** Solve `x = 1 (mod 2)`, `x = 2 (mod 3)`.

<details class="answer">
<summary>Step through</summary>

`x = 5 (mod 6)`. The odd numbers are 1, 3, 5, and only 5 has the remainder 2 modulo 3. The moduli have no common divisor, so there is one solution modulo 6.

</details>

**2. True or false.** `x = 0 (mod 4)` and `x = 2 (mod 6)` are solvable.

<details class="answer">
<summary>Shared factor 2</summary>

True: `gcd = 2` divides `2`. The answer is `8 (mod 12)`.

</details>

**3. Find the bug.** `m = m * n / g;`

<details class="answer">
<summary>Overflow</summary>

`m * n` may overflow before the division. Divide first: `m = m / g * n`. The division leaves no remainder.

</details>

**4. What changes if...** you want the smallest solution at least `L`?

<details class="answer">
<summary>Shift</summary>

Add multiples of the lcm: `x + ceil((L - x) / lcm) * lcm`.

</details>

**5. Compute by hand.** Smallest number with remainder 1 by 3, 4 and 5.

<details class="answer">
<summary>Equal remainders</summary>

`1`; the next is `61`.

</details>

**6. Explain it back.** Why does `0 mod 1` start the merge?

<details class="answer">
<summary>Neutral</summary>

Every integer satisfies it.

</details>

### Worked example: extended Euclid by hand

To merge `8 mod 15` with `2 mod 7` we needed `p` with `15 p = 1 (mod 7)`. Run Euclid on `(15, 7)`: `15 = 2 * 7 + 1`, then `7 = 7 * 1 + 0`. The gcd is `1`, and the first line already says `1 = 15 - 2 * 7`. So `p = 1`.

A longer case: find the inverse of `35` modulo `12`. `35 = 2 * 12 + 11`, `12 = 1 * 11 + 1`. Work backwards: `1 = 12 - 11 = 12 - (35 - 2 * 12) = 3 * 12 - 35`. So `35 * (-1) = 1 (mod 12)`, and `p = 11`. Check: `35 * 11 = 385 = 32 * 12 + 1`. ✓

The code does the same substitution on the way back up the recursion, which is why it returns two coefficients.

### Testing a merged answer

After merging, test the result against every original condition. It is three lines and catches sign errors at once. Also test that the final modulus equals the lcm of all moduli computed independently.

When the lcm may exceed 64 bits, check before multiplying: if `m > LIMIT / (n / g)`, report "too large" in whatever way the problem wants. Many problems promise the answer is at most some bound `B`. In that case stop merging once `m > B` and only test the remaining conditions against the single candidate `r`.

### Which method to choose

For two or three congruences with moduli below `10^5`, stepping is safest: loop `x = r, r + m, r + 2m, ...` until it fits. The loop runs at most `n` times. Use the extended Euclid merge when moduli are large or many.

### Change one thing

The conditions are `a_i x = b_i (mod m_i)`. Predict the extra step. Solve each for `x` first: divide by `gcd(a_i, m_i)`, which must divide `b_i`, then multiply by the inverse. Then merge as before.

### Variants and extensions

- **Garner's algorithm** builds a huge number digit by digit.
- **Big moduli** with `__int128` or custom big integers.
- **Cycle meeting problems** that combine phases.
- **Counting solutions** in a range using the period.

### What to practise next

- Solve three small systems by stepping.
- Write extended Euclid from memory.
- Continue with Lucas' theorem.

### Quick recap

- Merge two at a time into the lcm.
- Solvable iff `g` divides the difference.
- `x = r + m k`, solve for `k`.
- Watch for overflow.

