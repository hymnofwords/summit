## The 60-second version

**Secure Multiparty Computation (`MPC`)** lets mutually distrustful parties compute $f(x_1, \dots, x_n)$ while learning **only the final output**—and **zero** about anyone else's private input! Two giant engines power modern MPC: **Yao's Garbled Circuits** (constant rounds for 2 parties, super fast with **free-XOR** and **half-gates**!) and **Secret-Sharing MPC** (`GMW`, `BGW`, **`SPDZ`** with **Beaver triples**—cheap local additions, interactive multiplications!). Real deployments include **Private Set Intersection (`PSI`)** for contact discovery and breached-password checks, private auctions, ad attribution, and threshold key custody!

## Use this when

- Two parties want to compare values, match contact lists (**PSI**), or run a Boolean function with **minimal round trips** → **Yao's Garbled Circuits**.
- Three or more parties need **fast arithmetic** (sums, products, ML inference, statistics) → **BGW / Shamir MPC** or **SPDZ (with Beaver triples)**.
- You need to verify why **hash-only contact discovery** (`SHA-256(phone)`) is **completely broken**!

### What does the average give away?

Three clubs privately compute an average membership of 20. Two clubs know their own counts are 14 and 21. If they share those counts, what can they learn about the third?

The total is 60. Subtracting 14 and 21 leaves 25. Even a protocol that reveals only the requested output would allow this conclusion. Before choosing a private computation, work out what the published answer implies when combined with information participants already have.

## When you're stuck on a problem like this

Ask **adversary model + circuit type**:

1. **Semi-honest (*honest-but-curious*)** vs **Malicious** (can deviate/lie!)? Malicious MPC requires **MACs** (`SPDZ`), cut-and-choose, or ZK proofs.
2. **Honest majority** ($t < n/2$ passive, $t < n/3$ active for `BGW`) vs **Dishonest majority** (`n - 1` colluders, e.g., **2-party MPC** needs `OT` / `Yao` / `SPDZ`!).
3. **Boolean (comparisons, AES, SHA)** → **Garbled circuits** (`free-XOR` + `half-gates`) or `GMW`. **Arithmetic (sums, dot products)** → **`SPDZ` / Beaver triples**!

<details class="answer">
<summary>Could a private computation still reveal one person's salary?</summary>

Yes. If it publishes the total for a group of one, the answer itself is that salary. Check the size and composition of the group before deciding whether the requested output respects the privacy goal.
</details>

## Cheat card

| Protocol | Parties | Adversary | Rounds | Core trick |
|---|---|---|---|---|
| **Yao's Garbled Circuits** | 2 | Semi-honest (or malicious w/ tweaks) | **O(1)** constant! | Encrypted truth tables + **OT**; **free-XOR** (0 B!) + **half-gates** (2 ciphertexts/AND!) |
| **GMW** (1987) | $n \ge 2$ | Semi-honest | $O(\text{depth})$ | XOR secret sharing; local XOR, **OT** per AND gate |
| **BGW** (1988) | $n \ge 3$ | $t < n/2$ passive / $t < n/3$ active | $O(\text{depth})$ | **Shamir shares**; **unconditionally secure**! |
| **SPDZ** | $n \ge 2$ | **Dishonest majority** (malicious!) | Fast online | **Offline Beaver triples** + **information-theoretic MACs** |
| **PSI** (OPRF / DH) | 2 | Semi-honest / malicious | 1–2 rounds | Blinds set elements (`H(x)^a`) so **only matches** correlate! |
| **Fair exchange** | 2 | Malicious | Impossibility | Strict fairness without trusted arbiter / stake is impossible! |
