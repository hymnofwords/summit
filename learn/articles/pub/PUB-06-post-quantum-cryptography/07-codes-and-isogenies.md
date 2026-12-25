---
id: PUB-06.07
title: "Code-based KEMs (Classic McEliece, HQC) and isogenies (SIDH break, CSIDH)"
level: L6
hard: false
prereqs: []
cues: ["Classic McEliece", "HQC", "code-based", "Goppa code", "isogeny", "SIDH", "SIKE", "CSIDH", "Castryck-Decru"]
---

What if a breakthrough hits **lattices** tomorrow? NIST built **diversity** using **error-correcting codes**—while **isogenies** suffered one of the most dramatic breaks of the decade!

### Code-based KEMs: Classic McEliece & HQC

- **Classic McEliece (1978 — NIST Round 4 backup):**
  - Hides a fast-decodable **binary Goppa code** behind scrambling matrices (see [[PUB-07.04]]).
  - **48+ years** of cryptanalysis without a single structural break!
  - **Tiny ciphertexts** (`96–240 bytes`!) and ultra-fast encap/decap—**giant public keys** (`261 KB` up to `1.3 MB`!), unsuitable for normal TLS handshakes yet great for static/long-lived key distribution or firmware.
- **HQC (*Hamming Quasi-Cyclic* — SELECTED by NIST in March 2025!):**
  - Uses **quasi-cyclic** error-correcting codes—shrinking public keys drastically to **~2.2–7.2 KB** (ciphertexts **~4.5–14 KB**) with clean, lattice-independent security! Serves as the **official backup KEM** if ML-KEM ever weakens.

### Isogeny-based cryptography: the dramatic rise and fall

Supersingular elliptic-curve isogenies offered **the smallest PQC keys on Earth** (~300 bytes!). Then reality hit:

- **SIDH / SIKE (broken August 2022!):** **Castryck & Decru** (followed immediately by Maino–Martindale and Robert!) **completely obliterated full SIKEp434–p751 in under an hour on a single CPU core** using **Kani's theorem** on higher-dimensional abelian surfaces (genus-2 curves)! The fatal flaw: SIDH had to publish auxiliary **torsion-point images** $(\phi(P_B), \phi(Q_B))$ so Bob could finish key agreement—those extra points leaked the secret isogeny completely!
- **CSIDH (*Commutative SIDH*, 2018):** Avoids publishing torsion points using an **ideal class group action** (looks like Diffie–Hellman on curves!). Still unbroken classically, with tiny 64-byte keys, though slower and subject to **sub-exponential quantum attacks** (Kuperberg's algorithm)—currently **research-only**.
- *(Also note: the Round-1 extra signature candidate **HAWK** suffered cryptanalytic attacks in 2026 reducing its margin.)*

### Concrete parameter comparison (NIST Security Category 1 ≈ AES-128)

Notice the dramatic size tradeoffs that explain why **ML-KEM** leads general TLS while **HQC** serves as the standardized backup and **Classic McEliece** targets niche static-key roles:

| KEM Scheme | Hardness Family | Public Key | Ciphertext | Status (2026) |
|---|---|---|---|---|
| **ML-KEM-512** | Module-LWE (lattice) | **800 B** | **768 B** | Primary standard (`FIPS 203`) |
| **HQC-128** | Quasi-cyclic codes | **2,249 B** | **4,433 B** | **Selected backup** (March 2025) |
| **Classic McEliece** (`348864`) | Binary Goppa code | **261,120 B** | **96 B** | Round 4 conservative archive |
| **SIKEp434** | Supersingular isogeny | 330 B | 346 B | **Broken (2022, < 1 hour CPU!)** |
| **CSIDH-512** | Commutative isogeny | 64 B | 64 B | Research-only (slow; Kuperberg) |

### Why McEliece survived 48 years while SIDH fell in a weekend

Two sharp lessons emerge for cryptographic engineers:
1. **Age + minimal structure = confidence:** Classic McEliece hides an unstructured binary Goppa code behind a systematic generator matrix. Decoding a random linear code (`Syndrome Decoding`) has resisted exponential-time attacks since **1978**. HQC trades a tiny bit of that conservatism (adding quasi-cyclic ring structure so a 2.2 KB key represents a huge matrix!) to achieve practical TLS/SSH packet sizes.
2. **Auxiliary data kills algebraic schemes:** Pure isogeny path-finding remains believed hard even for quantum computers! What murdered **SIDH / SIKE** was *not* a flaw in elliptic-curve isogenies generally—it was publishing **auxiliary torsion-point evaluations** $(\phi(P_B), \phi(Q_B))$ needed to make the Diffie–Hellman diagram commute. By embedding that extra information inside Kani's 2-dimensional abelian surface theorem, Castryck and Decru turned a supposedly $2^{128}$ search into **polynomial-time linear algebra**!

*(For code-based encryption mechanics, see how syndrome encoding adds a low-weight error vector $e$ of Hamming weight $t$: $c = mG \oplus e$ in McEliece, or random masks $u, v$ in HQC's noisy syndrome ring!)*

### Check yourself

<details class="answer">
<summary>Why did NIST select HQC in March 2025 even though ML-KEM (FIPS 203) was already standardized?</summary>

**Algorithmic diversity**: HQC relies on **error-correcting codes** (quasi-cyclic decoding), completely independent of lattice hardness—providing a ready backup with manageable kilobyte key sizes if a surprise attack ever hurts ML-KEM.
</details>

<details class="answer">
<summary>What extra data published by SIDH/SIKE enabled Castryck and Decru's 2022 break?</summary>

SIDH published auxiliary **torsion-point images** ($\phi(P), \phi(Q)$) alongside the curve $j$-invariant so the peer could complete the key exchange; Kani's theorem embedded those points into a higher-dimensional abelian surface to recover the secret isogeny in polynomial time!
</details>
