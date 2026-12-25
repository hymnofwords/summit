---
id: SYM-07.04
title: "A full break: the FEAL story"
level: L7
hard: true
prereqs: []
cues: ["FEAL", "FEAL-4", "FEAL-8", "FEAL-NX", "differential break", "chosen plaintext"]
---

Nothing illustrates the power of iterative cryptanalysis better than **FEAL** (*Fast Data Encipherment Algorithm*), created by Akihiro Shimizu and Shoji Miyaguchi at NTT (Japan) in **1987** as a fast software alternative to DES.

Its designers replaced DES's lookup tables with simple byte additions (`mod 256`) and 2-bit left rotations (`ROL2`), making it blazingly fast on 1980s CPUs. Every time attackers broke FEAL, NTT added more rounds—and attackers broke those too:

| Variant | Year | Rounds | Key size | Notable break |
|---|---|---|---|---|
| **FEAL-4** | 1987 | 4 | 64-bit | Boer (1988): ~100–1,000 CP; Biham–Shamir (1991): **~20 chosen plaintexts**! |
| **FEAL-8** | 1988 | 8 | 64-bit | Gilbert–Chassé (1990): ~10,000 CP; Biham–Shamir: **2,000 CP** |
| **FEAL-N** | 1990 | $N$ (up to 31) | 64-bit | Biham–Shamir broke up to 31 rounds faster than brute force |
| **FEAL-NX** | 1990 | $N$ | 128-bit | Broken by differential & linear cryptanalysis well below $2^{128}$ |

> [!booknote] Why FEAL matters historically
> FEAL was the **punching bag** that taught an entire generation of cryptographers how differential and linear cryptanalysis actually work. Without FEAL's clean byte-addition round function, Biham and Shamir's 1990–1991 breakthroughs would have looked much more opaque.

### Inside FEAL's round function (`S0`, `S1`, `f`)

FEAL operates on 64-bit blocks split into two 32-bit halves $(L, R)$, using two tiny byte mixers:

$$S_0(a, b) = \text{ROL}_2\bigl((a + b) \bmod 256\bigr)$$
$$S_1(a, b) = \text{ROL}_2\bigl((a + b + 1) \bmod 256\bigr)$$

Its 32-bit round function $f(\alpha, \beta)$ takes a 32-bit data word $\alpha = (a_0, a_1, a_2, a_3)$ and a 16-bit subkey $\beta = (b_0, b_1)$, computes:
- $t_1 = a_0 \oplus a_1 \oplus b_0$
- $t_2 = a_2 \oplus a_3 \oplus b_1$
- $y_1 = S_1(t_1, t_2)$
- $y_0 = S_0(a_0, y_1)$
- $y_2 = S_0(y_1, t_2 \oplus a_3)$
- $y_3 = S_1(y_2, a_3)$

*(Notice the exact byte-addition carry behavior!)*

### Why adding `0x80` breaks FEAL with probability 1!

Here is the fatal differential flaw in $S_d(a, b) = \text{ROL}_2((a + b + d) \bmod 256)$:

**Flipping the top bit (MSB, `0x80`) of a byte never produces a carry out of bit 7!**

Therefore, for **every** pair of bytes $(a, b)$:

$$(a \oplus \mathtt{0x80}) + b \equiv (a + b) \oplus \mathtt{0x80} \pmod{256}$$

and rotating left by 2 turns `0x80` into `0x02` with **probability 1.0**:

$$S_d(a \oplus \mathtt{0x80}, b) \oplus S_d(a, b) = \mathtt{0x02} \qquad \text{(100\% deterministic!)}$$

Similarly, flipping `0x80` in **both** $a$ and $b$ cancels out completely:

$$(a \oplus \mathtt{0x80}) + (b \oplus \mathtt{0x80}) \equiv a + b \pmod{256}$$

So the difference is **`0x00` with probability 1.0**!

Chaining `0x80800000` (in the upper half) through FEAL-4 produces an exact **probability-1** differential into the final round! From just a handful of chosen plaintext pairs, you peel off the last round subkey byte-by-byte in **under a millisecond**.

### Demonstrating the probability-1 MSB flaw in Python

```python
# For learning only: demonstrates FEAL's deterministic MSB differential (never use FEAL!).
def rol2(x):
    return ((x << 2) | (x >> 6)) & 0xFF

def S(a, b, d):
    return rol2((a + b + d) & 0xFF)

# Verify probability-1 differentials across ALL 65,536 byte pairs (a, b):
hits_single = sum(1 for a in range(256) for b in range(256) if (S(a ^ 0x80, b, 1) ^ S(a, b, 1)) == 0x02)
hits_double = sum(1 for a in range(256) for b in range(256) if (S(a ^ 0x80, b ^ 0x80, 1) ^ S(a, b, 1)) == 0x00)

print(f"MSB flipped in a only -> diff is always 0x02: {hits_single}/65536")
print(f"MSB flipped in a & b  -> diff is always 0x00: {hits_double}/65536")

# Build a clean FEAL-4 round check showing zero-diff propagation for dx = 0x80800000:
def feal_f(x, k):
    a0, a1, a2, a3 = (x >> 24) & 0xFF, (x >> 16) & 0xFF, (x >> 8) & 0xFF, x & 0xFF
    b0, b1 = (k >> 8) & 0xFF, k & 0xFF
    f1 = a0 ^ a1 ^ b0
    f2 = a2 ^ a3 ^ b1
    y1 = S(f1, f2, 1)
    y2 = S(y1, f2, 0)
    y0 = S(a0, y1, 0)
    y3 = S(a3, y2, 1)
    return (y0 << 24) | (y1 << 16) | (y2 << 8) | y3

# Notice dx = 0x80800000 cancels inside f1 = a0 ^ a1 ^ b0!
diffs = {feal_f(x ^ 0x80800000, 0x1234) ^ feal_f(x, 0x1234) for x in range(0, 0x10000000, 0x01030709)}
print("Observed output diffs for 0x80800000:", [f"0x{d:08x}" for d in sorted(diffs)])
```

```output
MSB flipped in a only -> diff is always 0x02: 65536/65536
MSB flipped in a & b  -> diff is always 0x00: 65536/65536
Observed output diffs for 0x80800000: ['0x02000000']
```

Look at that single line: **`0x02000000` every single time, 100% of inputs, regardless of the secret key!** That is why modern ARX ciphers (like ChaCha20 and Speck) mix **full 32-bit/64-bit word additions** with varied asymmetric rotations instead of tiny isolated 8-bit additions.

**Modern status:** **Broken — museum history only.** Never deploy FEAL anywhere.

### Check yourself

<details class="answer">
<summary>Why does XORing 0x80 into a byte pass through addition mod 256 with probability 1?</summary>

Bit 7 (`0x80`) is the most significant bit of an 8-bit byte. Flipping it has no higher bit to carry into modulo 256, so addition mod 256 behaves identically to XOR in the MSB position.
</details>

<details class="answer">
<summary>What design lesson did FEAL's rapid fall teach symmetric cipher designers?</summary>

Simplicity and speed do not substitute for differential/linear resistance: tiny isolated non-linear mixers with fixed small rotations allow probability-1 differentials that collapse dozens of rounds.
</details>
