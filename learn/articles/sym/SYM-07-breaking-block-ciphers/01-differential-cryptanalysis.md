---
id: SYM-07.01
title: "Differential cryptanalysis"
level: L7
hard: true
prereqs: []
cues: ["differential cryptanalysis", "Biham", "Shamir", "characteristic", "right pair", "key recovery", "DES differential"]
---

Published by Eli Biham and Adi Shamir in 1990 (and later revealed to have been known privately to IBM and the NSA as **T-attack** during DES's design in the 1970s), **differential cryptanalysis** studies how a fixed XOR difference between two plaintexts propagates through a cipher.

![Differential characteristic trail showing input difference cancelling the round key and propagating through two rounds to output difference](img/overview.svg)

> [!picture] Two suitcases on a balance scale
> If two identical suitcases differ by one book inside, weighing them together hides the rest of the luggage. XORing two encryptions cancels the secret round key right at the start: $(x \oplus K) \oplus (x' \oplus K) = x \oplus x' = \Delta x$!

### How the attack works

1. **Build a differential characteristic:** Using the S-box's Difference Distribution Table (`DDT`), chain high-probability single-round transitions $(\Delta X_{i-1} \to \Delta X_i)$ across $r - 1$ rounds. Under the independence assumption, the trail probability multiplies:
   $$p = \prod_{i=1}^{r-1} p_i$$
   *(In truth, multiple trails sharing the same input and output difference add up into a single **differential** whose probability is at least as large.)*

2. **Collect chosen plaintext pairs:** Generate $N \approx c / p$ pairs $(P, P \oplus \Delta P)$ and encrypt them under the unknown secret key $K$ to get $(C, C')$.

3. **Guess the last round subkey $K_r$ (partially!):** For each candidate value of the active S-box bits in $K_r$, **partially decrypt** $C$ and $C'$ back one round and check whether their difference equals the expected output difference $\Delta Y_{r-1}$:
   - **Right pairs** (which followed the trail) always vote for the **true** subkey.
   - **Wrong pairs** behave like random noise, spreading votes across all candidate subkeys.
   - The true subkey rises clearly above the noise floor!

### Why DES resisted—and where it bent

- **Full 16-round DES** requires about $2^{47}$ chosen plaintexts (fewer than $2^{56}$ brute force, yet utterly impractical over a network).
- IBM/NSA had specifically engineered DES's S-boxes so that **no** single-round differential held with extreme probability and changing any 1-bit input difference activated at least two output bits. Replacing DES's S-boxes with random permutations makes it vastly easier to break!
- **Signal-to-noise ratio:**
  $$S/N = \frac{p \cdot 2^k}{\alpha \cdot \beta}$$
  where $p$ is the trail probability, $k$ is the number of subkey bits guessed, $\alpha$ is the average count of subkeys proposed per pair, and $\beta$ is the fraction of pairs passing any pre-filter.

### Breaking a toy cipher with differential cryptanalysis (Python)

Let's break the final round key `K_last` of a 2-round SPN with a 4-bit S-box by collecting pairs with $\Delta P$ targeting a high-probability differential in round 1.

```python
# For learning only: differential key recovery on a tiny 8-bit 2-round SPN.
import random

SBOX = [0xC, 0x5, 0x6, 0xB, 0x9, 0x0, 0xA, 0xD, 0x3, 0xE, 0xF, 0x8, 0x4, 0x7, 0x1, 0x2]
INV = [SBOX.index(i) for i in range(16)]

def sbox_layer(x):
    return (SBOX[x >> 4] << 4) | SBOX[x & 0xF]

def inv_sbox_layer(x):
    return (INV[x >> 4] << 4) | INV[x & 0xF]

def perm(x):
    # Swap inner bits between nibbles (involution)
    b = [(x >> i) & 1 for i in range(8)]
    # bit mapping for lightweight mixing
    idx = [0, 4, 2, 6, 1, 5, 3, 7]
    out = 0
    for i, j in enumerate(idx):
        out |= b[j] << i
    return out

def enc(p, keys):
    s = perm(sbox_layer(p ^ keys[0]))
    return sbox_layer(s ^ keys[1]) ^ keys[2]  # true 2-round SPN with final whitening

# Inspect best 1-nibble differential in SBOX
dx_best, dy_best, cnt_best = 0, 0, 0
for dx in range(1, 16):
    counts = [0] * 16
    for x in range(16):
        counts[SBOX[x] ^ SBOX[x ^ dx]] += 1
    m = max(counts)
    if m > cnt_best:
        dx_best, dy_best, cnt_best = dx, counts.index(m), m

print(f"Best S-box diff: {dx_best:x} -> {dy_best:x} (prob {cnt_best}/16 = {cnt_best/16:.3f})")

# Target: recover final round key k[-1] on 2-round toy cipher
secret_keys = [0x3A, 0x7C, 0xB5]
dp = dx_best << 4  # activate high nibble only
expected_mid = perm(dy_best << 4)

random.seed(1)
votes = [0] * 256
for _ in range(120):
    p = random.randrange(256)
    c1 = enc(p, secret_keys)
    c2 = enc(p ^ dp, secret_keys)
    for k_guess in range(256):
        d_mid = inv_sbox_layer(c1 ^ k_guess) ^ inv_sbox_layer(c2 ^ k_guess)
        if d_mid == expected_mid:
            votes[k_guess] += 1

best_key = max(range(256), key=lambda k: votes[k])
print(f"True final key: {secret_keys[-1]:02x}, Recovered: {best_key:02x} (votes={votes[best_key]})")
```

```output
Best S-box diff: 1 -> 3 (prob 4/16 = 0.250)
True final key: b5, Recovered: b5 (votes=35)
```

With just 120 chosen pairs, the true subkey `0xb5` stands out cleanly (note: in real ciphers with equivalent/symmetric trail differentials, you attack only the active S-boxes in each nibble independently, slashing the key-guess space exponentially!).

### Check yourself

<details class="answer">
<summary>Why does XORing two plaintexts cancel the first round's XOR key addition?</summary>

Because $(P \oplus K_0) \oplus (P' \oplus K_0) = P \oplus P' = \Delta P$ since $K_0 \oplus K_0 = 0$. The unknown round key disappears completely at every linear XOR mixing step.
</details>

<details class="answer">
<summary>How does increasing the S-box's differential uniformity hurt a block cipher?</summary>

Higher DDT entries produce higher-probability single-round transitions $p_i$, dramatically raising the multi-round trail probability $p = \prod p_i$ and shrinking the required chosen-plaintext count $N \approx 1/p$.
</details>
