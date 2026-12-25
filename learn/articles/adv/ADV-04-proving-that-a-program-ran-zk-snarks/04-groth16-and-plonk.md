---
id: ADV-04.04
title: "Putting it together: Groth16 and PLONK"
level: L7
hard: true
prereqs: []
cues: ["Groth16", "PLONK", "circuit-specific setup", "universal setup", "copy constraints", "custom gates", "lookup tables"]
---

### Groth16 (Jens Groth, 2016) — Tiny & Ultra-Fast

Compiles a **fixed** QAP into just **THREE elliptic-curve points** ($\pi = (A \in G_1, B \in G_2, C \in G_1)$):
- **Size:** ~**128 bytes** (BN254) or **192 bytes** (BLS12-381)!
- **Verification:** **1 single multi-pairing equation** (`~1–3 ms`!):
  $$e(A, B) \stackrel{?}{=} e(\alpha, \beta) \cdot e(L_{\text{pub}}, \gamma) \cdot e(C, \delta)$$
- **Zero-knowledge:** Random scalars $(r, s)$ blind $(A, B, C)$ cleanly—statistically indistinguishable from random curve points!
- **Drawback:** Requires a **per-circuit trusted setup ceremony**! Changing even 1 single gate in your program forces a brand-new ceremony (creating fresh **toxic waste**!). *(Used in **Zcash Sapling** and **Tornado Cash**.)*

### PLONK (Gabizon, Williamson, Ciobotaru, 2019) — Universal & Flexible

Replaces fixed QAPs with **universal** gate equations + **grand-product permutation checks** (wiring gates together!) + **KZG commitments**:
- **Universal setup:** Run **ONE** powers-of-tau ceremony once—it works for **ANY** program up to size $2^k$!
- **Custom gates & lookup tables (`Plookup`):** Express SHA-256 bit operations, Poseidon hashes, or elliptic-curve ops far more cheaply than bare R1CS!
- **Tradeoff:** Slightly larger proofs (~400–800 B) and slightly slower verification than Groth16, yet vastly easier to engineer and iterate!

### Inside PLONK's universal gate equation

Every row $i$ of a PLONK execution table holds three wire values $(a_i, b_i, c_i)$ (left input, right input, output) and five fixed *selector* constants defining what operation that row performs:

$$q_L \cdot a_i + q_R \cdot b_i + q_O \cdot c_i + q_M \cdot (a_i b_i) + q_C = 0$$

Look how cleanly that single template encodes completely different gates:
- **Addition gate ($a_i + b_i = c_i$):** set $(q_L, q_R, q_O, q_M, q_C) = (1, 1, -1, 0, 0)$.
- **Multiplication gate ($a_i \cdot b_i = c_i$):** set $(q_L, q_R, q_O, q_M, q_C) = (0, 0, -1, 1, 0)$.
- **Constant constraint ($a_i = 42$):** set $(q_L, q_R, q_O, q_M, q_C) = (1, 0, 0, 0, -42)$.
- **Boolean check ($a_i \in \{0, 1\}$):** set $(q_L, q_R, q_O, q_M, q_C) = (1, 0, 0, -1, 0)$ enforcing $a_i - a_i^2 = 0$ (wiring $b_i = a_i$ via copy constraints!).

**Copy constraints (wiring):** To guarantee the output $c_1$ of row 1 equals the left input $a_2$ of row 2, PLONK runs a **grand-product permutation argument** proving that the multiset of `(wire_index, value)` pairs matches identically after permuting wires along the circuit's fixed wiring diagram $\sigma$!

### Side-by-side comparison: Groth16 vs PLONK

| Dimension | Groth16 (2016) | PLONK (2019) |
|---|---|---|
| Arithmetization | Fixed R1CS → QAP | Universal gate + permutation + lookups |
| Trusted setup | **Per-circuit** (new ceremony on every edit!) | **Universal & updatable** (Powers of Tau) |
| Proof size (BN254) | **128 bytes** (2 $G_1$ + 1 $G_2$) | ~400–800 bytes |
| On-chain verify cost | Lowest (~200k Ethereum gas) | Moderate (~300k–400k gas) |
| Malleability hazard? | Yes (must guard `A, B, C` re-randomization!) | Generally better with Fiat–Shamir binding |
| Production users | Zcash Sapling, Tornado Cash, zkVM wrappers | zkSync, Scroll, Mina (with IPA), Aztec |

> [!watch] Groth16 proof malleability and under-constrained circuits
> **Warning:** A valid Groth16 proof `(A, B, C)` can be *re-randomized* by anyone knowing scalar $k \neq 0$ into `(kA, k^{-1}B, C)`—which still passes the pairing equation! Never use raw proof hashes as nullifiers. Even more dangerous are **under-constrained circuits** (e.g., forgetting to enforce `x ∈ {0, 1}` or forgetting a range check modulo $p$), which let a malicious prover invent fake witnesses that satisfy every equation in the SNARK!

### Check yourself

<details class="answer">
<summary>What is the biggest operational difference between Groth16's trusted setup and PLONK's trusted setup?</summary>

**Groth16** requires a **circuit-specific** setup ceremony every time the circuit changes, whereas **PLONK** uses a **universal, updatable** Powers-of-Tau setup that works across *every* circuit up to a maximum gate count.
</details>

<details class="answer">
<summary>How does a single PLONK gate equation encode an addition gate vs a multiplication gate?</summary>

By flipping the fixed **selector constants** $(q_L, q_R, q_O, q_M, q_C)$: setting $(1, 1, -1, 0, 0)$ checks $a_i + b_i - c_i = 0$, while $(0, 0, -1, 1, 0)$ checks $a_i b_i - c_i = 0$.
</details>
