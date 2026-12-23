---
id: CMB-01.04
title: Counting modulo a prime
level: L3
hard: false
prereqs: [CMB-01.03]
cues: ["print the answer modulo 10^9 + 7", "modulo 998244353", "nCr mod p", "n up to 10^6 choose k", "factorial modulo prime", "modular inverse", "Fermat's little theorem", "fast exponentiation", "division under a modulus", "answer can be very large"]
---
> [!story] The answer has a million digits
> A radio station has 1,000,000 songs and wants to know how many playlists of all of them it can make, with a rule about which songs may follow which. You work out a formula with factorials and binomial coefficients in it. Then you notice the problem: 1,000,000! has 5,565,709 digits. Nobody wants to read that answer, and no `long long` can hold it.
>
> Contest problems solve this with one line: "print the answer modulo 10^9 + 7". You must print only the remainder of the huge number when it is divided by 1,000,000,007. The remainder is small, so it fits in a variable. But computing it is not as easy as it looks: you cannot compute the huge number first. You must keep only remainders all the way through, and every formula with a **division** in it, like n!/(k!(n − k)!), needs a new trick. This section gives you that trick, and with it a ready-made tool for C(n, k) with n up to millions.

### The picture: a clock with p hours

> [!picture] Arithmetic on a clock, and an "undo" button for multiplying
> A clock face has 12 hours. Nine o'clock plus 5 hours is 2 o'clock: the hand goes past 12 and starts again. Arithmetic modulo m is the same with a clock of m hours, numbered 0 to m − 1. Adding moves the hand forward. Multiplying by x means "add x again and again". The hand only shows where it ends, never how many times it went round.
>
> Dividing is harder: the clock does not remember the full number, so "720 / 36" means nothing for a hand that only shows 720 mod 7 = 6. But on a clock with a **prime** number p of hours, every multiplication by a nonzero x has an **undo button**: a number y with x · y landing exactly on hour 1. Multiplying by y undoes multiplying by x. Division by x becomes "press the undo button for x".
>
> | On the clock | In counting modulo p |
> |---|---|
> | Hours 0 to p − 1 | The possible remainders |
> | Going round the clock | Taking the remainder: % p |
> | Adding, multiplying: where the hand ends | (a + b) mod p, (a · b) mod p |
> | The undo button for x | The inverse x⁻¹: x · x⁻¹ mod p = 1 |
> | Dividing by x | Multiplying by x⁻¹ |
> | A prime number of hours | Every x from 1 to p − 1 has an undo button |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

Addition, subtraction and multiplication can take the remainder at any moment: the final remainder comes out the same. So compute factorials step by step, taking the remainder after every multiplication.

Division cannot. Instead of dividing by x, multiply by the inverse of x. When the modulus p is prime, the inverse of x is x^(p−2) mod p, and fast exponentiation computes it in about 30 rounds for a typical modulus near 10^9, each using one or two multiplications.

For many C(n, k), build two tables once: fact[i] = i! mod p and invFact[i] = the inverse of i!. Then each C(n, k) is three numbers multiplied: fact[n] · invFact[k] · invFact[n − k].

### A tiny example by hand

Compute C(6, 3) = 20 modulo 7, using only remainders. The factorial formula says C(6, 3) = 6! / (3! · 3!) = 720 / 36. The program tried two ways:

{{trace: CMB-01/modular-divide.trace.md}}

Dividing the remainders, 6 / (6 · 6), gives nonsense. But on a clock of 7 hours, 6 has an undo button: 6 · 6 = 36 = 5 · 7 + 1, so the inverse of 6 is 6. Multiplying by it twice instead of dividing by 6 twice gives 6 · 6 · 6 mod 7 = 6, which is exactly 20 mod 7.

Every nonzero hour of the 7-hour clock has an undo button. The program found them with the formula x^(7−2) = x^5:

{{trace: CMB-01/modular-inverses.trace.md}}

![Multiplication by 3 permutes the six nonzero residues modulo 7, and multiplication by its inverse 5 restores them.](img/modular-undo.svg)

The last column is 1 for every x: the formula always found the inverse. For example, 3 · 5 = 15 = 2 · 7 + 1.

### The precise version

**Remainders.** For any integer a and a positive modulus m, a mod m is the canonical remainder r with 0 ≤ r < m and a = q · m + r for some integer q. Two numbers are **congruent** modulo m, written a ≡ b (mod m), if they have the same remainder.

**The rules that are safe.**

$$(a + b) \bmod m = ((a \bmod m) + (b \bmod m)) \bmod m,$$

$$(a \cdot b) \bmod m = ((a \bmod m) \cdot (b \bmod m)) \bmod m,$$

and the same for subtraction. In C++, `%` of a negative number is negative or zero, so a subtraction is written `(a - b + m) % m` when a and b are already remainders.

**Inverse.** For m ≥ 2, an inverse of x modulo m is a number y with x · y ≡ 1 (mod m). It exists exactly when x and m have no common divisor bigger than 1. For a prime p, that means every x that is not a multiple of p.

**Fermat's little theorem.** If p is prime and x is not a multiple of p, then

$$x^{p-1} \equiv 1 \pmod p,$$

so x · x^(p−2) ≡ 1, and x^(p−2) mod p is the inverse of x.

**Fast exponentiation.** To compute x^e mod p, write e in binary. Square x again and again to get x, x², x⁴, x⁸, …, and multiply together the squares whose bit is 1 in e. This takes about 2 · log₂ e multiplications instead of e.

{{code: CMB-01/modcomb.teach.cpp region=modpow}}

The program showed the rounds for 7^22 mod (10^9 + 7). 22 is 10110 in binary, so the result is 7² · 7⁴ · 7¹⁶:

{{trace: CMB-01/modular-modpow.trace.md}}

Five rounds instead of 22 multiplications, and the same answer. For an exponent near 10^9, it is about 30 rounds instead of 10^9 multiplications.

**The two tables.** For a prime p bigger than N:
- fact[0] = 1 and fact[i] = fact[i − 1] · i mod p.
- invFact[N] = fact[N]^(p−2) mod p, one fast exponentiation.
- invFact[i − 1] = invFact[i] · i mod p, going down. This works because 1/(i − 1)! = i / i!.
- For 0 ≤ k ≤ n ≤ N: C(n, k) mod p = fact[n] · invFact[k] · invFact[n − k] mod p, with a remainder after each multiplication.

{{code: CMB-01/modcomb.teach.cpp region=tables}}

The program built the tables for p = 7 and N = 6 and checked them:

{{trace: CMB-01/modular-tables.trace.md}}

Every fact[i] · invFact[i] is 1, and C(6, 3) mod 7 comes out as 6 again.

> [!booknote] The same tool in three books
> Laaksonen explains modular exponentiation and inverses in his number theory chapter, with the warning that an inverse exists only when x and m are coprime [[book:GCP:171|(p. 160 printed)]], [[book:GCP:172|(p. 161 printed)]], [[book:GCP:173|(p. 162 printed)]]; the Handbook has the same material [[book:CPH:212|(p. 202 printed)]], [[book:CPH:213|(p. 203 printed)]]. Halim, Halim and Effendy give the factorial table with Fermat's theorem as the standard contest code for C(n, k) mod p [[book:CP4-2:35|(p. 299 printed)]]. Their exercises ask why it fails for p = 997, and how to get all the inverse factorials in O(n) [[book:CP4-2:36|(p. 300 printed)]]. This section answers both.

### Why it works

**The rules for + and ·.** Write a = q₁m + r₁ and b = q₂m + r₂. Then a · b = (q₁q₂m + q₁r₂ + q₂r₁) · m + r₁r₂. The first part is a multiple of m, so a · b and r₁ · r₂ have the same remainder. Addition works the same way.

**Why division does not.** Division is not "the same with remainders": Both 14 and 21 leave remainder 0 modulo 7, but their exact quotients by 7 are 2 and 3. The remainder alone cannot recover those quotients. When the denominator is invertible, however, the modular quotient is determined by its inverse.

**Fermat's little theorem**, for a prime p and an x that is not a multiple of p. Multiply each of 1, 2, …, p − 1 by x and take remainders.
1. No result is 0: p would have to divide x · i, but p is prime and divides neither x nor i.
2. No two results are equal: if x · i ≡ x · j, then p divides x · (i − j), so p divides i − j, which is between −(p − 2) and p − 2, so i = j.
3. So the p − 1 results are the numbers 1, …, p − 1 in a different order: a permutation of them. Multiplying all of them gives the same product both ways: x^(p−1) · (p − 1)! ≡ (p − 1)! (mod p).
4. p does not divide (p − 1)!, because p is prime and bigger than every factor. So p divides x^(p−1) − 1, which is the theorem.

**Check on a small example.** For p = 7 and x = 3, the products 3, 6, 9, 12, 15, 18 have remainders 3, 6, 2, 5, 1, 4: all of 1 to 6, each once. And the inverses table above shows 3 · 3⁵ ≡ 1.

**The tables.** fact[i] is i! mod p by the product rule for remainders. invFact[N] is the inverse of N! by Fermat, which needs p not to divide N!, that is, p > N. Going down, invFact[i] · i is the inverse of i!/i = (i − 1)!. Then fact[n] · invFact[k] · invFact[n − k] is n! times the inverses of k! and (n − k)!, which is C(n, k) modulo p.

### What it costs

Building the tables up to N costs O(N) multiplications plus one fast exponentiation, O(log p). After that, each C(n, k) is O(1). The teaching program builds tables for N = 10^6, reads one query and ends in about 50 milliseconds (three runs took 44 to 64 ms).

Compare the alternatives:
- **Pascal's triangle modulo p:** O(N²). Fine for N up to a few thousand, far too slow for 10^6. It has one advantage: it needs no division, so it works for **any** modulus, prime or not.
- **An inverse for every factorial separately:** N fast exponentiations, O(N log p). It works, but each one takes about 30 rounds where the downward trick needs one multiplication.
- **An inverse by multiplying x by itself p − 2 times:** a test program needed 2.9 seconds for one inverse. Always use fast exponentiation.

Every product of two remainders is below p², about 10^18 for p = 10^9 + 7. That fits in a `long long` (limit about 9.2 · 10^18). A product of three remainders does not, so take the remainder after every multiplication.

### Example problem E1: Playlist shuffles

> **Problem.** A playlist has n different songs, and k of them are slow. Count the orders of all n songs in which no two slow songs are next to each other. Answer t such questions, each modulo 10^9 + 7.
>
> Limits: 1 ≤ n ≤ 10^6, 0 ≤ k ≤ n, t ≤ 10^5.

**Plan.**
1. Put the n − k fast songs in a row first: (n − k)! orders.
2. The fast songs make n − k + 1 gaps: one before the first, one between each two neighbours, one after the last. Two slow songs are next to each other exactly when they share a gap. So choose k **different** gaps, one per slow song: C(n − k + 1, k) ways.
3. Put the k slow songs into the chosen gaps, from left to right, in any order: k! orders.
4. Product rule: (n − k)! · C(n − k + 1, k) · k!. If k > n − k + 1, there are not enough gaps and C(n − k + 1, k) = 0, which is right.

**A small check by hand.** n = 4, k = 2: 2 fast songs in 2! = 2 orders, 3 gaps, C(3, 2) = 3 ways to pick 2 of them, 2! = 2 orders for the slow songs: 2 · 3 · 2 = 12. The brute-force program found the same 12 among the 24 orders.

{{code: CMB-01/shuffles.teach.cpp region=shuffles}}

The tables go up to 10^6 + 1, because the formula uses C(n − k + 1, k) with n − k + 1 up to n + 1. The prime 10^9 + 7 is bigger than every table index, so Fermat's theorem applies.

**Contest version.** A small struct keeps the tables and gives C and P in one line each:

{{code: CMB-01/shuffles.contest.cpp region=snippet}}

**How it was tested.** For small n, against a program that tries all n! orders with `next_permutation` (1,000 random tests with n ≤ 8, and edge cases such as k = 0, k = n and k just above the number of gaps). For big n, against a second program that uses a different formula with no inverses at all, (n − k)! · (n − k + 1)(n − k)…(n − 2k + 2), on 200 random tests with n up to 10^6. For n = 10^6 and k = 500,000, both print 172,593,131.

### Where the picture breaks

- **A clock with a composite number of hours has buttons without "undo".** On a 4-hour clock, multiplying by 2 sends both 1 and 3 to 2, so nothing can undo it. Fermat's formula then gives wrong numbers (see the watches).
- **The clock forgets size.** A remainder of 0 does not mean "zero ways", and a small remainder does not mean a small answer. You cannot compare two counts by their remainders.
- **Hour 0 has no undo button.** If any factorial in the tables is a multiple of p, its inverse does not exist. That happens as soon as the table reaches p.
- **Real division can still be done exactly sometimes.** If the problem asks for an exact count that fits in 64 bits, use [[CMB-01.03]] instead: remainders are only for answers that are too big.

### Mistakes and misconceptions

> [!watch] Dividing remainders
> Smallest breaking case above: C(6, 3) mod 7 by "6! mod 7 divided by (3! mod 7)²" gives 6 / 36 = 0 in integer division, but the answer is 6. Never use `/` on remainders. Multiply by an inverse.

> [!watch] Three remainders multiplied at once
> `fact[n] * invFact[k] * invFact[n - k] % MOD` multiplies three numbers near 10^9 before taking the remainder, about 10^27, far beyond 64 bits. And `int` cannot even hold two:
>
> {{trace: CMB-01/modular-overflow.trace.md}}
>
> Only the step-by-step products are right. Take `% MOD` after **every** multiplication, and keep remainders in `long long`.

> [!watch] Negative results of `%`
> A negative dividend can produce a negative remainder in C++; if divisible by the modulus the remainder is zero:
>
> {{trace: CMB-01/modular-negative.trace.md}}
>
> A count like "all minus bad", computed as `(all - bad) % MOD`, can print a negative number when `all` has a smaller remainder than `bad`. For two already-normalised residues, add MOD before taking the remainder. For a general signed value x, use `(x % MOD + MOD) % MOD` with arithmetic wide enough for MOD.

> [!watch] Fermat's formula with a modulus that is not prime
> x^(m−2) is the inverse only when m is prime. The program tried it on small moduli:
>
> {{trace: CMB-01/modular-notprime.trace.md}}
>
> Modulo 9, the formula says the inverse of 2 is 2, but 2 · 2 = 4, and the true inverse is 5. Modulo 4, 2 has no inverse at all. Check the modulus in the statement: 10^9 + 7 and 998,244,353 are prime; 10^9 and 2^32 are not. For other moduli, the extended Euclid method (NT-03) finds inverses when they exist.

> [!watch] Tables that reach the prime
> If the tables go up to N ≥ p, then N! is a multiple of p, invFact[N] = 0, and the downward step makes **every** invFact zero. The program built tables to 16 with p = 13:
>
> {{trace: CMB-01/modular-smallp.trace.md}}
>
> Even C(12, 5), whose own factorials are all below p, came out 0 instead of 12. Extended Euclid cannot rescue this table: a multiple of p is not invertible by any method. With a small prime, use Pascal's triangle modulo p for small n, or Lucas' theorem (NT-05) for big n.

> [!watch] Thinking a remainder of 0 means no ways
> C(13, 1) = 13 ways, but 13 mod 13 = 0. Code that tests "is it possible?" by checking whether the remainder is 0 is wrong. Decide possibility separately, for example with k > n − k + 1 in E1.

> [!watch] Slow exponentiation
> Computing x^(p−2) by multiplying p − 2 times took 2.9 seconds for a single inverse in a test. In a loop over 10^6 factorials, it would never finish. Use the binary method: about 30 rounds for p near 10^9.

### Check yourself

**1. Predict the output.**
What is 2^10 mod 1000? And (999 · 999) mod 1000?

<details class="answer">
<summary>Answer</summary>

2^10 = 1024, so 24. For the second, 999 ≡ −1 (mod 1000), so 999 · 999 ≡ (−1) · (−1) = 1. Indeed 999 · 999 = 998,001.

</details>

**2. True or false, with a reason.**
Modulo 7, the inverse of 3 is 5.

<details class="answer">
<summary>Answer</summary>

True: 3 · 5 = 15 = 2 · 7 + 1. The inverses table above shows it, too: 3^5 mod 7 = 5.

</details>

**3. Find the bug.**
```text
long long binom(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fact[n] / (fact[k] * fact[n - k]) % MOD;
}
```

<details class="answer">
<summary>Answer</summary>

Two bugs. It divides remainders, which gives nonsense (fact[n] may be smaller than the product). And fact[k] · fact[n − k] can be near 10^18, but even if it fits, the division is meaningless. Use fact[n] · invFact[k] % MOD · invFact[n − k] % MOD.

</details>

**4. What changes if …**
… the modulus is 998,244,353 instead of 10^9 + 7? And if it is 10^9?

<details class="answer">
<summary>Answer</summary>

998,244,353 is also prime and bigger than 10^6, so nothing changes except the constant. 10^9 is not prime (it is 2^9 · 5^9): many factorials have no inverse, and Fermat's formula gives wrong numbers. For n up to a few thousand, use Pascal's triangle modulo 10^9, which needs no division.

</details>

**5. Explain to a friend.**
Why do we compute only one inverse with fast exponentiation and get all the others from it?

<details class="answer">
<summary>Answer</summary>

Because 1/(i − 1)! = i · (1/i!). Once you know the inverse of N!, multiplying by N gives the inverse of (N − 1)!, then multiplying by N − 1 gives the inverse of (N − 2)!, and so on down. One exponentiation of about 30 rounds plus N multiplications, instead of N exponentiations.

</details>

**6. Predict the output.**
In E1, what is the answer for n = 5 and k = 3?

<details class="answer">
<summary>Answer</summary>

2 fast songs: 2! = 2 orders and 3 gaps. All 3 gaps are needed: C(3, 3) = 1. The slow songs: 3! = 6 orders. 2 · 1 · 6 = 12. In every such order the songs alternate slow, fast, slow, fast, slow.

</details>

### Variants and next steps

- **Inverses of all 1..N** in O(N) with the formula inv[i] = −(p / i) · inv[p mod i] mod p, and the proof of Fermat's theorem in full generality (Euler's theorem): NT-03.
- **Small primes and huge n** (for example C(10^18, 10^9) mod 13): Lucas' theorem, NT-05.
- **Composite moduli** like 10^9: split into prime powers and combine with the Chinese remainder theorem (NT-03 and later).
- **Counting with "at least one" and many forbidden things**: inclusion–exclusion with binomial coefficients modulo p (CMB-02).
- **The same tables everywhere.** Stars and bars, Catalan numbers and most counting formulas of CMB-02 use exactly this struct.
