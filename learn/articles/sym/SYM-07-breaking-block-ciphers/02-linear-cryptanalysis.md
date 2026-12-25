---
id: SYM-07.02
title: "Linear cryptanalysis (Matsui)"
level: L7
hard: true
prereqs: []
cues: ["linear cryptanalysis", "Matsui", "piling-up lemma", "bias", "known plaintext", "DES 2^43", "LAT"]
---

In 1993, Mitsuru Matsui introduced **linear cryptanalysis**, a **known-plaintext** attack (far more realistic than chosen-plaintext!) that broke full 16-round DES in **$2^{43}$ known plaintexts**—16 times faster in data than Biham–Shamir's differential attack, and actually demonstrated experimentally in 1994 across 12 workstations in 50 days.

### Linear approximations and bias

Instead of comparing two plaintexts, Matsui looked for a single **linear parity equation** linking selected plaintext bits ($P$), ciphertext bits ($C$), and key bits ($K$):

$$\langle a, P \rangle \oplus \langle b, C \rangle = \langle c, K \rangle$$

where $\langle a, x \rangle = \bigoplus_i a_i x_i \bmod 2$ is the binary dot product. For a random permutation, this holds with probability exactly $1/2$. If it holds with probability $p = 1/2 + \varepsilon$, the **bias** is $\varepsilon = p - 1/2$ (often non-zero when chained through biased S-box approximations!).

### Matsui's piling-up lemma

Suppose $n$ independent binary random variables $X_1, \dots, X_n$ have $\Pr[X_i = 0] = 1/2 + \varepsilon_i$. Then their XOR has probability:

$$\Pr[X_1 \oplus \dots \oplus X_n = 0] = \frac{1}{2} + 2^{n-1} \prod_{i=1}^{n} \varepsilon_i$$

So the combined bias across $n$ active S-boxes shrinks as:

$$\varepsilon = 2^{n-1} \prod_{i=1}^{n} \varepsilon_i$$

**Data complexity:** To distinguish a bias $\varepsilon$ reliably from uniform noise, you need roughly:

$$N \propto \frac{1}{\varepsilon^2}$$

known plaintexts! Notice the **squaring**: halving a linear bias multiplies required data by **4**!

### Matsui's Algorithm 1 vs Algorithm 2

- **Algorithm 1 (1-bit parity leak):** Count how many of $N$ known $(P, C)$ pairs make $\langle a, P \rangle \oplus \langle b, C \rangle = 0$. If the count $T > N/2$ (assuming $\varepsilon > 0$), guess $\langle c, K \rangle = 0$; otherwise guess $1$. That recovers **1 bit** of key information.
- **Algorithm 2 (subkey recovery):** Chain the linear trail through $r - 1$ rounds, then **partially decrypt** the last round for each candidate subkey $K_r$. The true subkey maximizes $|T(K_r) - N/2|$, recovering multiple bits of $K_r$ directly!

### Toy linear cryptanalysis in Python

```python
# For learning only: linear cryptanalysis (Algorithm 2) on a tiny 8-bit 1-round SPN.
import random

SBOX = [0xC, 0x5, 0x6, 0xB, 0x9, 0x0, 0xA, 0xD, 0x3, 0xE, 0xF, 0x8, 0x4, 0x7, 0x1, 0x2]
INV = [SBOX.index(i) for i in range(16)]

def parity(x):
    return bin(x).count("1") & 1

# Find strongest linear mask (a -> b) on SBOX
best = (0, 0, 0)
for a in range(1, 16):
    for b in range(1, 16):
        hits = sum(1 for x in range(16) if parity(a & x) == parity(b & SBOX[x]))
        bias = hits - 8
        if abs(bias) > abs(best[2]):
            best = (a, b, bias)

a_mask, b_mask, s_bias = best
print(f"Best S-box linear mask: in={a_mask:x} out={b_mask:x} bias={s_bias}/16 ({s_bias/16:+.3f})")

# Target: recover k2 on a 2-round toy cipher C = S(S(P ^ k0) ^ k1) ^ k2 using known (P, C) pairs
k0, k1, k2 = 0x3, 0x9, 0xD
random.seed(7)
pairs = [(p := random.randrange(16), SBOX[SBOX[p ^ k0] ^ k1] ^ k2) for _ in range(200)]

scores = {}
for k2_guess in range(16):
    # Partially invert last key xor & S-box, then measure parity bias across round 1
    t = sum(1 for p, c in pairs if parity(a_mask & p) == parity(b_mask & INV[c ^ k2_guess]))
    scores[k2_guess] = abs(t - len(pairs) / 2)

top = max(scores, key=scores.get)
print(f"True k2: {k2:x}, Best score key: {top:x} (|T-N/2|={scores[top]:.1f})")
```

```output
Best S-box linear mask: in=1 out=5 bias=-4/16 (-0.250)
True k2: d, Best score key: d (|T-N/2|=60.0)
```

*(On a 1-round cipher, checking `b_mask` directly on `INV[c ^ k2_guess]` actually reveals `k2` deterministically because `k2` shifts the exact S-box output! Across 2+ rounds, the inner S-box approximations introduce the $1/2 + \varepsilon$ bias so $|T - N/2|$ grows like $\sqrt{N}$ for wrong keys and $|\varepsilon| N$ for the true key.)*

### Check yourself

<details class="answer">
<summary>How does Matsui's piling-up lemma combine two independent biases of +1/4 and -1/4?</summary>

$\varepsilon = 2^{2-1} \cdot (+1/4) \cdot (-1/4) = 2 \cdot (-1/16) = -1/8$. The resulting parity equation holds with probability $1/2 - 1/8 = 3/8$.
</details>

<details class="answer">
<summary>Why is linear cryptanalysis often more practical to mount than differential cryptanalysis?</summary>

It only requires **known plaintext–ciphertext pairs** captured passively from normal traffic, whereas differential cryptanalysis requires **chosen plaintexts** with carefully crafted XOR differences.
</details>
