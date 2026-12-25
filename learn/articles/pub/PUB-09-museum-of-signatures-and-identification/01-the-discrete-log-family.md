---
id: PUB-09.01
title: "The discrete-logarithm family: Schnorr, DSA, GOST and Okamoto"
level: L6
hard: false
prereqs: []
cues: ["Schnorr identification", "DSA", "GOST", "Okamoto", "nonce reuse", "Nyberg-Rueppel", "message recovery"]
---

Every discrete-log signature obeys a single generalized template (**Horster–Michels–Petersen / ElGamal meta-equation**): given public key $y = g^x \bmod p$ (in prime-order-$q$ subgroup), pick random $k$, set $r = (g^k \bmod p) \bmod q$, and solve a **linear equation modulo $q$** connecting $k$, $x$, $r$, and $h = H(m)$:

$$A \cdot k + B \cdot x + C \equiv 0 \pmod q$$

![Merkle one-time signature tree combining four Lamport leaf public keys into a single root public key with an authentication path](img/overview.svg)

| Scheme | Signing equation mod $q$ | Verification check ($g^{\alpha} y^{\beta} \stackrel{?}{=} R$) | Notable trait |
|---|---|---|---|
| **Schnorr** (1989) | $s = k - e x$ ($e = H(R, m)$) | $g^s y^e \stackrel{?}{=} R$ | Cleanest, shortest, **linearly aggregatable** (MuSig2/FROST!) |
| **DSA** (`FIPS 186`, 1991) | $s = k^{-1}(h + x r)$ | $g^{h s^{-1}} y^{r s^{-1}} \bmod p \bmod q \stackrel{?}{=} r$ | Patent workaround; **nonce inversion** makes threshold signing hard! |
| **GOST R 34.10-94 / -2012** | $s = (k \cdot h + x \cdot r) \bmod q$ | $g^{s h^{-1}} y^{-r h^{-1}} \stackrel{?}{=} r$ | Eliminates $k^{-1}$! (Still exposes $x$ on nonce reuse!) |
| **Okamoto** (1992) | 2 secrets $(x_1, x_2)$: $y = g_1^{x_1} g_2^{x_2}$ | $g_1^{s_1} g_2^{s_2} y^e \stackrel{?}{=} R$ | Provably secure under **DL** (tighter witness-indistinguishable proof!) |
| **Nyberg–Rueppel** | $r = m \cdot g^{-k} \bmod p$, $s = k - x r$ | Recover $m = r \cdot g^s y^r \bmod p$! | **Message recovery** (no separate plaintext sent for tiny messages!) |

> [!watch] Reusing the nonce `k` breaks EVERY scheme in this table!
> Two signatures with the same `k` give two linear equations in two unknowns `(k, x)` mod $q$—solving for the private key $x$ in **one modular division**! (Famously exposed Sony's PS3 signing key in 2010 and countless Bitcoin wallets!)

### Verifying Schnorr, DSA and GOST side-by-side in Python

```python
# For learning only: demonstrates Schnorr, DSA, and GOST sharing one discrete-log root!
import hashlib, secrets

p, q, g = 1019, 509, 4  # p = 2q + 1, ord(g) = q
x = 137
y = pow(g, x, p)
h = int.from_bytes(hashlib.sha256(b"hello museum").digest(), "big") % q
k = 211
r_raw = pow(g, k, p)
r = r_raw % q

# 1. Schnorr
e = int.from_bytes(hashlib.sha256(f"{r_raw}|hello museum".encode()).digest(), "big") % q
s_sch = (k - e * x) % q
ok_sch = (pow(g, s_sch, p) * pow(y, e, p)) % p == r_raw

# 2. DSA
s_dsa = (pow(k, -1, q) * (h + x * r)) % q
w = pow(s_dsa, -1, q)
ok_dsa = ((pow(g, (h * w) % q, p) * pow(y, (r * w) % q, p)) % p) % q == r

# 3. GOST
s_gost = (k * h + x * r) % q
v = pow(h, -1, q)
ok_gost = ((pow(g, (s_gost * v) % q, p) * pow(y, (-r * v) % q, p)) % p) % q == r

print(f"Schnorr valid: {ok_sch}, DSA valid: {ok_dsa}, GOST valid: {ok_gost}")
```

```output
Schnorr valid: True, DSA valid: True, GOST valid: True
```

### Check yourself

<details class="answer">
<summary>Why is Schnorr easier to turn into multisignatures (MuSig2) and threshold signatures (FROST) than DSA?</summary>

Schnorr's signing equation $s = k - e x$ is **purely linear** in both the nonce $k$ and private key $x$—no modular inverse $k^{-1}$! Parties can simply add their partial signatures together without complex MPC multiplication protocols.
</details>

<details class="answer">
<summary>What is "signature with message recovery" (e.g., Nyberg–Rueppel)?</summary>

Instead of transmitting `(message, signature)` separately, the message is embedded inside the signature math so the verifier simultaneously **recovers** the short message and authenticates it—saving bytes in tight envelopes.
</details>
