---
id: SYM-11.02
title: "SEAL, WAKE, Sober, Rabbit and HC-128"
level: L5
hard: false
prereqs: []
cues: ["SEAL", "WAKE", "Sober", "Rabbit", "HC-128", "eSTREAM", "random access"]
---

Between 1993 and 2008, designers competed to build fast **software** stream ciphers without RC4's fragility.

### Pre-eSTREAM shelf (historical / retired)

- **SEAL (Rogaway & Coppersmith, IBM, 1993):** *Software-Optimized Encryption Algorithm.* Uses a **160-bit key** (expanded via SHA-1 into large lookup tables `T`, `S`, `R`) and a **32-bit position/IV $n$**. Breakthrough idea: **direct random access**—you can jump to byte offset $n$ without generating earlier keystream bytes! *Attack:* Handschuh & Gilbert (1997) distinguished SEAL 2.0/3.0 from random in $\approx 2^{30}$ bytes. *Status:* **Retired** (ChaCha20 achieves random access cleanly with a counter!).
- **WAKE (Wheeler, 1993):** *Word Auto Key Encryption.* Word-based cipher with a 256-entry S-box table and ciphertext feedback (self-synchronizing); weak against chosen-plaintext attacks (**broken**).
- **Sober family (Greg Rose / Qualcomm, 1999–2003):** `Sober-t16`, `t32`, and `Sober-128`. Combined a word-oriented LFSR over $\text{GF}(2^{32})$ with a non-linear filtering function and irregular *stuttering* decimation. *Status:* **Obsolete** (`t16/t32` faced distinguishing/guess-and-determine attacks; superseded by eSTREAM).

### eSTREAM software finalists (strong designs!)

- **Rabbit (Boesgaard, Vesterager, Zenner, 2003; `RFC 4503`):**
  - **Key / IV / State:** 128-bit key, 64-bit IV, **513-bit internal state** (eight 32-bit state variables + eight 32-bit counters + 1 carry bit).
  - **Core idea:** Couples the 8 state words using squaring mod $2^{32}$ mixed with XOR (`g(u) = (u^2 ^ (u^2 >> 32)) mod 2^32`)—inspired by chaotic coupled map lattices!
  - **Status:** **No known practical break** on full Rabbit (still solid, though rare compared to ChaCha20 and its 64-bit IV limits random-IV use).
- **HC-128 (Hongjun Wu, 2004):**
  - **Key / IV / State:** 128-bit key, 128-bit IV, **two 512-word (4 KB total) secret tables `P` and `Q`**.
  - **Core idea:** Extremely fast (~3 cycles/byte on desktop CPUs!) using table lookups modulated by rotations and additions.
  - **Caveat / Status:** **No practical cryptanalytic break**, yet table-based lookups create **cache-timing side-channel risk** and heavy initialization cost for short packets—so **ChaCha20** won universal adoption instead!

### Comparison table: pre-eSTREAM vs eSTREAM software finalists vs ChaCha20

| Cipher | Year | Key / IV (bits) | Internal state | Lookup tables? | Best attack / concern | Status (2026) |
|---|---|---|---|---|---|---|
| **SEAL 3.0** | 1993 | 160 / 32 | Large SHA-1 tables (`T, S, R`) | Yes (~3 KB) | Distinguisher (~$2^{30}$ B) | **Retired** |
| **WAKE** | 1993 | 128 / — | 256-word S-box + CFB | Yes (1 KB) | Chosen-plaintext breaks | **Broken** |
| **Sober-t32** | 1999 | 128–256 / var | Word LFSR + stuttering | Small | Guess-and-determine / distinguisher | **Obsolete** |
| **Rabbit** (`RFC 4503`) | 2003 | 128 / 64 | 513 bits (ARX + squaring) | **None** | Short 64-bit IV (random-IV risk) | Legacy solid |
| **HC-128** | 2004 | 128 / 128 | Two 512-word tables (`P, Q`) | Yes (**4 KB**) | Cache-timing + heavy init | Rare / niche |
| **ChaCha20** (`RFC 8439`) | 2008 | **256 / 96** | 512 bits (16×32-bit ARX) | **None** | None practical | **Global standard** |

### Why "eSTREAM" reshaped stream-cipher engineering

After RC4's WEP collapse (2001) and earlier ad-hoc breaks, the European **eSTREAM project (2004–2008)** ran an open multi-year competition modeled on AES—separating **Profile 1 (fast software)** (`HC-128`, `Rabbit`, `Salsa20/12`, `SOSEMANUK`) from **Profile 2 (tiny hardware)** (`Grain v1`, `MICKEY 2.0`, `Trivium`).

Notice how **Salsa20** (Daniel J. Bernstein's eSTREAM finalist) evolved directly into **ChaCha20**:
- Kept **zero secret-indexed tables** → naturally constant-time on every CPU.
- Replaced sequential feedback with a **block counter** → instant random access (keeping SEAL's best idea without SHA-1 lookup tables!).
- Added **XChaCha20** (192-bit nonce) → eliminates nonce-collision anxiety even with pure random nonces!

*(Also remember **stream-cipher authentication rule**: NONE of SEAL, Rabbit, HC-128, or bare ChaCha20 authenticate ciphertext! Without an AEAD MAC like **Poly1305**, an active attacker flips any bit in ciphertext $C_i$ to flip the exact same bit in decrypted plaintext $P_i$ silently!)*

### Check yourself

<details class="answer">
<summary>What useful property did SEAL pioneer that modern ChaCha20-CTR retains?</summary>

**Random-access keystream generation**: computing keystream block $k$ directly from `(key, nonce, k)` without generating blocks $0, \dots, k-1$ sequentially.
</details>

<details class="answer">
<summary>Why is ChaCha20 preferred over HC-128 in modern TLS despite HC-128 being unbroken?</summary>

HC-128 relies on two 512-word secret-indexed lookup tables (risking **cache-timing leaks** and heavy setup cost per small packet), whereas ChaCha20 is pure **ARX**—zero tables, tiny initialization, and naturally constant-time.
</details>
