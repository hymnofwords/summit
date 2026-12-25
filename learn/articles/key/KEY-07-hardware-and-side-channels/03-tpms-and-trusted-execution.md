---
id: KEY-07.03
title: "TPMs and trusted execution"
level: L5
hard: false
prereqs: [KEY-07.02]
cues: ["TPM", "secure boot", "measured boot", "sealed storage", "remote attestation", "enclave"]
---

A **TPM** is a small chip that records **measurements** (hashes) of each boot stage. It can **seal** a disk key so it is released only if the measurements match, and **attest** the state to a remote party. **Trusted execution environments** and enclaves run code isolated from the operating system. Researchers keep finding side channels in them.

| | keys | runs your code | typical use |
|---|---|---|---|
| secure element | yes | little | phones, cards |
| TPM | yes | no | disk unlock, attestation |
| enclave | yes | yes | cloud processing |
| HSM | yes | limited | banks, authorities |

#### Example: a measurement chain

```python
import hashlib
def measure(stages):
    reg = bytes(32)
    for s in stages:
        reg = hashlib.sha256(reg + hashlib.sha256(s).digest()).digest()
    return reg

good = [b'firmware v2', b'loader v5', b'kernel v9']
sealed_to = measure(good)
print(measure(good) == sealed_to)
print(measure([b'firmware v2', b'loader v5 changed', b'kernel v9']) == sealed_to)
```

```output
True
False
```

One altered file changes every later value, and the key stays sealed.

> [!watch] Forgetting a recovery key
> A legitimate update can change the measurements.

### Check yourself

<details class="answer">
<summary>What does sealing do?</summary>

Releases a key only in a matching system state.
</details>

<details class="answer">
<summary>What is attestation?</summary>

Proof to someone else of what is running.
</details>
