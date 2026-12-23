---
id: NT-04.08
title: "Exponent towers with Euler's theorem"
level: L4
hard: false
prereqs: [NT-04.05]
cues: ["power tower", "a to the b to the c mod m", "huge exponent", "reduce exponent modulo phi", "Euler's theorem", "non-coprime base and modulus", "periodic powers", "tail then cycle"]
---

> [!story] The tower of lamps
> Compute `2^100 mod 12`. A rule says you may reduce the exponent modulo `phi(12) = 4`, and `100 mod 4 = 0`, so the answer would be `2^0 = 1`. But `2^100` is divisible by `4`, and `1` is not. The real answer is `4`.
>
> The rule fails because `2` and `12` share a factor. This section keeps the rule and adds one condition that makes it safe for every base, then applies it to towers of any height.

**Euler's theorem** says `a^phi(m) = 1 (mod m)` when `gcd(a, m) = 1`. So for coprime bases you can reduce exponents modulo `phi(m)`. A tower `a1^(a2^(a3^...))` has an exponent far too large to write down, but only its value modulo `phi(m)` and its size matter.

### The picture: a clock with a winding-up stretch

> [!picture] A hand that settles into a loop
> Watching `a^e mod m` as `e` grows, the values first wander (the tail) and then repeat forever (the loop). Before you use the loop length, you must be past the tail.
>
> | On the clock | In the program |
> |---|---|
> | the hand's position | `a^e mod m` |
> | the winding-up stretch | `e` smaller than the largest prime multiplicity in `m` |
> | the repeating loop | period dividing `phi(m)` |
> | large `e` | reduce to `e mod phi(m) + phi(m)` |
> | small `e` | keep it exact |

![The values 2 to the e mod 12 for e from 0 to 8: 1, 2, then 4, 8 repeating. The first two are a tail, and the loop has length 2.](img/tail.svg)

### The idea in plain words

**For large exponents, the sequence repeats with period dividing** `phi(m)`**.** So replace a huge `e` with `e mod phi(m)`, plus one extra `phi(m)` so that the new exponent is still past the tail. When `e` is small, leave it alone.

**For a tower, work from the top down.** To find the tower modulo `m`, find the exponent modulo `phi(m)`, which needs the tower above modulo `phi(phi(m))`, and so on. The modulus falls quickly to `1`, where the answer is immediate.

### A tiny example by hand

Powers of `2` modulo `12`.

> [!pause] Before the table: predict
> From which exponent does the sequence repeat? What is the loop length?

{{trace: NT-04/tower.trace.md}}

After `e = 1` the values repeat `4, 8, 4, 8`. The loop has length `2`, which divides `phi(12) = 4`. The tail is `1, 2`. For `e = 100`, `100` is past the tail, so `2^100 = 2^(100 mod 4 + 4) = 2^4 = 16 = 4 (mod 12)`.

### The precise version

**Theorem.** For every `a >= 1`, every `m >= 1` and every `e >= log2(m)`:
`a^e = a^(e mod phi(m) + phi(m)) (mod m)`.

**Capped values.** Define `cap(v, m) = v` if `v < m`, and `v % m + m` otherwise. A capped value remembers both the residue and "I was at least `m`". The key property is `cap(x*y, m) = cap(cap(x, m) * cap(y, m), m)` for positive integers.

**Tower.** `T(i, m)` returns `cap` of the tower starting at `a_i`:
1. If `m = 1`, return `1`.
2. If `i` is the top level, return `cap(a_i, m)`.
3. Otherwise `e = T(i+1, phi(m))`, and return `cap` of `a_i^e` computed with capped multiplication.

{{code: NT-04/tower.teach.cpp region=solve}}

Rules to remember:

1. `cap` **adds** `m` **once,** never zero times, when the value is large.
2. **The base and every value must be at least** `1`**.** A `0` in a tower needs its own rule.
3. **The answer is** `T(0, m) % m`**.**
4. **Products of two capped values are below** `4m^2`**,** so `m` up to `10^9` is safe in `long long`.

### Why it works

**In one breath.** Modulo each prime power of `m`, either the base is coprime and Euler applies, or it is divisible by `p` and a large power is zero.

**Proof of the theorem.** Write `m` as a product of prime powers `p^k`. It is enough to prove it modulo each. If `p` does not divide `a`, then `a^phi(p^k) = 1`, and `phi(p^k)` divides `phi(m)`, so exponents may change by multiples of `phi(m)`. If `p` divides `a`, then both sides are `0 (mod p^k)` as soon as both exponents are at least `k`. Now `e >= log2(m) >= k`, and `phi(m) >= phi(p^k) = p^(k-1)(p-1) >= k` for every prime power. So both exponents `e` and `e mod phi(m) + phi(m)` are at least `k`.

**Why the cap is enough.** Let `E` be the true exponent. If `E < phi(m)`, the cap passes `E` on exactly, so nothing changes. If `E >= phi(m)`, the cap passes on `E % phi(m) + phi(m)`. The argument above only used `E >= k` for each prime power `p^k` of `m`. That holds here, because `E >= phi(m) >= phi(p^k) >= k`. So both exponents are past every tail, and they agree modulo `phi(m)`.

**Check on the tiny example.** `100 >= phi(12) = 4`, so the exponent used is `4`, and `2^4 = 16 = 4 (mod 12)`. ✓

### What it costs

Each level replaces `m` by `phi(m)`. Two steps at least halve `m`, so there are at most about `2 log2(m)` levels. Each level costs `O(sqrt(m))` for `phi` and `O(log m)` multiplications. For `m = 10^9` that is around `10^6` steps.

### Example problem E1: the tower of lamps

> **Problem.** Given `k` numbers `a1..ak` and `m`, compute `a1^(a2^(...^ak)) mod m`.
>
> Limits: `1 ≤ k ≤ 100`, `1 ≤ a_i ≤ 10^9`, `1 ≤ m ≤ 10^9`.
>
> Example: `k = 3`, `m = 1000`, numbers `7 7 7` gives `343`. And `k = 2`, `m = 64`, numbers `2 3` gives `8`.

**Plan.** Recurse from the bottom of the tower, carrying the capped value. Levels past the point where the modulus reaches `1` never matter.

**Testing.** The program was compared with a brute force that builds the exponent exactly and multiplies it out, on towers of height at most four with small values. Cases where the exponent stays below the modulus exercise the exact branch.

**Contest version** is the same function as the teaching one, since it is short.

{{code: NT-04/tower.contest.cpp region=snippet}}

Test the function on small towers whose true value fits into 64 bits, for all moduli from 1 to 200. Mistakes with the cap show up there at once.

### Where the picture breaks

> [!picture] Where the clock stops helping
> The clock assumes values only multiply.
>
> | The picture says | What to remember |
> |---|---|
> | the hand repeats after the tail | only for powers; factorials modulo `m` become zero, a different pattern |
> | one modulus per tower | the modulus changes at every level, so memoise `phi` if queries repeat |
> | bases are positive | a base `0` needs the convention `0^0`, which depends on the problem |
> | exponents are integers | towers with addition between levels need a separate cap |

### Mistakes and misconceptions

> [!watch] Reducing modulo phi with no extra phi
> `2^100 mod 12` becomes `2^0 = 1` instead of `4`. Add `phi(m)` when the exponent is large.

> [!watch] Always adding phi
> For `2^1 mod 12` with exponent `1 < phi`, adding `4` gives `2^5 = 32 = 8` instead of `2`. Add only when the true value is at least `phi`.

> [!watch] Reducing the exponent modulo m
> Powers do not repeat with period `m`. For `3^9 mod 7`, reducing `9` modulo `7` gives `3^2 = 2`. The right value is `3^(9 mod 6) = 3^3 = 27`, which is `6`.

> [!watch] Using Fermat for a modulus that is not prime
> For `m = 12` somebody reduces the exponent modulo 11. `5^11` would then be `5^0 = 1`, but `5^11 = 5 (mod 12)`. The right number is `phi(12) = 4`, not `m - 1`. Only for primes are the two equal.

> [!watch] Testing the size after the reduction
> For `2^8 mod 12` you write `e = 8 % 4`, which is 0, and then `if (e >= 4) e += 4`. The test sees the 0 and does nothing, so `2^0 = 1` comes out instead of 4. Compare the **original** exponent with `phi(m)` first, and reduce afterwards.

> [!watch] Overflow with m near 10^18
> Capped values are up to `2m`, and their product overflows 64 bits. Use `__int128`.

> [!watch] Evaluating the tower from the bottom
> `2^3^2` means `2^(3^2) = 512`. From left to right you get `(2^3)^2 = 64`. The first step of a wrong solution looks harmless, since both are powers of 2. Begin with the topmost number, and go down.

### Check yourself

**1. Predict.** `3^(3^3) mod 100`.

<details class="answer">
<summary>phi(100) = 40 and 27 < 40</summary>

The exponent `27` stays exact, and `3^27 mod 100 = 87`.

</details>

**2. True or false.** If `gcd(a, m) = 1`, then `a^e = a^(e mod phi(m)) (mod m)` for every `e >= 0`.

<details class="answer">
<summary>Is there a tail?</summary>

True. Coprime bases have no tail, so no extra `phi` is needed.

</details>

**3. Find the bug.** `cap(v, m) = v % m + m` for all `v`.

<details class="answer">
<summary>What happens to small values?</summary>

A small exponent like `1` becomes `1 + m`, which changes the answer when the tail has not finished. `v < m` must stay exact.

</details>

**4. What changes if...** the modulus is prime `p` and the tower has two levels, `a^(b^c) mod p`?

<details class="answer">
<summary>Reduce the exponent modulo p - 1</summary>

If `p` does not divide `a`, compute `e = b^c mod (p-1)` and then `a^e mod p`. If `p` divides `a`, the answer is `0` whenever `b^c >= 1`.

</details>

**5. Compute by hand.** `7^(7^7) mod 1000`, given `phi(1000) = 400`.

<details class="answer">
<summary>7^7 = 823543</summary>

`823543 mod 400 = 343`, and `823543 >= 400`, so the exponent is `743`. `7^743 mod 1000 = 343`.

</details>

**6. Explain it back.** Why does the modulus chain `m, phi(m), phi(phi(m)), ...` end quickly?

<details class="answer">
<summary>What happens to even numbers?</summary>

`phi(m)` is even for `m >= 3`, and for even `m`, `phi(m) <= m/2`. So two steps at least halve the modulus.

</details>

### Worked example: a three-level tower by hand

Compute `3^(4^5) mod 100`. The top is `4^5 = 1024`. The exponent of `3` is `1024`, and `phi(100) = 40`. Since `1024 >= 40`, use `1024 mod 40 + 40 = 24 + 40 = 64`. Now `3^64 mod 100`: repeated squaring gives `3^2 = 9`, `3^4 = 81`, `3^8 = 61`, `3^16 = 21`, `3^32 = 41`, `3^64 = 81`. The answer is `81`.

The recursion does the same thing with the cap. The call for the exponent works modulo `40`, and returns `cap(1024, 40) = 24 + 40 = 64`. The level below raises `3` to it, capped modulo `100`.

### Why the recursion is short

For `m = 10^9` the chain `m, phi(m), phi(phi(m)), ...` reaches `1` after about thirty steps. So a tower of a million numbers costs the same as a tower of thirty: the levels above the point where the modulus is `1` are never touched.

Computing `phi` by trial division at each level costs `sqrt` of the current modulus, about `31623` steps at the first level and far less after. If many towers share the same `m`, compute the chain once and keep it in a vector.

### A trap with bases of one

If some `a_i = 1`, everything from there up is irrelevant, since `1^anything = 1`. The code handles it naturally, because `cappedPower(1, e, m)` returns `cap(1, m)`. The level below then receives the exponent `cap(1, m)`, which is `1`.

### Change one thing

Make the tower's top level `a_k = 1`. Predict the effect on the whole tower. Every level below sees an exponent `1` above it, so only the next levels change: `a_(k-1)^1 = a_(k-1)`. The code handles this with no special case, since `cap(1, m) = 1`.

### Variants and extensions

- **Tower of one repeated number.** The same recursion with `a_i = a`, stopping when the modulus is `1`.
- **Carmichael's function** is the smallest universal exponent, often smaller than `phi`, with the same tail caveat.
- **Factorial exponents.** `a^(n!) mod m` uses the cap on `n!`.
- **Discrete logarithm** runs the clock backwards and is a different method.

### What to practise next

- Trace `3^(4^5) mod 1000` by hand.
- Compare with a brute force on towers of height three.
- Finish with the practice pack.

### Quick recap

- Large exponents may be replaced by `e mod phi(m) + phi(m)`.
- Small exponents stay exact.
- `cap(v, m)` records both.
- Towers recurse with `phi(m)` and end at `m = 1`.
