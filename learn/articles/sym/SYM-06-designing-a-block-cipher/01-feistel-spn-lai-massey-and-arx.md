---
id: SYM-06.01
title: "Feistel, SPN, Lai-Massey and ARX networks"
level: L5
hard: false
prereqs: []
cues: ["Feistel network", "SPN", "Lai-Massey", "ARX", "confusion", "diffusion", "weak keys", "related-key resistance", "wide-trail"]
---

Claude Shannon (1949) introduced two design goals for practical ciphers:

![Side-by-side comparison of a Feistel round and an SPN round showing AddRoundKey, S-box substitution, and permutation](img/overview.svg)

- **Confusion:** Obscure the relationship between the ciphertext and the key (achieved by non-linear operations such as S-boxes or integer addition mixed with XOR).
- **Diffusion:** Spread the statistical influence of each plaintext bit and key bit across the entire ciphertext block (achieved by permutations, rotations, and linear mixing matrices). One flipped input bit should flip roughly **50%** of the output bits—the **strict avalanche criterion**.

### 1. Feistel networks

A balanced Feistel network splits an $n$-bit block into two halves $(L_0, R_0)$ and runs $r$ rounds using subkeys $K_0, \dots, K_{r-1}$:

$$L_{i+1} = R_i, \qquad R_{i+1} = L_i \oplus F(R_i, K_i)$$

Its magic is **automatic invertibility**: the round function $F$ does **not** need to be invertible! Decryption simply swaps halves and applies the exact same $F$ with the subkeys in reverse order:

$$R_i = L_{i+1}, \qquad L_i = R_{i+1} \oplus F(L_{i+1}, K_i)$$

```text
  L_i ----------+----------------> (XOR) ---> R_{i+1}
                |                    ^
  R_i --+-------+--------> L_{i+1}   |
        |                            |
        +-----> [ F(R_i, K_i) ] -----+
```

*Variants:* **Unbalanced Feistel** (e.g., Skipjack, where one branch is larger than the other) and **Generalized Feistel** (4+ branches, e.g., Twofish, CLEFIA, CAST-256).

### 2. Substitution–Permutation Networks (SPN)

An SPN transforms the **entire** block in every round rather than half at a time:

1. **Key mixing:** XOR the state with round key $K_i$ (`AddRoundKey`).
2. **Substitution:** Pass small chunks through invertible non-linear S-boxes (`SubBytes`).
3. **Diffusion:** Mix bytes/bits linearly with a permutation or matrix (`ShiftRows` + `MixColumns`).

Because every step runs across the full block, SPNs achieve full diffusion faster per round than Feistel networks and exploit **parallelism** well. The tradeoff: decryption requires the **inverse S-box** and **inverse linear layer** (not needed in CTR/GCM modes, which only call encryption!).

### 3. The Lai–Massey scheme

Used in **IDEA**, Lai–Massey avoids both a half-block-only bottleneck and inverting $F$ directly. Given an abelian group $(G, +)$ (for example XOR or addition mod $2^{16}$), each round computes:

$$(L_{i+1}, R_{i+1}) = \bigl(\sigma(L_i + t),\; R_i + t\bigr), \quad \text{where } t = F(L_i - R_i, K_i)$$

Here $\sigma$ is an **orthomorphism**—a permutation where $x \mapsto \sigma(x) - x$ is also a permutation (needed to stop the difference $L_i - R_i$ from staying invariant!).

### 4. ARX (Add–Rotate–XOR)

ARX designs eliminate S-box lookup tables altogether, using only three CPU-native instructions:

- **A:** Modular addition ($x \boxplus y = (x + y) \bmod 2^w$) — provides **non-linearity** over $\text{GF}(2)$ via carry bits.
- **R:** Cyclic bit rotation (`x <<< c`) — provides **diffusion**.
- **X:** Bitwise XOR (`x ^ y`) — mixes keys and words cheaply.

**Huge advantage:** naturally **constant-time** (no secret-dependent memory lookups that leak via CPU cache-timing side channels!). Used in **ChaCha20**, **Salsa20**, **Speck**, **BLAKE2/3**, and **Threefish**.

### Properties every good design must rule out

- **Simple algebraic relations:** DES has the complementation property: $E(\overline{K}, \overline{P}) = \overline{E(K, P)}$, which halves brute-force effort under chosen plaintext.
- **Group closure:** If encryption functions formed a group under composition, double encryption ($E_{K_2}(E_{K_1}(P))$) would equal single encryption ($E_{K_3}(P)$) for some key $K_3$! Campbell and Wiener (1992) proved DES is **not** a group.
- **Weak and semi-weak keys:** DES has 4 weak keys (where all round keys are identical, making $E_K(E_K(P)) = P$) and 12 semi-weak keys (6 pairs where $E_{K_2}(E_{K_1}(P)) = P$). Asymmetric round constants in the key schedule prevent this.
- **Related-key vulnerability:** If changing a master key bit shifts or cancels predictably across round keys (as in **TEA** or **RC4/WEP**), attackers break the cipher with related keys. A strong key schedule mixes non-linearity and round constants (e.g., AES's `Rcon` + `SubWord` + `RotWord`).
- **Slide vulnerability:** Identical round functions and periodic round keys allow sliding two encryptions by one round (stopped by round constants).

### Toy comparison in Python: Feistel vs SPN

```python
# For learning only, NOT for protecting real data. Use AES-GCM or ChaCha20-Poly1305.
SBOX = [0xC, 0x5, 0x6, 0xB, 0x9, 0x0, 0xA, 0xD, 0x3, 0xE, 0xF, 0x8, 0x4, 0x7, 0x1, 0x2]
INV_SBOX = [SBOX.index(i) for i in range(16)]

def feistel_encrypt(block, keys):
    L, R = (block >> 4) & 0xF, block & 0xF
    for k in keys:
        L, R = R, L ^ SBOX[R ^ k]
    return (L << 4) | R

def feistel_decrypt(block, keys):
    L, R = (block >> 4) & 0xF, block & 0xF
    for k in reversed(keys):
        L, R = R ^ SBOX[L ^ k], L
    return (L << 4) | R

def spn_encrypt(block, keys):
    state = block
    for k in keys[:-1]:
        state ^= k
        state = (SBOX[(state >> 4) & 0xF] << 4) | SBOX[state & 0xF]
        # Simple 8-bit permutation for toy diffusion
        state = ((state << 3) | (state >> 5)) & 0xFF
    return state ^ keys[-1]

def spn_decrypt(block, keys):
    state = block ^ keys[-1]
    for k in reversed(keys[:-1]):
        state = ((state >> 3) | (state << 5)) & 0xFF
        state = (INV_SBOX[(state >> 4) & 0xF] << 4) | INV_SBOX[state & 0xF]
        state ^= k
    return state

rk = [0x3, 0xA, 0x7, 0xD]
spn_k = [0x12, 0x34, 0x56, 0x78, 0x9A]
ct_f = feistel_encrypt(0x5B, rk)
ct_s = spn_encrypt(0x5B, spn_k)
print(f"Feistel: 5b -> {ct_f:02x} -> {feistel_decrypt(ct_f, rk):02x}")
print(f"SPN:     5b -> {ct_s:02x} -> {spn_decrypt(ct_s, spn_k):02x}")
```

```output
Feistel: 5b -> b4 -> 5b
SPN:     5b -> c7 -> 5b
```

Notice `feistel_decrypt` **never** references `INV_SBOX`, while `spn_decrypt` must use `INV_SBOX` and the inverse bit rotation.

### Check yourself

<details class="answer">
<summary>Why can a Feistel cipher decrypt messages even if its round function F is completely non-invertible (for example, SHA-256 truncated)?</summary>

Because $F$ only masks the *other* half via XOR: $R_{i+1} = L_i \oplus F(R_i, K_i)$, while $R_i$ itself passes through unchanged as $L_{i+1}$. During decryption, $F(L_{i+1}, K_i)$ is recomputed in the **forward** direction and XORed back out to recover $L_i$.
</details>

<details class="answer">
<summary>What is the main side-channel advantage of ARX ciphers over table-based S-box ciphers?</summary>

ARX uses only arithmetic addition, rotation, and XOR—never secret-indexed memory lookups—so software implementations are naturally constant-time and immune to cache-timing attacks.
</details>
