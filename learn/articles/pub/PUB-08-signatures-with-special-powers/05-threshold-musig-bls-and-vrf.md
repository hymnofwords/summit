---
id: PUB-08.05
title: "Threshold (FROST, GG20), MuSig2, BLS aggregate and VRF"
level: L5
hard: true
prereqs: []
cues: ["threshold signature", "FROST", "GG20", "MuSig2", "multisignature", "BLS", "aggregate signature", "VRF", "RFC 9591", "RFC 9381"]
---

These four constructions dominate **modern production distributed cryptography**—blockchains, hardware custody, root CAs, and DNS!

### 1. Threshold signatures (`t-of-n`): FROST & GG20
Using **Distributed Key Generation (DKG)** and **Shamir secret sharing** (see [[ADV-02]]), $n$ devices hold shares $s_i$ of one master private key $s$—**the full key NEVER exists in any single place, not even during creation or signing!** Any $t$ devices cooperate to output **one standard signature** (verifiable with zero hint it was threshold-signed!).

- **`FROST` (`RFC 9591`, 2024 — Flexible Round-Optimized Schnorr Threshold):** **2 rounds** (or **1 round** with pre-processed nonces!). Fast, clean, standardized for Ed25519/ristretto255/secp256k1.
- **`GG20` / `CGGMP21` (Threshold ECDSA):** Much trickier than Schnorr because ECDSA divides by the nonce ($k^{-1}$ mod $n$) and multiplies $k^{-1} x$! Uses **Paillier** homomorphic encryption or **Oblivious Transfer** inside MPC to multiply shared secrets safely. *(Note: early GG20 implementations had subtle **key-extraction attacks** when abort proofs weren't checked—modern `CGGMP21` adds rigorous identifiable-abort ZK proofs!)*

### 2. Multisignatures (`n-of-n`): MuSig2 (`BIP-327`)
Unlike threshold `t-of-n`, **MuSig2** aggregates $n$ **independently generated** Schnorr public keys $P_1, \dots, P_n$ into **one single aggregate key** $P_{\text{agg}}$ (using **key-aggregation coefficients** $a_i = H(L, P_i)$ to block **rogue-key attacks**, where Mallory sets $P_2 = G^x - P_1$ to cancel Alice's key!). Requires **2 rounds** (just 1 online round with precomputed nonce pairs!) and produces **one standard 64-byte Schnorr signature**—powering **Bitcoin Taproot**.

### 3. BLS Aggregate Signatures (Boneh–Lynn–Shacham, 2001)
Built on **bilinear pairings** $e: G_1 \times G_2 \to G_T$ (e.g., `BLS12-381`):
- **Sign:** $\sigma_i = sk_i \cdot H(m_i) \in G_1$ (just **48 bytes**! Deterministic & unique!).
- **Verify:** Check $e(\sigma_i, g_2) = e(H(m_i), pk_i)$.
- **MAGIC — Non-interactive aggregation!** Given 10,000 signatures from 10,000 validators (even on **different messages**!), **anyone** can simply **add them together**:
  $$\sigma_{\text{agg}} = \sum_{i=1}^n \sigma_i \quad \text{(still 48 bytes!)}$$
  and verify in a batch! *(For identical messages, **proof-of-possession** blocks rogue-key cancellation.)* Powers **Ethereum Proof-of-Stake** consensus!

### 4. Verifiable Random Functions (`VRF`, Micali–Rabin–Vadhan 1999; `RFC 9381`)
A **keyed hash with a zero-knowledge proof**:
- Given secret key $sk$ and public seed $\alpha$, owner computes `(output beta, proof pi)`.
- **Unique & deterministic:** Only **one** valid $\beta$ exists per `(sk, alpha)`—Alice cannot "reroll" to bias a lottery!
- **Pseudorandom:** Anyone without $sk$ sees $\beta$ as completely random—until Alice reveals $\pi$ so **everyone** can verify $\beta$ belongs to $pk$ and $\alpha$!
- Used in **Algorand** (secret self-selecting committee lotteries!), **Cardano**, and **DNSSEC `NSEC5`** (preventing zone enumeration).

### Demonstrating MuSig rogue-key attack vs safe aggregation (Python)

```python
# For learning only: shows why naive key addition pk1 + pk2 is broken (rogue-key attack),
# and how MuSig's hash coefficient a_i = H(L, pk_i) defeats it!
import hashlib

p, q, g = 1019, 509, 4
# Alice generates legitimate key pair (x1, P1 = g^x1 mod p)
x1 = 123
P1 = pow(g, x1, p)

# ROGUE-KEY ATTACK against naive P_agg = P1 * P2:
# Mallory picks x_evil = 77 and sets P2 = g^x_evil * P1^-1 mod p!
x_evil = 77
P2_rogue = (pow(g, x_evil, p) * pow(P1, -1, p)) % p
P_agg_naive = (P1 * P2_rogue) % p
print("Naive P_agg == g^x_evil (Mallory stole Alice's key!):", P_agg_naive == pow(g, x_evil, p))

# SAFE MuSig2 fix: weight each key by a_i = H(P1, P2, P_i)
def musig_coeff(L, Pi):
    return int.from_bytes(hashlib.sha256(f"{L}|{Pi}".encode()).digest(), "big") % q

L = hashlib.sha256(f"{P1}|{P2_rogue}".encode()).hexdigest()
a1, a2 = musig_coeff(L, P1), musig_coeff(L, P2_rogue)
P_agg_safe = (pow(P1, a1, p) * pow(P2_rogue, a2, p)) % p
print("Safe MuSig2 P_agg == g^x_evil (attack thwarted!): ", P_agg_safe == pow(g, x_evil, p))
```

```output
Naive P_agg == g^x_evil (Mallory stole Alice's key!): True
Safe MuSig2 P_agg == g^x_evil (attack thwarted!):  False
```

### Check yourself

<details class="answer">
<summary>What is a "rogue-key attack" in multisignatures and BLS aggregation, and how do MuSig2 / BLS prevent it?</summary>

An attacker registers a malicious public key $P_2 = g^{x_{\text{evil}}} \cdot P_1^{-1}$ that **cancels out** Alice's key when multiplied together, letting the attacker forge "joint" signatures alone. **MuSig2** multiplies each key by a hash coefficient $a_i = H(L, P_i)$; **BLS** requires a **proof of possession** (self-signature) when registering each public key.
</details>

<details class="answer">
<summary>Why is BLS ideal for Ethereum consensus with tens of thousands of validators?</summary>

BLS allows **non-interactive aggregation** of arbitrary numbers of signatures into **one constant-size 48-byte signature**—shrinking block header bandwidth and verification overhead dramatically.
</details>
