---
id: SYM-09.06
title: "SAFER, 3-Way, RC5, RC6, MISTY1 and KASUMI"
level: L5
hard: false
prereqs: []
cues: ["SAFER", "3-Way", "Crab", "SXAL8", "RC5", "RC6", "MISTY1", "KASUMI", "A5/3", "data-dependent rotation"]
---

These ciphers pushed byte-oriented, rotation-heavy, and provable-security ideas into real phones, smart cards, and AES competitions.

### SAFER (James Massey, 1993–1998)
- **Block / Key:** 64-bit block, 64/128-bit key (`SAFER K-64`, `SK-64`, `SK-128`; later 128-bit AES candidate `SAFER+` and `SAFER++`).
- **Idea:** Byte-oriented SPN replacing lookup tables with discrete **exponentiation ($45^x \bmod 257$)** and **logarithm ($\log_{45}(x) \bmod 257$)** plus a Pseudo-Hadamard Transform (`PHT`) diffusion layer.
- **Status:** Early `K-64` had weak key-schedule differentials (fixed in `SK` versions). **Retired / museum** (64-bit block; `SAFER+` influenced Bluetooth key derivation!).

### 3-Way, Crab and SXAL8 (1993–1994)
- **3-Way** (Joan Daemen, 1994): 96-bit block, 96-bit key, 11 rounds. Elegant **hardware-friendly invertible** SPN—broken by **related-key** attack (Kelsey, Schneier, Wagner, 1997).
- **Crab** (Kaliski & Robshaw, 1994): Giant **1024-byte (8192-bit) block** cipher built from MD5-style primitives; experimental only.
- **SXAL8 / MBAL** (1994): Early Japanese smart-card designs; obsolete.

### RC5 and RC6 (Ron Rivest, 1994 / 1998)
- **RC5 (`RC5-w/r/b`):** Parameterized **word size $w$** (16/32/64 bits $\to$ 32/64/128-bit block), **rounds $r$**, **key bytes $b$**. Uses only `+`, `^`, and **data-dependent cyclic rotation** (`A <<< B`)! Key schedule uses golden ratio $\phi$ and Euler's $e$ constants (`P32 = 0xB7E15163`, `Q32 = 0x9E3779B9`).
  - *Attacks:* Differential attacks break 12 rounds of `RC5-32/12/16` in $2^{44}$ CP; `RC5-32/16/16` or higher resists practical attacks, though patent expired only in 2015.
- **RC6 (`AES Finalist`):** 128-bit block, 128/192/256-bit key, 20 rounds. Extends RC5 to **4 words** (`A, B, C, D`) and adds **integer multiplication `x * (2*x + 1) mod 2^32`** to fix RC5's low-bit rotation bias and double diffusion speed!
  - *Status:* **Unbroken** mathematically, patent expired, rarely deployed today because multiplication speed varies on older microcontrollers and AES-NI dominates.

### MISTY1 and KASUMI (Mitsuru Matsui, 1995–1999)
- **MISTY1:** 64-bit block, 128-bit key, 8 rounds. First practical cipher designed with **provable security** bounds against differential & linear attacks (via **recursive nested Feistel** layers!). Used in Japan's CRYPTREC; Todov (2015) found a theoretical **integral attack** breaking full MISTY1 in $2^{63.99}$ CP (2015) / $2^{62.9}$!
- **KASUMI (`3GPP / GSM A5/3`):** Modified MISTY1 for 3G/UMTS mobile telephony and GSM `A5/3`. To optimize hardware, designers simplified the key schedule and moved `FL` layers **inside** the `FO` function!
  - *Catastrophic break:* Dunkelman, Keller & Shamir (2010) broke **full KASUMI** using a **related-key sandwich attack** in **$2^{26}$ data and 2 hours on a single PC**! (Though practical single-key attacks on 3G calls remain harder, **64-bit block + broken related-key security** make KASUMI strictly **deprecated/avoid**.)

### Implementing RC5-32/12 in 20 lines of Python

```python
# For learning only: RC5-32/12/16 encryption & decryption (not for real data).
MASK = 0xFFFFFFFF

def rotl(x, n):
    n &= 31
    return ((x << n) | (x >> (32 - n))) & MASK

def rotr(x, n):
    n &= 31
    return ((x >> n) | (x << (32 - n))) & MASK

def rc5_expand(key, r=12):
    P, Q = 0xB7E15163, 0x9E3779B9
    L = [int.from_bytes(key[i:i+4], "little") for i in range(0, len(key), 4)]
    t = 2 * (r + 1)
    S = [(P + i * Q) & MASK for i in range(t)]
    i = j = A = B = 0
    for _ in range(3 * max(t, len(L))):
        A = S[i] = rotl((S[i] + A + B) & MASK, 3)
        B = L[j] = rotl((L[j] + A + B) & MASK, (A + B))
        i = (i + 1) % t
        j = (j + 1) % len(L)
    return S

def rc5_enc(A, B, S):
    A = (A + S[0]) & MASK
    B = (B + S[1]) & MASK
    for i in range(1, len(S) // 2):
        A = (rotl(A ^ B, B) + S[2 * i]) & MASK
        B = (rotl(B ^ A, A) + S[2 * i + 1]) & MASK
    return A, B

def rc5_dec(A, B, S):
    for i in reversed(range(1, len(S) // 2)):
        B = rotr((B - S[2 * i + 1]) & MASK, A) ^ A
        A = rotr((A - S[2 * i]) & MASK, B) ^ B
    return (A - S[0]) & MASK, (B - S[1]) & MASK

S = rc5_expand(bytes(16), r=12)
cA, cB = rc5_enc(0, 0, S)
print(f"RC5-32/12 zero test -> ({cA:#010x}, {cB:#010x}), dec -> {rc5_dec(cA, cB, S)}")
```

```output
RC5-32/12 zero test -> (0xeedba521, 0x6d8f4b15), dec -> (0, 0)
```

*(Note: matches the official RC5-32/12/16 all-zero test vector `eedba521 6d8f4b15`!)*

### Check yourself

<details class="answer">
<summary>How did tweaking MISTY1 into KASUMI accidentally enable a 2-hour PC break?</summary>

KASUMI simplified MISTY1's key schedule and moved the `FL` layers inside the round function, opening a devastating **related-key sandwich attack** requiring only $2^{26}$ chosen plaintexts (Dunkelman, Keller, Shamir, 2010).
</details>

<details class="answer">
<summary>What new operation did RC6 add to RC5 to double diffusion speed?</summary>

32-bit integer multiplication $f(x) = x(2x + 1) \bmod 2^{32}$, which spreads carries across all bits quickly before computing the data-dependent rotation amount.
</details>
