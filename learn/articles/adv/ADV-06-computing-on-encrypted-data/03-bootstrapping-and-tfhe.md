---
id: ADV-06.03
title: "Gentry's blueprint: bootstrapping and TFHE"
level: L7
hard: true
prereqs: []
cues: ["bootstrapping", "Craig Gentry", "TFHE", "programmable bootstrapping", "blind rotation", "squashing"]
---

In **2009**, **Craig Gentry** solved a **30-year open problem** with one breathtaking idea called **bootstrapping**!

### How Gentry's bootstrapping resets noise to zero

Imagine your ciphertext $c = E_{pk}(m)$ has **almost hit the noise ceiling**—one more multiplication will break it!
1. The secret-key holder previously published an **encryption of their own secret key** (*bootstrapping key*): $\overline{sk} = E_{pk}(sk)$! *(Requires circular security assumption.)*
2. The server **double-encrypts** the noisy ciphertext $c$ under $pk$: $\overline{c} = E_{pk}(c)$.
3. The server now runs the **decryption algorithm `Dec(sk, c)` homomorphically** using $\overline{sk}$ and $\overline{c}$!
4. **MAGIC:** Decryption **wipes out the old noise** inside $c$, outputting a **brand-new ciphertext $c_{\text{fresh}} = E_{pk}(m)$** with only the small fixed noise of the `Dec` circuit itself!

```text
  Noisy c = E(m, high noise)
     |
     v  [ Run Dec( Enc(sk), Enc(c) ) homomorphically! ]
     |
  Fresh c' = E(m, low fixed noise)  --> Ready for more multiplications!
```

### Why `TFHE` (Chillotti, Gama, Georgieva, Izabachène, 2016) changed everything
Gentry's 2009 bootstrap took **30 minutes per single AND gate**! **TFHE** (*Torus Fully Homomorphic Encryption*) slashed bootstrapping down to **~1–10 milliseconds per gate** on a normal CPU—and introduced **Programmable Bootstrapping (`PBS`)**: while refreshing noise during `Dec`, it evaluates **ANY arbitrary lookup table (`LUT`)** (`ReLU`, `sigmoid`, `if x > y`, S-box!) **for FREE**!

### How TFHE's "blind rotation" works (the core trick!)

In **LWE / Torus-LWE**, a ciphertext encrypting a small message $\mu$ with noise $e$ is a pair $(\mathbf{a}, b) \in \mathbb{T}^n \times \mathbb{T}$ where:

$$b - \langle \mathbf{a}, \mathbf{s} \rangle = \mu + e \pmod 1$$

To run `Dec` homomorphically without knowing the secret bits $s_1, \dots, s_n \in \{0, 1\}$, TFHE encodes any desired lookup table $T$ as the coefficients of a **test polynomial** $V(X)$ modulo $X^N + 1$ (since $X^N \equiv -1$, multiplying by $X^{-k}$ rotates coefficients cyclically with a sign flip!).

1. **Initialize:** Multiply $V(X)$ by $X^{-\tilde{b}}$ (the rounded public part of $c$).
2. **Blind rotate:** For each secret key bit $s_i$ (encrypted in the bootstrapping key as an `RGSW` ciphertext `BK[i]`), homomorphically compute a **CMUX** (*controlled multiplexer*):
   $$\text{ACC} \leftarrow \text{CMUX}\bigl(\text{BK}[i],\; \text{ACC} \cdot X^{\tilde{a}_i},\; \text{ACC}\bigr)$$
   If $s_i = 1$, rotate by $\tilde{a}_i$; if $s_i = 0$, leave unchanged!
3. **Final position:** After $n$ steps, the accumulator has rotated by exactly $\tilde{b} - \sum \tilde{a}_i s_i \approx \mu + e$!
4. **Sample extract:** Reading the constant term of `ACC` outputs a **brand-new, low-noise LWE ciphertext encrypting $T(\mu)$**!

### Evolution of bootstrapping speed (17 years of progress!)

| Scheme / Milestone | Year | Time per bootstrap | Key innovation |
|---|---|---|---|
| **Gentry original** | 2009 | ~30 minutes | Ideal lattices + squashing |
| **BGV / BFV** | 2011–2012 | Seconds – minutes | Mod-switching, SIMD packing |
| **FHEW** | 2015 | ~0.6 seconds | Bootstrapping per NAND gate |
| **TFHE** | 2016 | **~10–13 ms** (CPU) | Torus rings + external product (`CMUX`) |
| **Modern GPU / ASIC TFHE** | 2024–2026 | **< 1 ms** (batched!) | NTT hardware acceleration |

> [!watch] The circular-security assumption
> Encrypting the secret key under its *own* public key ($\text{Enc}_{pk}(sk)$) is **not** implied by standard IND-CPA security! Although no attack breaks circular security for well-parameterized LWE/RLWE today, it remains an extra assumption required by *all* known bootstrapping FHE schemes. (In **leveled FHE**, you can avoid circular security completely by sizing parameters for a fixed circuit depth $L$.)

### Check yourself

<details class="answer">
<summary>What exact function does a server evaluate homomorphically during FHE bootstrapping?</summary>

It evaluates the scheme's own **decryption function `Dec(sk, c)`** on an encrypted copy of the secret key `Enc(sk)` and the noisy ciphertext `c`—producing a fresh encryption of the exact same plaintext with dramatically lower noise!
</details>

<details class="answer">
<summary>What bonus superpower does TFHE's "Programmable Bootstrapping" provide?</summary>

While refreshing the ciphertext's noise back down, it can simultaneously evaluate **any arbitrary univariate lookup table** (like `ReLU` or comparisons) at virtually no extra cost.
</details>
