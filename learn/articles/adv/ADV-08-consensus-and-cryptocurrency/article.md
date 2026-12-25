## The 60-second version

A **blockchain** solves **double-spending without a central bank** by uniting **hash-linked timestamped blocks**, **digital signatures**, and **distributed consensus**. Two great consensus families dominate: **Classical BFT** (`PBFT`, `HotStuff`/`DiemBFT`) works with **known validators** and tolerates **$< 1/3$ Byzantine liars** ($n \ge 3f + 1$) with **instant finality**; **Nakamoto Consensus** (`Bitcoin` PoW) works **permissionlessly** via a **hash lottery**, longest-chain rule, and **probabilistic finality**—needing **$> 50\%$ honest hash power** (actually **$> 66\%$** against **selfish mining**!). **Ethereum** combined both worlds in **Proof-of-Stake (`Casper`/`Gasper`)** using economic stake & slashing!

## Use this when

- You need to explain **why $3f + 1$ nodes** are required for BFT, or why **probabilistic finality** differs from **deterministic BFT finality**.
- You are comparing **UTXO** (Bitcoin) vs **account** (Ethereum) models, or verifying payments with **Merkle SPV proofs**.
- You are analyzing blockchain security threats (**51% attacks**, **selfish mining**, **double-spends**, **smart-contract reentrancy**, **cross-chain bridges**).

### When two payments compete

A ledger shows a balance of ten tokens. Two payments of seven arrive close together. Either would fit on its own. Why is checking the signature on each payment insufficient?

Both payments might genuinely be authorised. Once the first is applied, only three tokens remain, so the second cannot be applied under the balance rule. Participants need a common order and must check each transaction against the state produced by earlier ones. Agreement on the history makes the balance meaningful.

## When you're stuck on a problem like this

Ask **what assumption keeps two honest nodes from accepting conflicting histories**:

1. **Permissioned / known validator set (`n = 3f + 1`)?** **Safety** (no two conflicting finalized blocks) requires two quorums of size $2f + 1$ to overlap in **at least 1 honest node**!
2. **Permissionless PoW?** Who can create blocks? Only whoever burns scarce energy (`H(header || nonce) < target`). Wait **6+ confirmations** so a minority attacker cannot outpace the honest chain!
3. **Permissionless PoS (`Casper`/`Gasper`)?** Sybil resistance comes from **bonded capital**—equivocating (signing two conflicting blocks!) triggers **cryptographic slashing**!
4. **Weakest link in real crypto losses?** Rarely SHA-256 or ECDSA—overwhelmingly **stolen private keys**, **smart-contract bugs**, and **multisig cross-chain bridges**!

<details class="answer">
<summary>Two replicas have the same payments in different orders. Must they finish with the same balances?</summary>

No. A payment that needs funds from an earlier deposit might be refused if processed first. Agreement on the collection of messages alone is insufficient when applying one message changes whether another is valid.
</details>

## Cheat card

| Property | Bitcoin (Nakamoto PoW) | Ethereum (PoS Gasper) | DiemBFT / HotStuff |
|---|---|---|---|
| **Membership** | Open / permissionless | Open via bonded stake (32 ETH) | Permissioned / fixed validator set |
| **Honest threshold** | $> 50\%$ hash (wait for confirmations!) | $\ge 2/3$ staked ETH | $n \ge 3f + 1$ ($< 1/3$ faulty) |
| **Finality** | **Probabilistic** (~60 min for 6 blocks) | **Economic finality** (~12.8 min epochs) | **Instant deterministic** |
| **State model** | **UTXO** (unspent outputs + Script) | **Account** (balances + EVM state trie) | Replicated state machine |
| **Signature / Crypto** | ECDSA / **Schnorr (Taproot)**, SHA-256 | **BLS aggregate** (`BLS12-381`), Keccak | Ed25519 / BLS quorum certs |
| **Sybil defense** | Mining energy cost | Staked coins + **slashing** | Identities / certificates |
