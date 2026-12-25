---
id: PUB-07.03
title: "ElGamal and Paillier (homomorphic workhorses)"
level: L5
hard: false
prereqs: []
cues: ["ElGamal", "Paillier", "additive homomorphism", "multiplicative homomorphism", "DDH", "composite residuosity", "malleability"]
---

### ElGamal encryption (Taher Elgamal, 1985)

Built on Diffie–Hellman in a cyclic group $G$ of prime order $q$ (finite field $\mathbb{Z}_p^*$ or elliptic curve!) with generator $g$:
- **KeyGen:** Secret $x \in \mathbb{Z}_q$, public key $h = g^x$.
- **Encrypt($m$):** Pick a **fresh random nonce** $r \in \mathbb{Z}_q$ every time! Output:
  $$(c_1, c_2) = (g^r,\; m \cdot h^r)$$
- **Decrypt:** Compute $m = c_2 \cdot (c_1^x)^{-1}$!
- **Semantic security:** Probabilistic—encrypting the same message twice yields completely different ciphertexts (under the **Decisional Diffie–Hellman, DDH**, assumption!).
- **Homomorphism:**
  - *Standard ElGamal* is **multiplicatively homomorphic**: $(g^{r_1}, m_1 h^{r_1}) \cdot (g^{r_2}, m_2 h^{r_2}) = (g^{r_1+r_2}, (m_1 m_2) h^{r_1+r_2})$!
  - *Exponential ElGamal* encrypts $g^m$ instead of $m$, making it **additively homomorphic** (great for tallying small e-voting counts like Helios—see [[ADV-07.03]]!).
  - **Warning:** Because it is malleable, **raw ElGamal is NOT CCA-secure!** (Anyone can double $m$ to $2m$ by multiplying $c_2$ by 2 without knowing $x$!)

### Paillier cryptosystem (Pascal Paillier, 1999)

The gold standard for **native additive homomorphic encryption** over large integers $\mathbb{Z}_N$ (without needing a discrete-log lookup at the end!):
- **KeyGen:** Pick primes $p, q$ of equal length; set $N = pq$ and $\lambda = \operatorname{lcm}(p-1, q-1)$. With standard choice **$g = N + 1$**, note the magic binomial shortcut modulo $N^2$:
  $$(1 + N)^m \equiv 1 + mN \pmod{N^2}!$$
  Let $L(u) = (u - 1) / N$. Private key = $(\lambda, \mu)$ where $\mu = \lambda^{-1} \bmod N$ (for $g = N+1$).
- **Encrypt($m \in \mathbb{Z}_N$):** Pick random $r \in \mathbb{Z}_N^*$. Compute:
  $$c = g^m \cdot r^N \bmod N^2$$
- **Decrypt($c$):**
  $$m = L(c^{\lambda} \bmod N^2) \cdot \mu \bmod N$$
- **Additive Homomorphism:**
  - **Add two encrypted values:** $E(m_1) \cdot E(m_2) \bmod N^2 = E(m_1 + m_2 \bmod N)$!
  - **Multiply encrypted value by a public constant $k$:** $E(m)^k \bmod N^2 = E(k \cdot m \bmod N)$!

### Working Paillier additive homomorphism in Python

```python
# For learning only: tiny Paillier cryptosystem demonstrating encrypted addition!
# (Real Paillier needs >= 3072-bit modulus N and is quantum-vulnerable via Shor.)
import math, secrets

p, q = 61, 53  # toy primes
N = p * q
N2 = N * N
lam = math.lcm(p - 1, q - 1)
g = N + 1
mu = pow(lam, -1, N)

def paillier_enc(m):
    while True:
        r = secrets.randbelow(N - 1) + 1
        if math.gcd(r, N) == 1:
            break
    return (pow(g, m, N2) * pow(r, N, N2)) % N2

def paillier_dec(c):
    u = pow(c, lam, N2)
    return (((u - 1) // N) * mu) % N

c1 = paillier_enc(42)
c2 = paillier_enc(58)
c_sum = (c1 * c2) % N2            # Encrypt(42 + 58) WITHOUT decrypting!
c_scaled = pow(c1, 3, N2)         # Encrypt(3 * 42) WITHOUT decrypting!

print("Dec(E(42) * E(58)) =", paillier_dec(c_sum), "(expected 100)")
print("Dec(E(42)^3)       =", paillier_dec(c_scaled), "(expected 126)")
```

```output
Dec(E(42) * E(58)) = 100 (expected 100)
Dec(E(42)^3)       = 126 (expected 126)
```

### Check yourself

<details class="answer">
<summary>How do you compute an encryption of `m1 + m2` given two Paillier ciphertexts `E(m1)` and `E(m2)`?</summary>

Simply **multiply** the two ciphertexts modulo $N^2$: $E(m_1) \cdot E(m_2) \bmod N^2 = g^{m_1 + m_2} (r_1 r_2)^N \bmod N^2 = E(m_1 + m_2 \bmod N)$.
</details>

<details class="answer">
<summary>What happens if you reuse the random nonce $r$ when encrypting two messages with ElGamal?</summary>

The masking factor $h^r$ repeats! Knowing one plaintext $m_1$ immediately lets an attacker recover $h^r = c_2 / m_1$ and decrypt the second ciphertext $m_2 = c_2' / h^r$.
</details>
