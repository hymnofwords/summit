---
id: ADV-03.03
title: "Definitions, simulation, Sigma protocols and Fiat-Shamir NIZK"
level: L6
hard: true
prereqs: []
cues: ["completeness", "soundness", "simulation paradigm", "HVZK", "Sigma protocol", "Fiat-Shamir", "weak Fiat-Shamir", "NIZK", "perfect vs computational ZK"]
---

### The three formal axioms & the Simulation Paradigm

1. **Completeness:** Honest $(P, V)$ accepts with probability $1$ (or $1 - \text{negl}$).
2. **Soundness:** Any cheating prover $P^*$ fails to convince honest $V$ on a false statement (error $\le \text{negl}$). *Proof of Knowledge* strengthens this: if $P^*$ succeeds, a **Knowledge Extractor** can recover the secret witness $w$!
3. **Zero-Knowledge (Simulation Paradigm):** There exists a polynomial-time **Simulator $S$** that—**without knowing the secret witness $w$**—generates fake transcripts `(a, e, z)` indistinguishable from real interactions!
   - **Perfect ZK:** Identical probability distribution.
   - **Statistical ZK:** Statistically negligible distance.
   - **Computational ZK:** Indistinguishable to polynomial-time verifiers.

*(Intuition: if Victor could generate the exact same transcript **by himself** using $S$, then talking to Peggy could not possibly have taught him anything new!)*

### Sigma ($\Sigma$) Protocols & Special Soundness

A **$\Sigma$-protocol** is any 3-move public-coin proof: **`Commit (a) -> Challenge (e) -> Response (z)`**:
- **Special Soundness:** Given two accepting transcripts `(a, e, z)` and `(a, e', z')` with the **same `a`** and **$e \neq e'$**, anyone can extract witness $w$ directly! (For Schnorr: $w = (z - z')(e - e')^{-1} \bmod q$!)
- **SHVZK (Special Honest-Verifier ZK):** Given any challenge $e$ in advance, a simulator generates `(a, e, z)` cleanly backward!

### Fiat–Shamir Transform → Non-Interactive ZK (`NIZK`)

Replace the verifier's random challenge $e$ with a cryptographic hash (modeled as a **Random Oracle**):

$$e = H\bigl(\text{domain} \parallel \text{statement } x \parallel \text{commitment } a\bigr)$$

Now Peggy sends just `(a, z)` in **one single non-interactive message**!

> [!watch] The #1 real-world ZK bug: "Weak Fiat–Shamir"!
> Forgetting to include the **public statement `x`** (like the public key `Y` or circuit inputs!) inside the Fiat–Shamir hash `H(...)` lets an attacker **re-use or forge proofs** on arbitrary fake statements! Even major production ZK systems (like the 2023 *Frozen Heart* vulnerability across Plonk/Bulletproofs implementations!) were broken by this exact bug!

### Demonstrating Weak Fiat–Shamir forgery vs Safe Fiat–Shamir in Python

```python
# For learning only: proves leaving public key Y out of Fiat-Shamir hash allows forging!
import hashlib, secrets

p, q, g = 1019, 509, 4
# Forger does NOT know secret x for any valid key—instead picks random z, e first!
z_fake = 123
e_fake = 77

# 1. Suppose naive verifier computes e = H(a) -- FORGETTING Y!
# Wait: forger picks a random `a`, computes e = H(a), then picks z freely and solves for Y = (g^z * a^-1)^(e^-1)!
a_fake = pow(g, 55, p)
e_weak = int.from_bytes(hashlib.sha256(str(a_fake).encode()).digest(), "big") % q
# Solve for a forged public key Y_evil satisfying g^z == a * Y^e!
Y_evil = pow((pow(g, z_fake, p) * pow(a_fake, -1, p)) % p, pow(e_weak, -1, q), p)
ok_weak = pow(g, z_fake, p) == (a_fake * pow(Y_evil, e_weak, p)) % p
print("Forged proof for rogue Y_evil passes WEAK Fiat-Shamir:", ok_weak)

# 2. Safe Fiat-Shamir includes BOTH Y AND a in H(domain || Y || a) -- solver stuck in circular hash!
e_safe = int.from_bytes(hashlib.sha256(f"SCHNORR|{Y_evil}|{a_fake}".encode()).digest(), "big") % q
ok_safe = pow(g, z_fake, p) == (a_fake * pow(Y_evil, e_safe, p)) % p
print("Same forged proof passes SAFE Fiat-Shamir:           ", ok_safe)
```

```output
Forged proof for rogue Y_evil passes WEAK Fiat-Shamir: True
Same forged proof passes SAFE Fiat-Shamir:            False
```

### Check yourself

<details class="answer">
<summary>How does the Simulation Paradigm formally prove a protocol is zero-knowledge?</summary>

By showing an efficient **Simulator** exists that—given *only* the public statement (no secret witness!)—produces transcripts indistinguishable from real executions. Anything a verifier could extract from the real transcript, it could already have computed alone by running the simulator.
</details>

<details class="answer">
<summary>What is the "weak Fiat–Shamir" (Frozen Heart) vulnerability?</summary>

Omitting public inputs or statement parameters (like the public key or committed values) from the Fiat–Shamir hash `H(...)`, allowing a malicious prover to solve for a matching rogue statement or reuse challenges to forge proofs.
</details>
