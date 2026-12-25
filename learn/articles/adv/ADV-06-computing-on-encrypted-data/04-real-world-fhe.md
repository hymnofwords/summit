---
id: ADV-06.04
title: "Real-world FHE: uses, libraries and honest performance costs"
level: L5
hard: false
prereqs: []
cues: ["FHE performance", "PIR", "OpenFHE", "TFHE-rs", "SEAL", "HE slowdown", "encrypted search"]
---

### Honest performance reality (2026)

| Workload | Plaintext CPU | FHE (Software) | Key bottleneck |
|---|---|---|---|
| **Simple sum / tally** | ~1 nanosecond | ~0.1 ms (Paillier) | Bigint multiply |
| **1 Boolean gate (`TFHE`)** | ~1 nanosecond | **~1–10 ms** (**$10^6\times$ slower**!) | Bootstrapping NTTs |
| **SIMD dot product (`CKKS`)** | Microseconds | **~1–50 ms** (batched across 4k+ slots!) | Ciphertext expansion (10×–1000× RAM) |
| **Full encrypted LLM layer** | Milliseconds | Seconds–minutes (accelerating on GPUs/ASICs!) | Bandwidth & bootstrapping |

### Where FHE actually wins today
1. **Private Information Retrieval (`PIR`):** Query a huge database (e.g., Apple **Live Caller ID**, compromised-credential checks, DNS!) so the server **cannot learn which row you asked for**!
2. **Private password/contact discovery** (complementing OPRF/PSI).
3. **Regulated medical / financial analytics:** Hospitals scoring encrypted patient genomes or banks running fraud models without exposing raw PII.
4. **Confidential smart contracts:** Encrypted on-chain auctions and voting powered by **`TFHE-rs`**, **`OpenFHE`**, **`Microsoft SEAL`**, and **`HElib`**.

### Picking the right FHE scheme for your workload

Not all FHE libraries speak the same math—choosing the wrong family easily costs a **100× slowdown**:

| Scheme | Best data type | Approximate or exact? | Typical library | Sweet spot |
|---|---|---|---|---|
| **BFV / BGV** | Exact integers mod $t$ (SIMD vectors) | **Exact** | `OpenFHE`, `SEAL`, `HElib` | Sums, PIR, exact database joins |
| **CKKS** | Floating-point real/complex vectors | **Approximate** (rounding error!) | `OpenFHE`, `SEAL`, `Lattigo` | ML inference, linear regression, stats |
| **TFHE** | Small integers / booleans + arbitrary LUTs | **Exact** | `TFHE-rs` | Comparisons (`x > y`), `ReLU`, branching |

### Security & engineering gotchas in production FHE

1. **CKKS key-recovery via decryption errors (Li & Micciancio, 2021):** Because CKKS outputs *approximate* floating-point numbers containing small noise, handing raw decrypted CKKS results straight back to an untrusted client lets them solve for the **secret key** from the tiny error term! Real systems add **noise flooding** (large fresh Gaussian noise) before sharing any decrypted CKKS output (or keep decryption strictly inside a trusted owner).
2. **Memory & ciphertext expansion:** A single 64-bit integer might expand into **16 KB – 500 KB** when encrypted! Batching thousands of values into a single SIMD ciphertext amortizes that overhead—crucial for server RAM and network transfer.
3. **Access-pattern leakage:** Even when FHE encrypts every *value*, an `if/else` branch whose control flow depends on encrypted data cannot run natively—you must evaluate **both branches** and multiplex (`cond * A + (1 - cond) * B`), otherwise execution time leaks the secret condition!

### Decision rule: FHE vs MPC vs TEE

- **Single untrusted server, minimal client round trips:** Choose **FHE** (or **PIR** for lookups).
- **2+ non-colluding organizations with fast network:** Choose **MPC** (orders of magnitude faster!).
- **Strict sub-millisecond latency & trusted hardware vendor:** Consider a **TEE** (e.g., confidential VMs / SGX/SEV)—trading pure math security for hardware trust assumptions.

### Check yourself

<details class="answer">
<summary>When should you pick MPC over FHE?</summary>

When **two or more non-colluding servers** are available and network bandwidth is decent—MPC runs orders of magnitude faster than general FHE. Choose **FHE** when you want **non-interactive outsourcing to a single untrusted server** with minimal client work.
</details>

<details class="answer">
<summary>Why is revealing raw decrypted CKKS outputs back to an untrusted querier dangerous?</summary>

Because CKKS carries residual encryption noise inside the decrypted floating-point result; observing enough exact decrypted outputs reveals linear equations in the secret key (the Li–Micciancio attack). Systems must apply noise flooding or restrict decryption to the data owner only.
</details>
