---
id: SYM-07.03
title: "Boomerang, impossible, integral, biclique, algebraic and side-channel attacks"
level: L7
hard: true
prereqs: []
cues: ["boomerang", "impossible differential", "integral cryptanalysis", "square attack", "slide attack", "meet-in-the-middle", "biclique", "algebraic attack", "side-channel"]
---

Beyond differential and linear trails, cryptanalysts invented an entire toolbox of structural attacks. Modern ciphers must survive *all* of them.

### 1. Boomerang attack (Wagner, 1999)

Sometimes a cipher resists a long differential trail, yet has two **short** high-probability differentials:
- Top half $E_0$: $\Delta \to \Delta^*$ with probability $p$
- Bottom half $E_1$: $\nabla \to \nabla^*$ with probability $q$

A **boomerang** sends a **quartet** of adaptive chosen plaintexts and ciphertexts:
1. Encrypt $P_1$ and $P_2 = P_1 \oplus \Delta$ to get $C_1, C_2$.
2. Shift both ciphertexts by $\nabla$: $C_3 = C_1 \oplus \nabla$, $C_4 = C_2 \oplus \nabla$.
3. **Decrypt** $C_3, C_4$ to get $P_3, P_4$.
4. Check if $P_3 \oplus P_4 = \Delta$!

When both forward pairs hit $E_0$ (probability $p^2$) and both backward pairs hit $E_1^{-1}$ (probability $q^2$), the middle XOR difference cancels automatically! Overall probability is roughly **$p^2 q^2$**—far beating $2^{-n}$ when $p$ and $q$ are large. **Amplified/rectangle** variants convert it to non-adaptive chosen plaintext.

### 2. Impossible differential cryptanalysis (Biham, Biryukov, Shamir, 1998)

Instead of looking for a trail with *high* probability, find a transition with probability **strictly zero** (usually by **miss-in-the-middle**: meeting two probability-1 truncated differentials whose middle states contradict each other!).

Then **sieve out** wrong keys: any candidate outer subkey that maps an observed $(P, C)$ pair into the impossible transition is **guaranteed to be wrong** and discarded forever. Famous targets: **31-round Skipjack** and **7-round AES-128**.

### 3. Integral / Square cryptanalysis (Daemen, Knudsen, Rijmen, 1997)

Encrypt a structured **$\Lambda$-set** of 256 plaintexts where one byte takes **all 256 values** (`A` = Active) and all other bytes stay **constant** (`C` = Constant). Follow four byte states:
- **A (All):** every byte value occurs equally often.
- **C (Constant):** same value in every text.
- **B (Balanced):** XOR sum across all 256 texts equals `0x00`.
- **U (Unknown):** no guarantee.

After 3 rounds of AES, every byte is still **Balanced** (XOR = 0)—a probability-1 distinguisher that easily recovers the 4th-round key and extends to **6–7 rounds** of AES!

### 4. Slide attacks (Biryukov & Wagner, 1999)

If a cipher uses identical round functions and repeating/periodic round keys ($E = F^r$), the number of rounds becomes **irrelevant**! Find a **slid pair** $(P, P')$ such that $P' = F(P)$ (cost: $\approx 2^{n/2}$ known plaintexts by birthday paradox). Then $C' = F(C)$ holds simultaneously, letting the attacker peel off the single round $F$ directly regardless of whether $r = 10$ or $r = 1{,}000$!

### 5. Related-key, truncated, higher-order, and differential–linear attacks

- **Related-key attacks:** Query $E_K$ and $E_{K \oplus \Delta K}$. Devastating against weak key schedules (**TEA**, **RC4/WEP**, full **AES-256** has related-key distinguishers at $2^{99.5}$—irrelevant for single-key TLS, critical for ciphers used as hash compression functions!).
- **Truncated differentials:** Track only *which bytes are zero/non-zero* instead of exact differences.
- **Differential–linear (Hellman & Langford, 1994):** Glue a differential trail on top of a linear approximation on bottom.
- **Higher-order differentials:** Measure differences-of-differences over an affine subspace; kills low algebraic degree ciphers.

### 6. Meet-in-the-middle (MITM) and Biclique attacks

- **MITM** splits a cipher into two halves using independent subkey subsets and finds a colliding internal state via table lookup.
- **Biclique cryptanalysis** (Bogdanov, Khovratovich, Rechberger, 2011) attaches a tiny bipartite graph (*biclique*) of independent key variations to a MITM attack. It produced the famous **first full-round AES key-recovery attacks**:
  - AES-128: **$2^{126.1}$** (vs $2^{128}$ brute force—barely a $3.7\times$ speedup!)
  - AES-192: **$2^{189.7}$**
  - AES-256: **$2^{254.4}$**
  These remain completely **unusable in practice**, proving AES's extraordinary margin!

### 7. Algebraic attacks & side-channel reality

- **Algebraic attacks** (XL, XSL, Gröbner bases) encode encryption as a sparse multivariate polynomial system over $\text{GF}(2)$ or $\text{GF}(2^8)$ and try to solve for key bits from a handful of known plaintexts. While powerful against low-degree ciphers (and relevant to ZK-friendly ciphers like MiMC/Poseidon if under-rounded), standard AES resists known algebraic solvers.
- **Side-channel attacks (SCA):** While cryptanalysts fight over $2^{126}$ vs $2^{128}$, real deployments fall in **milliseconds** to:
  - **Cache-timing attacks** (table-lookup AES leaking S-box indices via CPU cache lines).
  - **Differential Power Analysis (DPA)** and **EM emanations** (reading secret bits from smart-card current spikes).
  - **Fault injection** (clock/voltage glitches triggering Differential Fault Analysis, recovering an AES-128 key from **2 faulty ciphertexts**!).

### Toy slide attack in Python

```python
# For learning only: slide attack breaking a 64-round cipher with identical round keys!
import random

SBOX = [0xC, 0x5, 0x6, 0xB, 0x9, 0x0, 0xA, 0xD, 0x3, 0xE, 0xF, 0x8, 0x4, 0x7, 0x1, 0x2]

def one_round(x, k):
    L, R = (x >> 4) & 0xF, x & 0xF
    return (R << 4) | (L ^ SBOX[R ^ k])

def encrypt_64_rounds(p, k):
    s = p
    for _ in range(64):  # Even 64 rounds cannot stop a slide attack!
        s = one_round(s, k)
    return s

secret_k = 0xA
# Collect a small pool of known (P, C) pairs (8-bit block => birthday bound ~16)
pool = {p: encrypt_64_rounds(p, secret_k) for p in range(256)}
# Test each pair candidate for a slid relation: P' == F(P, k) AND C' == F(C, k)
for k_guess in range(16):
    hits = 0
    for p in range(30):
        p_next = one_round(p, k_guess)
        if pool[p_next] == one_round(pool[p], k_guess):
            hits += 1
    if hits >= 20:
        print(f"Candidate k={k_guess:x} matched {hits}/30 slid pairs!")
```

```output
Candidate k=a matched 30/30 slid pairs!
```

Even 64 rounds (or 64,000!) collapse instantly when the round key repeats without asymmetric round constants.

### Check yourself

<details class="answer">
<summary>How does an impossible-differential attack recover the secret key?</summary>

It uses a middle transition of probability **strictly zero**. Any candidate outer subkey that causes an observed plaintext–ciphertext pair to hit that forbidden transition is guaranteed wrong and eliminated.
</details>

<details class="answer">
<summary>Why is the famous biclique attack on full AES-128 ($2^{126.1}$) not a practical threat?</summary>

It saves less than 2 bits over exhaustive search ($2^{128}$), still requiring astronomically more energy and computation than could ever be built.
</details>
