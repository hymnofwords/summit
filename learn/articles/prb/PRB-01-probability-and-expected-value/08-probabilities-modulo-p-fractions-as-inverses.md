---
id: PRB-01.08
title: "Probabilities modulo p (fractions as inverses)"
level: L4
hard: false
prereqs: [PRB-01.07, NT-03]
cues: ["print the answer modulo 998244353", "probability modulo p", "P times Q inverse", "modular probability", "fraction modulo prime"]
---

> [!story] The answer that looks like noise
> A statement says: "the answer is a fraction `P/Q`; print `P x Q^-1` modulo 1,000,000,007". You expected `1/2` and the program printed `500000004`. It is not a bug. That number **is** one half in the arithmetic modulo that prime.
>
> Judges ask for this form to avoid floating-point error. Your job is to carry out the usual probability formulas, using inverses for division.

### The picture: a clock with prime hours

> [!picture] Arithmetic on a clock face
> On a clock with 7 hours, "one half" is the hour that gives 1 when doubled: hour 4, since `4 + 4 = 8`, which shows as 1. Every fraction you can form has such an hour, and adding hours matches adding fractions.
>
> | On the clock | In the program |
> |---|---|
> | the number of hours | the prime `p` |
> | hour `q^-1` | inverse of `q` |
> | hour `a x b^-1` | the fraction `a/b` |
> | adding and multiplying hours | adding and multiplying fractions |
> | dividing by hour 0 | forbidden: a denominator divisible by `p` |

![A row of residues 0 to 6 modulo 7. One half is 4, one third is 5, and 4 plus 5 is 9, which is 2, the residue of five sixths.](img/clock.svg)

### The idea in plain words

**Replace every fraction by one residue, then forget it was a fraction.** `+, -, x` work as usual. To divide by `q`, multiply by `q^(p-2)`, which Fermat's theorem makes the inverse when `p` is prime. See [[NT-03]].

### A tiny example by hand

> [!pause] Before the table: predict
> If `1/3` becomes `333333336`, what should `2/3` become?

{{trace: PRB-01/coins.trace.md}}

`2/3` is twice `1/3`: `666666672`. The residues look random, but the rules of fractions hold among them. Adding `1/3` and `2/3` gives `1000000008`, which is 1.

Check one residue yourself: `3 x 333333336 = 1000000008`. That is one more than the modulus, so the remainder is 1. And "three times it gives 1" is all that `1/3` has to do.

A residue says nothing about size. `1/5` becomes `400000003`, which is larger than the residue of `1/3`. So never compare such values. If the problem asks for the larger probability, you need the real fractions.

### The precise version

**Representation.** `a/b` with `b` not divisible by `p` becomes `a x b^(p-2) mod p`.

**Rules.** `P(not E) = (1 - P(E) + p) % p`. Sums, products and linearity carry over. Comparisons do not.

For exactly `k` heads in `n` tosses with head chance `a/b`, run a DP on the number of heads:

{{code: PRB-01/coins.teach.cpp region=solve}}

### Why it works

**In one breath.** Reducing a fraction modulo `p` respects addition and multiplication, as long as no denominator is a multiple of `p`.

**Proof.** Let `f(a/b) = a b^-1 mod p`. If `a/b = c/d` then `ad = bc`, and multiplying by `b^-1 d^-1` shows `f` is well defined. `f(a/b + c/d) = (ad + bc)(bd)^-1 = a b^-1 + c d^-1`. Products are similar. So any formula built from `+` and `x` gives the same residue whether you reduce at the end or at every step.

**Why** `b` **mod** `p` **must not be 0.** Then no inverse exists. Judges choose limits so this cannot happen.

**Check on the tiny example.** `1/2 + 1/3 = 5/6`; modulo 7 this reads `4 + 5 = 2` and `5 x 6^-1 = 5 x 6 = 30 = 2`. ✓

### What it costs

One inverse costs `O(log p)`. The DP is `O(n^2)`; the closed formula with factorials is `O(n)` after one pass.

### Example problem E1: biased coin

> **Problem.** A coin shows heads with chance `a/b`. Print the chance of exactly `k` heads in `n` tosses, modulo 1,000,000,007.
>
> Limits: `0 ≤ n ≤ 5000`, `0 ≤ a ≤ b ≤ 100`, `b ≥ 1`.
>
> Example: `3 2 1 3` asks for `3 x (1/3)^2 x 2/3 = 2/9`.

**Plan.** Turn `a/b` into one residue, then run the usual DP.

**Testing.** The program was compared with a brute force over all `2^n` results that collects a numerator and divides by `b^n` once.

**Contest version,** the binomial formula:

{{code: PRB-01/coins.contest.cpp region=snippet}}

### Worked example: sticker album modulo 13

How many packets does one need on average for all four stickers? The answer is `4 · (1 + 1/2 + 1/3 + 1/4) = 25/3`. Compute it modulo 13 in two ways.

- **As a fraction:** `25 = 12 (mod 13)`, and the inverse of 3 is 9. `12 · 9 = 108 = 4`.
- **Step by step:** the inverses of 1, 2, 3, 4 are `1, 7, 9, 10`, with sum `27 = 1`. Times 4 is 4. ✓

Both ways agree although no fraction was ever written down in the second one.

The inverses came from the linear rule `inv[i] = -(13 / i) · inv[13 mod i]`. For `i = 3`: `13 / 3 = 4`, remainder 1, so `-4 · 1 = 9`. For `i = 4`: `13 / 4 = 3`, remainder 1, so `-3 = 10`. ✓

### Worked example: back to the fraction

Your program prints 577 modulo 1009, and you want to know the fraction behind it. Run Euclid's algorithm on 1009 and 577, and carry a second row along, which says how often 577 is contained:

| remainder | factor |
|:---:|:---:|
| 1009 | 0 |
| 577 | 1 |
| 432 | -1 |
| 145 | 2 |
| 142 | -5 |
| 3 | 7 |

Every row means "remainder = factor · 577 (mod 1009)". In the last one: `7 · 577 = 4039 = 4 · 1009 + 3`. ✓ So `577 = 3/7`.

Stop as soon as the remainder falls below about `√(p/2)`. If numerator and denominator are both below that bound, the fraction is unique, and this finds it. For `10^9 + 7` the bound is about 22,000. For samples in statements that is usually enough, and it turns a mute number into something you can compare with your calculation on paper.

### What you must not do with residues

- **Compare.** "Which chance is larger?" cannot be read from residues. For a maximum over choices, decide with `double` or exact fractions, and carry the residue along.
- **Round or cut off.** There is no "small enough to ignore". An endless sum needs a closed form first.
- **Divide by something that might be 0.** A difference such as `1 - p` can be 0 modulo the prime although the true value is not. With fixed small inputs that hardly ever happens; with a value the opponent may choose, it can.

If you are unsure whether a step is allowed, ask: would the same step be right with exact fractions? If yes, it is right with residues. Addition, multiplication and division by a known non-zero number pass this test. Order and rounding do not.

### Where the picture breaks

> [!picture] Where the clock is not a number line
> Hours go round. Fractions have an order; residues do not.
>
> | The picture says | What to remember |
> |---|---|
> | every fraction has an hour | two different fractions may share one, rarely |
> | arithmetic works | "greater than" is meaningless; compare before reducing |
> | you can check by eye | you cannot turn a residue back into a fraction without small bounds |
> | the answer is exact | a `0` residue need not mean an impossible event |

### Mistakes and misconceptions

> [!watch] Using ordinary division
> `a / b` for 1 and 3 is 0 in whole numbers, and all later products are 0. In the world of remainders, 1/3 is the number that gives 1 when multiplied by 3: 333333336. Compute it as `power(3, p - 2)`.

> [!watch] A negative value after `1 - p`
> For the residue of 1/3 the difference is -333333335. C++ keeps the sign in `%`, and you print a negative number. Add the modulus first: `(1 - p + MOD) % MOD` gives 666666672, the residue of 2/3.

> [!watch] Comparing remainders to find the better move
> 1/2 modulo 7 is 4, and 1/3 is 5. So 1/3 seems larger. Remainders have no order. Decide with `double` or with exact fractions which move is better, and carry the remainder along only for the output.

> [!watch] Fermat's inverse with a composite modulus
> Modulo 10 the inverse of 3 is 7, since `21 = 1`. `3^(10-2)` gives 1, which is wrong. The exponent `p - 2` works for primes only. For other moduli use the extended Euclidean algorithm from [[NT-04.03]].

> [!watch] Computing the same inverse again and again
> A table with 10^7 cells that divides by `m` in each cell needs 30 squarings per cell, over 3·10^8 multiplications. The inverse of `m` never changes. Compute it once, before the loop.

> [!watch] Using the exponent `p - 1`
> `3^(p-1)` is 1 for every number that is not divisible by `p`. Used as an "inverse" it leaves everything as it was, and 1/3 becomes 1. The right exponent is one less: `3 · 3^(p-2) = 3^(p-1) = 1`. Test each inverse by multiplying back.

> [!watch] Judging a residue by its size
> 500000004 looks huge and is the residue of 1/2. 2 looks harmless and is the residue of 2, which cannot be a probability. You cannot see a wrong result. For testing, run the same program with `double` or exact fractions on small inputs, and compare.

### Check yourself

**1. Predict.** What residue is `1/1`?

<details class="answer">
<summary>Inverse of one</summary>

`1`. Dividing by 1 changes nothing.

</details>

**2. True or false.** `f(1/2) + f(1/2) = f(1)`.

<details class="answer">
<summary>500000004 twice</summary>

True: `1000000008 mod 1000000007 = 1`.

</details>

**3. Find the bug.** Code computes `q = 1 - p;` then uses `q` directly.

<details class="answer">
<summary>Sign</summary>

If `p > 1` as a residue, `q` is negative and later products go negative. Use `(1 - p + MOD) % MOD`.

</details>

**4. What changes if...** `b` equals the modulus?

<details class="answer">
<summary>No inverse</summary>

The fraction has no residue. The method cannot apply.

</details>

**5. Compute by hand.** `3/4` modulo 7.

<details class="answer">
<summary>Inverse of 4</summary>

`4 x 2 = 8 = 1`, so the inverse is 2 and `3/4 = 6`.

</details>

**6. Explain it back.** Why may you reduce at every step?

<details class="answer">
<summary>What does reduction respect?</summary>

It respects sums and products, so the order of reducing and combining does not matter.

</details>

### Worked example: a small clock by hand

Modulo 13, the inverses are pairs that multiply to 1: `2` with `7`, `3` with `9`, `4` with `10`, `5` with `8`, `6` with `11`, while `1` and `12` are their own. So `1/2 = 7`, `1/3 = 9`, and `1/2 + 1/3 = 16 = 3`. Also `5/6 = 5 x 11 = 55 = 3`. The two agree, as they must.

### Many inverses at once

Sums such as `1 + 1/2 + ... + 1/n` need every inverse up to `n`. One power each costs `n log p`. A linear rule does better: write `p = (p / i) x i + (p % i)`, reduce modulo `p`, and solve for `1/i`:

`inv[i] = -(p / i) x inv[p % i] (mod p)`, starting with `inv[1] = 1`.

Since `p % i < i`, the value on the right is already known.

### A whole solution in residues

Take expected-value DP with faces `1..m`. In residues the recurrence reads `E[s] = 1 + (sum of the next m values) x inv(m)`. Only one inverse is needed, computed once. With a self-loop of chance `q`, the factor `inv(1 - q)` is needed for each distinct `q`.

### Testing modular answers

A wrong residue gives no hint of how wrong it is. Test in two stages. First write the solution with doubles for tiny inputs and compare with a brute force. Then switch to residues and check against the exact fraction: compute numerator and denominator in the brute force, and reduce once at the end. If the two disagree, print the residues of small known fractions, such as `500000004` for one half, to see which step went wrong.

### Which modulus

Both `1000000007` and `998244353` are primes. Use exactly the one in the statement. Keep products in 64-bit before reducing, since two residues multiply to about `10^18`.

### Worked example: a row that must add to 1

Three tosses of a coin with head chance `1/3`. The chances of `0, 1, 2, 3` heads are `8/27, 12/27, 6/27, 1/27`. In residues each is its numerator times `inv(27)`. The four residues add to `27 x inv(27) = 1`. Printing that sum is a cheap test of a whole DP: if the total is not 1, a transition is missing or double counted.

### Expected-value DP with a self-loop, in residues

A die has faces `0..m`, and face 0 wastes the turn. Then `E[s] = 1 + (E[s] + E[s+1] + ... + E[s+m]) / (m+1)`. Move `E[s]` left: `E[s] x m/(m+1) = 1 + (rest)/(m+1)`, so `E[s] = (m + 1 + rest) / m`. In code, compute `inv(m)` once and keep a running window of the next `m` values. No iteration and no floating point appear.

### Can a zero denominator appear?

A denominator built from small numbers, such as `n!` with `n` below the prime, is never divisible by the prime. A denominator such as `1 - q` for a computed probability could in theory be `0` modulo `p` although the true value is not zero. Problem setters avoid it, and you may assume what the statement promises.

### Change one thing

Ask for the expected number of heads instead. Predict the residue rule: `n x a x b^-1`. Linearity works with residues too.

### Variants and extensions

- **Expected-value DP modulo p:** self-loops need an inverse of `1 - q`.
- **Gaussian elimination modulo p** solves cyclic chains exactly.
- **Many inverses at once.** Multiply everything, invert only the product, and walk back. That needs one inverse and about `3n` products ([[NT-03.05]]).
- **Two moduli** reduce the chance of an accidental zero.

### What to practise next

- Convert your dice program to residues.
- Compute the inverse of 6 by hand modulo 13.
- Continue with the classics.

### Quick recap

- `a/b` is `a x b^(p-2)` modulo a prime `p`.
- Sums and products carry over; order does not.
- Guard subtraction against negatives.
- Never compare residues.
