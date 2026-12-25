---
id: PUB-09.05
title: "Guillou-Quisquater (GQ) and one-time hash signatures"
level: L6
hard: false
prereqs: []
cues: ["Guillou-Quisquater", "GQ", "smart card", "Lamport", "Winternitz", "Merkle tree", "one-time signature"]
---

### Guillou–Quisquater (`GQ`, 1988)

Feige–Fiat–Shamir needed **multiple** rounds (or large secret-key vectors `s_1..s_k`) to beat cheating. **Louis Guillou and Jean-Jacques Quisquater** compressed it to **ONE single 3-move exchange** with a **single secret key**—ideal for 1980s identity-based smart cards!

- **Setup:** RSA modulus $N = pq$, large public exponent $v$ (e.g., 160-bit prime!). Alice's identity $J$ and secret key $B$ satisfy:
  $$J \cdot B^v \equiv 1 \pmod N$$
  (i.e. $B = J^{-1/v} \bmod N$, computed by the CA knowing $p, q$!).
- **Protocol (1 exchange!):**
  1. **Commit (Alice):** Pick random $r \in \mathbb{Z}_N^*$, send $T = r^v \bmod N$.
  2. **Challenge (Bob):** Send **one integer** $d \in \{0, \dots, v - 1\}$!
  3. **Respond (Alice):** Send $D = r \cdot B^d \bmod N$.
- **Verify (Bob):** Check whether:
  $$D^v \cdot J^d \equiv r^v \cdot (B^v)^d \cdot J^d \equiv r^v \cdot 1^d \equiv T \pmod N!$$

**Cheating probability in ONE round:** **$1 / v \approx 2^{-160}$!** Tiny bandwidth, tiny smart-card key (just $B$!), zero multi-round loop!

### Comparing classical ID schemes

| Protocol | Hard problem | Rounds | Secret size | Forgery probability (1 round) |
|---|---|---|---|---|
| **Feige–Fiat–Shamir** | Square root mod $N$ | $t$ (or parallel) | $k$ elements | $2^{-k}$ |
| **Guillou–Quisquater** | $v$-th root mod $N$ | **1** | **1** element | **$1/v$** |
| **Schnorr ID** | Discrete log | **1** | **1** scalar | **$1/q$** |

### Working Guillou–Quisquater 1-round ID & signature in Python

Notice how applying **Fiat–Shamir** (`d = H(T, m) mod v`) instantly converts GQ identification into a **GQ digital signature**!

```python
# For learning only: tiny Guillou-Quisquater (GQ) 1-round ID check (RSA trapdoor setup).
import hashlib, secrets

p, q = 1009, 1013
N = p * q
phi = (p - 1) * (q - 1)
v = 257  # prime public exponent (coprime to phi)
# Alice's identity representation J (public), CA computes B = J^(-1/v) mod N
J = 42
d_rsa = pow(v, -1, phi)
B = pow(pow(J, -1, N), d_rsa, N)
assert (J * pow(B, v, N)) % N == 1

# 1. Commit (Alice)
r = secrets.randbelow(N - 2) + 2
T = pow(r, v, N)
# 2. Challenge (Bob sends d in [0, v-1])
d = secrets.randbelow(v)
# 3. Respond (Alice)
D = (r * pow(B, d, N)) % N
# 4. Verify (Bob): D^v * J^d == T (mod N)
lhs = (pow(D, v, N) * pow(J, d, N)) % N
print(f"GQ verified: {lhs == T} (challenge d={d}, 1-round cheat prob=1/{v})")
```

```output
GQ verified: True (challenge d=..., 1-round cheat prob=1/257)
```

*(Why GQ never permits **two** answers for the same commitment $T$: if a cheater answers both $d_1$ and $d_2$ with $D_1, D_2$ on the same $T$, then $(D_1 / D_2)^v \equiv J^{d_2 - d_1} \pmod N$. Since $\gcd(v, d_2 - d_1) = 1$, Bézout's identity extracts the secret $v$-th root $B = J^{-1/v} \bmod N$ directly! That proves **special soundness** cleanly—and explains why reusing nonce $r$ in GQ signatures exposes Alice's secret key $B$ immediately!)*

### Connecting back to one-time hash signatures (Lamport, Winternitz, Merkle)

Unlike all the factoring/discrete-log schemes above (which Shor's quantum algorithm breaks!), **Lamport (1979)**, **Winternitz (WOTS)**, and **Merkle signature trees (1979)** build authentication purely from **one-way hash functions**—bridging this museum directly to modern post-quantum **`XMSS`**, **`LMS`**, and **`SLH-DSA` (`FIPS 205`)** (covered in full with Python implementations in [[PUB-06.02]] and [[PUB-06.03]]!).

### Check yourself

<details class="answer">
<summary>How does Guillou–Quisquater shrink Feige–Fiat–Shamir from many rounds to a single exchange?</summary>

Instead of binary challenge bits ($0$ or $1$) against square roots, GQ uses a **large exponent $v$** (e.g., 160-bit) and accepts a single integer challenge $d \in [0, v-1]$, driving one-round cheating probability down to $1/v$.
</details>

<details class="answer">
<summary>Which historical signature idea from 1979 survived untouched into 2024's post-quantum FIPS 205 standard?</summary>

**Lamport/Winternitz one-time signatures combined into Merkle trees** (Ralph Merkle, 1979)—forming the exact foundation of **`SLH-DSA` (`SPHINCS+`)**!
</details>
