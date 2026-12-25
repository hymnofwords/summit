---
id: SYM-08.03
title: "Whitening (DES-X), Even-Mansour and doubling"
level: L5
hard: false
prereqs: []
cues: ["whitening", "DES-X", "Even-Mansour", "CDMF", "key shortening", "xDESi", "block doubling"]
---

If a cipher's inner rounds are already strong against differential and linear attacks, and its only problem is a **short key** (like DES's 56-bit key), you do **not** have to pay for 3 full encryptions! **Key whitening** adds two cheap XOR masks around the cipher.

### DES-X (Ron Rivest, 1984)

$$\text{DES-X}_{K, K_1, K_2}(P) = K_2 \oplus \text{DES}_K(P \oplus K_1)$$

- **Cost:** Almost zero—just two 64-bit XORs alongside one DES call!
- **Key size:** $56 + 64 + 64 = 184$ bits (or 120 bits if $K_2$ is derived from $K_1$, though independent keys are standard).
- **Security (Kilian & Rogaway, 1996):** Against generic brute force, an attacker with $m$ known plaintext–ciphertext pairs needs roughly:
  $$T \approx 2^{56 + 64 - \log_2 m} = \frac{2^{120}}{m}$$
  Even with $2^{32}$ known plaintexts, that is still **$2^{88}$** work—far stronger than single DES ($2^{56}$)!
- **What whitening does *NOT* fix:** It does **not** enlarge the 64-bit block size (Sweet32 still applies!), and it does **not** fix **differential or linear attacks** directly because $(P \oplus K_1) \oplus (P' \oplus K_1) = P \oplus P'$ cancels $K_1$!

### The Even–Mansour construction (1991)

What if you remove the cipher's key $K$ completely and wrap a **public, fixed, unkeyed permutation** $\pi$ between two secret keys?

$$E_{K_1, K_2}(P) = K_2 \oplus \pi(P \oplus K_1)$$

Even & Mansour proved this startlingly minimalist cipher is **provably secure** in the ideal permutation model up to the tradeoff bound:

$$D \cdot T = \Omega(2^n)$$

where $D$ is the number of encryption/decryption queries and $T$ is offline queries to $\pi$. (In single-key Even–Mansour, $K_1 = K_2 = K$ achieves the exact same bound!)

**Why you care today:** Iterated Even–Mansour is the exact theoretical blueprint behind **SPN ciphers like AES**—every round alternates a round key XOR with a fixed unkeyed permutation!

### Toy DES-X whitening vs slide/differential caveat (Python)

```python
# For learning only: DES-X whitening around a toy cipher.
def desx_enc(enc_fn, k_inner, k_pre, k_post, pt):
    return enc_fn(k_inner, pt ^ k_pre) ^ k_post

def desx_dec(dec_fn, k_inner, k_pre, k_post, ct):
    return dec_fn(k_inner, ct ^ k_post) ^ k_pre

# Verify XOR whitening hides input/output values from direct inner-cipher queries
# while leaving XOR differentials completely unchanged:
P1, P2 = 0x12345678, 0x12345600
k_pre = 0xDEADBEEF
print(f"Input diff before whitening:  0x{P1 ^ P2:08x}")
print(f"Input diff after  whitening:  0x{(P1 ^ k_pre) ^ (P2 ^ k_pre):08x}")
```

```output
Input diff before whitening:  0x00000078
Input diff after  whitening:  0x00000078
```

### Other historical twists

- **Doubling the block size:** Schemes like `Luby-Rackoff`, `Bear/Lion`, or naive block-doubling Feistel tricks attempt to construct a 128-bit cipher out of 64-bit building blocks—tricky to get right without subtle birthday-bound or slide flaws.
- **Quintuple encryption / `xDESi`:** Historical proposals stacking 5 stages to guard against hypothetical 3DES breaks; unnecessary once 128-bit AES arrived.
- **CDMF (Commercial Data Masking Facility, IBM):** Deliberately **weakened** 56-bit DES down to an effective **40-bit key** (by hashing/masking bits) solely to comply with 1990s US export rules! Now purely a historical cautionary tale.

### Check yourself

<details class="answer">
<summary>What attacks does DES-X key whitening defeat, and which ones does it fail to defeat?</summary>

It strongly defeats **exhaustive key search** (pushing $2^{56}$ up to $\approx 2^{120}/m$) and **precomputed lookup tables** for a fixed plaintext. It does **not** fix the 64-bit block limit (Sweet32), nor does it prevent **differential or linear cryptanalysis** because XOR cancels input/output whitening keys.
</details>

<details class="answer">
<summary>What is the Even–Mansour security tradeoff for an $n$-bit public permutation?</summary>

Any generic attack requires data $D$ and offline permutation queries $T$ satisfying $D \cdot T = \Omega(2^n)$ (so balanced complexity is $2^{n/2}$).
</details>
