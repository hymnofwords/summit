---
id: PUB-07.02
title: "Pohlig-Hellman and Rabin cryptosystem"
level: L5
hard: false
prereqs: []
cues: ["Pohlig-Hellman", "Rabin", "squaring mod pq", "four square roots", "factoring equivalence", "CCA factoring oracle"]
---

### Pohlig–Hellman symmetric cipher (1978)
Encrypts with $C = M^e \bmod p$ and decrypts with $M = C^d \bmod p$ where $ed \equiv 1 \pmod{p-1}$—with a **prime modulus $p$** (so knowing $e$ immediately leaks $d$, making it **symmetric**, *not* public-key!). Far slower than AES; remembered mainly because it is **commutative** (used historically in mental poker, see [[ADV-01.03]]).

### Rabin cryptosystem (Michael O. Rabin, 1979)
Pick two **Blum primes** $p \equiv q \equiv 3 \pmod 4$, set public key **$N = p \cdot q$**, and encrypt simply by **squaring**:

$$C = M^2 \bmod N$$

- **Decryption:** Compute the square root mod $p$ ($r_p = C^{(p+1)/4} \bmod p$) and mod $q$ ($r_q = C^{(q+1)/4} \bmod q$), then combine with **Chinese Remainder Theorem (CRT)** to get **FOUR candidate plaintexts** $(\pm r_p, \pm r_q)$! Redundant padding tells the receiver which of the 4 is real.
- **Remarkable theorem:** Breaking Rabin against chosen-plaintext/ciphertext-only inversion is **provably equivalent to factoring $N$** (RSA has no such tight equivalence proof!).
- **Fatal flaw without CCA padding:** **A bare Rabin decryption oracle factors $N$ in ~2 queries!** Pick a random $x$, feed $C = x^2 \bmod N$ to the decryption oracle. With probability **1/2**, it returns a *different* root $y \not\equiv \pm x \pmod N$. Then:
  $$\gcd(x - y,\; N) = p \text{ or } q!$$

### Factoring N using a Rabin decryption oracle (Python)

```python
# For learning only: proves raw Rabin decryption immediately factors N = pq!
import math, random

p, q = 383, 503  # both == 3 mod 4
N = p * q

def rabin_decrypt_all(c):
    rp = pow(c, (p + 1) // 4, p)
    rq = pow(c, (q + 1) // 4, q)
    # CRT coefficients
    yp = pow(p, -1, q)
    yq = pow(q, -1, p)
    r1 = (yq * q * rp + yp * p * rq) % N
    r2 = (N - r1) % N
    r3 = (yq * q * rp - yp * p * rq) % N
    r4 = (N - r3) % N
    return [r1, r2, r3, r4]

random.seed(11)
for attempt in range(1, 10):
    x = random.randrange(2, N - 1)
    y = random.choice(rabin_decrypt_all(pow(x, 2, N)))
    g = math.gcd(abs(x - y), N)
    if 1 < g < N:
        print(f"Attempt {attempt}: FACTORED N={N} -> {g} * {N // g}!")
        break
```

```output
Attempt 2: FACTORED N=192649 -> 503 * 383!
```

*(Note: **Rabin–Williams** with structured OAEP-like padding prevents the oracle leak, though modern systems use ML-KEM/RSA-OAEP instead.)*

### Check yourself

<details class="answer">
<summary>How many candidate decryptions does a valid Rabin ciphertext $C = M^2 \bmod pq$ have?</summary>

**Four** distinct square roots modulo $N = pq$ (combining $+r_p, -r_p \bmod p$ with $+r_q, -r_q \bmod q$ via the Chinese Remainder Theorem). Structured redundancy selects the intended plaintext.
</details>

<details class="answer">
<summary>How does an attacker factor $N$ if given access to a raw Rabin decryption oracle?</summary>

Pick random $x$, compute $C = x^2 \bmod N$, and ask the oracle to decrypt $C$. Half the time it returns a root $y \not\equiv \pm x \pmod N$, and $\gcd(x - y, N)$ immediately yields a prime factor of $N$.
</details>
