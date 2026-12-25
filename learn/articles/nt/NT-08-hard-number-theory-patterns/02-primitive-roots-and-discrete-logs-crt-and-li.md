---
id: NT-08.02
title: "Primitive roots, discrete logarithms and linear congruences"
level: L8
hard: false
prereqs: [NT-08.01]
cues: ["discrete logarithm", "baby-step giant-step", "extended BSGS", "Chinese remainder theorem", "linear congruence", "multiplicative order"]
---

> [!story] The combination dial
> A safe has a dial that multiplies its current number by a fixed factor at each click and keeps only the remainder. A technician sees the final number and must find how many clicks were made.
>
> Turning click by click could take a billion turns. The technician writes down the results of the first few thousand clicks, then jumps a few thousand clicks at a time until landing on a number in the notebook.

The **discrete logarithm** asks for the smallest `x` with `a^x = b mod m`. **Baby-step giant-step** finds it in about `sqrt(m)` work, and the **Chinese remainder theorem** glues answers from different moduli.

### The picture: two short walks

> [!picture] Small steps meet big steps
> Two tables of size root m replace a walk of length m.
>
> | At the safe | In the program |
> |---|---|
> | one click | multiply by a |
> | the notebook | baby steps in a hash map |
> | a long jump | giant step a to the n |
> | a matching number | the collision |
> | clicks counted | n times p minus q |

![Time and memory both about the square root.](img/dlog.svg)

### The idea in plain words

You look for the exponent `x` with `a^x = b`. Trying every `x` up to `m` takes too long. So split `x` into big steps and one small step, with about `√m` of each kind. First write down where all the small steps lead. Then take big steps until you land on a value you have written down. That is about `2√m` tries instead of `m`.

Write `x = n·p - q` with `0 ≤ q ≤ n`. Then `a^(np) = b·a^q`. Store all right sides, then try `p = 1, 2, ...` on the left.

### A tiny example by hand

`2^x = 3 mod 5` with block size 3.

> [!pause] Before the table: predict
> Which x appears?

> [!pause] Predict first
> Why keep the largest q for a repeated value?

<details class="answer">
<summary>Then check</summary>

Because `x = n·p - q`: for the same giant step `p`, a larger `q` gives the smaller exponent.

</details>

{{trace: NT-08/dlog.trace.md}}

Baby values `3, 1, 2, 4`; the first giant value `2^3 = 3` matches `q = 0`, so `x = 3`.

### The precise version

If `gcd(a, m) = 1` the powers of `a` are reversible and the method is exact. Otherwise repeatedly divide the equation by `g = gcd(a, m)`: `b` must be divisible by `g`, the modulus shrinks, and one step of `x` is used up, leaving `k·a^y = b'`.

{{code: NT-08/dlog.teach.cpp region=solve}}

Rules to remember:

1. **Check small exponents** while peeling.
2. **Fail if g does not divide b.**
3. **Store the last q.**
4. **Remember the peeled count.**

### Why it works

**In one breath.** Every exponent is a big step minus a small step, so two short lists cover a long range.

**In more detail.** Each `x` in `1..n^2` can be written uniquely as `n·p - q` with `1 ≤ p ≤ n` and `0 ≤ q < n`. Since `a` is invertible modulo the reduced modulus, `a^(np-q) = c` holds exactly when `a^(np) = c·a^q`. The period of the powers is at most `m`, so if any solution exists one lies in that range, and scanning `p` upwards with the largest stored `q` returns the smallest. While peeling, each step divides the whole congruence, including the modulus, by the same `g`, which preserves the set of solutions of the remaining exponent.

**Check on the tiny example.** `2^3 = 8 = 3 mod 5`, and `2^1, 2^2` give 2 and 4, so 3 is smallest. ✓

### What it costs

`O(sqrt(m))` expected time and memory.

| m | table size |
|:---|:---|
| 10^9 | 31,623 |
| 10^12 | 10^6, products need 128 bits |

### Example problem E1: how many clicks

> **Problem.** Print the smallest `x ≥ 0` with `a^x = b mod m`, or -1.
>
> Limits: `m ≤ 120` in the tests, `10^9` in problems.
>
> Example: `m = 1` gives 0.

**Plan.** Peel common factors, then baby and giant steps.

**Testing.** Compared with trying every exponent.

**Contest version.**

{{code: NT-08/dlog.contest.cpp region=snippet}}

### Combining congruences

Given `x = r1 mod m1` and `x = r2 mod m2`, write `x = r1 + m1·t`. Then `m1·t = r2 - r1 mod m2`. This is a linear congruence `A·t = B mod M`: it has a solution only when `g = gcd(A, M)` divides `B`, and then `t = (B/g)·inverse(A/g) mod M/g`. The new modulus is `m1·M/g`, the lcm. Repeating this folds any number of equations into one. The moduli need not be coprime; the divisibility test catches contradictions.

### A worked example

`x = 2 mod 4` and `x = 4 mod 6`. Put `x = 2 + 4t`: `4t = 2 mod 6`. Here `g = 2`, which divides 2, so `2t = 1 mod 3`, giving `t = 2`. Then `x = 10` and the combined modulus is 12. Had the second equation been `x = 3 mod 6`, the difference 1 would not be divisible by 2, and there is no solution: one number cannot be both even and odd.

### Order of an element

The smallest `k > 0` with `a^k = 1` divides `phi(m)` when `a` is coprime to `m`. Factor `phi(m)`, then for each prime `q` keep dividing `k` by `q` while `a^(k/q)` is still 1. This costs far less than a discrete logarithm and tells how all solutions look: if `x0` is the smallest, the others are `x0 + k, x0 + 2k` and so on.

### Using a primitive root

Modulo a prime `p` pick a primitive root `g`. One logarithm turns `a = g^s` and `b = g^t`, and `a^x = b` becomes the linear congruence `s·x = t mod p - 1`. The same trick solves `x^k = a`: with `x = g^y`, `k·y = s mod p - 1`. So multiplicative equations become linear ones, and the whole theory of linear congruences applies, including the number of solutions `gcd(k, p - 1)`.

### Many queries with one base

If `a` and `m` stay fixed and there are `Q` targets, build a bigger baby table of size about `sqrt(mQ)` and take `sqrt(m/Q)` giant steps per query. The total is `2·sqrt(mQ)` instead of `2Q·sqrt(m)`.

### Large prime power orders

When `p - 1` has only small prime factors, the logarithm can be found one factor at a time and the pieces joined by the remainder theorem (Pohlig-Hellman). Contest tasks sometimes choose such a prime on purpose. The same fact is why cryptography insists on a large prime factor.

### Details that decide correctness

Check `x = 0` first, since `b = 1` or `m = 1` makes it the answer. Reduce `a` and `b` modulo `m` at the start, including negative inputs. Reserve the hash map to avoid rehashing, and for adversarial inputs use a custom hash or sort a vector of pairs and binary search. With `m` near `10^18` every product needs 128 bits and the table alone is a billion entries, so the method stops being practical near `10^14`.

### Where the picture breaks

> [!picture] Where the dial differs
> A dial has no remainder theorem.
>
> | The picture says | What to remember |
> |---|---|
> | clicks are reversible | only when a and m are coprime |
> | one dial | several moduli must agree |
> | notebook is free | memory is the square root |
> | always opens | some targets are unreachable |

### Mistakes and misconceptions

> [!watch] Using the plain method when `a` and `m` share a factor
> For `2^x = 4 mod 12` the answer is `x = 2`. The plain method cancels powers of 2, which has no inverse modulo 12, and may report nothing or a wrong `x`. First peel off steps until `gcd(a, m) = 1`, then start the search.

> [!watch] Keeping the first baby step for a value
> The solution is `x = n·p - q`, so a **larger** `q` gives a smaller `x`. If a value occurs for `q = 0` and `q = 4`, storing the first one returns an exponent that is 4 too large. Overwrite the entry each time.

> [!watch] Forgetting the peeled steps at the end
> Suppose that you divide out the common factor twice and then find `x = 5` in the smaller problem. The original equation has the answer 7. Add the number of peeled steps, and before peeling test the small exponents one by one.

> [!watch] Multiplying two large remainders in 64 bits
> For `m` near 10^18 a product reaches 10^36. The result wraps around, and the table contains values that are not powers of `a`. Use `(__int128) x * y % m`. Up to `m` about 3·10^9, `long long` is enough.

> [!watch] Assuming that the moduli are coprime
> `x = 1 mod 4` and `x = 2 mod 6` contradict each other: the first says odd, the second even. A formula for coprime moduli still returns a number. Test whether the difference of the remainders is divisible by the gcd, here 1 by 2.

> [!watch] Dividing a negative remainder
> For `(s - r) = -4` with `n = 7`, C++ gives `-4 % 7 = -4`. As an index or a count of steps that is useless. Bring it into the range 0 to 6 first, `(-4 % 7 + 7) % 7 = 3`.

> [!watch] Modulus 1
> Modulo 1 all numbers are 0, so `a^x = b` holds for every `x`, and the smallest answer is 0. Code that starts with "current = 1" compares 1 with 0 and says "no solution". Reduce the start value too: `1 % m`.

### Check yourself

**1. Predict.** Smallest x with 2^x = 1 mod 7.

<details class="answer">
<summary>Powers</summary>

0, since `2^0 = 1`. The next one is 3, because `2^3 = 8 = 7 + 1`. Read whether the statement wants a positive exponent.

</details>

**2. True or false.** 2^x = 3 mod 8 has a solution.

<details class="answer">
<summary>Powers of two</summary>

False. The powers of 2 modulo 8 are 1, 2, 4, 0, 0, … and never 3. All after the first one are even.

</details>

**3. Find the bug.** baby[cur] is set only if absent.

<details class="answer">
<summary>Smallest x</summary>

Overwrite so the largest q stays.

</details>

**4. What changes if....** moduli are pairwise coprime?

<details class="answer">
<summary>No test</summary>

Then a solution always exists, and exactly one modulo the product. No gcd test is needed.

</details>

**5. Compute by hand.** x = 1 mod 3 and 2 mod 5.

<details class="answer">
<summary>Step by 3 or 5</summary>

7. The numbers with the remainder 2 modulo 5 are 2, 7, 12, and 7 is the first with the remainder 1 modulo 3. The next one is 22.

</details>

**6. Explain it back.** Why square root?

<details class="answer">
<summary>Balance</summary>

The work is table size plus number of jumps, `n + m/n`. The sum is smallest when both are equal, at `n = √m`.

</details>

**7. Cost.** m = 10^9?

<details class="answer">
<summary>Root</summary>

About 63,000: some 31,623 small steps and as many large ones, because `√(10^9) ≈ 31,623`.

</details>

### The remainder theorem in code

The loop below keeps one combined congruence and merges the next equation into it. The extended Euclidean part finds the inverse of the current modulus, and the final multiplication uses 128 bits because two numbers near the modulus are multiplied.

{{code: NT-08/crt.teach.cpp region=solve}}

It returns `-1 -1` on a contradiction. The combined modulus is the lcm of all moduli, so the caller must make sure it fits in 64 bits; when it cannot, the statement usually asks for the answer modulo something and requires pairwise coprime moduli, which allows Garner style rebuilding instead.

### A full trace of the peeling step

Solve `6^x = 4 mod 10`. The base and modulus share 2. Since `b = 4` is divisible by 2, divide: the modulus becomes 5, the target becomes 2, one step of `x` is used, and the multiplier becomes `k = 6/2 = 3`. Now `gcd(6, 5) = 1`, so the loop stops with the equation `3 · 6^y = 2 mod 5` where `x = y + 1`. Because `6 = 1 mod 5`, the left side is always 3, never 2, so there is no solution. Direct checking agrees: powers of 6 modulo 10 are 1, 6, 6, 6 and 4 never appears.

Change the target to 6 and the same steps give `3 = 3`, found at `y = 0`, so `x = 1`. The test `b == k` inside the loop catches exactly the answers that are too small to survive the peeling.

### Why the number of peels is small

Each division removes at least a factor of 2 from the modulus, so there are at most about 60 rounds for 64-bit inputs, and about 30 for typical ones. After them the base is a unit and the classic method applies unchanged.

### Choosing the block size

The table costs `n` insertions and the search costs up to `m/n` lookups. Their sum is smallest at `n = sqrt(m)`. Hash insertions are several times slower than a multiplication, so in practice a slightly smaller table and more giant steps runs a little faster; the difference rarely matters below `10^10`. What does matter is computing the giant step factor once and then multiplying by it, instead of calling a power function inside the loop, which would add a logarithm to every step.

### When there is no answer

A return value of `-1` is a real result, not an error. It appears when a divisibility test fails during peeling, or when the whole giant loop finishes without a hit. Test both paths: `2^x = 3 mod 8` fails in the first way, and `2^x = 3 mod 7` in the second, since the powers of 2 modulo 7 are only 1, 2 and 4.

### Practising by hand

Take `3^x = 13 mod 17`. With block size 5 the baby values are `13·3^q` for `q` from 0 to 5, namely 13, 5, 15, 11, 16, 14. The giant factor is `3^5 = 5 mod 17`, and the giant values are 5, 8, 6, 13, 14. The first giant value is 5, which sits in the baby list at `q = 1`, so `x = 5·1 - 1 = 4`. Indeed `3^4 = 81 = 13 mod 17`. Doing this once on paper makes the role of the two indices plain: `p` counts whole blocks and `q` walks back from the end of the last block.

### Linking to other tools

A logarithm answers when a sequence `x(k+1) = a·x(k) mod m` first reaches a value. With an added constant, `x(k+1) = a·x(k) + c`, shift by the fixed point to get a pure multiplication again, provided `a - 1` is invertible. Recognising that shift turns many generator puzzles into this exact routine.

### Change one thing

Find all `x` below `10^18`. Predict. Find the smallest, then add multiples of the order.

### Variants and extensions

- **`k`-th roots.** Write `x = gʸ`. Then `k·y ≡ log a` modulo `p − 1`, a linear equation ([[NT-04.02]]).
- **Pohlig–Hellman.** If `p − 1` has only small prime factors, find the logarithm modulo each prime power and join the parts. The cost follows the largest prime.
- **Many queries.** Build the baby-step table once, and larger. Each query then needs fewer giant steps.
- **Large moduli.** Joining two remainders multiplies numbers of size `m₁·m₂`. Use `__int128` ([[NT-05.01]]).

### What to practise next

- Fold three congruences by hand.
- Code the extended version.
- Continue with factorisation.

### Quick recap

- Big step minus small step.
- Peel common factors.
- Merge by gcd test.
- Order gives all solutions.
