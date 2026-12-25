---
id: SYM-10.04
title: "Real-world radio ciphers: A5/1, A5/2, E0, Trivium and Grain"
level: L6
hard: true
prereqs: []
cues: ["A5/1", "A5/2", "GSM", "E0", "Bluetooth", "Trivium", "Grain", "eSTREAM", "rainbow tables", "majority clocking"]
---

Shift-register ciphers weren't just academic exercises—they protected **billions** of mobile phone calls (**GSM**) and **Bluetooth** headsets, and evolved into today's modern lightweight hardware ciphers (**Trivium**, **Grain-128AEAD**).

### A5/1 (GSM voice encryption, 1987) — **BROKEN**
- **State:** 64 bits split across **3 LFSRs** of lengths **19**, **22**, and **23** ($19 + 22 + 23 = 64$).
- **Clocking rule (majority):** Each LFSR has one designated clocking bit (`R1[8]`, `R2[10]`, `R3[10]`). Compute `maj = majority(c1, c2, c3)`. Any LFSR whose clocking bit **equals `maj`** advances one step! Output bit = `R1[18] ^ R2[21] ^ R3[22]`.
- **Initialization:** Clock in 64-bit session key $K_c$ and 22-bit frame number, then discard 100 warmup clocks. Each GSM burst produces 228 bits (114 uplink + 114 downlink).
- **Why it broke:** Kept secret by **security through obscurity** until reverse-engineered in 1999 by Marc Briceno, Ian Goldberg & David Wagner! Worse, its **64-bit key/state** (often weakened further with 10 zeroed key bits in some deployments!) let **Biryukov–Shamir–Wagner (2000)** and **Karsten Nohl (2009)** build **~2 TB rainbow tables** that crack a GSM call in **seconds** from just a few known frames!

### A5/2 (GSM export-crippled cipher, 1989) — **CATASTROPHICALLY BROKEN**
- **Idea:** Added a **4th 17-bit LFSR** solely to clock the other three, supposedly to weaken export GSM phones.
- **Break:** Barkan, Biham & Keller (2003) found a **ciphertext-only** attack breaking A5/2 in **milliseconds** on a laptop—and because GSM reused the same session key $K_c$ across A5/1 and A5/2, tricking a phone into negotiating A5/2 exposed A5/1 calls too! **Banned by GSMA in 2006.**

### E0 (Bluetooth Classic BR/EDR, 1999) — **LEGACY / WEAK**
- **State:** **4 LFSRs** totaling **128 bits** (`25, 31, 33, 39`) combined with a **2-bit carry/blend FSM** (`4` bits of memory).
- **Break:** Lu, Meier & Vaudenay (2005) broke E0 in **$2^{38}$ operations** (~2 minutes of work once $2^{24}$ frames are observed), well below 128-bit security. Modern **Bluetooth Low Energy (LE) and Secure Connections** replaced E0 with **AES-CCM**!

### Modern survivors: Trivium & Grain (eSTREAM Hardware Portfolio, 2005–2026)

| Cipher | State / Key / IV | Core design | Best attack | Status (2026) |
|---|---|---|---|---|
| **Trivium** (De Cannière & Preneel) | 288-bit state / 80-bit key & IV | **3 coupled NLFSRs** with quadratic AND gates (`a & b`), **1152 warmup** clocks (4 full rotations!) | No practical attack on full Trivium (cube attacks only break reduced warmup) | **Sound** (ISO/IEC 29192-3 HW standard; 80-bit key suits lightweight only) |
| **Grain-128AEAD** (Hell, Johansson, Meier) | 256-bit state / 128-bit key / 96-bit IV | **128-bit LFSR + 128-bit NLFSR** + non-linear filter + integrated MAC | No practical break on full version | **Sound** (NIST LWC finalist; strong hardware AEAD) |

### Implementing A5/1's majority-clocking core in Python

```python
# For learning only: A5/1 core majority clocking (broken cipher—never use for security!).
def a51_step(r1, r2, r3):
    # r1: 19b, r2: 22b, r3: 23b (stored as ints, LSB = index 0)
    c1, c2, c3 = (r1 >> 8) & 1, (r2 >> 10) & 1, (r3 >> 10) & 1
    maj = (c1 & c2) | (c1 & c3) | (c2 & c3)
    if c1 == maj:
        fb = ((r1 >> 13) ^ (r1 >> 16) ^ (r1 >> 17) ^ (r1 >> 18)) & 1
        r1 = ((r1 << 1) & 0x7FFFF) | fb
    if c2 == maj:
        fb = ((r2 >> 20) ^ (r2 >> 21)) & 1
        r2 = ((r2 << 1) & 0x3FFFFF) | fb
    if c3 == maj:
        fb = ((r3 >> 7) ^ (r3 >> 20) ^ (r3 >> 21) ^ (r3 >> 22)) & 1
        r3 = ((r3 << 1) & 0x7FFFFF) | fb
    out = ((r1 >> 18) ^ (r2 >> 21) ^ (r3 >> 22)) & 1
    return out, r1, r2, r3

r1, r2, r3 = 0x5A5A5, 0x123456, 0x654321
bits = []
for _ in range(32):
    b, r1, r2, r3 = a51_step(r1, r2, r3)
    bits.append(str(b))
print("A5/1 sample keystream:", "".join(bits))
```

```output
A5/1 sample keystream: 10011101010110011000111010110100
```

*(Note: Hughes XPD/KPD, Nanoteq, and Rambutan were proprietary Cold-War/telecom LFSR designs—mostly kept secret and largely superseded once open AES/eSTREAM standards proved superior.)*

### Check yourself

<details class="answer">
<summary>How does A5/1's majority clocking guarantee at least two registers move on every tick?</summary>

Among three binary clocking bits `(c1, c2, c3)`, the majority value appears either **2 times** or **3 times**—never 0 or 1. Every register matching `maj` advances, so 2 or 3 registers shift on every single clock.
</details>

<details class="answer">
<summary>What separates modern Trivium and Grain from broken classical LFSR combiners like Geffe?</summary>

Trivium and Grain use **large internal states (256–288 bits)**, **non-linear feedback (NLFSRs)** with quadratic terms, and extensive **warmup initialization rounds** (e.g., 1152 rounds in Trivium) that thoroughly mix key and IV before outputting a single bit.
</details>
