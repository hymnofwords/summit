---
id: HSH-05.03
title: "Building hash functions from block ciphers (PGV, Davies-Meyer, MDC-2)"
level: L6
hard: true
prereqs: []
cues: ["Davies-Meyer", "Matyas-Meyer-Oseas", "Miyaguchi-Preneel", "PGV", "MDC-2", "MDC-4", "fixed points", "block cipher hash"]
---

Suppose you already have a rock-solid block cipher $E_K(X)$ (like AES). Can you turn it into a collision-resistant **compression function** $H(H_{i-1}, M_i) \to H_i$?

Careful! **12 out of 64** natural single-block-length schemes (classified by **Preneel, Govaerts & Vandewalle — PGV, 1993**, and proven secure in the ideal-cipher model by **Black, Rogaway & Shrimpton, 2002**) work safely. The other **52** are broken—often trivially!

### The three famous secure PGV constructions

| Name | Compression formula | Where it appears |
|---|---|---|
| **Davies–Meyer** | $H_i = E_{M_i}(H_{i-1}) \oplus H_{i-1}$ | **MD5, SHA-1, SHA-256, SHA-512** (their compression cores are all Davies–Meyer!) |
| **Matyas–Meyer–Oseas** | $H_i = E_{g(H_{i-1})}(M_i) \oplus M_i$ | Classic symmetric compression |
| **Miyaguchi–Preneel** | $H_i = E_{g(H_{i-1})}(M_i) \oplus M_i \oplus H_{i-1}$ | **Whirlpool** |

> [!watch] Why a bad combination breaks instantly!
> Try dropping the feed-forward XOR: $H_i = E_{M_i}(H_{i-1})$. Given *any* target output $Y$ and *any* message block $M$, just compute $H_{i-1} = D_{M}(Y)$—instant **free preimage and collision**!
> Also beware **fixed points** in Davies–Meyer: for any block $M$, set $H_{i-1} = D_M(0)$ so $E_M(H_{i-1}) \oplus H_{i-1} = 0 \oplus H_{i-1} = H_{i-1}$! (Merkle–Damgård padding prevents easy second-preimage abuse on full messages, though fixed points still matter in long-message attacks like Kelsey–Schneier.)

### Double-length hashes: MDC-2, MDC-4, Tandem-DM & Abreast-DM

Because an $n$-bit block cipher produces an $n$-bit hash with only **$n/2$-bit** collision resistance (too small for 64-bit DES = **32-bit** collision bound!), designers built **double-length ($2n$-bit)** schemes:
- **MDC-2 (Meyer–Schilling, 1988):** Runs **two** DES/cipher calls per message block, swaps halves of outputs, and feeds them forward. Costs 2 encryptions/block (collision resistance $\approx 2^{n}$ in ideal model, actually slightly tighter bounds proven later).
- **MDC-4:** Runs 4 calls per block for higher margin.
- **Tandem-DM / Abreast-DM:** Parallel/chained Davies–Meyer pairs producing $2n$-bit digests.

### Finding a fixed point in Davies–Meyer (Python)

```python
# For learning only: demonstrates a trivial Davies-Meyer fixed point and broken no-feedforward hash.
def tiny_enc(k, x):
    return ((x * 131 + k * 17 + 7) & 0xFFFF) ^ ((x >> 5) | ((x << 11) & 0xFFFF))

def dm_compress(h_prev, m):
    return tiny_enc(m, h_prev) ^ h_prev

# Wait: fixed point means E_m(h) == 0 => h = D_m(0)!
# Verify directly by finding h such that tiny_enc(m, h) == 0 for m = 0x1234:
m = 0x1234
# Since tiny_enc is bijective on 16 bits, find its inverse on 0:
h_fp = next(h for h in range(65536) if tiny_enc(m, h) == 0)
print(f"Found fixed point h = {h_fp:#06x}: dm_compress(h, m) = {dm_compress(h_fp, m):#06x} == h!")
```

```output
Found fixed point h = 0x2817: dm_compress(h, m) = 0x2817 == h!
```

*(With a real block cipher, you don't even search—you call **`D_m(0)`** directly in **1 single operation**!)*

### Check yourself

<details class="answer">
<summary>Why does dropping the XOR feed-forward from Davies–Meyer ($H_i = E_{M_i}(H_{i-1})$) destroy preimage resistance completely?</summary>

Because block ciphers are invertible! Anyone can pick an arbitrary message block $M_i$, decrypt the target digest $Y$ via $H_{i-1} = D_{M_i}(Y)$, and find valid preimages and collisions in a single decryption call.
</details>

<details class="answer">
<summary>How many of the 64 single-block-length PGV block-cipher hash constructions are secure in the ideal-cipher model?</summary>

**12 out of 64** (including **Davies–Meyer**, **Matyas–Meyer–Oseas**, and **Miyaguchi–Preneel**). The other 52 succumb to trivial preimage, collision, or free-start attacks.
</details>
