---
id: SYM-08.02
title: "Triple encryption (3DES and EDE)"
level: L5
hard: false
prereqs: []
cues: ["3DES", "Triple DES", "EDE", "3TDEA", "2TDEA", "Sweet32", "inner CBC", "outer CBC", "withdrawn"]
---

Because Double-DES fell to $2^{57}$ meet-in-the-middle, IBM and ANSI moved to **Triple DES (3DES / TDEA)**:

$$C = E_{K_3}\!\Bigl(D_{K_2}\!\bigl(E_{K_1}(P)\bigr)\Bigr)$$

### Why EDE (Encrypt–Decrypt–Encrypt)?

Using **Decrypt** in the middle adds zero security weakness (since $D_{K_2}$ is just another permutation), and buys **backward compatibility**: setting $K_1 = K_2 = K_3$ collapses 3DES seamlessly to **single DES**:

$$E_{K}(D_{K}(E_{K}(P))) = E_{K}(P)$$

### The three keying options

| Option | Keys | Key length | Best attack | Status |
|---|---|---|---|---|
| **3-key 3DES (`3TDEA`)** | $K_1 \neq K_2 \neq K_3$ | 168 bits (192 w/ parity) | **$2^{112}$** time, $2^{56}$ memory (MITM) | **Withdrawn Jan 2024** |
| **2-key 3DES (`2TDEA`)** | $K_1 \neq K_2,\; K_3 = K_1$ | 112 bits | **$2^{112 - \log_2 n}$** (van Oorschot–Wiener: $2^{80}$ w/ $2^{40}$ KP!) | **Disallowed since 2017** |
| **1-key 3DES** | $K_1 = K_2 = K_3$ | 56 bits | $2^{56}$ (same as DES) | Broken since 1998 |

> [!why] Why 3-key 3DES only gives 112-bit security (not 168)
> Meet-in-the-middle cuts between $E_{K_1}$ and $D_{K_2}$: compute $E_{K_1}(P)$ forward ($2^{56}$ memory) and $D_{K_3}(C) \to E_{K_2}(\cdot)$ backward ($2^{112}$ work). Even better, **Lucks (1998)** shaved this slightly below $2^{108.2}$ with chosen plaintexts.

### Outer CBC vs Inner CBC

When chaining 3DES in CBC mode, two ways exist:
- **Outer CBC (standard):** Run the full EDE triple block cipher inside **one** CBC loop: $C_i = E_{K_3}(D_{K_2}(E_{K_1}(P_i \oplus C_{i-1})))$. Safer against differential/chosen-block splices.
- **Inner CBC:** Run three separate CBC passes with three IVs. **Weaker**—an attacker can flip/modify individual intermediate blocks and mount **chosen-ciphertext splice attacks** that recover keys faster!

### Sweet32 (2016): the fatal 64-bit block limit

No matter how many times you run DES in series, its **block size remains 64 bits**.

In 2016, Karthikeyan Bhargavan and Gaëtan Leurent demonstrated **Sweet32**: in long-lived HTTPS (`TLS`) or OpenVPN sessions using 3DES-CBC (or Blowfish-CBC), encrypting around **$2^{32}$ blocks ($\approx 32\text{ GB}$)** produces a ciphertext collision $C_i = C_j$ with high probability by the birthday paradox:

$$C_i = C_j \implies P_i \oplus C_{i-1} = P_j \oplus C_{j-1} \implies P_i \oplus P_j = C_{i-1} \oplus C_{j-1}$$

With known HTTP headers, Sweet32 recovered **secret session cookies** in under an hour!

**Modern status (2026):** NIST **formally withdrew Triple DES (`SP 800-67 Rev. 2`) on January 1, 2024** for all new encryption. Legacy decryption of archived historical data is the only permitted exception. Use **AES-GCM** or **ChaCha20-Poly1305**.

### Calculating 3DES collision risk in Python

```python
import math

def collision_prob(num_blocks, block_bits=64):
    # Birthday approximation: 1 - exp(-N*(N-1) / (2 * 2^b))
    space = 2 ** block_bits
    return 1.0 - math.exp(-(num_blocks * (num_blocks - 1)) / (2.0 * space))

for label, gb in [("1 GB", 1), ("8 GB", 8), ("32 GB", 32), ("128 GB", 128)]:
    blocks_64 = (gb * (1024 ** 3)) // 8
    print(f"{label:>6}: 64-bit block (3DES) collision prob = {collision_prob(blocks_64, 64):.6f}")

blocks_1tb_aes = (1024 * (1024 ** 3)) // 16
print(f"  1 TB: 128-bit block (AES) collision prob = {collision_prob(blocks_1tb_aes, 128):.3e}")
```

```output
  1 GB: 64-bit block (3DES) collision prob = 0.000488
  8 GB: 64-bit block (3DES) collision prob = 0.030767
 32 GB: 64-bit block (3DES) collision prob = 0.393469
128 GB: 64-bit block (3DES) collision prob = 0.999665
  1 TB: 128-bit block (AES) collision prob = 0.000e+00
```

At **32 GB**, a single 3DES key already carries a **39.3%** collision chance—and by **128 GB**, a collision is **99.97% guaranteed**! Meanwhile 1 TB of AES rounds to `0.000e+00` in IEEE-754 double precision!

### Check yourself

<details class="answer">
<summary>Why does 3DES use Encrypt–Decrypt–Encrypt (EDE) instead of Encrypt–Encrypt–Encrypt (EEE)?</summary>

For backward compatibility with single DES: setting $K_1 = K_2 = K_3$ causes $E_K(D_K(E_K(P))) = E_K(P)$, so 3DES hardware could talk to legacy DES systems with one setting.
</details>

<details class="answer">
<summary>Why did NIST withdraw 3DES even though 3-key 3DES resists brute force up to $2^{112}$?</summary>

Because its **64-bit block size** causes birthday-bound ciphertext collisions after tens of gigabytes (**Sweet32**, 2016), leaking plaintext XOR differences in CBC/CTR modes—and 3DES is drastically slower than hardware-accelerated AES.
</details>
