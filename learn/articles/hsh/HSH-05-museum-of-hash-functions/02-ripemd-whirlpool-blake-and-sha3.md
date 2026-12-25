---
id: HSH-05.02
title: "RIPEMD-160, Whirlpool, Tiger, BLAKE/BLAKE2/BLAKE3 and SHA-3/Keccak"
level: L5
hard: false
prereqs: []
cues: ["RIPEMD-160", "Whirlpool", "Tiger", "BLAKE", "BLAKE2", "BLAKE3", "SHA-3", "Keccak", "sponge construction", "rate", "capacity"]
---

This hall showcases the **strong** alternatives to SHA-1/SHA-2—culminating in **SHA-3 (Keccak)** and **BLAKE3**.

### RIPEMD-160 (Dobbertin, Bosselaers, Preneel, 1996)
- **Digest:** 160 bits. Original `RIPEMD` (128-bit) fell to Wang et al. (2004).
- **Idea:** Runs **two parallel independent MD-like 5-round computation lanes** in opposite/shifted order and adds them together at the end—making simultaneous differential cancellation much harder!
- **Status (2026):** **No full collision known** (only reduced-round attacks). However, its 160-bit output gives only an **80-bit birthday collision bound**—used in legacy **Bitcoin `HASH160`** (`RIPEMD160(SHA256(pk))`), not recommended for new standalone collision-resistant designs.

### Whirlpool (Vincent Rijmen & Paulo Barreto, 2000)
- **Digest:** **512 bits**. ISO/IEC 10118-3 standard.
- **Idea:** Built from a dedicated **AES-like 512-bit block cipher `W`** (10 rounds, 8×8 byte state, MDS diffusion) plugged into the **Miyaguchi–Preneel** compression function.
- **Status (2026):** **Unbroken** on full 10 rounds; strong conservative margin, though slower than SHA-512/BLAKE2 in software.

### Tiger (Ross Anderson & Eli Biham, 1995)
- **Digest:** **192 bits** (3 × 64-bit words), optimized specifically for **64-bit CPUs** using four large 8-to-64-bit S-boxes.
- **Status (2026):** Best collisions break 19 of 24 rounds; full Tiger remains technically unbroken, though 192 bits and table lookups (cache timing) make it **legacy**.

### SHA-3 / Keccak (Bertoni, Daemen, Peeters, Van Assche, 2008; FIPS 202, 2015)
Won NIST's open SHA-3 competition—explicitly designed with a **completely different architecture** from SHA-2 so any breakthrough against Merkle–Damgård won't touch SHA-3!

**The Sponge Construction:** Maintains an internal state of **$b = r + c$ bits** (for Keccak-f[1600], $b = 1600$ bits!):
- **Rate ($r$):** Outer portion XORed with message blocks (absorbing) and read out as digest blocks (squeezing).
- **Capacity ($c$):** Hidden inner portion **never** touched directly by input or output! Security level against generic attacks is **$c / 2$ bits** (e.g., `SHA3-256` uses $r = 1088$, $c = 512 \to 256$-bit collision/preimage margin!).

```text
  m_1   m_2   m_3                    z_1   z_2 ...
   |     |     |                      ^     ^
  XOR   XOR   XOR   (padding)         |     |
   v     v     v                      |     |
  [r] -> f -> [r] -> f -> [r] -> f -> [r] -> f -> ...
  [c]         [c]         [c]         [c]
       ABSORBING PHASE              SQUEEZING PHASE
```

- **Killer advantages:**
  - **Immune to length-extension attacks** (the secret capacity $c$ hides internal state!).
  - **Extendable-Output Functions (`SHAKE128`, `SHAKE256`):** Squeeze *arbitrary-length* digests or random streams directly—used heavily in **ML-KEM** and **ML-DSA**!
  - Fast in **hardware** (tiny permutation logic); slower than SHA-2/BLAKE3 in plain CPU software.

### BLAKE, BLAKE2 and BLAKE3 (Aumasson et al., 2008–2020)
- **BLAKE (2008):** SHA-3 finalist built on **ChaCha20's ARX quarter-round** inside a HAIFA compression structure (salt + counter + finalization).
- **BLAKE2 (`RFC 7693`, 2012):** Streamlined BLAKE (`BLAKE2b` 64-bit, `BLAKE2s` 32-bit)—faster than MD5/SHA-1/SHA-2 in software, built-in **keyed MAC** (no HMAC wrapper needed!) and **no length extension**. Used in **WireGuard**, **Argon2**, and **`libsodium`**.
- **BLAKE3 (2020):** Drops from 10–12 rounds to **7 rounds** (still huge margin!) and organizes messages into a **binary Merkle tree of 1 KB chunks**! Result: **massive SIMD + multi-core parallelism**, achieving **multiple GB/s per core**, native XOF, native keyed hashing, and **key derivation** in one unified primitive!

### Mini sponge simulation in Python (conceptual!)

```python
# For learning only: tiny educational sponge over a 64-bit state (r=32, c=32).
# Real Keccak-f[1600] uses r=1088, c=512 (for SHA3-256).
import hashlib

def toy_perm(state: bytes) -> bytes:
    # Stand-in for a bijective fixed permutation f (e.g., Keccak-f[1600])
    return hashlib.sha256(b"PERM" + state).digest()[:8]

def toy_sponge(data: bytes, out_len: int, rate=4):
    state = bytearray(8)  # 4-byte rate (r) + 4-byte capacity (c)
    # Pad with simple 10*1 rule
    padded = bytearray(data) + b"\x06"
    while len(padded) % rate != 0:
        padded += b"\x00"
    padded[-1] |= 0x80
    # Absorb
    for i in range(0, len(padded), rate):
        for j in range(rate):
            state[j] ^= padded[i + j]
        state = bytearray(toy_perm(bytes(state)))
    # Squeeze arbitrary length!
    out = bytearray()
    while len(out) < out_len:
        out.extend(state[:rate])
        if len(out) < out_len:
            state = bytearray(toy_perm(bytes(state)))
    return bytes(out[:out_len])

print("Short digest (8B):", toy_sponge(b"hello", 8).hex())
print("Long XOF (16B):   ", toy_sponge(b"hello", 16).hex())
```

```output
Short digest (8B): 944c594da02e228a
Long XOF (16B):    944c594da02e228a43e999809f818217
```

Notice the 8-byte prefix of the 16-byte XOF matches the 8-byte digest identically!

### Check yourself

<details class="answer">
<summary>Why is SHA-3/Keccak completely immune to length-extension attacks?</summary>

The digest only exposes the **rate ($r$)** portion of the internal state while keeping the **capacity ($c$)** hidden (e.g., 512 secret inner bits in SHA3-256). Without knowing $c$, an attacker cannot continue absorbing extra blocks from a final digest.
</details>

<details class="answer">
<summary>What architectural trick lets BLAKE3 hash huge files many times faster than SHA-256 on modern CPUs?</summary>

BLAKE3 splits the input into **1 KB chunks** inside a **binary Merkle tree**, letting SIMD lanes (AVX-512, NEON) and multiple CPU cores hash chunks in parallel instead of strictly sequentially.
</details>
