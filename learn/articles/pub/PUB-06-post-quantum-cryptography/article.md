## The 60-second version

A sufficiently large fault-tolerant quantum computer running **Shor's algorithm** breaks **every** deployed classical public-key system—RSA, Diffie–Hellman, ECDH, ECDSA, and Ed25519—in polynomial time. By contrast, **Grover's algorithm** only offers a quadratic speedup against brute force, so **AES-256** and **SHA-256/SHA-3** remain safe. To defeat "harvest now, decrypt later", NIST finalized **ML-KEM** (Kyber, `FIPS 203`), **ML-DSA** (Dilithium, `FIPS 204`), and **SLH-DSA** (SPHINCS+, `FIPS 205`) in August 2024—backed up by **Falcon** (`FN-DSA`), **Classic McEliece**, and **HQC** (selected March 2025).

## Use this when

- You are planning a **hybrid post-quantum migration** (`X25519MLKEM768` in TLS 1.3 / SSH).
- You need exact key/ciphertext/signature sizes comparing **ML-KEM**, **ML-DSA**, **Falcon**, **SLH-DSA**, and **Classic McEliece**.
- You are distinguishing **Post-Quantum Cryptography (PQC)** (pure math on standard hardware) from **Quantum Key Distribution (QKD)** (specialized photon hardware).

### Why a migration starts with a list

A school plans to update the public-key technology in its systems. The website is easy to find. Where else might an older choice still be embedded?

Consider the software updater, a document signing service and a device that checks signatures before it starts. Each has a producer and a verifier. Updating only the producer can strand devices that cannot read the new format. Pairing each sender with its receivers turns a vague migration into compatibility tests.

## When you're stuck on a problem like this

Match each problem to its quantum impact:

1. **Factoring or discrete log (RSA, DH, ECC, pairings)?** **BROKEN completely** by Shor's algorithm → migrate to **ML-KEM / ML-DSA / SLH-DSA**.
2. **Symmetric ciphers or hashes (AES, ChaCha20, SHA-256/SHA-3)?** Only Grover's $\sqrt{N}$ speedup → **double key size** (AES-256, ChaCha20, SHA-256/384/SHA-3 are already safe!).
3. **Why deploy hybrids first?** Combining `X25519` + `ML-KEM-768` ensures security holds unless *both* classical elliptic curves AND module lattices fail!

<details class="answer">
<summary>A device checks updates only once a year. Why include it early in a migration schedule?</summary>

It may need an earlier update that teaches it to recognise a replacement signature format. If it misses that transition, the next release could arrive in a form the device cannot yet verify.
</details>

## Cheat card

| Scheme / Standard | Family | Security basis | Public key | Ciphertext / Sig | Status (2026) |
|---|---|---|---|---|---|
| **ML-KEM-768** (Kyber) | Lattice (KEM) | Module-LWE | 1,184 B | 1,088 B (ct) | **Standard** (`FIPS 203`, Aug 2024) |
| **ML-DSA-65** (Dilithium) | Lattice (Sig) | Module-LWE/SIS | 1,952 B | 3,309 B (sig) | **Standard** (`FIPS 204`, Aug 2024) |
| **Falcon-512** (FN-DSA) | Lattice (Sig) | NTRU lattices | 897 B | **666 B** (sig) | Selected (`FIPS 206` draft pending) |
| **SLH-DSA-128f** (SPHINCS+) | Hash (Sig) | Hash preimage/CR | **32 B** | 17,088 B (sig) | **Standard** (`FIPS 205`, Aug 2024) |
| **XMSS / LMS** | Hash (Stateful) | Hash security | 32–64 B | ~2–3 KB | Standardized (`RFC 8391` / `8554`) — **stateful hazard!** |
| **Classic McEliece** | Code (KEM) | Binary Goppa codes | **261 KB–1.3 MB** | **96–240 B** (ct) | Round 4 backup; rock-solid since 1978 |
| **HQC-128** | Code (KEM) | Quasi-cyclic codes | ~2.2 KB | ~4.5 KB (ct) | **Selected backup KEM** (March 2025) |
| **SIDH / SIKE** | Isogeny (KEM) | Supersingular isogenies | — | — | **BROKEN** (Castryck–Decru, 2022!) |
| **CSIDH** | Isogeny (NIKE) | Commutative isogenies | 64 B | 64 B | Research only (sub-exponential quantum attacks) |
