---
id: NT-06.05
title: "Discrete logarithm by baby-step giant-step"
level: L6
hard: false
prereqs: [NT-06.04]
cues: ["discrete logarithm", "baby step giant step", "solve a^x = b mod m", "meet in the middle on exponents", "multiplicative order", "non coprime modulus"]
---

> [!story] The lost dial
> A safe has a wheel with `m` positions. Each press multiplies the position by `a`. Someone left it at `b` and you want to know how many presses it took.
>
> Pressing until `b` shows up may need almost `m` presses, a billion for a large wheel. But suppose you first write down where you would be after each of the first thousand presses counted from `b`, and then turn a second wheel in jumps of a thousand presses. The first time a jump lands on a written position, the two counts together give the answer.

The **discrete logarithm** is the smallest `x ≥ 0` with `a^x ≡ b (mod m)`. **Baby-step giant-step** finds it with about `sqrt(m)` work by splitting the exponent into two halves and matching them.

### The picture: small steps meet big steps

> [!picture] Table one half, walk the other
> Store short distances from the target, then stride from the start.
>
> | At the safe | In the algorithm |
> |---|---|
> | pressing once | multiplying by `a` |
> | notes made from position `b` | the table of `b·a^j` |
> | the big jumps | the powers `a^(s·i)` |
> | landing on a note | `a^(s·i) = b·a^j` |
> | the number of presses | `x = s·i - j` |

![Every exponent can be written as a multiple of the step minus a small remainder.](img/bsgs.svg)

### The idea in plain words

Write `x = s·i - j` with `1 ≤ j ≤ s`, where the step `s` is just above `sqrt(m)`. The equation becomes `a^(s·i) = b·a^j`. The right side has only `s` possible values, so store them; then try `i = 1, 2, ...` on the left until one is found.

### A tiny example by hand

Solve `3^x = 13 (mod 17)` with step 5.

> [!pause] Before the table: predict
> How many table entries and how many big steps at most?

> [!pause] Predict the collision
> The table holds `b·3^j`. What does a match with `3^5` mean?

<details class="answer">
<summary>Then check</summary>

That `3^5 = 13·3^j`, so `13 = 3^(5 - j)`. With `j = 1` this gives `x = 4`.

</details>

{{trace: NT-06/bsgs.trace.md}}

Five entries, and at most about five big steps, instead of up to sixteen presses.

### The precise version

First handle `x = 0`. Let `s = floor(sqrt m) + 1`. Step `j` from 1 to `s`, keeping `e = a^j`: if `e` equals `b`, return `j`; otherwise record `b·e` with the **largest** `j`. If `gcd(m, a^s)` differs from `gcd(m, b)`, return -1. Then multiply `e` by `a^s` repeatedly and return `s·i - j` at the first value found in the table.

{{code: NT-06/bsgs.teach.cpp region=solve}}

Rules to remember:

1. **Keep the largest** `j` for each table value, so the first hit is the smallest `x`.
2. **Check** `x = 0` **and** `x ≤ s` **directly.**
3. **Compare gcds** before the giant steps.
4. **Keep** `m ≤ 10^9` so a product of two residues fits in 64 bits.

### Why it works

**In one breath.** Exponents up to about `m` are covered by `s` baby values times `s` giant values, so two lists of size `sqrt(m)` replace one list of size `m`.

**In more detail.** **Coprime case.** If `gcd(a, m) = 1`, `a` can be cancelled: `a^(s·i) = b·a^j` is the same as `b = a^(s·i - j)`. For a given `i` the exponents `s·i - j` with `j` from 1 to `s` form the block `s(i-1) .. s·i - 1`. Blocks do not overlap and are tried in order, so the first `i` with a match gives the smallest answer, and inside a block the largest `j` is the smallest exponent.

**General case.** When `a` shares primes with `m`, the sequence of powers has a tail of length at most `log2 m` before it starts to cycle, and `s` is longer than that tail. So any answer beyond `s` lies on the cycle, where `gcd(m, a^x)` is constant and equal to `g = gcd(m, a^s)`. If `gcd(m, b)` differs, there is no solution. If it agrees, divide the equation `b·a^j ≡ a^(s·i)` through by `g`: modulo `m/g` the base `a` is invertible, because no more factors can be absorbed on the cycle, and `a^j` may be cancelled after all.

**Range.** The order of the cycle is below `m`, and `(s+1)·s` exceeds `m + s`, so every exponent that matters is reached.

**Check on the tiny example.** Table: 5, 15, 11, 16, 14 for `j = 1..5`. `3^5 = 5` matches `j = 1`: `x = 5 - 1 = 4`, and `3^4 = 81 = 13 (mod 17)`. ✓

### What it costs

Time `O(sqrt m)` on average with a hash table, memory `O(sqrt m)`. For `m = 10^9` that is about 32,000 entries and as many giant steps, instantaneous. A brute force loop would need up to `10^9` multiplications.

| `m` | brute steps | table size |
|---:|---:|---:|
| `10^6` | `10^6` | 1,001 |
| `10^9` | `10^9` | 31,623 |
| `10^14` | `10^14` | `10^7`, with 128-bit products |

With many queries to the same base and modulus, enlarge the table and shrink the stride to balance the total.

### Example problem E1: presses of the dial

> **Problem.** Answer `q` queries `a b m`: the smallest `x ≥ 0` with `a^x` congruent to `b` modulo `m`, or -1.
>
> Limits: `q ≤ 8` and `m ≤ 400` in the tests; `m ≤ 10^9` for the program.
>
> Example: `2 3 8` has no solution, since the powers of 2 modulo 8 are 1, 2, 4, 0.

**Plan.** Baby table of `b·a^j`, then giant steps, with the gcd test for shared factors.

**Testing.** Answers were compared with pressing one step at a time for more than `m` steps, including non-prime moduli.

**Contest version.**

{{code: NT-06/bsgs.contest.cpp region=snippet}}

### Why non-prime moduli are awkward

Modulo a prime, every base that is not zero is invertible and the textbook version works. Modulo 8 the powers of 2 are `1, 2, 4, 0, 0, 0, ...`: the value 2 appears once, in the tail, and never again. A version that assumes a pure cycle either misses tail values or reports exponents that are not real. This program avoids both: tail exponents are all below `s` and are tested one by one, and the gcd test rejects targets that cannot lie on the cycle.

### The order of an element

The smallest positive `x` with `a^x ≡ 1` is the **multiplicative order**. It exists when `gcd(a, m) = 1` and divides `phi(m)`. The quicker way to compute it is to start from `phi(m)` and remove prime factors while the power stays 1. Once the order `t` is known, all solutions of `a^x ≡ b` are `x0 + k·t`.

### Primitive roots

If `g` is a generator modulo a prime `p`, every nonzero residue is a power of `g`, and discrete logarithms turn multiplication into addition of exponents. To solve `x^k ≡ c (mod p)`, write `x = g^y`, take the logarithm of `c`, and solve the linear congruence `k·y ≡ log c (mod p - 1)`.

### Stronger methods

When `p - 1` has only small prime factors, the Pohlig–Hellman method splits the problem into small logarithms and joins them with the Chinese remainder theorem. For a modulus of hundreds of digits no fast classical method is known, which is why public-key exchange relies on this problem. Those methods are outside this topic and are not coded here.

### The same idea elsewhere

Meeting in the middle turns a search of size `N` into two of size `sqrt N` whenever the unknown splits into two independent halves that can be matched by equality: subset sums on 40 items, four-number sums, and solving puzzles from both ends. The ingredients to check are that both halves can be enumerated, and that joining them is a lookup.

### Worked example: finding a cube root modulo 17

Wanted: `x` with `x³ = 13 (mod 17)`. Trying all is possible for 17. For a prime near `10^9` one needs a plan.

1. **A generator.** Is 3 a generator modulo 17? Its order must divide 16. If it were smaller than 16, it would divide 8. But `3² = 9`, `3⁴ = 81 = 13`, `3⁸ = 169 = 16`, not 1. So the order is 16.
2. **Discrete logarithm.** `13 = 3⁴`, as we have just seen. In general baby-step giant-step finds the 4.
3. **Write** `x = 3^y`**.** Then `3^(3y) = 3⁴`, so `3y = 4 (mod 16)`. This is an ordinary linear congruence.
4. The inverse of 3 modulo 16 is 11, since `33 = 2·16 + 1`. So `y = 44 mod 16 = 12`.
5. `x = 3^12 = 3⁸ · 3⁴ = 16 · 13 = 208 = 4 (mod 17)`.

Check: `4³ = 64 = 3·17 + 13`. ✓

The generator turns multiplication into addition, exactly like the logarithm in school. If the exponent shares a factor with 16, there are several solutions or none. For squares: `2y = 4 (mod 16)` has two solutions, `y = 2` and `y = 10`, while `2y = 5` has none. This is why half of all numbers have no square root.

### Finding an order without a table

The order of `a` divides `phi(m)`. So start with `phi(m)` and make it smaller as long as it works: for each prime `q` of `phi(m)`, divide by `q` as long as `a` to the smaller exponent is still 1.

Order of 2 modulo 17: `phi = 16`. `2⁸ = 256 = 1`, so go down to 8. `2⁴ = 16`, not 1, stop. The order is 8. So 2 is no generator, and `2^x = 3 (mod 17)` has no solution: the powers of 2 are only `1, 2, 4, 8, 16, 15, 13, 9`.

With the order known, choose the table size `√order` and not `√m`. For a small order that saves a great deal.

### Where the picture breaks

> [!picture] Where the safe differs
> The wheel may not return.
>
> | The picture says | What to remember |
> |---|---|
> | the dial goes round for ever | with shared factors there is a one-way tail |
> | every position is reachable | many targets have no solution |
> | turn back one press | only possible when `a` is invertible |
> | write notes on paper | the table costs `sqrt(m)` memory |

### Mistakes and misconceptions

> [!watch] Keeping the smallest `j`
> From `x = s·i - j`, a larger `j` gives a smaller `x`. If the same value occurs for `j = 1` and `j = 4`, keeping the first returns an answer that is 3 too large. Let later entries overwrite earlier ones.

> [!watch] Forgetting `x = 0`
> `3^x = 1 mod 17` holds for 0 and next for 16. If the statement allows 0, printing 16 is wrong. With `m = 1` every equation is true for `x = 0`. Test `1 % m == b % m` first.

> [!watch] A step that is too small
> Modulo 7, `3^x = 5` has the answer 5. With `s = 2` the method covers only the exponents 0 to 3 and says "no solution". It needs `s · s >= m`. `sqrt(m) + 1`, rounded down, is always enough.

> [!watch] Assuming that `a` has an inverse
> Modulo 12, 2 has no inverse. A version that divides by `2^s` computes with a number that does not exist. The form `a^(s·i) = b · a^j` needs no inverse, but a match must still be tested, because cancelling is not allowed.

> [!watch] Overflow of the product
> Up to a modulus of 10^9 the product stays below 10^18 and fits. For 10^12 it has 24 digits. Then the table holds values that are not powers of `a` at all, and no match is found. Multiply in `__int128`.

> [!watch] An ordered map in the inner loop
> For `m = 10^12` the table has a million entries. A `map` needs about 20 comparisons per access, often outside the cache, and takes over a second. Use a hash map with reserved space, or sort once and use binary search.

> [!watch] Believing the first match without a test
> Modulo 4, look for `2^x = 3`. There is none. But `2^2 = 0` and `3 · 2^2 = 0`: the table reports a match. If `a` and `m` share a factor, compute `a^x` for the candidate and compare it with `b`.

### Check yourself

**1. Predict.** Smallest `x` with `2^x = 1 (mod 7)`, `x ≥ 0`.

<details class="answer">
<summary>Zero exponent</summary>

0, because `2^0 = 1`. The next one is 3.

</details>

**2. Compute by hand.** `2^x = 3 (mod 5)`.

<details class="answer">
<summary>Powers 1, 2, 4, 3</summary>

3. The powers of 2 modulo 5 are 2, 4, 3, so the third one fits.

</details>

**3. True or false.** The table size grows like `m`.

<details class="answer">
<summary>Square root</summary>

False. The table holds about `√m` entries, for 10^12 about a million.

</details>

**4. Find the bug.** `if (!baby.count(v)) baby[v] = j;`

<details class="answer">
<summary>Which j?</summary>

It keeps the **smallest** `j` for each value. For the smallest `x = i·m − j` you need the largest `j`, so later entries must overwrite earlier ones.

</details>

**5. What changes if....** you need the smallest positive `x`?

<details class="answer">
<summary>Skip zero</summary>

Remove the early test for `x = 0`, and accept only matches with `x ≥ 1`.

</details>

**6. Explain it back.** Why are blocks tried in order?

<details class="answer">
<summary>Disjoint ranges</summary>

Block `i` holds only exponents smaller than block `i+1`.

</details>

**7. Edge case.** `6^x = 4 (mod 8)`?

<details class="answer">
<summary>Powers 1, 6, 4, 0</summary>

2, because `6² = 36 = 4` modulo 8. The base and the modulus share the factor 2, so the usual method with inverses does not apply. The small exponents must be tested directly.

</details>

### Change one thing

The modulus is a 14-digit prime. Predict. The same method with 128-bit multiplication and a table of about `10^7` entries works; consider fewer baby steps if memory is tight.

### Variants and extensions

- **Many targets.** Make the table larger, about `√(q·p)` entries for `q` questions. Then each question needs fewer giant steps.
- **Order of an element.** Start with `φ(m)` and divide out prime factors as long as the power stays 1 ([[NT-07.03]]).
- **Roots.** With a primitive root, `xᵏ = a` becomes a linear equation in the exponents ([[NT-08.02]]).
- **Orders with small primes.** Pohlig–Hellman solves the question for each prime power and joins the results with the Chinese remainder theorem.

### What to practise next

- Run the dial example with `b = 5`.
- Test the program on a power of two modulus.
- Continue with floor sums.

### Quick recap

- `x = s·i - j`.
- Table `b·a^j`, stride `a^s`.
- Gcd test for shared factors.
- `O(sqrt m)`.
