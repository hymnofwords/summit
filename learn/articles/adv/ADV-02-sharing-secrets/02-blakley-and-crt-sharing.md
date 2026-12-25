---
id: ADV-02.02
title: "Other sharing schemes: Blakley, CRT and weighted access"
level: L6
hard: false
prereqs: []
cues: ["Blakley", "hyperplanes", "Asmuth-Bloom", "CRT secret sharing", "linear secret sharing", "weighted shares"]
---

Shamir isn't the only way to split a secret!

- **Blakley's Geometric Scheme (1979 — invented independently the same year as Shamir!):**
  Encode the secret as one coordinate of a point $\mathbf{P} \in \mathbb{F}_p^k$ in $k$-dimensional space. Each share is a random **affine hyperplane** ($a_1 x_1 + \dots + a_k x_k = b \bmod p$) passing through $\mathbf{P}$!
  - Any $k$ non-parallel hyperplanes intersect at the **unique point $\mathbf{P}$**!
  - Fewer than $k$ hyperplanes leave a line, plane, or higher subspace containing every candidate secret equally.
  - *Downside:* Each share stores $k + 1$ field elements (vs just 1 in Shamir!).

- **Asmuth–Bloom / CRT Secret Sharing (1983):**
  Pick pairwise coprime moduli $m_0 < m_1 < \dots < m_n$ such that the product of the $k$ smallest share moduli exceeds $m_0$ times the product of the $k - 1$ largest (`m_1..m_k > m_0 * m_{n-k+2}..m_n`). Pick random $A$, set $y = s + A m_0$, and give share $i$ = **$y \bmod m_i$**. Any $k$ shares recover $y$ via the **Chinese Remainder Theorem** and compute $s = y \bmod m_0$!

- **Weighted & General Access Structures:** Give a CEO 2 shares (weight 2) and VPs 1 share each, or compose a **secret-sharing tree** (e.g., `(Alice AND Bob) OR (Carol AND Dave AND Eve)` using Linear Secret Sharing Schemes, `LSSS`, also used inside Attribute-Based Encryption!).

### Worked numerical example: Asmuth–Bloom $(2, 3)$ CRT sharing

Suppose the secret is $s = 11$, and we choose pairwise coprime moduli:
- Secret modulus: $m_0 = 13$ (must exceed $s$)
- Share moduli: $m_1 = 17,\; m_2 = 19,\; m_3 = 23$

Check the **Asmuth–Bloom threshold condition** for $k = 2$:

$$m_1 \cdot m_2 = 17 \cdot 19 = 323 \;>\; m_0 \cdot m_3 = 13 \cdot 23 = 299$$

It holds! Now pick random integer $A = 2$, compute $y = s + A m_0 = 11 + 2 \cdot 13 = 37$ (checking $y < m_1 m_2 = 323$), and hand out shares:
- Share 1: $37 \bmod 17 = 3$
- Share 2: $37 \bmod 19 = 18$
- Share 3: $37 \bmod 23 = 14$

Any **2** shares (say, Share 1 and Share 3) yield the unique $y \in [0, 17 \cdot 23) = [0, 391)$ satisfying $y \equiv 3 \pmod{17}$ and $y \equiv 14 \pmod{23}$: that gives $y = 37$, so $s = 37 \bmod 13 = \mathbf{11}$! Any **1** share (say, $y \equiv 3 \pmod{17}$) leaves roughly $23$ candidates spaced by $17$, covering every residue modulo $13$ nearly uniformly (exact secrecy improves as the gap $m_1 \cdots m_k / (m_0 m_{n-k+2} \cdots m_n)$ widens—a slight statistical bias exists if the gap is tiny!).

### Comparing Shamir, Blakley, and Asmuth–Bloom

| Scheme | Mathematical basis | Share size (for secret `|s|`) | Reconstruction | Perfect secrecy? |
|---|---|---|---|---|
| **Shamir (1979)** | Polynomials over $\mathbb{F}_p$ | **$1 \times |s|$** | Lagrange interpolation | Yes (exact) |
| **Blakley (1979)** | Hyperplanes in $\mathbb{F}_p^k$ | $(k + 1) \times |s|$ | Gaussian elimination | Yes (with random hyperplane) |
| **Asmuth–Bloom (1983)** | Chinese Remainder Theorem | $\approx 1 \times |s|$ (modulus $m_i$) | CRT modular solve | Near-perfect (depends on moduli gap) |

### Verifying Asmuth–Bloom in Python

```python
# For learning only: tiny Asmuth-Bloom (2, 3) CRT secret sharing.
def crt(pairs):
    M = 1
    for _, m in pairs:
        M *= m
    total = 0
    for r, m in pairs:
        Mi = M // m
        total = (total + r * Mi * pow(Mi, -1, m)) % M
    return total

m0, m1, m2, m3 = 13, 17, 19, 23
assert m1 * m2 > m0 * m3
s, A = 11, 2
y = s + A * m0  # 37
shares = [(y % m, m) for m in (m1, m2, m3)]
print("Shares (r, m):", shares)
print("Recover from (1,3):", crt([shares[0], shares[2]]) % m0)
print("Recover from (2,3):", crt([shares[1], shares[2]]) % m0)
```

```output
Shares (r, m): [(3, 17), (18, 19), (14, 23)]
Recover from (1,3): 11
Recover from (2,3): 11
```

### Check yourself

<details class="answer">
<summary>How does Blakley's scheme achieve k-of-n reconstruction geometrically?</summary>

Each share defines a $(k-1)$-dimensional hyperplane passing through the secret point $\mathbf{P} \in \mathbb{F}_p^k$. Any $k$ independent hyperplanes intersect at the unique point $\mathbf{P}$, while fewer than $k$ leave an unconstrained line or subspace.
</details>

<details class="answer">
<summary>In Asmuth–Bloom CRT sharing, why must the product of the $k$ smallest share moduli exceed $m_0$ times the product of the $k - 1$ largest?</summary>

That inequality guarantees that $y = s + A m_0$ is uniquely reconstructed from any $k$ shares (since $y < m_1 \cdots m_k$) while ensuring any $k - 1$ shares wrap around $m_0$ completely so all candidate secrets remain consistent.
</details>
