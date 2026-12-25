## The 60-second version

Almost every classical signature and identification scheme is a variation on **one blueprint**: **commit $\to$ challenge $\to$ respond** (a zero-knowledge proof of identity!), turned non-interactive by replacing the verifier's random challenge with a **hash** (**Fiat–Shamir transform**). **Schnorr** won the discrete-log branch (bypassed in 1991 only because of its patent, forcing **DSA** and **GOST**!). Meanwhile **Feige–Fiat–Shamir** and **Guillou–Quisquater** powered early smart cards, **OSS** collapsed fast, **ESIGN** retired, and **Matsumoto–Imai** sparked modern post-quantum multivariate cryptography!

## Use this when

- You encounter **Fiat–Shamir**, **Feige–Fiat–Shamir**, **Guillou–Quisquater**, **Okamoto**, **GOST R 34.10**, **ESIGN**, or **OSS** in protocols, specs, or exams.
- You want to derive verification equations for any discrete-logarithm signature family member.
- You want to trace how one-time hash signatures (**Lamport/Winternitz/Merkle**) connect classical identification to post-quantum **SLH-DSA**.

### Proving presence or signing a page?

A museum visitor uses a card to enter a reading room. Later the curator asks whether the same visitor approved a particular manuscript. Would the entry record settle that question?

An identification exchange can establish that a credential was presented for that visit. Approval of a manuscript needs evidence tied to that manuscript and the intended action. When comparing historical protocols, ask what a verifier can show another person afterwards. A successful conversation and a lasting signed document have different uses.

## When you're stuck on a problem like this

Ask **three questions**:

1. **What secret does the prover know?**
   - Discrete log $x$ ($y = g^x$) → **Schnorr, DSA, GOST, Okamoto**.
   - Square root $s$ ($v = s^2 \bmod N$) → **Fiat–Shamir, Feige–Fiat–Shamir**.
   - $v$-th root ($J = s^v \bmod N$) → **Guillou–Quisquater**.
   - Hash preimage → **Lamport, Winternitz, Merkle**.
2. **Is the challenge interactive or hashed?** Hashing `(commitment, message)` gives a signature via **Fiat–Shamir**!
3. **Is the nonce unique?** Reusing $k$ in **any** linear discrete-log scheme (Schnorr/DSA/GOST) exposes $x$ immediately!

<details class="answer">
<summary>Can yesterday's successful identification prove approval of today's contract?</summary>

Yesterday's exchange concerns a past session. To record approval today, the evidence must refer to today's specific agreement. Compare the document version, the purpose of the action and the person authorised to take it.
</details>

## Cheat card

| Scheme | Hard problem | Rounds (ID) | Key trait / Status (2026) |
|---|---|---|---|
| **Schnorr** (1989) | Discrete log | 3-move | **Winner** (patent expired 2008 → Ed25519, Taproot, FROST) |
| **DSA** (`FIPS 186`, 1991) | Discrete log | Signature | Schnorr-patent workaround; **deprecated for new signing** in FIPS 186-5 |
| **GOST R 34.10** | DL / Elliptic curve | Signature | Russian national standard (`-94` prime field retired; `-2012` EC active in RU) |
| **Okamoto** (1992) | DL representation | 3-move | Provably secure witness-indistinguishable dual-base variant |
| **Fiat–Shamir / Feige–Fiat–Shamir** | Factoring / square roots | $t$ parallel | Classic smart-card ID; retired for Ed25519/PQ |
| **Guillou–Quisquater (GQ)** | RSA $v$-th root | 1 exchange (3-move) | Compresses FFS into 1 round for smart cards |
| **Ong–Schnorr–Shamir (OSS)** | Quadratic eq. mod $N$ | Signature | **BROKEN** (Pollard 1984!) |
| **ESIGN** | Approximate $k$-th root | Signature | Fast verification; legacy/superseded |
| **Matsumoto–Imai** | Multivariate quadratic | Signature | **BROKEN** (Patarin 1995), yet birthed **MQ PQ research** |
| **Lamport / Winternitz / Merkle** | Hash preimage | One-time / Tree | **PQ-safe foundation** of XMSS, LMS, SLH-DSA (see [[PUB-06]]) |
