---
id: ADV-04.05
title: "Transparent & PQ-safe: Bulletproofs and zk-STARKs (FRI)"
level: L6
hard: false
prereqs: []
cues: ["Bulletproofs", "zk-STARK", "FRI", "transparent setup", "post-quantum", "range proof", "AIR"]
---

What if you refuse **any** trusted setup—**even a ceremony with 10,000 participants**? Two brilliant transparent families eliminate toxic waste completely!

### 1. Bulletproofs (Bünz, Bootle, Boneh, Poelstra, Wuille, 2018)
- **How:** Uses Pedersen commitments + a recursive **Inner Product Argument (`IPA`)** that halves vector size every step (`n -> n/2 -> ... -> 1`).
- **Pros:** **Zero trusted setup**, compact logarithmic proofs (~**672 B** for a 64-bit range proof—proving a confidential transaction amount is in $[0, 2^{64})$ without overflowing!). Powers **Monero**!
- **Cons:** **Linear $O(n)$ verification time** (no succinctness for huge millions-of-gates circuits!), and discrete-log-based (**not** post-quantum).

### 2. zk-STARKs (Ben-Sasson, Bentov, Horesh, Riabzev, 2018)
*Scalable, **T**ransparent **AR**guments of **K**nowledge:*
- **Algebraic Intermediate Representation (`AIR`):** Models CPU/VM execution traces as rows in a table with transition polynomial constraints.
- **FRI (*Fast Reed-Solomon Interactive Oracle Proof of Proximity*):** Replaces KZG elliptic-curve pairings with **Merkle trees + hash functions**! Proves a committed codeword lies *close* to a low-degree polynomial by folding it in half repeatedly (like FFT!).
- **Huge wins:**
  1. **Zero trusted setup** (pure public randomness / hashes—completely **transparent**!).
  2. **Post-quantum secure** (relies **ONLY on collision-resistant hashes**—no elliptic curves, no pairings!).
  3. **Fast prover** for huge traces (powers **Starknet**, **RISC Zero**, **SP1**, **Polygon**, and modern zkVMs!).
- **Tradeoff:** Larger proofs (**40 KB–200 KB**), which systems often **wrap inside 1 final Groth16/PLONK proof** when posting to space-constrained blockchains!

### How FRI folding works (the core intuition)

Suppose Peggy claims a degree-$< d$ polynomial $f(x)$ evaluated over a large Reed–Solomon domain $D$ (e.g., $d = 2^{16}$, $|D| = 2^{20}$ — blowup factor $\rho = 1/16$). She splits $f(x)$ into its **even** and **odd** degree terms:

$$f(x) = f_{\text{even}}(x^2) + x \cdot f_{\text{odd}}(x^2)$$

Notice both $f_{\text{even}}$ and $f_{\text{odd}}$ have **half the degree** ($< d/2$)! Victor sends one random folding scalar $\alpha \in \mathbb{F}_p$, and Peggy computes the folded polynomial:

$$f'(y) = f_{\text{even}}(y) + \alpha \cdot f_{\text{odd}}(y) \quad \text{evaluated on } D^2 = \{x^2 : x \in D\}$$

Crucially, **every** value $f'(x^2)$ is uniquely determined by just **two** evaluations of $f$:

$$f'(x^2) = \frac{f(x) + f(-x)}{2} + \alpha \cdot \frac{f(x) - f(-x)}{2x}$$

So Victor queries a random pair $(x, -x)$, checks Merkle authentication paths against Peggy's committed tree for $f$, and checks consistency with Peggy's committed tree for $f'$! Repeating $\log_2 d$ times shrinks a degree-$2^{16}$ polynomial down to a **single constant** checked directly in plain sight!

### Quantitative comparison: Bulletproofs vs STARKs vs Groth16

| Property | Bulletproofs (IPA) | zk-STARK (FRI) | Groth16 (SNARK) |
|---|---|---|---|
| Proof size (large circuit) | $O(\log n)$ (~1–2 KB) | $O(\log^2 n)$ (~40–200 KB) | **$O(1)$ (~128–192 B)** |
| Verifier time | $O(n)$ (multi-exp!) | $O(\log^2 n)$ (~5–20 ms) | **$O(1)$ (~1–3 ms)** |
| Field arithmetic | ECC curve scalars | Small fast fields (`Goldilocks`, `BabyBear`, `M31`) | 254-bit pairing curves |
| Trusted setup | **None** | **None** | Per-circuit ceremony |
| Quantum security | No (Shor breaks DL) | **Yes** (hash-only) | No (Shor breaks pairings) |

*(Small 31-bit or 64-bit prime fields like **Mersenne-31** and **BabyBear** allow modern STARK provers to run tens of times faster than 254-bit elliptic-curve SNARKs on ordinary CPUs and GPUs!)*

### Check yourself

<details class="answer">
<summary>Why are zk-STARKs both transparent AND post-quantum secure?</summary>

They use **FRI** (built purely on **Merkle trees and cryptographic hash functions**) instead of elliptic-curve pairings or trusted-setup SRS powers of $\tau$—eliminating both "toxic waste" and vulnerability to Shor's algorithm!
</details>

<details class="answer">
<summary>Why do many production zkVMs generate a STARK internally and then wrap it in a final Groth16 proof on-chain?</summary>

STARKs offer **fast proving** and **no per-circuit setup** for huge programs, while wrapping that single STARK verifier inside Groth16 shrinks the final posted proof from ~100 KB down to **~192 bytes** for ultra-cheap on-chain verification!
</details>
