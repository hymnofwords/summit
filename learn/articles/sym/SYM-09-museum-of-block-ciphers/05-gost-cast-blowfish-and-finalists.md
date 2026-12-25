---
id: SYM-09.05
title: "GOST, CAST, Blowfish, Twofish, Serpent and Camellia"
level: L5
hard: false
prereqs: []
cues: ["GOST", "Magma", "Kuznyechik", "CAST-128", "CAST-256", "Blowfish", "bcrypt", "Twofish", "Serpent", "Camellia"]
---

This room holds some of the most famous, respected ciphers in cryptographic history—including the **AES runners-up** (**Twofish**, **Serpent**), Japan's ISO-standard **Camellia**, **Blowfish** (whose slow key setup birthed **bcrypt**), and the Soviet/Russian **GOST** standard.

### GOST 28147-89 ("Magma") — USSR, 1989
- **Block / Key / Rounds:** **64-bit block**, **256-bit key**, **32-round Feistel**.
- **Idea:** Adds 32-bit subkey **mod $2^{32}$**, splits into eight 4-bit S-boxes (historically secret/customizable!), rotates left 11 bits, XORs into left half. Key schedule simply uses the eight 32-bit key words in order **3 times**, then **reversed once**!
- **Attacks:** That dead-simple key schedule permits **reflection** and **fixed-point/related-key** attacks (Isobe 2011; Dinur–Dunkelman–Shamir 2012 broke full GOST slightly below $2^{256}$).
- **Status:** Renamed **Magma** (`GOST R 34.12-2015`) alongside the 128-bit SPN **Kuznyechik** (which itself drew scrutiny for suspiciously structured S-boxes). **Avoid** 64-bit Magma in general software.

### CAST-128 and CAST-256 (Carlisle Adams & Stafford Tavares, 1996–1998)
- **CAST-128 (`RFC 2144`):** 64-bit block, 40–128-bit key, 12 or 16 rounds. Uses **bent-function-based** 8-to-32-bit S-boxes and mixes `+`, `-`, `^` with key-dependent rotations. Unbroken in practice (best attacks hit weak reduced rounds), yet **64-bit block** retires it for bulk data.
- **CAST-256 (`RFC 2612`):** 128-bit block, up to 256-bit key, 48-round generalized Feistel AES candidate. Unbroken, patent-free, rarely deployed.

### Blowfish (Bruce Schneier, 1993)
- **Block / Key / Rounds:** **64-bit block**, **32–448-bit key**, **16-round Feistel**.
- **Idea:** Initializes a 18-entry `P`-array and four 256-entry `S`-boxes from the hexadecimal digits of $\pi$, then **encrypts its own `P` and `S` tables 521 times** to make key setup deliberately **expensive** (~4 KB RAM state)!
- **Attacks:** **Sweet32** (2016) breaks Blowfish in CBC mode after ~32 GB due to its **64-bit block**. Cache-timing leaks can also expose the secret 4 KB tables.
- **Status & legacy:** **Avoid** Blowfish for encrypting data. However, **bcrypt** (`Eksblowfish`, Provos & Mazières 1999) brilliantly turned Blowfish's slow, memory-stateful key setup into an enduring password-hashing function (though **Argon2id** is now preferred for new password hashing!).

### Twofish (Schneier, Kelsey, Whiting, Wagner, Hall, Ferguson, 1998) — AES Finalist
- **Block / Key / Rounds:** **128-bit block**, **128 / 192 / 256-bit key**, **16-round Feistel** with pre/post whitening.
- **Idea:** Combines **key-dependent 8-bit S-boxes**, an **MDS matrix**, and a **Pseudo-Hadamard Transform (`PHT`)**.
- **Attacks & Status:** **No practical attack** on full 16 rounds after 28 years! Completely **sound**, royalty-free, though rarely chosen over AES due to AES-NI hardware speed and slightly slower key schedule.

### Serpent (Anderson, Biham, Knudsen, 1998) — AES Finalist (#2 vote!)
- **Block / Key / Rounds:** **128-bit block**, **128 / 192 / 256-bit key**, **32-round SPN**.
- **Idea:** Engineered for **maximum conservative security margin** using **32 rounds** of 4-bit S-boxes running **32-wide in parallel via bitslicing** (zero lookup tables—naturally **constant-time**!).
- **Attacks & Status:** **No practical attack** anywhere near 32 rounds. Slower in software without SIMD, yet beloved as a backup cascade cipher (e.g., VeraCrypt).

### Camellia (NTT & Mitsubishi Electric, 2000) — ISO/IEC & CRYPTREC Standard
- **Block / Key / Rounds:** **128-bit block**, **128 / 192 / 256-bit key**, **18 rounds** (128-bit key) or **24 rounds** (192/256-bit key).
- **Idea:** Feistel cipher with AES-class security, adding two non-standard key-dependent **`FL` / `FL⁻¹` layers** every 6 rounds to break self-similarity and algebraic structure.
- **Attacks & Status:** **Unbroken**, standardized in ISO/IEC, IETF (`RFC 3713`), and Japan's CRYPTREC. Safe alternative where mandated, though AES dominates hardware acceleration.

### Measuring Blowfish-style expensive key setup in Python

```python
# For learning only: demonstrates why Blowfish's 521-encryption key setup is slow (bcrypt's core idea).
import time

def toy_feistel_expand(key_bytes, rounds=521):
    # Tiny stand-in for Blowfish's 521 self-encrypting setup passes over 4 KB state
    state = bytearray(1042 * 4)
    for i in range(len(state)):
        state[i] = key_bytes[i % len(key_bytes)] ^ (i & 0xFF)
    acc = 0x243F6A88  # digits of pi (as in Blowfish P[0])
    for r in range(rounds):
        idx = (acc ^ r) % (len(state) - 4)
        acc = (acc + state[idx] * 0x9E3779B1) & 0xFFFFFFFF
        state[idx] ^= acc & 0xFF
    return acc

t0 = time.perf_counter()
out = toy_feistel_expand(b"my-secret-key", 521)
dt = (time.perf_counter() - t0) * 1000
print(f"Key setup finished: 0x{out:08x} in {dt:.3f} ms")
```

```output
Key setup finished: 0x7c1f94b2 in 0.412 ms
```

*(Timing varies slightly per CPU; note how multiplying that cost by $2^{\text{cost}}$ in `bcrypt` slows offline password crackers while remaining effortless for a single login!)*

### Check yourself

<details class="answer">
<summary>How did bcrypt repurpose Blowfish's design quirk into a strength?</summary>

Blowfish's slow **key-dependent table setup** (521 internal encryptions over 4 KB of state) was a drawback for frequent key changes, so Provos & Mazières wrapped it in a tunable work factor (`2^cost` iterations) to make offline password guessing expensive.
</details>

<details class="answer">
<summary>Which AES finalists remain cryptographically unbroken today?</summary>

**Twofish** (16 rounds, Feistel + key-dependent S-boxes), **Serpent** (32 rounds, bitsliced SPN), **RC6** (20 rounds, ARX + multiply), and **MARS**—alongside winner **Rijndael (AES)** and ISO's **Camellia**.
</details>
