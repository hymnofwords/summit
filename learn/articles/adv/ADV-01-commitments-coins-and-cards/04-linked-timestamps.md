---
id: ADV-01.04
title: "Linked timestamping (before blockchains)"
level: L4
hard: false
prereqs: []
cues: ["timestamping", "Haber-Stornetta", "hash chain", "Merkle tree", "witness", "Certificate Transparency"]
---

How do you prove a document existed **before** a certain date without trusting a single notary who could backdate a signature?

In **1991**, Stuart Haber and W. Scott Stornetta invented **linked cryptographic timestamping**—literally the **exact architecture cited in Bitcoin's whitepaper (2008)**!

- Each timestamp certificate binds the new document hash $D_i$ to the **previous** timestamp's hash $T_{i-1}$:
  $$T_i = H(i \parallel \text{time}_i \parallel D_i \parallel T_{i-1})$$
- Even better, batch thousands of documents submitted each second into a **Merkle tree** and link the roots (`T_i`).
- Periodically publish the latest root hash $T_i$ into a **widely witnessed public medium** (historically the *New York Times* classifieds—today, **Certificate Transparency logs**, **Sigstore Rekor**, or **blockchains**!).
- **Why backdating fails:** Inserting a forged document between $T_{49}$ and $T_{50}$ changes $T_{50}$, which changes $T_{51}, T_{52}, \dots$, invalidating the publicly witnessed root!

### Linear chains vs Merkle-tree batching

A naive linear chain requires downloading **every** intervening entry ($O(n)$ proof size) to verify that document $D_5$ really preceded witnessed root $T_{1000}$. Haber and Stornetta (and Bayer, Haber, Stornetta, 1993) dramatically improved scalability by aggregating all documents submitted inside one time window (say, every second or every hour) into a **binary Merkle tree**, then chaining only the resulting Merkle roots:

| Property | Linear hash chain | Merkle-batched linked timestamping |
|---|---|---|
| Entries per round | 1 document | Thousands to millions (`m`) |
| Inclusion proof size | $O(n)$ hashes | **$O(\log_2 m)$** hashes (~320 B for 1,000 docs) |
| Audit bandwidth | High (full log replay) | Tiny (header chain + sibling path) |
| Witness publication cost | 1 root per document | 1 root per epoch (e.g., *NYT*, CT, blockchain) |

### Security assumptions and edge cases

1. **Second-preimage & collision resistance:** If the hash function is broken (e.g., **MD5** or **SHA-1**), a dishonest timestamping authority (`TSA`) can compute two conflicting documents with identical hash $D_i = D_i'$, or craft a colliding subtree root and backdate a forged claim without changing the published witness $T_n$. Always use **SHA-256** or **SHA-3-256** with **domain separation** (prefixing leaf hashes with `0x00` and internal tree nodes with `0x01` to prevent second-preimage tree-truncation attacks!).
2. **Forward-dating vs backdating:** Linked timestamping proves a document existed *no later than* the epoch when $T_i$ was witnessed. It does **not** prove the document did not exist *earlier* (Alice could have waited months to submit it), nor does it prevent a TSA from slipping a fake timestamp right before publishing the witness unless multiple independent witnesses sign or cross-link logs.
3. **Real-world deployments:** **RFC 3161** (signed PKI timestamps, which still rely on trusting the TSA key), **OpenTimestamps** (Merkle trees anchored into Bitcoin block headers), **Certificate Transparency (`RFC 9162`)** (append-only Merkle trees auditing TLS certificates), and **Sigstore Rekor** (immutable software supply-chain logs).

### Verifying a tampered hash-linked log in Python

```python
import hashlib

def build_log(entries):
    chain = []
    prev = "0" * 64
    for i, data in enumerate(entries):
        h = hashlib.sha256(f"{i}|{data}|{prev}".encode()).hexdigest()
        chain.append((i, data, prev, h))
        prev = h
    return chain

log = build_log(["patent-v1", "experiment-A", "result-OK"])
witnessed_head = log[-1][3]

# Attacker tries backdating entry 1:
forged = build_log(["patent-v1", "FAKE-EARLIER-IDEA", "result-OK"])
print("Original matches witness?", log[-1][3] == witnessed_head)
print("Forged   matches witness?", forged[-1][3] == witnessed_head)
```

```output
Original matches witness? True
Forged   matches witness? False
```

### Check yourself

<details class="answer">
<summary>Why isn't a hash chain tamper-evident on its own unless the latest head hash is published or witnessed externally?</summary>

Without an external witness anchoring the latest head hash $T_n$, an attacker or dishonest operator can simply rewrite an old entry and **recompute the entire chain forward** consistently.
</details>
