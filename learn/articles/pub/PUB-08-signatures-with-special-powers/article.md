## The 60-second version

A standard signature proves *"Alice signed message $m$,"* visible to anyone. **Specialized signatures** bend that rule on purpose: **blind signatures** sign a hidden message (e-cash, Privacy Pass tokens); **ring signatures** (LSAG/Monero) prove *"someone in this set signed"* with zero setup; **group signatures** add an opener who can trace cheaters; **threshold signatures** (`FROST`, `GG20`) split one key across $t$-of-$n$ signers; **MuSig2** and **BLS** compress many signatures into **one**; **VRFs** prove a deterministic pseudorandom output; and **undeniable/designated-verifier** signatures restrict *who* can verify!

## Use this when

- You need **unlinkable tokens or anonymous payments** → **Blind signatures** (`RFC 9474`).
- You need **spontaneous anonymity inside a public key list** → **Ring signatures (LSAG)** (no group manager!).
- You need **$t$-of-$n$ custody or wallet signing** producing a normal single signature → **FROST** (`RFC 9591`, Schnorr) or **GG20/CGGMP21** (ECDSA).
- You need **consensus aggregation** (thousands of validators → 48-byte signature!) → **BLS** (or **MuSig2** for fixed signers).
- You need **verifiable, unbiasable lottery/DNSSEC outputs** → **VRF** (`RFC 9381`).

### Two approvals for one release

A project wants any two of three maintainers to approve a release. The downloader would prefer to verify a single signature. How can both preferences fit together?

In a threshold signature scheme the maintainers hold separate shares. A qualifying group participates in signing, and the result can verify under one group public key. A downloader learns that the threshold was met under the scheme's assumptions. If the project also needs the names of the approvers, it should retain a separate approval record.

## When you're stuck on a problem like this

Ask **what the signature hides, aggregates, or restricts**:

- Hides the **message** from signer? → **Blind signature** (Chaum).
- Hides the **signer** with no manager? → **Ring signature** (linkable: LSAG stops double-spend!).
- Hides the **signer** with a **tracing authority**? → **Group signature**.
- Hides the **signature verification** from outsiders? → **Undeniable** or **Designated-verifier** signature.
- Hides a **secret payload inside** a valid signature? → **Subliminal channel** (fixed by deterministic RFC 6979 nonces!).
- **Merges $n$ signatures into 1**? → **MuSig2** (interactive Schnorr) or **BLS** (non-interactive pairing!).

<details class="answer">
<summary>Why might a signer deliberately avoid seeing the final message?</summary>

Imagine an organisation authorising an anonymous survey token. It needs to check eligibility at issue time while limiting links to the later response. A blind signature can separate those steps. The surrounding survey still needs to protect identifying metadata.
</details>

## Cheat card

| Scheme | What it achieves | Key real-world use |
|---|---|---|
| **Blind RSA** (`RFC 9474`) | Signer cannot link signing to unblinded token | Privacy Pass, Chaumian e-cash, anonymous credentials |
| **Ring / LSAG** | Sign as "1 of $n$" ad hoc; link tag prevents reuse | **Monero** private transactions, anonymous whistleblowing |
| **Group signature** | Sign as member; Group Manager can revoke anonymity | Hardware attestation (TPM/EPID) |
| **Threshold (`FROST` / `GG20`)** | $t$-of-$n$ parties sign; full key never assembled | Crypto custody, root keys, distributed CAs |
| **Multisig (`MuSig2`)** | $n$-of-$n$ keys aggregate into 1 Schnorr key & sig | Bitcoin **Taproot** (`BIP-327`) |
| **BLS aggregate** | Merge *any* $n$ sigs on *distinct* messages non-interactively! | **Ethereum** PoS consensus (100k+ validators!) |
| **VRF** (`RFC 9381`) | Unique deterministic hash + ZK proof of secret key | **Algorand**, Cardano, **DNSSEC NSEC5** |
| **Undeniable / Designated-verifier** | Cannot verify without signer (or only one receiver checks) | Licensed software, anti-coercion proofs |
