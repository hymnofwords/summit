---
id: SYM-09.07
title: "Lightweight ciphers and the rest of the shelf (PRESENT, Simon, Speck, TEA)"
level: L5
hard: false
prereqs: []
cues: ["PRESENT", "Simon", "Speck", "TEA", "XTEA", "XXTEA", "MacGuffin", "BaseKing", "equivalent keys", "lightweight"]
---

Tiny RFID tags, smart sensors, and embedded microcontrollers drove a wave of **lightweight block ciphers**—and early minimalist designs like **TEA** taught a painful lesson about equivalent keys.

### PRESENT (Bogdanov et al., 2007) — ISO/IEC 29192-2
- **Block / Key / Rounds:** **64-bit block**, **80 or 128-bit key**, **31-round SPN**.
- **Idea:** Ultra-tiny **hardware gate footprint** (~1,000–1,570 GE): a single 4-bit S-box applied 16 times, followed by a **wire-only bit permutation** (zero logic gates in silicon!).
- **Status:** Well-studied lightweight ISO standard for **extreme hardware constraints** with low data volumes. Still a **64-bit block**, so do not use for gigabyte streams; for new lightweight AEAD, **NIST selected Ascon (2023)**.

### Simon and Speck (NSA, 2013)
- **Block / Key:** Flexible family from 32/64-bit up to **128/128, 128/192, and 128/256-bit** blocks/keys!
- **Simon:** Hardware-optimized **Feistel** cipher using only bitwise AND, XOR, and circular shifts (`(ROL(x,1) & ROL(x,8)) ^ ROL(x,2)`).
- **Speck:** Software-optimized **ARX** cipher (add, rotate, XOR)—blazingly fast on tiny 8/16/32-bit microcontrollers!
- **Controversy & Status:** Both survived strong public cryptanalysis on full rounds (Speck-128/256 and Simon-128/256 retain solid margins). However, **ISO/IEC initially rejected** standardizing them in 2018 over post-Snowden trust concerns (missing design rationale); both remain widely benchmarked references in lightweight research.

### TEA, XTEA and XXTEA (Wheeler & Needham, Cambridge, 1994–1998)
- **TEA (Tiny Encryption Algorithm):** 64-bit block, 128-bit key, 64 Feistel half-rounds (32 cycles). Fits in **10 lines of code** using the golden-ratio constant `delta = 0x9E3779B9`.
- **Fatal flaw — Equivalent Keys!** Flipping **bit 31** of `K[0]` and `K[1]` (or `K[2]` and `K[3]`) simultaneously **produces the exact same ciphertext for every input**! Each key has **3 equivalent keys**, cutting effective entropy to **126 bits** and enabling a trivial **related-key attack** in $2^{23}$ chosen plaintexts (Kelsey, Schneier, Wagner, 1996). That killed TEA's use as a hash function (e.g., Xbox bootloader bypass!).
- **XTEA / XXTEA:** Fixed the equivalent-key schedule slightly; XXTEA (1998) supports variable block lengths but fell to chosen-plaintext differential attacks (Yarrkov, 2010). **Status: Avoid all TEA variants.**

### Rapid index cards: the rest of the shelf

| Cipher | Year | Idea | Fate / Lesson |
|---|---|---|---|
| **MacGuffin** | 1994 | Unbalanced 32/32→16/48 Feistel variant of DES | Broken in hours via differential cryptanalysis |
| **BaseKing** | 1993 | Self-inverse predecessor to 3-Way | Superseded by 3-Way & AES |
| **Rao–Nam** | 1987 | Private-key error-correcting code cipher | Broken via chosen plaintext; algebraic codes leak structure |
| **McEliece-style / Li–Wang** | 1990s | Experimental algebraic/matrix block schemes | Academic curiosities; never vetted for deployment |
| **CRYPTO-MECCANO** | 1995 | Modular composite scheme | Obsolete museum entry |

### Demonstrating TEA's equivalent-key flaw in Python

```python
# For learning only: proves TEA has 4 equivalent keys producing IDENTICAL ciphertexts!
MASK = 0xFFFFFFFF
DELTA = 0x9E3779B9

def tea_encrypt(v0, v1, k):
    s = 0
    for _ in range(32):
        s = (s + DELTA) & MASK
        v0 = (v0 + (((v1 << 4) + k[0]) ^ (v1 + s) ^ ((v1 >> 5) + k[1]))) & MASK
        v1 = (v1 + (((v0 << 4) + k[2]) ^ (v0 + s) ^ ((v0 >> 5) + k[3]))) & MASK
    return v0, v1

k_orig = [0x11223344, 0x55667788, 0x99AABBCC, 0xDDEEFF00]
# Flip MSB (0x80000000) in k[0] AND k[1] simultaneously:
k_eq1 = [k_orig[0] ^ 0x80000000, k_orig[1] ^ 0x80000000, k_orig[2], k_orig[3]]
k_eq2 = [k_orig[0], k_orig[1], k_orig[2] ^ 0x80000000, k_orig[3] ^ 0x80000000]
k_eq3 = [x ^ 0x80000000 for x in k_orig]

pt = (0x01234567, 0x89ABCDEF)
cts = {tea_encrypt(*pt, k) for k in [k_orig, k_eq1, k_eq2, k_eq3]}
print("Distinct ciphertexts from 4 DIFFERENT keys:", len(cts))
print("All produce:", tuple(hex(x) for x in next(iter(cts))))
```

```output
Distinct ciphertexts from 4 DIFFERENT keys: 1
All produce: ('0x64041949', '0xaea49584')
```

*(Just like FEAL's byte MSB, flipping bit 31 in two XORed 32-bit terms cancels with zero carry modulo $2^{32}$—giving 4 distinct 128-bit keys the exact same encryption map!)*

### Check yourself

<details class="answer">
<summary>Why does every TEA key have three other equivalent keys?</summary>

Inside TEA's round function, flipping the most significant bit (`0x80000000`) of `k[0]` and `k[1]` simultaneously flips bit 31 of both addition results with no carry out mod $2^{32}$, and the XOR cancels both flips identically. The same holds independently for `(k[2], k[3])`, yielding $2 \times 2 = 4$ equivalent keys.
</details>

<details class="answer">
<summary>What is the difference between NSA's Simon and Speck lightweight ciphers?</summary>

**Simon** is a hardware-optimized Feistel cipher built from AND, XOR, and shifts (tiny silicon area). **Speck** is a software-optimized ARX cipher (add, rotate, XOR) designed for high throughput on small CPUs.
</details>
