---
id: ADV-02.03
title: "Feldman VSS, Pedersen VSS and proactive secret sharing"
level: L6
hard: true
prereqs: []
cues: ["Feldman VSS", "Pedersen VSS", "verifiable secret sharing", "proactive secret sharing", "share refresh", "cheater detection"]
---

Standard Shamir trusts both the **dealer** (to hand out consistent points from one degree-$(k-1)$ polynomial) and every **shareholder** (not to lie during recovery!). **Verifiable Secret Sharing (`VSS`)** catches both instantly!

### 1. Feldman's VSS (1987)
Using prime-order-$q$ group $G$ with generator $g$, alongside shares $(i, f(i))$, the dealer broadcasts **public commitments to every coefficient** of $f(x) = a_0 + a_1 x + \dots + a_{k-1} x^{k-1}$:

$$C_j = g^{a_j} \qquad (j = 0, 1, \dots, k - 1)$$

Every shareholder $i$ **independently verifies** their share $s_i = f(i)$ **in the exponent**:

$$g^{s_i} \stackrel{?}{=} \prod_{j=0}^{k-1} C_j^{\,i^j}$$

- **Catches fake dealer & fake shares instantly!** No two shares can lie unless they break discrete log!
- **Subtle caveat:** $C_0 = g^s$ *computationally* leaks the public key of $s$ (fine for signing keys—NOT perfectly hiding!).

### 2. Pedersen's VSS (1991)
Upgrades Feldman with a **second generator $h$** (unknown $\log_g h$!) and a random blinding polynomial $b(x) = \sum b_j x^j$:

$$C_j = g^{a_j} h^{b_j}$$

Shareholder $i$ receives $(s_i, t_i) = (f(i), b(i))$ and checks:

$$g^{s_i} h^{t_i} \stackrel{?}{=} \prod_{j=0}^{k-1} C_j^{\,i^j}$$

Result: **unconditionally (perfectly) hiding** + computationally binding!

### 3. Proactive Secret Sharing (Herzberg et al., 1995)
What if a patient hacker steals 1 share in January, 1 share in March, and 1 share in June? **Proactive refresh** defeats mobile adversaries **without changing the secret $s$**!
- Generate a random **zero-constant polynomial** $\delta(x) = 0 + r_1 x + \dots + r_{k-1} x^{k-1}$ ($\delta(0) = 0$!).
- Every shareholder adds $\delta(i)$ to their old share: $s_i' = s_i + \delta(i) \bmod q$!
- **Magic:** $f'(0) = f(0) + \delta(0) = s + 0 = s$ — the secret stays identical, **yet all old shares stolen before refresh become completely useless**!

### Catching a lying shareholder with Feldman VSS in Python

```python
# For learning only: Feldman VSS catches a corrupted/malicious share immediately!
import secrets

p, q, g = 1019, 509, 4  # p = 2q + 1, ord(g) = q
secret = 299
k, n = 3, 5
coeffs = [secret] + [secrets.randbelow(q) for _ in range(k - 1)]

# Public commitments C_j = g^(a_j) mod p
commitments = [pow(g, a, p) for a in coeffs]

def eval_poly(c, x):
    return sum(a * pow(x, j, q) for j, a in enumerate(c)) % q

def feldman_verify(i, s_i):
    lhs = pow(g, s_i, p)
    rhs = 1
    for j, Cj in enumerate(commitments):
        rhs = (rhs * pow(Cj, pow(i, j, q), p)) % p
    return lhs == rhs

shares = [(i, eval_poly(coeffs, i)) for i in range(1, n + 1)]
print("Honest share 2 valid?   ", feldman_verify(*shares[1]))
print("Tampered share 2 valid? ", feldman_verify(shares[1][0], (shares[1][1] + 1) % q))
```

```output
Honest share 2 valid?    True
Tampered share 2 valid?  False
```

### Check yourself

<details class="answer">
<summary>How does proactive secret sharing invalidate previously stolen shares without changing the master secret?</summary>

Each refresh epoch adds shares of a **fresh random degree-$(k-1)$ polynomial whose constant term is `0`** ($\delta(0) = 0$). The new shares interpolate to the exact same $s = f(0) + 0$, yet old shares cannot be mixed with new shares!
</details>

<details class="answer">
<summary>What privacy upgrade does Pedersen VSS provide over Feldman VSS?</summary>

Feldman broadcasts $C_0 = g^s$, which leaks $s$ to an unbounded (or quantum) attacker. Pedersen blinds every commitment as $C_j = g^{a_j} h^{b_j}$, achieving **information-theoretic (perfect) hiding**!
</details>
