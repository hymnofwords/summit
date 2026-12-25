## The 60-second version

A **zk-SNARK** (*Zero-Knowledge Succinct Non-Interactive Argument of Knowledge*) lets a prover run a huge program on secret inputs and output a **few-hundred-byte proof** that anyone can verify in **milliseconds**—even faster than re-running the program! The pipeline converts code $\to$ **arithmetic circuit** $\to$ **R1CS constraints** $\to$ **QAP polynomials**, then checks the polynomial identity at **one random secret point** using **pairings / KZG** (`Groth16`, `PLONK`), **inner-product arguments** (`Bulletproofs`), or **FRI hash trees** (`zk-STARKs` — transparent AND post-quantum!).

## Use this when

- You want to **compress heavy computation** into a tiny proof verifiable on a phone or blockchain (**ZK rollups**, zkVM).
- You want to prove *"I know a secret preimage / valid transaction / age ≥ 18"* **without revealing the secret**.
- You are choosing between **Groth16**, **PLONK**, **Bulletproofs**, and **zk-STARKs** on setup trust, proof size, prover time, and quantum resistance.

### What did the program actually prove?

A student proves that a private list of marks has an average of 80. Could the list contain just one invented mark of 80?

Yes, if the statement checks only the arithmetic. A useful statement must also tie the marks to an authorised class record and check the expected count. With four pupils an average of 80 requires a sum of 320. A proof can establish the specified computation precisely, so every omitted condition deserves attention.

## When you're stuck on a problem like this

Follow the **5-step compiler pipeline** from top to bottom:

```text
Program / Statement
  -> 1. Arithmetic Circuit (flatten to +, * gates over finite field F_p)
  -> 2. R1CS (each gate becomes (a . w) * (b . w) = (c . w))
  -> 3. QAP / AIR (interpolate columns into polynomials: A(x)B(x) - C(x) = H(x)Z(x))
  -> 4. Polynomial Commitment (KZG pairing / IPA / FRI Merkle tree)
  -> 5. Fiat-Shamir (collapse random challenge point into 1 non-interactive proof!)
```

**Core soundness rule (Schwartz–Zippel lemma):** Two *different* degree-$d$ polynomials over a 256-bit prime field $\mathbb{F}_p$ can agree at **at most $d$ points**—so evaluating at one random point catches a fake proof with probability $\ge 1 - d / p \approx 1 - 2^{-240}$!

<details class="answer">
<summary>Four marks sum to 320. Does that prove every pupil scored at least 70?</summary>

No. The marks 60, 80, 90 and 90 also sum to 320. A claim about every individual mark requires a separate condition. A correct proof of the sum cannot establish an unstated minimum.
</details>

## Cheat card

| Family | Trusted setup? | Proof size | Verify time | Post-quantum? | Sweet spot |
|---|---|---|---|---|---|
| **Groth16** | **Per-circuit** ceremony! | **~128–200 B** (tiny!) | **~1–3 ms** (3 pairings) | No (pairings) | Smallest proofs & cheapest L1 verify |
| **PLONK** (+ KZG) | **Universal** (1 ceremony for all circuits) | ~400–800 B | ~3–5 ms | No (pairings) | Rapid dev, custom gates, lookup tables |
| **Bulletproofs** | **Transparent** (none!) | ~1–2 KB (log-size) | $O(n)$ (slower) | No (DL) | Range proofs (**Monero** confidential tx) |
| **zk-STARKs** (`FRI`) | **Transparent** (none!) | ~40–200 KB | Fast (hashes!) | **Yes!** (hash-only) | Huge zkVMs, long-term PQ safety |
| **Halo2 / Nova** | **Transparent** (or KZG) | Small | Fast / recursive | No (curves) | Proof recursion & folding |
