---
id: SYM-11.05
title: "Provably secure generators (Blum-Micali, RSA, Blum-Blum-Shub)"
level: L6
hard: true
prereqs: []
cues: ["Blum-Blum-Shub", "BBS", "Blum-Micali", "RSA PRG", "Shamir PRG", "Maurer", "Rip van Winkle", "provable PRG"]
---

Can a stream cipher be **proven** indistinguishable from true randomness—assuming a single classic number-theory problem is hard? Yes!

### 1. Blum–Micali (1984)
Pick a large prime $p$ and generator $g$. Starting from secret seed $x_0$:
$$x_{i+1} = g^{x_i} \bmod p, \qquad z_i = [x_i < (p-1)/2]$$
Predicting the next bit $z_{i+1}$ reduces cleanly to solving the **discrete logarithm problem** mod $p$.

### 2. Blum–Blum–Shub (`BBS`, 1986)
Pick a **Blum integer** $N = p \cdot q$ where $p \equiv q \equiv 3 \pmod 4$. Pick seed $s$ coprime to $N$, set $x_0 = s^2 \bmod N$, and iterate:
$$x_{i+1} = x_i^2 \bmod N, \qquad z_i = x_i \bmod 2 \text{ (the LSB!)}$$
- **Theorem (Blum, Blum, Shub; Alexi–Chor–Goldreich–Schnorr):** Distinguishing the next bit from random is **as hard as factoring $N$** (quadratic residuosity assumption)!
- **Fun bonus (random access via $\phi(N)$):** Anyone knowing the secret factors $(p, q)$ can jump directly to step $i$ via:
  $$x_i = x_0^{\,2^i \bmod \lambda(N)} \bmod N$$
- **Why nobody uses BBS for TLS:** Producing **1 single bit** requires a full **3072-bit modular squaring**—roughly **1,000,000× slower** than ChaCha20! Plus Shor's quantum algorithm factors $N$!

### Toy Blum–Blum–Shub in Python

```python
# For learning only: tiny Blum-Blum-Shub PRG (NOT secure—tiny primes!).
p, q = 383, 503  # Both == 3 (mod 4) -> Blum primes
N = p * q
seed = 101355
x = pow(seed, 2, N)

bits = []
for _ in range(24):
    x = pow(x, 2, N)
    bits.append(str(x & 1))

print(f"N = {p} * {q} = {N}")
print("BBS output bits:", "".join(bits))
```

```output
N = 383 * 503 = 192649
BBS output bits: 010011101100111000100101
```

### Bounded-storage & randomized ciphers
- **Rip van Winkle cipher (Massey & Ingemarson, 1985):** Sender and receiver share a tiny secret index into an astronomically long random tape; security holds with no unproven math assumptions—purely impractical bandwidth.
- **Maurer's cipher (1992):** Provably secure in the **bounded-storage model** assuming an attacker cannot record an entire public multi-terabyte random broadcast.

### Comparing provable PRGs vs practical symmetric CSPRNGs

| Generator | Security basis | Output per step | Relative speed (CPU) | Quantum status |
|---|---|---|---|---|
| **Blum–Micali (1984)** | Discrete log mod $p$ | 1 bit (or $O(\log\log p)$) | ~1,000,000× slower | Broken by Shor |
| **Blum–Blum–Shub (1986)** | Factoring / QR mod $N$ | 1 bit (LSB) | ~1,000,000× slower | Broken by Shor |
| **RSA PRG (ACGS)** | RSA assumption | 1–few bits | ~500,000× slower | Broken by Shor |
| **ChaCha20 / AES-CTR DRBG** | Practical symmetric analysis | **512 / 128 bits** | **> 2–10 GB/s** | **Safe** (256-bit key!) |

*(One subtle trap in **BBS**: you **cannot** safely pull out the lower half of bits of $x_i$ to speed it up without carefully matching the proven Alexi–Chor–Goldreich–Schnorr bound of $O(\log \log N)$ least-significant bits—for a 3072-bit modulus, that's barely ~11 bits per squaring! And notice the **tightness problem**: concrete reduction proofs often lose factors of $n^2$ or $\varepsilon^{-2}$, meaning you need even **larger** moduli than standard RSA to match 128-bit concrete security!)*

### Check yourself

<details class="answer">
<summary>What hardness assumption underpins the Blum–Blum–Shub generator?</summary>

The **Quadratic Residuosity** assumption modulo a Blum integer $N = pq$ (with $p \equiv q \equiv 3 \pmod 4$), which reduces to the hardness of **integer factoring**.
</details>

<details class="answer">
<summary>Why is BBS practically unused for encrypting network traffic?</summary>

It generates only **1 bit** (or $O(\log \log N)$ bits) per full multi-thousand-bit modular squaring—orders of magnitude slower than AES or ChaCha20—and would also break under a large quantum computer running Shor's algorithm.
</details>
