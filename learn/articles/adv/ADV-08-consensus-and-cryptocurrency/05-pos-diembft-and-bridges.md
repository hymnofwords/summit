---
id: ADV-08.05
title: "Proof-of-Stake (Casper/Gasper), DiemBFT/HotStuff and bridges"
level: L6
hard: true
prereqs: []
cues: ["Proof of Stake", "Casper", "Gasper", "slashing", "DiemBFT", "HotStuff", "quorum certificate", "smart contracts", "cross-chain bridge", "reentrancy"]
---

### 1. Voting-Based BFT Chains: HotStuff & DiemBFT
Modern high-throughput chains replace energy mining with **pipelined BFT voting** (`HotStuff`, Yin et al. 2019; `DiemBFT`, originally Meta's Diem project—closed 2022, lives on in **Aptos, Sui, Monad**, etc.!):
- Validators rotate a **leader** each round.
- **Quorum Certificate (`QC`):** When $\ge 2f + 1$ validators sign the leader's block (aggregated via **BLS**!), the leader forms a compact `QC`!
- **Two voting rules** guarantee **safety** even when leaders crash or lie:
  1. Only vote for monotonically increasing rounds.
  2. Only vote for a block extending your **locked/preferred** `QC` (3-chain commit rule $\implies$ **instant irreversible finality**!).

### 2. Ethereum Proof-of-Stake (`Casper FFG` + `LMD-GHOST` = **Gasper**, Sept 2022!)
Eliminated PoW energy consumption by **>99.9%**!
- Validators lock **32 ETH** collateral as stake.
- **Slots (12 s) & Epochs (32 slots = 6.4 min):** Committees attest to the head block (`LMD-GHOST` fork choice) and vote on **checkpoint epochs** (`Casper FFG`).
- **Economic Finality + Slashing:** Once $\ge 2/3$ of staked ETH justifies and finalizes a checkpoint (~2 epochs = **12.8 minutes**), reversing it requires **$\ge 1/3$ of ALL staked ETH** to double-sign—triggering **cryptographic slashing** (destroying billions of dollars of attacker stake automatically!).

### 3. Smart Contracts & Cross-Chain Bridges (where billions are actually lost!)
Cryptographic consensus rarely fails—**application & interoperability code** fails catastrophically:
- **Smart-contract bugs:** **Reentrancy** (calling `withdraw()` recursively before updating balance—e.g., *The DAO* 2016!), integer overflow/underflow, unchecked external calls, oracle price manipulation, and flash-loan governance attacks.
- **Cross-chain bridges:** Moving assets from Chain A to Chain B usually locks funds on A and mints wrapped tokens on B—requiring a **bridge multisig / validator set** (often tiny, e.g., 5-of-9 keys!) or **ZK light-client proof**. Compromising those few bridge keys caused several of the **largest hacks in crypto history** (hundreds of millions of dollars per incident!). *Emerging fix:* Trust-minimized **ZK-verified cross-chain bridges**!

### Check yourself

<details class="answer">
<summary>How does Ethereum's Casper/Gasper Proof-of-Stake punish a validator caught signing two conflicting blocks at the same height?</summary>

Through **cryptographic slashing**: anyone submits the two conflicting BLS signatures on-chain as indisputable fraud proof, automatically burning a large portion of the validator's bonded 32 ETH stake and ejecting them from the validator set!
</details>

<details class="answer">
<summary>Why have cross-chain bridges been responsible for some of the largest financial losses in cryptocurrency history?</summary>

Many bridges rely on a small **multisig or external validator committee** holding keys to giant locked liquidity pools rather than verifying the source chain's consensus cryptographically (via light clients or ZK proofs)—creating concentrated single-point-of-failure targets!
</details>
