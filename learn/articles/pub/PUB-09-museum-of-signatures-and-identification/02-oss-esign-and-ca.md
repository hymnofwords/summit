---
id: PUB-09.02
title: "Ong-Schnorr-Shamir, ESIGN and cellular-automata signatures"
level: L6
hard: false
prereqs: []
cues: ["Ong-Schnorr-Shamir", "OSS", "ESIGN", "cellular automata signature", "Pollard break"]
---

### Ong–Schnorr–Shamir (`OSS`, 1984) — **BROKEN**
Promised ultra-fast signatures without modular exponentiation: given composite $N$ and secret $s$, publish $k = -s^{-2} \bmod N$. Sign $m$ as $(x, y)$ satisfying:

$$x^2 + k \cdot y^2 \equiv m \pmod N$$

**Fatal break (John Pollard, 1984):** Pollard discovered an efficient algorithm to solve $x^2 + k y^2 \equiv m \pmod N$ **without knowing the factors of $N$ OR the secret $s$**—**forging arbitrary signatures completely!** **Status: Broken / dead.**

### ESIGN (Okamoto & Miyaguchi, NTT, 1985)
Designed for ultra-fast signing on smart cards using modulus $N = p^2 q$ and exponent $e \ge 8$: find signature $s$ such that **$s^e \bmod N$ merely lands inside a narrow target interval** $[H(m), H(m) + 2^{\lceil 2|N|/3 \rceil})$ rather than equaling $H(m)$ exactly!
- **Speed:** Signing runs **one** modular solve (much faster than RSA!).
- **Status:** Small $e$ variants faced attacks (`e = 2, 3`); large-$e$ versions survived academically, yet never displaced RSA/ECDSA/Ed25519. **Obsolete.**

### How ESIGN actually signs (and why the interval trick is clever!)

In textbook RSA, solving $s^e \equiv H(m) \pmod N$ requires the full factoring trapdoor $d = e^{-1} \bmod \lambda(N)$. In **ESIGN** ($N = p^2 q$), any signer who knows $p$ and $q$ only needs $s^e$ to match the **top third of bits** of $H(m)$!

1. Pick random $r \in \mathbb{Z}_{pq}^*$ and compute $z = r^e \bmod N$.
2. Compute the shortfall $\Delta = \bigl(H(m) - z\bigr) \bmod N$, and round **up** to a multiple of $pq$: $w = \lceil \Delta / (pq) \rceil$.
3. Solve a single tiny linear equation modulo $p$:
   $$t = w \cdot \bigl(e \cdot r^{e-1}\bigr)^{-1} \bmod p$$
4. Output signature **$s = (r + t \cdot pq) \bmod N$**!

**Why it works (binomial expansion!):** Because $(pq)^2 \equiv 0 \pmod{p^2 q}$:

$$s^e = (r + t pq)^e \equiv r^e + e r^{e-1} t pq \equiv z + w \cdot pq \pmod N$$

Since $w \cdot pq$ differs from $\Delta = H(m) - z$ by strictly less than $pq \approx 2^{2|N|/3}$, $s^e \bmod N$ **automatically lands inside the target interval** $[H(m), H(m) + 2^{\lceil 2|N|/3 \rceil})$!

### Comparing OSS, ESIGN, and cellular-automata signatures

| Scheme | Year | Hard problem | Signing cost | Fate / Status |
|---|---|---|---|---|
| **OSS** (Ong–Schnorr–Shamir) | 1984 | Solving $x^2 + ky^2 \equiv m \pmod N$ | Tiny (no exp!) | **Completely broken** (Pollard 1984) |
| **ESIGN** | 1985 | Interval $e$-th root mod $p^2 q$ | Very fast (1 linear solve) | Small $e$ broken; large $e$ **obsolete** |
| **Cellular-automata sigs** | 1980s–90s | Reversing 1D/2D rule grids | Fast bit ops | Weak cryptanalysis; **obsolete** |

*(Historical warning: OSS looked wonderfully fast until John Pollard noticed you can use **Brahmagupta–Fibonacci's identity** and modular reduction on binary quadratic forms to forge solutions $(x, y)$ directly in polynomial time without ever factoring $N$!)*

### Check yourself

<details class="answer">
<summary>Why did Ong–Schnorr–Shamir (OSS) collapse the same year it was published?</summary>

John Pollard found a polynomial-time algorithm solving $x^2 + k y^2 \equiv m \pmod N$ directly without needing the secret trapdoor $s$ or factoring $N$, allowing universal signature forgery.
</details>

<details class="answer">
<summary>How does ESIGN avoid computing a full modular $d$-th power like RSA when signing?</summary>

By using modulus $N = p^2 q$, where $(pq)^2 \equiv 0 \pmod N$. Expanding $(r + t \cdot pq)^e \bmod N$ linearizes cleanly in $t$, letting the signer nudge $r^e$ into a wide target interval above $H(m)$ using just one linear solve modulo $p$!
</details>
