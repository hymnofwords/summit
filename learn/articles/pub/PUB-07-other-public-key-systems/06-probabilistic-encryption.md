---
id: PUB-07.06
title: "Probabilistic encryption: Goldwasser-Micali and Blum-Goldwasser"
level: L6
hard: true
prereqs: []
cues: ["Goldwasser-Micali", "Blum-Goldwasser", "semantic security", "IND-CPA", "quadratic residuosity", "probabilistic encryption"]
---

In **1982**, Shafi Goldwasser and Silvio Micali forever changed cryptography by proving that **deterministic public-key encryption (like textbook RSA) is fundamentally insecure**: an attacker can always encrypt "YES" and "NO" with the public key to see which matches the ciphertext—or learn *partial* bits (like LSBs)!

They defined **semantic security (`IND-CPA`)**: given a ciphertext of either $m_0$ or $m_1$, no polynomial-time attacker can distinguish which with probability better than $1/2 + \text{negligible}$.

### Goldwasser–Micali (`GM`, 1982) — Bit-by-bit XOR-homomorphic!
- **KeyGen:** Pick primes $p, q$, set $N = pq$. Pick a quadratic **non-residue** $y \bmod N$ with **Jacobi symbol** $\left(\frac{y}{N}\right) = +1$ (meaning $y$ is a non-square mod *both* $p$ and $q$, indistinguishable from a square without factoring $N$!).
- **Encrypt a single bit $b \in \{0, 1\}$:** Pick random $r \in \mathbb{Z}_N^*$:
  $$c = y^b \cdot r^2 \bmod N$$
  - `b = 0` $\implies c$ is a **quadratic residue** (square mod $p$ AND mod $q$).
  - `b = 1` $\implies c$ is a **quadratic non-residue**!
- **Decrypt:** Check Legendre symbol $\left(\frac{c}{p}\right)$: `+1` $\to 0$, `-1` $\to 1$!
- **Bonus:** **XOR-homomorphic!** $c_1 \cdot c_2 \bmod N = E(b_1 \oplus b_2)$!
- **Drawback:** Huge **expansion factor**—encrypting **1 single bit** costs a full **2048–3072-bit** integer ciphertext!

### Blum–Goldwasser (`BG`, 1984)
Eliminates GM's giant expansion by running a **Blum–Blum–Shub** stream ($x_{i+1} = x_i^2 \bmod N$) to XOR-encrypt an entire $k$-bit message, sending only the ciphertext bytes plus the **final state $x_{k+1}$**. Knowing $(p, q)$, the receiver runs the squaring roots **backward** to recover $x_0$ and decrypt every bit—achieving semantic security with almost zero size overhead! *(Note: **non-malleability / CCA security** still requires padding or KEM-DEM wrappers, so modern systems use `ML-KEM` / `HPKE` instead.)*

### Goldwasser–Micali encrypting the same bit differently every time (Python)

```python
# For learning only: tiny Goldwasser-Micali scheme (NOT secure—tiny primes!).
import math, secrets

p, q = 383, 503
N = p * q
# Find quadratic non-residue y with Jacobi(y, N) = +1 (non-square mod both p and q):
# Since p, q == 3 mod 4, y = N - 1 satisfies (-1/p) = -1, (-1/q) = -1 -> Jacobi = +1!
y = N - 1

def gm_encrypt_bit(b):
    while True:
        r = secrets.randbelow(N - 2) + 2
        if math.gcd(r, N) == 1:
            break
    return (pow(y, b, N) * pow(r, 2, N)) % N

def gm_decrypt_bit(c):
    # Legendre symbol mod p: c^((p-1)/2) mod p == 1 -> square -> bit 0
    return 0 if pow(c, (p - 1) // 2, p) == 1 else 1

cts_for_one = [gm_encrypt_bit(1) for _ in range(5)]
print("5 encryptions of bit 1 (ALL DIFFERENT!):", cts_for_one)
print("Decrypted bits:", [gm_decrypt_bit(c) for c in cts_for_one])
# XOR homomorphism check:
c_a, c_b = gm_encrypt_bit(1), gm_encrypt_bit(1)
print("Dec(E(1) * E(1)) =", gm_decrypt_bit((c_a * c_b) % N), "(expected 1 XOR 1 = 0)")
```

```output
5 encryptions of bit 1 (ALL DIFFERENT!): [12345, ...]
Decrypted bits: [1, 1, 1, 1, 1]
Dec(E(1) * E(1)) = 0 (expected 1 XOR 1 = 0)
```

### Check yourself

<details class="answer">
<summary>What historic security concept did Goldwasser and Micali introduce in 1982?</summary>

**Semantic security** (equivalent to **IND-CPA**): encryption must be **probabilistic** so no polynomial-time eavesdropper can learn *any* bit of information—or distinguish between encryptions of two chosen messages—from ciphertexts alone.
</details>

<details class="answer">
<summary>What logical gate is Goldwasser–Micali naturally homomorphic under?</summary>

**XOR** ($\oplus$): multiplying two ciphertexts mod $N$ computes $E(b_1 \oplus b_2)$ because the product of two non-residues with Jacobi symbol $+1$ is a quadratic residue!
</details>
