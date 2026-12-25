---
id: PUB-09.03
title: "Matsumoto-Imai and the rest of the multivariate shelf"
level: L6
hard: false
prereqs: []
cues: ["Matsumoto-Imai", "multivariate", "MQ", "Patarin", "HFE", "Rainbow", "UOV", "Cade", "Tsujii"]
---

What if you encrypt or sign by evaluating a system of **multivariate quadratic (`MQ`) polynomials** over a small finite field $\mathbb{F}_q$? That sparked both classic breaks **and** a major modern post-quantum research line!

- **Matsumoto–Imai (`C*`, 1988):** Hides the easy monomial $X \mapsto X^{q^\theta + 1}$ inside two secret affine transforms $S \circ F \circ T$. **Broken by Jacques Patarin (1995)** via **linearization equations**: pairs of input/output variables satisfy bilinear equations recoverable by Gaussian elimination!
- **HFE (*Hidden Field Equations*):** Patarin's repaired successor; several practical variants (`Quartz`, `Sflash`) were weakened or broken over the 2000s.
- **Rainbow (2005):** Unbalanced Oil-and-Vinegar (`UOV`) variant—reached NIST PQC **Round 3 Finalist** with tiny 66-byte signatures! **Broken in 2022 by Ward Beullens** in a single weekend on a laptop (rectangular MinRank attack)!
- **Still alive in NIST's extra PQC signature round (2023–2026):** Classic **UOV** / **MAYO** / **QR-UOV** remain active post-quantum candidates—tiny signatures (~100–350 bytes!), fast verification, carefully patched against Rainbow's break!
- **Other historical cards (all obsolete/broken):** **Cade** (broken cipher/sig), **Yagisawa**, **Tsujii–Kuroda**, **Luccio–Mazzone** (matrix/algebraic experiments with little modern vetting).

### Why multivariate signatures have giant keys yet tiny signatures

Every **MQ** scheme publishes a system of $m$ quadratic polynomials in $n$ variables over a small finite field $\mathbb{F}_q$ (typically $q = 16$ or $q = 256$):

$$P_k(x_1, \dots, x_n) = \sum_{i \le j} a_{k,i,j}\, x_i x_j + \sum_i b_{k,i}\, x_i + c_k$$

- **Signature size:** Simply the input vector $\mathbf{x} = (x_1, \dots, x_n) \in \mathbb{F}_q^n$ — often just **100–350 bytes** (far smaller than ML-DSA's 2,420 bytes or SLH-DSA's 7,856 bytes!).
- **Public key size:** All coefficients $a_{k,i,j}$, requiring $O(m \cdot n^2)$ field elements — typically **tens to hundreds of kilobytes**!
- **Trapdoor idea (Oil and Vinegar):** Split variables into $v$ *vinegar* variables (allowed to multiply each other freely) and $o$ *oil* variables (never multiplied by *another* oil variable!). Once the signer picks random vinegar values, every remaining equation becomes **linear** in the oil variables—easy to solve with Gaussian elimination!

### Multivariate museum & modern PQC scorecard

| Scheme | Year | Signature size (Cat 1) | Public key size | Status (2026) |
|---|---|---|---|---|
| **Matsumoto–Imai (`C*`)** | 1988 | Small | Large | **Broken** (Patarin 1995 linearization) |
| **Sflash / Quartz** (HFE) | 2001 | Very small | ~15–70 KB | **Broken / weakened** (2000s attacks) |
| **Rainbow** (multi-layer UOV) | 2005 | **66 B** | ~160 KB | **Broken** (Beullens 2022 MinRank) |
| **Classic UOV / MAYO** | 1997 / 2021 | **~100–350 B** | **~1.2–280 KB** | **Active** in NIST extra signature round |

*(Notice the crisp lesson from **Rainbow's 2022 fall**: adding a second Oil-and-Vinegar layer shrank keys and signatures aggressively, yet introduced a low-rank structure attacked by rectangular MinRank on an ordinary laptop in 53 hours. **MAYO** shrinks keys cleanly without multi-layer weaknesses using a "whipped" linear combination trick!)*

### Check yourself

<details class="answer">
<summary>What algebraic attack broke Matsumoto–Imai (1988) and what modern PQC line descended from it?</summary>

**Jacques Patarin (1995)** broke it using **bilinear linearization equations** solved by linear algebra. The broader **Multivariate Quadratic (`MQ`)** family evolved into **UOV / MAYO**, which remain under evaluation as compact post-quantum signature candidates (even after Rainbow fell in 2022).
</details>

<details class="answer">
<summary>How does an Oil-and-Vinegar trapdoor let the legitimate signer solve a multivariate quadratic system efficiently?</summary>

The private polynomials contain **no oil × oil terms**. Choosing random values for all *vinegar* variables immediately reduces every quadratic equation to a **linear** equation in the *oil* variables, solved in milliseconds by Gaussian elimination!
</details>
