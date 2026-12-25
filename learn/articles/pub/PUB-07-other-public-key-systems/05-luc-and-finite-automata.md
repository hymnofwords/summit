---
id: PUB-07.05
title: "LUC and finite-automata public-key systems"
level: L6
hard: false
prereqs: []
cues: ["LUC", "Lucas sequence", "finite automata", "FAPK", "historical public-key"]
---

A brief museum detour through two clever 1980s–1990s alternatives that never displaced RSA or ECC:

- **LUC (Smith & Lennon, 1993):** Replaces modular exponentiation $M^e \bmod N$ in RSA with **Lucas sequences** $V_e(M, 1) \bmod N$ defined by the recurrence $V_0 = 2,\; V_1 = P,\; V_k = P V_{k-1} - V_{k-2} \pmod N$.
  - *Promise:* Claimed resistance against certain low-exponent/sub-exponential attacks.
  - *Reality:* Bleichenbacher, Bosma & Lenstra (1995) showed LUC has the **same sub-exponential NFS complexity as factoring** (its group order is $(p \pm 1)(q \pm 1)$, broken cleanly by factoring $N$!), and is slower/less flexible than RSA. **Status: Obsolete.**
- **Finite Automata Public Key (`FAPK`, Tao Renji, 1984):** Uses compositions of weakly invertible finite-state transducers (`M0`, `M1`) as the trapdoor. While mathematically creative, multiple variants suffered algebraic state-recovery attacks and never reached industrial vetting. **Status: Obsolete.**

### Worked numerical example: LUC encryption and decryption

Pick tiny primes $p = 11,\; q = 17 \implies N = 187$, message $M = 5$, and public exponent $e = 5$ (since $\gcd(3, 48) = 3$ isn't invertible!).

1. **Compute Lucas sequence $V_k(5, 1) \bmod 187$:**
   - $V_0 = 2,\; V_1 = 5$
   - $V_2 = 5 \cdot V_1 - V_0 = 25 - 2 = 23$
   - $V_3 = 5 \cdot V_2 - V_1 = 115 - 5 = 110$
   - $V_4 = 5 \cdot V_3 - V_2 = 550 - 23 = 527 \equiv 153 \pmod{187}$
   - $V_5 = 5 \cdot V_4 - V_3 = 765 - 110 = 655 \equiv \mathbf{94} \pmod{187}$ → Ciphertext $C = 94$!
2. **Compute the private key $d$ using the Jacobi signs of $\Delta = C^2 - 4 \bmod N$:**
   Notice the discriminant of $x^2 - C x + 1$ is $\Delta = 94^2 - 4 = 8832 \equiv 43 \pmod{187}$. Depending on whether $\left(\frac{\Delta}{p}\right) = \pm 1$, the period of the Lucas sequence modulo $p$ divides **$p - 1$** (when $\Delta$ is a square mod $p$) or **$p + 1$** (when $\Delta$ is a non-square mod $p$)!
   - Modulo $11$: $43 \equiv 10 \pmod{11}$ (non-square $\implies$ period divides $11 + 1 = 12$).
   - Modulo $17$: $43 \equiv 9 = 3^2 \pmod{17}$ (square $\implies$ period divides $17 - 1 = 16$).
   - Combined period: $S(N) = \operatorname{lcm}(12, 16) = 48$!
   - Private exponent: $d = e^{-1} \bmod 48 = 5^{-1} \bmod 48 = \mathbf{29}$!

### Verifying LUC with Python (`e = 5`)

```python
# For learning only: tiny LUC encryption/decryption using Lucas sequences V_k(P, 1) mod N.
def lucas_v(P, k, N):
    # Fast double-and-add ladder for V_k(P, 1) mod N
    if k == 0: return 2 % N
    if k == 1: return P % N
    v0, v1 = 2 % N, P % N
    for bit in bin(k)[2:]:
        if bit == "0":
            v1 = (v0 * v1 - P) % N
            v0 = (v0 * v0 - 2) % N
        else:
            v0 = (v0 * v1 - P) % N
            v1 = (v1 * v1 - 2) % N
    return v0

def legendre(a, p):
    v = pow(a % p, (p - 1) // 2, p)
    return -1 if v == p - 1 else v

import math
p, q, M, e = 11, 17, 5, 5
N = p * q
C = lucas_v(M, e, N)
delta = (C * C - 4) % N
S = math.lcm(p - legendre(delta, p), q - legendre(delta, q))
d = pow(e, -1, S)
recovered = lucas_v(C, d, N)
print(f"Ciphertext C={C}, Lucas period S={S}, d={d}, Decrypted M={recovered}")
```

```output
Ciphertext C=94, Lucas period S=48, d=29, Decrypted M=5
```

### Why LUC lost to RSA (and both lose to Shor)

| Feature | RSA | LUC (1993) |
|---|---|---|
| Core operation | $M^e \bmod N$ | $V_e(M, 1) \bmod N$ |
| Hardness | Factoring $N = pq$ (NFS) | Factoring $N = pq$ (NFS — **identical!**) |
| Multiplicative trapdoor | Yes (works with blinding) | **No** (no trivial $V_e(a) V_e(b) = V_e(ab)$) |
| Decryption exponent | **Fixed** $d = e^{-1} \bmod \lambda(N)$ | Depends on ciphertext's Jacobi symbol $\Delta$! |
| Quantum safety | Broken by Shor | Broken by Shor |

### Check yourself

<details class="answer">
<summary>What happens to LUC's security if an attacker factors its public modulus $N = pq$?</summary>

It breaks completely, just like RSA—knowing $p$ and $q$ yields the Lucas group period $\operatorname{lcm}(p \pm 1, q \pm 1)$, letting the attacker compute the private decryption multiplier $d$ directly.
</details>

<details class="answer">
<summary>Why is LUC slightly clumsier to implement for decryption than RSA?</summary>

In RSA, one single decryption exponent $d$ works for *every* ciphertext. In LUC, the group order $(p \pm 1)(q \pm 1)$ depends on the **Jacobi sign of the ciphertext discriminant** $\Delta = C^2 - 4$, so the decryptor must evaluate Legendre symbols mod $p$ and $q$ (or precompute four possible inverses) per message!
</details>
