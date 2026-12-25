---
id: ADV-03.04
title: "Proofs about numbers: Schnorr protocol and OR-proofs"
level: L6
hard: false
prereqs: []
cues: ["Schnorr protocol", "DLEQ", "Chaum-Pedersen", "OR-proof", "CDS", "disjunctive proof", "witness extraction"]
---

### Schnorr Identification / ZK Proof of Discrete Log (1989)

Prover wants to prove knowledge of secret $x$ such that $y = g^x \bmod p$ (prime-order-$q$ subgroup):
1. **Commit:** Pick random $r \in \mathbb{Z}_q$, send $a = g^r$.
2. **Challenge:** Verifier sends random $e \in \mathbb{Z}_q$.
3. **Respond:** Send $z = r + e x \bmod q$.
4. **Verify:** Check **$g^z \stackrel{?}{=} a \cdot y^e$**!

- **Simulator (HVZK):** Pick random $e, z \in \mathbb{Z}_q$, set $a = g^z \cdot y^{-e}$! Identical distribution!
- **Extractor (Special Soundness):** From `(a, e, z)` and `(a, e', z')`:
  $$x = (z - z')(e - e')^{-1} \bmod q!$$

### CDS OR-Proofs (Cramer, Damgård, Schoenmakers, 1994)

How do you prove **"I know $x_0$ for $y_0 = g^{x_0}$ OR I know $x_1$ for $y_1 = g^{x_1}$"** *without revealing which one you know*?

Suppose you actually know **$x_0$** (and **not** $x_1$):
1. **Simulate** the branch you do *not* know ($b = 1$): pick random $e_1, z_1$, compute $a_1 = g^{z_1} y_1^{-e_1}$!
2. **Run honestly** on the branch you *do* know ($b = 0$): pick random $r_0$, compute $a_0 = g^{r_0}$. Send `(a_0, a_1)`.
3. Receive overall challenge **$e$**. Set **$e_0 = (e - e_1) \bmod q$**! (You have **no** freedom over the *sum* $e_0 + e_1 = e$, only how to split it!)
4. Finish branch 0 honestly: **$z_0 = r_0 + e_0 x_0 \bmod q$**. Send `(e_0, e_1, z_0, z_1)`.
5. Verifier checks: **`(e_0 + e_1) mod q == e`**, $g^{z_0} = a_0 y_0^{e_0}$, AND $g^{z_1} = a_1 y_1^{e_1}$!

*(Exact real-world superpower: proves a **Pedersen/ElGamal encrypted ballot** encrypts either **`0` OR `1`**—never `100` or `-5`—powering **Helios** voting in [[ADV-07.03]]!)*

### Working Schnorr ZK OR-Proof in Python

```python
# For learning only: proves knowledge of log_g(y0) OR log_g(y1) without revealing which!
import hashlib, secrets

p, q, g = 1019, 509, 4
x0 = 217                     # Prover KNOWS x0!
y0 = pow(g, x0, p)
y1 = pow(g, 389, p)          # Prover does NOT know x1 = 389!

# 1. Simulate branch 1 (unknown)
e1 = secrets.randbelow(q)
z1 = secrets.randbelow(q)
a1 = (pow(g, z1, p) * pow(pow(y1, e1, p), -1, p)) % p

# 2. Honest commit on branch 0 (known)
r0 = secrets.randbelow(q)
a0 = pow(g, r0, p)

# 3. Fiat-Shamir challenge binding ALL public values + commitments
e = int.from_bytes(hashlib.sha256(f"OR|{y0}|{y1}|{a0}|{a1}".encode()).digest(), "big") % q

# 4. Split challenge e = e0 + e1 mod q, finish branch 0
e0 = (e - e1) % q
z0 = (r0 + e0 * x0) % q

# 5. Verifier checks (learns ZERO about whether prover knew x0 or x1!)
e_chk = int.from_bytes(hashlib.sha256(f"OR|{y0}|{y1}|{a0}|{a1}".encode()).digest(), "big") % q
ok = ((e0 + e1) % q == e_chk
      and pow(g, z0, p) == (a0 * pow(y0, e0, p)) % p
      and pow(g, z1, p) == (a1 * pow(y1, e1, p)) % p)
print("OR-proof verified (prover hid which secret they knew):", ok)
```

```output
OR-proof verified (prover hid which secret they knew): True
```

### Check yourself

<details class="answer">
<summary>In a CDS OR-proof, why can't a cheating prover who knows NEITHER secret fake both branches?</summary>

They can simulate both branches backward only by picking $e_0$ and $e_1$ **before** knowing $e$—and the verifier requires $e_0 + e_1 \equiv e \pmod q$. Without knowing at least one secret, they cannot adjust either response after $e$ arrives!
</details>
