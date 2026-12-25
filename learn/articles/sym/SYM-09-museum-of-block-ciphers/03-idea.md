---
id: SYM-09.03
title: "IDEA (International Data Encryption Algorithm)"
level: L5
hard: false
prereqs: []
cues: ["IDEA", "Lai-Massey", "PGP", "mod 65537", "weak keys", "incompatible group operations"]
---

Designed by **Xuejia Lai and James Massey** (ETH Zurich, **1991**, evolving from PES), **IDEA** was widely celebrated in the 1990s as the cleanest, strongest DES replacement—famous for powering **PGP** (*Pretty Good Privacy*).

- **Block / Key / Rounds:** **64-bit block**, **128-bit key**, **8.5 rounds**.
- **Structure:** **Lai–Massey** network—**zero S-boxes and zero lookup tables**!
- **Core idea:** Mix **three algebraically incompatible group operations** on 16-bit unsigned words:
  1. **Bitwise XOR** ($\oplus$)
  2. **Addition modulo $2^{16} = 65{,}536$** ($\boxplus$)
  3. **Multiplication modulo $2^{16} + 1 = 65{,}537$** ($\odot$), where **`0x0000` represents $2^{16} = 65{,}536 \equiv -1$**! (Since $65{,}537$ is a Fermat **prime**, every non-zero element mod 65,537 has a unique multiplicative inverse!)

> [!why] Why no two operations associate or distribute cleanly
> Mixing XOR, mod-$2^{16}$ addition, and mod-$65{,}537$ multiplication destroys simple algebraic, linear, and differential approximations across the 16-bit words without needing a single S-box table.

### Key schedule, weak keys, and best attack

- **Key schedule:** Simple cyclic 25-bit left rotation of the 128-bit master key to slice out fifty-two 16-bit subkeys (6 per round + 4 output transform).
- **Weak keys:** That overly simple schedule created **$2^{51}$ weak keys** (out of $2^{128}$—negligible to hit randomly, yet real!) where many subkeys are `0` or `1`, allowing fast linear/differential checks.
- **Best attack:** Biham, Dunkelman, Keller & Shamir (2012) mounted the best full-round **narrow-biclique** attack at **$2^{126.8}$** (barely faster than brute force!), making IDEA remarkably resilient against differential/linear cryptanalysis even after 35 years!
- **Patents & status (2026):** Ascom/MediaCrypt patents **expired in 2011–2012**. Despite its unbroken 128-bit key margin, IDEA is **deprecated / avoid** for new systems because of its **64-bit block size (Sweet32)** and slowness on modern CPUs compared to AES-NI.

### Implementing IDEA's mod-65537 multiply & inverse in Python

```python
# For learning only: IDEA's signature mod-65537 multiplication and inverse.
MOD = 65537  # Prime Fermat number F4 = 2^16 + 1

def idea_mul(a, b):
    # 0 encodes 65536 (i.e. -1 mod 65537)
    if a == 0:
        a = 65536
    if b == 0:
        b = 65536
    r = (a * b) % MOD
    return 0 if r == 65536 else r

def idea_mul_inv(a):
    if a == 0:
        return 0  # inverse of 65536 == -1 is -1 == 65536 (encoded as 0)
    return pow(a, MOD - 2, MOD)  # Fermat's Little Theorem since 65537 is prime

# Verify invertibility for sample values including edge case 0!
for x in [0, 1, 2, 0x1234, 0xFFFF]:
    inv = idea_mul_inv(x)
    assert idea_mul(x, inv) == 1
    print(f"x={x:#06x}  inv={inv:#06x}  idea_mul(x, inv)={idea_mul(x, inv)}")
```

```output
x=0x0000  inv=0x0000  idea_mul(x, inv)=1
x=0x0001  inv=0x0001  idea_mul(x, inv)=1
x=0x0002  inv=0x8001  idea_mul(x, inv)=1
x=0x1234  inv=0x9e9a  idea_mul(x, inv)=1
x=0xffff  inv=0x8000  idea_mul(x, inv)=1
```

*(Notice `idea_mul(0, 0) = (-1)(-1) = 1 mod 65537`—an elegant trick allowing a full 16-bit word to represent every non-zero element of $\text{GF}(65{,}537)^*$!)*

### Check yourself

<details class="answer">
<summary>Why is 65,537 (and not 65,536) used for multiplication in IDEA?</summary>

65,537 is a **prime** (a Fermat prime), so every element in $\{1, \dots, 65{,}536\}$ has a unique multiplicative inverse—guaranteeing decryption can always invert the subkey multiplication. Mapping `0` to `65536` fits all 65,536 non-zero elements cleanly into 16 bits.
</details>

<details class="answer">
<summary>If IDEA's full-round biclique attack still takes $2^{126.8}$ work, why shouldn't you choose IDEA today?</summary>

Its **64-bit block size** triggers birthday collisions (**Sweet32**) around 32 GB, and it is dramatically slower and less supported than AES-256-GCM or ChaCha20-Poly1305.
</details>
