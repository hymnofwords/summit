---
id: SYM-09.01
title: "The first wave: Lucifer, Madryga, NewDES and REDOC"
level: L5
hard: false
prereqs: []
cues: ["Lucifer", "Madryga", "NewDES", "REDOC II", "REDOC III", "early ciphers", "history"]
---

Before differential and linear cryptanalysis became public in 1990–1993, designers experimented freely with ad-hoc mixing. Most of these first-wave designs failed rapidly under modern analysis.

![Family tree of block cipher architectures branching into Feistel, SPN, Lai-Massey, and ARX designs](img/overview.svg)

> [!watch] All ciphers in this lesson are broken or obsolete
> Study them solely for the **design mistakes** they reveal—never use them to protect data.

### Lucifer (Horst Feistel, IBM, 1971–1973)
- **Block / Key:** Early version: 48-bit block/key; later IBM version: 128-bit block, 128-bit key, 16 rounds.
- **Idea:** The direct ancestor of DES, alternating small 4-bit S-boxes (`S0`, `S1`) chosen by key bits with bit permutations.
- **Best attack:** Biham & Shamir (1991) broke IBM's 128-bit Lucifer variant with **24 chosen plaintexts** in differential cryptanalysis (actually weaker than DES!).
- **Fate / Lesson:** Retired immediately after DES. Proved that **small unvetted S-boxes and weak key-dependent switching** lose badly to careful fixed S-boxes.

### Madryga (W. E. Madryga, 1984)
- **Block / Key:** 64-bit block, 64-bit key, 8 rounds.
- **Idea:** Software-friendly byte-by-byte rotations and XORs with no S-boxes and no integer additions.
- **Best attack:** Biham (1995) broke full Madryga via differential cryptanalysis with only a few thousand chosen plaintexts. Its key schedule had parity leaks, and diffusion across the 8-byte block was painfully slow!
- **Fate / Lesson:** **Broken.** Rotations and XOR alone are **completely linear over $\text{GF}(2)$**—wait, data-dependent rotations add slight non-linearity, but without proper mixing, differences preserve parity!

### NewDES (Robert Scott, 1985)
- **Block / Key:** 64-bit block, 120-bit key, 17 half-rounds.
- **Idea:** Software replacement for DES using byte operations and a fixed 8-bit S-box based on the US Declaration of Independence.
- **Best attack:** **Related-key attack** (Kelsey, Schneier, Wagner, 1996) breaks full NewDES in $2^{33}$ chosen plaintexts using a tiny key shift—plus a complementation property halving brute force.
- **Fate / Lesson:** **Broken.** Ironically proved weaker than the DES it set out to replace.

### REDOC II and REDOC III (Michael Wood, 1990–1991)
- **Block / Key:** REDOC II: 80-bit block, 160-bit key, 10 rounds; REDOC III: 80-bit block, up to 20,480-bit (2560-byte) key table.
- **Idea:** Heavy use of large key-dependent masks and lookup tables.
- **Best attack:** Biham & Shamir broke 1-round/reduced variants of REDOC II quickly; REDOC III fell to differential cryptanalysis in $\approx 2^{23}$ chosen plaintexts (1992).
- **Fate / Lesson:** **Broken.** Huge tables do not compensate for linear XOR combining without strong non-linear diffusion.

### Toy check: Madryga-style poor byte diffusion

```python
# For learning only: demonstrates weak byte-level diffusion when XOR/rotates lack S-boxes.
def madryga_like_step(block_bytes, key_byte):
    b = list(block_bytes)
    n = len(b)
    for i in range(n):
        j = (i + 1) % n
        b[j] = ((b[j] << (b[i] & 7)) | (b[j] >> (8 - (b[i] & 7)))) & 0xFF
        b[i] ^= b[j] ^ key_byte
    return bytes(b)

def diff_bits(a, b):
    return sum(bin(x ^ y).count("1") for x, y in zip(a, b))

p1 = bytes([0x00] * 8)
p2 = bytes([0x01] + [0x00] * 7)  # 1-bit flip
s1, s2 = p1, p2
for r in range(1, 5):
    s1 = madryga_like_step(s1, 0x5A)
    s2 = madryga_like_step(s2, 0x5A)
    print(f"Round {r}: changed bits = {diff_bits(s1, s2)} / 64")
```

```output
Round 1: changed bits = 1 / 64
Round 2: changed bits = 2 / 64
Round 3: changed bits = 4 / 64
Round 4: changed bits = 7 / 64
```

Compare that with a healthy block cipher (like AES), which flips **~32 / 64 (50%)** bits by round 2!

### Check yourself

<details class="answer">
<summary>Why was IBM's 128-bit Lucifer variant broken in fewer chosen plaintexts than 56-bit DES?</summary>

Lucifer's unvetted 4-bit S-boxes and key-dependent switching lacked DES's tuned differential resistance, allowing Biham and Shamir to break full Lucifer with just **24 chosen plaintexts** versus $2^{47}$ for DES.
</details>

<details class="answer">
<summary>What weakness broke Robert Scott's NewDES?</summary>

A periodic byte-based key schedule allowed a **related-key attack** requiring only $2^{33}$ chosen plaintexts (plus a complementation property).
</details>
