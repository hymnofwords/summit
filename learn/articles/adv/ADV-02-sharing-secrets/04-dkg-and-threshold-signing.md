---
id: ADV-02.04
title: "Distributed Key Generation (DKG) and threshold Schnorr (FROST)"
level: L7
hard: true
prereqs: []
cues: ["DKG", "threshold signing", "FROST", "RFC 9591", "Lagrange coefficient", "no trusted dealer"]
---

Even Shamir + VSS still has **one brief moment of danger**: when a **trusted dealer** creates $s$ and splits it—or when participants reassemble $s$ to sign! **DKG + Threshold Signing** removes *both* single points of failure forever!

### 1. Distributed Key Generation (Joint Pedersen VSS)
- All $n$ participants **each** pick a random secret polynomial $f_i(x)$ with secret $f_i(0) = a_{i,0}$, run Pedersen/Feldman VSS to distribute sub-shares $f_i(j)$ to every peer $j$, and verify commitments!
- Each participant $j$ sums the sub-shares they received: $s_j = \sum_i f_i(j) \bmod q$.
- The **joint secret key** is $s = \sum_i a_{i,0}$, and the **joint public key** is $Y = \prod_i g^{a_{i,0}}$—**yet NOBODY on Earth ever computed or held $s$!**

### 2. Threshold Schnorr Signing (`FROST`, `RFC 9591`)
To sign message $m$ with any subset $S$ of $t$ signers:
1. **Round 1 (nonce commit):** Each signer $i \in S$ picks random nonce $d_i, e_i$, broadcasts commitments $D_i = g^{d_i}, E_i = g^{e_i}$. *(Pre-processed offline in 1-round mode!)*
2. **Round 2 (partial sign):** Compute binding factors $\rho_i$, joint nonce $R = \prod D_i E_i^{\rho_i}$, and challenge $c = H(R, Y, m)$. Each signer $i$ computes their **Lagrange coefficient $\lambda_i$** for subset $S$ and sends partial signature:
   $$z_i = (d_i + e_i \rho_i) + \lambda_i \cdot s_i \cdot c \pmod q$$
3. **Aggregate:** Coordinator sums $z = \sum_{i \in S} z_i \pmod q$!
4. **Verify:** Anyone checks the **completely ordinary Schnorr equation** $g^z \stackrel{?}{=} R \cdot Y^c$!

### Working 2-of-3 Threshold Schnorr in Python

```python
# For learning only: simplified 2-of-3 threshold Schnorr signing (use RFC 9591 FROST in prod!).
import hashlib, secrets

p, q, g = 1019, 509, 4
# Dealer sets up demo 2-of-3 shares (in real life, use DKG so nobody sees s!)
s_true = 321
a1 = secrets.randbelow(q)
Y = pow(g, s_true, p)
shares = {i: (s_true + a1 * i) % q for i in (1, 2, 3)}

def lagrange_coeff(i, subset):
    num, den = 1, 1
    for j in subset:
        if j != i:
            num = (num * (-j)) % q
            den = (den * (i - j)) % q
    return (num * pow(den, -1, q)) % q

# Sign with subset S = {1, 3} ONLY (participant 2 is offline!)
subset = [1, 3]
nonces = {i: secrets.randbelow(q - 1) + 1 for i in subset}
R = 1
for i in subset:
    R = (R * pow(g, nonces[i], p)) % p

msg = "treasury-transfer-100"
c = int.from_bytes(hashlib.sha256(f"{R}|{Y}|{msg}".encode()).digest(), "big") % q

# Each signer contributes partial signature z_i WITHOUT revealing s_i!
z_parts = {i: (nonces[i] + lagrange_coeff(i, subset) * shares[i] * c) % q for i in subset}
z = sum(z_parts.values()) % q

# Verify standard single-key Schnorr equation!
valid = pow(g, z, p) == (R * pow(Y, c, p)) % p
print(f"2-of-3 threshold signature (R={R}, z={z}) valid as normal Schnorr? {valid}")
```

```output
2-of-3 threshold signature (R=..., z=...) valid as normal Schnorr? True
```

*(Note why real `FROST` adds **two** nonces $(d_i, e_i)$ and binding factor $\rho_i$: single-nonce naive Schnorr threshold signing falls to **Wagner's / Drijvers' concurrent-session attack**! Always use full `RFC 9591`!)*

### Check yourself

<details class="answer">
<summary>Why do real-world FROST implementations use TWO nonces (d_i, e_i) and a binding factor rho_i instead of a single nonce?</summary>

To defeat **concurrent-session forgery attacks** (Drijvers et al., 2019 / Benhamouda et al., 2021) where an attacker opens many parallel signing sessions and linearly combines challenges to forge a signature!
</details>
