---
id: HSH-05.01
title: "The broken MD family and SHA-0 / SHA-1"
level: L5
hard: false
prereqs: []
cues: ["MD2", "MD4", "MD5", "SHA-0", "SHA-1", "Wang", "Flame", "SHAttered", "chosen-prefix collision", "Snefru", "HAVAL"]
---

Every hash function in this gallery taught the world how **differential cryptanalysis** applies to keyless compression functions!

![Merkle-Damgard padded compression chaining compared with the Keccak SHA-3 sponge absorbing rate and squeezing output](img/overview.svg)

### Snefru, N-Hash, MD2 and HAVAL (all broken/retired)
- **Snefru (Ralph Merkle, 1990):** 128/256-bit hash built from random 8-bit S-boxes ("Xerox encryption function"). Biham & Shamir broke 2-pass Snefru in minutes and 4-pass Snefru fast; 8-pass Snefru survived longer but is painfully slow. **Retired.**
- **N-Hash (NTT, 1990):** Built from FEAL-like rounds; broken rapidly by Biham & Shamir and den Boer. **Broken.**
- **MD2 (Ron Rivest, 1989; `RFC 1319`):** 8-bit byte-oriented hash using a 256-byte $\pi$-table S-box and checksum byte. Preimage and collision attacks fall well below ideal bounds ($2^{73}$ preimage, $2^{63}$ collision). **Deprecated (`RFC 6149`).**
- **HAVAL (Zheng, Pieprzyk, Seberry, 1992):** 128–256-bit, 3/4/5 passes. Wang et al. broke 3-pass HAVAL-128 in seconds (2004). **Broken.**

### MD4 (Ron Rivest, 1990) — Broken in milliseconds
- **Digest:** 128-bit, 3 rounds of 16 steps each (48 steps total) over 32-bit words.
- **Breaks:** Dobbertin (1996) produced collisions in seconds; **Wang et al. (2004)** solved MD4 collisions **by hand/in milliseconds** (single-block!) using *modular differential cryptanalysis* and *message modification*. **Completely broken** (legacy NTLM password hashes still haunt Windows!).

### MD5 (Ron Rivest, 1991) — Broken in seconds, weaponized by Flame
- **Digest:** 128-bit, 4 rounds of 16 steps (64 steps total).
- **Breaks:**
  - **Xiaoyun Wang et al. (2004):** First practical MD5 collisions (two distinct 128-byte blocks with the exact same hash!) in minutes on a laptop—now **under 1 second** with **HashClash** (Marc Stevens)!
  - **Chosen-prefix collisions (Stevens et al., 2007–2009):** Created a **rogue Certificate Authority** certificate trusted by all browsers (2008)!
  - **Flame malware (2012):** State-sponsored attack used a **novel chosen-prefix MD5 collision** to forge a Microsoft Windows Update code-signing signature, proving MD5 collisions had real offensive military impact!
- **Status (2026):** **DEAD for security.** Never use MD5 for signatures, passwords, integrity checks, or certificates!

### SHA-0 (1993) and SHA-1 (1995) — From 1-bit rotation to SHAttered
- **SHA-0 (`FIPS 180`, 1993):** 160-bit digest, 80 rounds. Silently withdrawn by NSA in 1995 because it lacked a single **1-bit left rotation** in the message schedule (`W[i] = W[i-3] ^ W[i-8] ^ W[i-14] ^ W[i-16]` became `ROL1(...)` in SHA-1!). Broken by Wang et al. (2005) in $2^{39}$ work.
- **SHA-1 (`FIPS 180-1`, 1995):**
  - **2005:** Wang, Yin & Yu dropped collision complexity to $2^{69}$ (vs $2^{80}$ birthday bound).
  - **2017 — SHAttered (Stevens, Bursztein, Karpman, Albertini, Markov):** First **real SHA-1 collision**—two visibly different PDF files sharing the **exact same SHA-1 hash**! (~$2^{63.1}$ work, ~6,500 CPU-years + 100 GPU-years.)
  - **2020 — SHA-1 is a Shambles (Leurent & Peyrin):** First **chosen-prefix** SHA-1 collision (~$2^{61.2}$, roughly \$45,000 in rented GPUs!)—forging a rogue PGP/GnuPG key signature!
- **Status (2026):** **BROKEN for collision resistance.** Browsers, CAs, Git (migrating to SHA-256), SSH, and TLS 1.3 ban SHA-1 signatures. *(Note: `HMAC-SHA1` remains mathematically unbroken for now because HMAC doesn't rely on collision resistance, though you should still use `HMAC-SHA256`.)*

### Quick Python demo: inspecting MD5 / SHA-1 deprecation reality

```python
import hashlib

# Notice: both md5 and sha1 are still in hashlib ONLY for legacy checksums/compatibility.
# Always prefer sha256, sha3_256, or blake2b for new security work!
msg = b"Summit Cryptography Track"
print("MD5  (BROKEN):   ", hashlib.md5(msg).hexdigest())
print("SHA1 (BROKEN):   ", hashlib.sha1(msg).hexdigest())
print("SHA256 (SAFE):   ", hashlib.sha256(msg).hexdigest())
print("SHA3-256 (SAFE): ", hashlib.sha3_256(msg).hexdigest())
print("BLAKE2b (SAFE):  ", hashlib.blake2b(msg, digest_size=32).hexdigest())
```

```output
MD5  (BROKEN):    328fff192433fb9b1e5f2ff42f36d49a
SHA1 (BROKEN):    8a1f5d8fc7c14a8372c02067a7236e2d2d886083
SHA256 (SAFE):    334fe42e742f825a8c9e11d432cd19e1d76f8e946bd71fe36731017ef8cd9a31
SHA3-256 (SAFE):  8c465ee001c9521dc0a9baa4edc7a712465a2d49a52da108a94c5c68af27de29
BLAKE2b (SAFE):   96b3a3681e036586efa7e215fc3f7c188424cb58772f8c4d5a5f1fce5993235c
```

### Check yourself

<details class="answer">
<summary>What single tweak separated SHA-1 (1995) from the rapidly broken SHA-0 (1993)?</summary>

A single **1-bit left circular rotation** inside the message-expansion schedule: `W[i] = ROL1(W[i-3] ^ W[i-8] ^ W[i-14] ^ W[i-16])`.
</details>

<details class="answer">
<summary>Why is a chosen-prefix collision (like Flame against MD5 or Shambles against SHA-1) far more dangerous than an identical-prefix collision?</summary>

It lets an attacker pick **two completely meaningful, different headers** (like `victim.com` vs `attacker.com` in two certificates), then compute garbage collision blocks to force the two files to have the exact same signature hash!
</details>
