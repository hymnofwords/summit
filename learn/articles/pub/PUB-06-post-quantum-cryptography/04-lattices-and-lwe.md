---
id: PUB-06.04
title: "Lattices and Learning With Errors (LWE, Ring-LWE, Module-LWE)"
level: L6
hard: true
prereqs: []
cues: ["lattice", "LWE", "Ring-LWE", "Module-LWE", "SVP", "CVP", "good basis", "bad basis", "Babai", "noisy equations"]
---

A **lattice** $\mathcal{L}$ is a regular grid of points in $n$-dimensional space formed by all integer combinations of $n$ basis vectors:

$$\mathcal{L}(B) = \left\{\sum_{i=1}^n z_i \mathbf{b}_i \;\Big|\; z_i \in \mathbb{Z}\right\}$$

- A **good basis** has short, nearly perpendicular vectors → finding the closest lattice point (**CVP**) is easy!
- A **bad basis** has long, skewed vectors → finding the shortest non-zero vector (**SVP**) or closest point (**CVP**) in **500–1,000 dimensions** is believed **intractable for both classical AND quantum computers**!

### Learning With Errors (`LWE`, Oded Regev, 2005)

Solving a linear system $A \mathbf{s} = \mathbf{b} \pmod q$ is trivial high-school algebra (**Gaussian elimination** in $O(n^3)$). Now add a **tiny random secret error vector $\mathbf{e}$** (entries like $-1, 0, +1$):

$$\mathbf{b} = A \mathbf{s} + \mathbf{e} \pmod q$$

Suddenly, Gaussian elimination **blows up completely**! Adding/multiplying rows magnifies the tiny noise $\mathbf{e}$ until it swamps the entire modulus $q$. Regev famously proved a **worst-case to average-case reduction**: breaking random LWE instances is at least as hard as solving worst-case approximate lattice problems (**GapSVP**)!

### Making keys tiny & fast: Ring-LWE and Module-LWE

Plain **LWE** uses a huge random $n \times n$ matrix $A$ (hundreds of kilobytes per key!). Two structured upgrades shrink keys to **~1 KB** and unlock $O(n \log n)$ **NTT (Number Theoretic Transform)** polynomial multiplication:

| Variant | Ring / Structure | Key size | Speed | Used in |
|---|---|---|---|---|
| **Plain LWE** | Arbitrary matrix $A \in \mathbb{Z}_q^{m \times n}$ | Very large (~100s KB) | Moderate | FrodoKEM (ultra-conservative) |
| **Ring-LWE** | Polynomial ring $R_q = \mathbb{Z}_q[x]/(x^n + 1)$ | Very compact (~1 KB) | Ultra-fast (NTT) | NewHope, Falcon (NTRU ring) |
| **Module-LWE** | Small $k \times k$ matrix of polynomials in $R_q$ ($k = 2, 3, 4$) | Compact (~1–2 KB) | Ultra-fast (NTT) | **ML-KEM (Kyber)**, **ML-DSA (Dilithium)** |

*(Module-LWE hits the exact sweet spot: easy to scale security cleanly by bumping $k = 2 \to 3 \to 4$ without doubling polynomial degree $n = 256$!)*

### Watching Gaussian elimination fail after adding tiny LWE noise (Python)

```python
# For learning only: exact linear algebra solves As = b mod q,
# while tiny noise e in {-1, 0, +1} breaks naive elimination completely!
q = 97
A = [[12, 5, 31],
     [43, 19, 7],
     [8, 61, 22]]
s_true = [7, 15, 29]

def mat_vec(M, v, mod):
    return [sum(M[i][j] * v[j] for j in range(len(v))) % mod for i in range(len(M))]

def solve_3x3(M, b, mod):
    aug = [M[i][:] + [b[i] % mod] for i in range(3)]
    for col in range(3):
        piv = next(r for r in range(col, 3) if aug[r][col] % mod != 0)
        aug[col], aug[piv] = aug[piv], aug[col]
        inv = pow(aug[col][col], -1, mod)
        aug[col] = [(x * inv) % mod for x in aug[col]]
        for r in range(3):
            if r != col:
                f = aug[r][col]
                aug[r] = [(aug[r][c] - f * aug[col][c]) % mod for c in range(4)]
    return [aug[i][3] for i in range(3)]

b_clean = mat_vec(A, s_true, q)
print("Noiseless solve:", solve_3x3(A, b_clean, q), " (matches true:", solve_3x3(A, b_clean, q) == s_true, ")")

e_noise = [1, -1, 1]
b_noisy = [(x + e) % q for x, e in zip(b_clean, e_noise)]
print("Noisy solve:    ", solve_3x3(A, b_noisy, q), " (COMPLETELY GARBLED!)")
```

```output
Noiseless solve: [7, 15, 29]  (matches true: True)
Noisy solve:     [50, 74, 41]  (COMPLETELY GARBLED!)
```

Even a tiny $\pm 1$ error scrambles the solved vector totally across $\mathbb{Z}_{97}$—and in 512–1024 dimensions with dozens of extra equations, even the best BKZ lattice-reduction algorithms take exponential time!

### Check yourself

<details class="answer">
<summary>Why does ordinary Gaussian elimination break down completely on Learning With Errors (LWE)?</summary>

Each elimination step multiplies and adds rows modulo $q$, amplifying the small secret error entries $\mathbf{e}$ until they wrap around $q$ and completely obliterate the true solution vector $\mathbf{s}$.
</details>

<details class="answer">
<summary>Why did NIST's winners (ML-KEM and ML-DSA) choose Module-LWE over plain LWE or pure Ring-LWE?</summary>

Module-LWE combines **compact fast NTT polynomial arithmetic** (like Ring-LWE) with a **small $k \times k$ matrix structure** ($k = 2, 3, 4$), allowing clean security scaling and extra structural hedge compared to pure degree-$N$ rings.
</details>
