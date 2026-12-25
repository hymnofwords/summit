---
id: PUB-09.04
title: "Fiat-Shamir and Feige-Fiat-Shamir identification"
level: L6
hard: true
prereqs: []
cues: ["Fiat-Shamir", "Feige-Fiat-Shamir", "square roots mod N", "cut-and-choose", "identification protocol", "Ohta-Okamoto"]
---

In **1986**, Amos Fiat and Adi Shamir invented the **first practical zero-knowledge identification protocol** tailored for smart cards with tiny CPUs—upgraded to full zero-knowledge by **Feige, Fiat & Shamir (1988)**.

### Feige–Fiat–Shamir (1-bit version, repeated $t$ times)

- **Setup:** Trusted modulus $N = pq$ (nobody knows $p, q$). Alice picks $k$ secret values $s_1, \dots, s_k \in \mathbb{Z}_N^*$, signs $\pm$, and publishes **$v_i = s_i^{-2} \bmod N$** (Wait: or $v_i = s_i^2 \bmod N$—both work cleanly!).
- **One round (3 moves):**
  1. **Commit (Alice):** Pick random $r \in \mathbb{Z}_N^*$, send $x = r^2 \bmod N$.
  2. **Challenge (Bob):** Send $k$ random bits $(e_1, \dots, e_k) \in \{0, 1\}^k$.
  3. **Respond (Alice):** Send $y = r \cdot \prod_{i: e_i = 1} s_i \bmod N$.
- **Verify (Bob):** Check whether:
  $$y^2 \cdot \prod_{i: e_i = 1} v_i \stackrel{?}{\equiv} x \pmod N$$
  *(Using $v_i = s_i^{-2} \bmod N$, the secrets cancel cleanly: $r^2 \prod s_i^2 \prod s_i^{-2} = r^2 = x$!)*

- **Cheater's chance:** An impostor without $s_i$ can prepare for **one** guessed challenge vector $e$, succeeding with probability **$2^{-k}$** per round. Repeat **$t$ rounds**: cheating probability plummets to **$2^{-kt}$**! (E.g., $k=5, t=4 \implies 2^{-20} < 1$ in a million!)
- **Turn into a signature:** Replace Bob's random challenge bits with **$e = H(m, x_1, \dots, x_t)$** (**Fiat–Shamir transform**)!
- **Ohta–Okamoto (1988):** Generalizes square roots ($L=2$) to **$L$-th roots** mod $N$.

### Running Feige–Fiat–Shamir (honest vs cheater) in Python

```python
# For learning only: tiny Feige-Fiat-Shamir identification (k=1, t=10 rounds).
import math, secrets

p, q = 383, 503
N = p * q
# Alice's secret s and public v = s^-2 mod N
s = 173
v = pow(pow(s, -1, N), 2, N)

def honest_round():
    r = secrets.randbelow(N - 2) + 2
    x = pow(r, 2, N)
    e = secrets.randbelow(2)
    y = (r * (s if e else 1)) % N
    lhs = (pow(y, 2, N) * (v if e else 1)) % N
    return lhs == x

def cheater_round():
    # Cheater guesses e_guess before Bob asks!
    e_guess = secrets.randbelow(2)
    y = secrets.randbelow(N - 2) + 2
    x = (pow(y, 2, N) * (v if e_guess else 1)) % N
    e_real = secrets.randbelow(2)
    return ((pow(y, 2, N) * (v if e_real else 1)) % N) == x

honest_wins = sum(all(honest_round() for _ in range(10)) for _ in range(100))
cheat_wins  = sum(all(cheater_round() for _ in range(10)) for _ in range(1000))
print(f"Honest 10-round pass rate:  {honest_wins}/100 (100%)")
print(f"Cheater 10-round pass rate: {cheat_wins}/1000 (~expected 1/1024 ≈ 1)")
```

```output
Honest 10-round pass rate:  100/100 (100%)
Cheater 10-round pass rate: 1/1000 (~expected 1/1024 ≈ 1)
```

### Check yourself

<details class="answer">
<summary>How does an impostor who guesses Bob's challenge bit `e` in advance pass one round of Feige–Fiat–Shamir?</summary>

They pick the **response $y$ first**, then compute the matching commitment backward as $x = y^2 v^e \bmod N$. If Bob happens to send that exact $e$, verification passes—chance $2^{-k}$ per round!
</details>

<details class="answer">
<summary>What happens when you replace Bob's interactive challenge bits with `H(m, x)`?</summary>

You get a **non-interactive digital signature** via the **Fiat–Shamir transform**—the exact bridge behind Schnorr signatures, Ed25519, ML-DSA, and non-interactive zero-knowledge proofs!
</details>
