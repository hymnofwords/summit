## The 60-second version

A **zero-knowledge proof (`ZKP`)** (Goldwasser, Micali & Rackoff, 1985) lets a **Prover** convince a **Verifier** that a mathematical statement is true **without leaking a single bit about the secret witness**. Every ZKP satisfies three axioms: **Completeness** (honest provers always pass), **Soundness** (cheaters fail except with tiny probability), and **Zero-Knowledge** (a **Simulator** without the secret can generate *indistinguishable* fake transcripts!). Most practical ZKPs are 3-move **Sigma protocols** (like **Schnorr's**), collapsed into a single message (**NIZK**) via the **Fiat–Shamir transform**.

## Use this when

- You want to prove knowledge of a password, private key, or credential **without sending it**.
- You are designing **Schnorr proofs**, **OR-proofs** (e.g., proving a vote is `0` OR `1` without revealing which!), or **non-interactive proofs (`NIZK`)**.
- You want to audit a **Fiat–Shamir hash** for missing inputs (**weak Fiat–Shamir**, a hugely common real-world bug!).

### Showing eligibility without a birthday

A club admits members aged eighteen or older. A visitor wants to prove eligibility without revealing a birth date. Which fact should the verifier learn, and which information should stay private?

The public claim is that the age condition holds on the agreed date. The private evidence could include a birth date in a trusted issuer's credential. The proof must connect the claim to that credential. Proving that some date is eighteen years in the past would say nothing about the visitor.

## When you're stuck on a problem like this

Check the **three axioms + Fiat–Shamir inputs**:

1. **Completeness:** Run the honest protocol—does the verifier accept with probability 1?
2. **Soundness (Special Soundness):** If a prover answers *two* different challenges `(e, e')` for the *same* commitment `a`, can an extractor compute the secret witness `w`?
3. **Zero-Knowledge (Simulator):** Can you pick the challenge `e` and response `z` *first* and compute `a` backward to produce an indistinguishable transcript? (That also explains why a **video recording** of an interactive ZKP convinces nobody else!)
4. **Fiat–Shamir trap:** Did the hash $e = H(\text{domain} \parallel \text{statement} \parallel \text{public inputs} \parallel \text{commitment})$ include **EVERY** public parameter and statement? Leaving out the statement or public key allows trivial forgery!

<details class="answer">
<summary>If a proof reveals that a visitor is over eighteen, why call it zero knowledge?</summary>

The verifier is meant to learn whether the stated claim holds. The privacy goal concerns additional knowledge about the hidden evidence. The choice of public statement therefore matters even when the proof system works perfectly.
</details>

## Cheat card

| Concept | Meaning | Classic example |
|---|---|---|
| **Completeness** | Honest prover convinces honest verifier | Knowing the cave password always exits the called side |
| **Soundness** | Cheater cannot convince verifier (error $\le 2^{-k}$) | Guessing left/right fails with prob $1/2$ per round |
| **Zero-Knowledge** | Verifier learns nothing beyond truth | Exists a **Simulator** producing identical transcripts *without* witness |
| **Sigma ($\Sigma$) protocol** | 3-move: `Commit (a) -> Challenge (e) -> Response (z)` | **Schnorr ID**, Chaum–Pedersen DLEQ |
| **Fiat–Shamir transform** | Replace random `e` with `H(statement, a)` | Turns interactive $\Sigma$-protocol into **NIZK** / signature! |
| **OR-proof (CDS)** | Prove $A \lor B$ without revealing which holds | Proving an encrypted vote is `0` OR `1`! |
| **Relay / Mafia fraud** | Forwarding challenges live between victim & verifier | Car keyless-entry relay theft (stopped by tight distance-bounding!) |
