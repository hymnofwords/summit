---
id: PUB-07.04
title: "McEliece (codes) and NTRU (lattices)"
level: L6
hard: true
prereqs: []
cues: ["McEliece", "Goppa code", "Hamming code", "NTRU", "polynomial lattice", "syndrome decoding", "post-quantum"]
---

These two **non-RSA** veterans from 1978 and 1996 outlasted dozens of fashionable schemes to become pillars of **post-quantum cryptography**!

### McEliece cryptosystem (Robert McEliece, 1978)
- **Secret key:** $(S, G, P)$ where:
  - $G$ is a generator matrix of an easy-to-decode **$t$-error-correcting binary Goppa code**.
  - $S$ is a random invertible binary scrambling matrix.
  - $P$ is a random permutation matrix.
- **Public key:** $\hat{G} = S \cdot G \cdot P$ (looks like an arbitrary random linear code—decoding random codes is **NP-hard**!).
- **Encrypt($m$):** Encode and **inject exactly $t$ random bit-flip errors $\mathbf{e}$**:
  $$\mathbf{c} = \mathbf{m}\hat{G} \oplus \mathbf{e}$$
- **Decrypt:** Multiply by $P^{-1}$ to undo the permutation, run the **fast Goppa decoder** to erase $\mathbf{e}$ and recover $\mathbf{m}S$, then multiply by $S^{-1}$!
- **Status (2026):** **Classic McEliece** has resisted **48 years** of attacks classically *and* quantumly! (Huge public keys of 261 KB–1.3 MB, tiny 96–240 B ciphertexts.)

### Tiny McEliece using a Hamming(7, 4) code in Python

```python
# For learning only: McEliece concept with a 1-error-correcting Hamming(7,4) code!
# (Real Classic McEliece uses huge binary Goppa codes with t=64..128 errors.)
G = [
    [1, 0, 0, 0, 1, 1, 0],
    [0, 1, 0, 0, 1, 0, 1],
    [0, 0, 1, 0, 0, 1, 1],
    [0, 0, 0, 1, 1, 1, 1],
]
H = [  # Parity-check columns identify flipped bit 0..6 via syndrome
    [1, 1, 0, 1, 1, 0, 0],
    [1, 0, 1, 1, 0, 1, 0],
    [0, 1, 1, 1, 0, 0, 1],
]

def encode(m):
    return [sum(m[i] * G[i][j] for i in range(4)) & 1 for j in range(7)]

def decode(c):
    syn = tuple(sum(H[r][j] * c[j] for j in range(7)) & 1 for r in range(3))
    out = c[:]
    if syn != (0, 0, 0):
        for j in range(7):
            if tuple(H[r][j] for r in range(3)) == syn:
                out[j] ^= 1  # flip the erroneous bit back!
                break
    return out[:4]

m = [1, 0, 1, 1]
cw = encode(m)
noisy = cw[:]
noisy[2] ^= 1  # inject 1 error (representing e)
print("Codeword:", cw)
print("Noisy:   ", noisy)
print("Decoded: ", decode(noisy), "matches original:", decode(noisy) == m)
```

```output
Codeword: [1, 0, 1, 1, 0, 1, 0]
Noisy:    [1, 0, 0, 1, 0, 1, 0]
Decoded:  [1, 0, 1, 1] matches original: True
```

### NTRU (Hoffstein, Pipher, Silverman, 1996)
Works in the **truncated polynomial ring** $R = \mathbb{Z}[x]/(x^N - 1)$ with two coprime moduli: small $p = 3$ and larger $q$ (e.g., $q = 2048$):
- **Secret key:** Two tiny polynomials $f, g$ with coefficients in $\{-1, 0, +1\}$, plus inverses $f_p = f^{-1} \bmod p$ and $f_q = f^{-1} \bmod q$.
- **Public key:** $h = p \cdot f_q \cdot g \pmod q$.
- **Encrypt($m$):** Pick small random $r$; compute $e = r \cdot h + m \pmod q$.
- **Decrypt:** Compute $a = f \cdot e \bmod q$ (centered in $(-q/2, q/2]$), which equals $p r g + f m$ **without wrapping mod $q$** because all terms are tiny! Reduce mod $p$: $p r g$ vanishes, leaving $f m \bmod p$. Multiply by $f_p$ to recover **$m$**!
- **Legacy & Status (2026):** Original patent expired **2020**! Fast, tiny keys (~1 KB), **post-quantum safe**—and **NTRU lattices** power **`Falcon` (`FN-DSA`)** and `sntrup761` (used in OpenSSH!).

### Check yourself

<details class="answer">
<summary>What two engineering traits distinguish Classic McEliece from lattice KEMs like ML-KEM?</summary>

**Giant public keys** (261 KB–1.3 MB vs ~1.2 KB) paired with **remarkably tiny ciphertexts** (96–240 bytes vs ~1.1 KB) and nearly five decades of cryptanalysis.
</details>

<details class="answer">
<summary>In NTRU decryption, why does `p * r * g` vanish when reducing `f * e` modulo `p`?</summary>

Because $f \cdot e = f(r p f_q g + m) \equiv p r g + f m \pmod q$. Since $f, g, r, m$ all have tiny coefficients, centering into $(-q/2, q/2]$ yields the **exact integer polynomial** $p r g + f m$ with zero wraparound—so taking mod $p$ erases the multiple $p r g$ completely!
</details>
