---
id: SYM-06.04
title: "Choosing a block cipher today"
level: L3
hard: false
prereqs: []
cues: ["choosing a cipher", "block size", "Sweet32", "AES vs ChaCha20", "hardware acceleration", "AES-NI", "Ascon", "key size"]
---

Picking a cipher used to require weighing patent fees, 64-bit vs 128-bit blocks, and dozens of competing candidates. Today the decision is dramatically simpler—and getting it wrong usually happens because someone picked an obsolete 64-bit cipher or an unsafe mode.

### Why block size matters just as much as key size

A **128-bit key** protects against brute force, but a **64-bit block** leaks structure after roughly $\sqrt{2^{64}} = 2^{32}$ blocks (**32 GB** of data!) because of the **birthday bound**. In CBC or CTR mode, once two ciphertext blocks collide, plaintext relationships leak directly (**Sweet32 attack**, 2016, against 3DES and Blowfish).

| Block size | Birthday collision threshold ($2^{b/2}$ blocks) | Byte volume | Verdict |
|---|---|---|---|
| **64 bits** (DES, 3DES, Blowfish, IDEA, CAST-128) | $2^{32}$ blocks | **32 GB** (unsafe well below 1 GB!) | **Avoid** for new systems |
| **128 bits** (AES, Camellia, Twofish, Serpent) | $2^{64}$ blocks | **256 exabytes** | **Safe default** (GCM caps single-key messages well earlier for nonce/GHASH reasons) |
| **256+ bits** (Threefish, Rijndael-256) | $2^{128}$ blocks | Astronomical | Specialized use only |

> [!watch] Never pick a bare block cipher
> Always choose a complete **AEAD** (Authenticated Encryption with Associated Data) construction—not raw AES-CBC or AES-ECB. Authentication stops tampering, padding oracles, and bit-flipping attacks simultaneously.

### Practical decision checklist (2026)

1. **General servers, laptops, phones with AES hardware (`AES-NI`, ARMv8 Crypto Extensions):**
   Use **AES-256-GCM** (or **AES-128-GCM**; AES-256 offers extra Grover quantum margin). If accidental nonce reuse is a risk (stateless servers, huge clusters), prefer **AES-256-GCM-SIV** (`RFC 8452`).
2. **Software-only CPUs, older IoT, or environments wanting simple constant-time code:**
   Use **ChaCha20-Poly1305** (`RFC 8439`)—or **XChaCha20-Poly1305** when you need random 192-bit nonces with negligible collision risk.
3. **Constrained microcontrollers (tiny RAM/gate count):**
   Use **Ascon-AEAD128** (selected by NIST in 2023 as its lightweight cryptography standard, `SP 800-232`).
4. **Full-disk encryption (no room for authentication tag expansion):**
   Use **AES-256-XTS** (`IEEE 1619`), acknowledging it provides confidentiality without authentication.
5. **Regional compliance or crypto-agility backups:**
   **Camellia** (ISO/IEC, strong European/Japanese vetting) or **Twofish/Serpent** (AES finalists) remain unbroken mathematically, though less supported in hardware and libraries than AES.

### Decision worksheet: three real devices

| Device / Workload | Constraints | Recommended primitive | Why |
|---|---|---|---|
| Cloud HTTPS API gateway | Intel/ARM64 server with AES-NI, millions of TLS 1.3 req/s | `AES-256-GCM` (with `ChaCha20-Poly1305` fallback) | Hardware speed > 5 GB/s per core, constant-time, universal TLS 1.3 support |
| Low-cost smart temperature sensor | 8-bit/32-bit MCU, no AES accelerator, 8 KB RAM | `Ascon-AEAD128` or `ChaCha20-Poly1305` | Small footprint, no lookup tables, safe against cache/power-timing traps |
| Client-side encrypted backup archive | Random nonces generated independently by many devices | `XChaCha20-Poly1305` or `AES-256-GCM-SIV` | Eliminates catastrophic nonce-reuse failures across stateless writers |

### Key-size reality check

- **128-bit symmetric key:** Secure against all classical adversaries for the foreseeable future.
- **256-bit symmetric key:** Standard choice when preparing for Grover's algorithm (which at best halves symmetric search exponents theoretically, leaving 128-bit effective quantum security—plenty).
- **License & patents:** All modern winners (**AES**, **ChaCha20**, **Poly1305**, **Ascon**) are completely patent-free and royalty-free worldwide.

### Check yourself

<details class="answer">
<summary>Why is Blowfish unsafe for encrypting terabytes of data even with a 448-bit key?</summary>

Blowfish has a **64-bit block size**. Regardless of key length, collisions appear around $2^{32}$ blocks ($\approx$ 32 GB) by the birthday paradox, enabling Sweet32-style plaintext recovery in CBC mode.
</details>

<details class="answer">
<summary>When should you prefer XChaCha20-Poly1305 over AES-GCM?</summary>

When software-only constant-time speed matters (no AES hardware), or when clients generate **random nonces** independently—because XChaCha20's **192-bit nonce** makes random collisions negligible compared to AES-GCM's 96-bit nonce.
</details>
