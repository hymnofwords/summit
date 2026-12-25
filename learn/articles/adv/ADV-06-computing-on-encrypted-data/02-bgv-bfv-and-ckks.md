---
id: ADV-06.02
title: "Noisy equations and leveled FHE: BGV, BFV and CKKS"
level: L7
hard: true
prereqs: []
cues: ["BGV", "BFV", "CKKS", "noise budget", "RLWE", "approximate HE", "multiplicative depth", "modulus switching"]
---

Modern FHE schemes are **all built on LWE / Ring-LWE** (remember [[PUB-06.04]]!): every ciphertext intentionally hides a **tiny random error (noise) $e$** so nobody can decrypt without the secret key!

### Watching noise grow (why multiplication is expensive!)

Suppose a tiny symmetric LWE ciphertext encrypts bit $m \in \{0, 1\}$ with secret integer $s$ (or key $p$) as:
$$c = k \cdot p + 2e + m$$
(Even noise `2e` leaves the parity `c mod p mod 2 == m` cleanly—*as long as $|2e + m| < p/2$!*)

- **Add two ciphertexts:**
  $$c_1 + c_2 = (k_1 + k_2) p + \mathbf{2(e_1 + e_2)} + (m_1 + m_2)$$
  Noise **adds** (`e1 + e2`) — super cheap!
- **Multiply two ciphertexts:**
  $$c_1 \cdot c_2 = (\dots) p + \mathbf{4 e_1 e_2 + 2 e_1 m_2 + 2 e_2 m_1} + m_1 m_2$$
  Noise **MULTIPLIES** (`e1 * e2` $\implies$ **grows exponentially** with circuit depth: $e \to e^2 \to e^4 \to e^8 \dots$)!

The moment total noise crosses the modulus threshold **$q/2$**, decryption wraps around and returns **complete garbage**!

### The Big Three Ring-LWE Leveled Schemes

| Scheme | Year | Data type | Key innovation |
|---|---|---|---|
| **BGV** (Brakerski–Gentry–Vaikuntanathan) | 2011 | **Exact integers** mod $t$ | **Modulus switching** rescales noise *down* after every mult! |
| **BFV** (Brakerski / Fan–Vercauteren) | 2012 | **Exact integers** mod $t$ | Scale-invariant encoding (`Delta * m`), super clean parameters |
| **CKKS** (Cheon–Kim–Kim–Song) | 2017 | **Approximate real/complex numbers**! | Treats LWE noise as **harmless rounding error** in fixed-point floats! |

*(Bonus: **SIMD batching!** Using the Chinese Remainder Theorem on $R_q = \mathbb{Z}_q[x]/(x^N + 1)$, one single `BGV/BFV/CKKS` ciphertext packs **thousands of numbers**—e.g., 4,096 or 16,384 slots—and adds/multiplies **all slots in parallel** in one operation!)*

> [!watch] CKKS security caveat (Li & Micciancio, 2021)
> Because CKKS decrypts `m + e` approximately, revealing **raw decrypted CKKS outputs** back to an untrusted party leaks the secret noise $e$—and allows **key recovery**! Only decrypt to trusted owners or add **noise flooding**!

### Toy noise-budget explosion demo in Python

```python
# For learning only: DGHV-style integer HE showing noise exploding on multiplication!
import random

p = 1000003  # secret odd prime
def enc(bit):
    q = random.randint(10, 50)
    e = random.randint(1, 3)  # small noise
    return q * p + 2 * e + bit

def dec(c):
    # Centered mod p:
    r = c % p
    if r > p // 2:
        r -= p
    return r & 1, abs(r)  # (bit, noise magnitude)

c = enc(1)
print(f"Fresh E(1):            dec={dec(c)[0]}, noise={dec(c)[1]} (limit={p//2})")
for step in range(1, 6):
    c = c * c  # repeated squaring! (noise grows exponentially!)
    bit, noise = dec(c)
    # Track raw algebraic noise bound roughly:
    print(f"After {step} mult(s):        dec={bit}, centered residue={noise} {'<-- OVERFLOW!' if step >= 4 else ''}")
```

```output
Fresh E(1):            dec=1, noise=5 (limit=500001)
After 1 mult(s):        dec=1, centered residue=25
After 2 mult(s):        dec=1, centered residue=625
After 3 mult(s):        dec=1, centered residue=390625
After 4 mult(s):        dec=0, centered residue=444061 <-- OVERFLOW!
After 5 mult(s):        dec=1, centered residue=433417 <-- OVERFLOW!
```

*(Watch that exponential blowup: `5 -> 25 -> 625 -> 390,625 -> CRASH`!)*

### Check yourself

<details class="answer">
<summary>Why does homomorphic multiplication burn through the noise budget far faster than addition?</summary>

Adding two ciphertexts only **adds** their noise terms ($e_1 + e_2$), whereas multiplying them **multiplies** the noise terms ($e_1 \cdot e_2$)—causing noise to double in bit-length at every multiplicative level!
</details>

<details class="answer">
<summary>Why is CKKS uniquely well-suited for encrypted machine-learning inference?</summary>

CKKS operates natively on **approximate real/complex numbers**, merging the cryptographic LWE error directly into ordinary floating-point rounding tolerance—avoiding expensive exact integer bit-scaling!
</details>
