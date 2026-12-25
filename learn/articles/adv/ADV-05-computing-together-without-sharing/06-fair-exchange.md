---
id: ADV-05.06
title: "Fair exchange and signing contracts simultaneously"
level: L6
hard: false
prereqs: []
cues: ["fair exchange", "contract signing", "gradual release", "certified mail", "atomic swap", "HTLC"]
---

Alice wants to trade her digital signature (or file) for Bob's signature (or payment): **either BOTH get what they want, or NEITHER does!**

- **The naive trap:** Whoever sends first can be **cheated** by the other walking away!
- **Gradual release (bit-by-bit):** Trading 1 bit of a signature/key per round still lets the richer party stop 1 bit early and brute-force the remaining bit while the victim lacks 2 bits!
- **Optimistic fair exchange:** Exchange encrypted blobs verified via ZK proof, with an **offline trusted arbiter** called **ONLY if someone cheats**!
- **Cryptographic atomic swaps (`HTLC`):** Blockchains enforce fair exchange economically using **hash time-locked contracts**—Alice publishes preimage $x$ to claim Bob's coin on Chain B, automatically enabling Bob to use that same $x$ to claim Alice's coin on Chain A before the timeout expires!

### Worked HTLC atomic swap timeline (why timeouts MUST be staggered!)

Suppose Alice holds **1 BTC** on Chain A and Bob holds **20 ETH** on Chain B:

1. **Alice** generates a secret 256-bit preimage $x$ and computes hash lock $H = \text{SHA-256}(x)$.
2. **Alice locks 1 BTC** on Chain A with rule: *"Pay Bob if Bob supplies $x$ such that $\text{SHA-256}(x) = H$; otherwise refund Alice after **48 hours**."*
3. **Bob verifies** Chain A's lock, then **locks 20 ETH** on Chain B with rule: *"Pay Alice if Alice supplies $x$ with $\text{SHA-256}(x) = H$; otherwise refund Bob after **24 hours**."*
4. **Alice claims 20 ETH** on Chain B before hour 24 by revealing $x$ on-chain!
5. **Bob reads $x$** directly from Chain B and **claims 1 BTC** on Chain A before hour 48!

**Why staggered timeouts (`48h` vs `24h`) are mandatory!** If both contracts expired at `24h`, Alice could wait until `23h 59m`, claim Bob's ETH on Chain B, and race the block clock so Bob runs out of time to claim Alice's BTC on Chain A—stealing **both** assets! Staggering gives Bob a full 24-hour safety margin.

### Comparing fair-exchange approaches

| Mechanism | Requires trusted party? | Fairness guarantee | Typical deployment |
|---|---|---|---|
| **Gradual bit-by-bit release** | No | **Approximate** (richer party gains edge) | Historical textbook model |
| **Optimistic fair exchange** | **Offline** arbiter (only on dispute!) | Strong (contractual / legal / cryptographic) | Certified email, e-contract signing |
| **HTLC atomic swap** | Public blockchains (censorship-resistant) | Strong if timelocks respected | Cross-chain swaps, **Lightning Network** |
| **Adaptor signatures** | Public blockchains (private/scriptless!) | Strong + hides hash link on-chain | Modern Schnorr/BTC Lightning upgrades |

### Impossibility result (Pagnia & Gärtner, 1999)

Just as Cleve's theorem restricts fair two-party coin flips, Pagnia and Gärtner proved **strong fair exchange without a trusted third party is impossible** in purely asynchronous message-passing networks without economic/ledger enforcement (such as a blockchain acting as an unstoppable arbiter!). Even optimistic fair exchange relies on the offline arbiter responding promptly when a dispute is raised.

### Check yourself

<details class="answer">
<summary>Why does naive "bit-by-bit" gradual secret exchange still fail to achieve exact fairness?</summary>

Because the party receiving the $k$-th bit first is always **one step ahead**—and can abort and brute-force the remaining gap with half the work of the victim (or use faster hardware!). Exact fairness generally requires an arbiter (optimistic) or enforceable ledger timeouts (atomic swaps).
</details>

<details class="answer">
<summary>In an HTLC atomic swap, why must Alice's timelock (e.g., 48 hours) be strictly longer than Bob's timelock (e.g., 24 hours)?</summary>

So that if Alice reveals the preimage $x$ at the very last minute to claim Bob's funds on Chain B, Bob still has a guaranteed window (the extra 24 hours) to copy $x$ and claim Alice's funds on Chain A before Alice's refund path unlocks!
</details>
