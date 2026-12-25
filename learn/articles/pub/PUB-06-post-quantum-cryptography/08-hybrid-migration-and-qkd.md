---
id: PUB-06.08
title: "Hybrid migration, crypto agility and Quantum Key Distribution (QKD)"
level: L4
hard: false
prereqs: []
cues: ["hybrid PQC", "X25519MLKEM768", "crypto agility", "migration", "QKD", "BB84", "quantum key distribution"]
---

### Deploying safely today: hybrid key exchange

Never rip out battle-tested classical crypto overnight for brand-new PQC math! Industry consensus (**Chrome, Cloudflare, Apple, Signal, OpenSSH, AWS, NIST**) uses **hybrid key exchange**:

```text
Shared secret = KDF( SS_X25519 || SS_ML-KEM-768 || transcript )
```

*(Standardized in TLS 1.3 as **`X25519MLKEM768`**, in OpenSSH as `sntrup761x25519` / `mlkem768x25519`, and in Signal's **PQXDH** / iMessage **PQ3**!)*

An attacker must break **BOTH** elliptic curves **AND** module lattices to decrypt your session—meaning even a surprise break in ML-KEM drops you back to full `X25519` security!

### Should you panic? A practical migration order

1. **Inventory cryptography:** Find every place using RSA/ECDH/ECDSA (TLS, SSH, VPNs, JWTs, code signing, archives, KMS).
2. **Switch symmetric/hashes to 256-bit** (`AES-256-GCM`, `ChaCha20`, `SHA-256`/`SHA-384`).
3. **Prioritize key exchange first** (`X25519MLKEM768`) to stop **harvest now, decrypt later**.
4. **Plan signature sizes next:** TLS certificates & DNSSEC packets grow from ~64 B to ~3+ KB (`ML-DSA`), so test MTU/fragmentation limits!
5. **Keep crypto agility:** Configure algorithm identifiers cleanly (never hardcode key lengths or assume 32-byte keys everywhere).

### QKD (`BB84`) is NOT Post-Quantum Cryptography!

**Quantum Key Distribution** (Bennett & Brassard, **1984**) sends polarized **single photons** over fiber/free space in random rectilinear (`+`) or diagonal (`×`) bases. An eavesdropper (`Eve`) measuring photons in the wrong basis inevitably disturbs them, raising the error rate so Alice & Bob abort!

- **What QKD cannot do:** It **cannot authenticate** endpoints (still requires classical/PQC signatures!), requires dedicated **optical fiber/satellites**, cannot run through standard internet routers, and real-world detectors suffer physical **side-channel blinding attacks**.
- **Agency consensus (NSA, BSI, ANSSI, NCSC):** Prefer **software-based PQC** (`ML-KEM`, `ML-DSA`, `SLH-DSA`) over QKD for nearly all real-world systems!

### Simulating BB84 photon interception in Python

```python
# For learning only: demonstrates how Eve measuring BB84 photons creates a ~25% error rate!
import random

random.seed(42)
N = 200
alice_bits  = [random.randint(0, 1) for _ in range(N)]
alice_bases = [random.choice(["+", "x"]) for _ in range(N)]
bob_bases   = [random.choice(["+", "x"]) for _ in range(N)]

def transmit(with_eve=False):
    bob_bits = []
    for i in range(N):
        bit, basis = alice_bits[i], alice_bases[i]
        if with_eve:
            eve_basis = random.choice(["+", "x"])
            if eve_basis != basis:
                bit = random.randint(0, 1)
                basis = eve_basis
        bob_bits.append(bit if bob_bases[i] == basis else random.randint(0, 1))
    sifted = [(alice_bits[i], bob_bits[i]) for i in range(N) if alice_bases[i] == bob_bases[i]]
    errors = sum(1 for a, b in sifted if a != b)
    return len(sifted), errors, errors / len(sifted)

print("No Eve (sifted, errs, QBER):  ", transmit(False))
print("With Eve (sifted, errs, QBER):", transmit(True))
```

```output
No Eve (sifted, errs, QBER):   (103, 0, 0.0)
With Eve (sifted, errs, QBER): (103, 27, 0.2621359223300971)
```

*(When Alice and Bob compare a sample of sifted bits publicly, 0% errors means the line was clean; ~25% errors catches Eve red-handed!)*

### Check yourself

<details class="answer">
<summary>What security guarantee does hybrid key exchange (`X25519 + ML-KEM-768`) give you?</summary>

The combined session key remains secure as long as **at least one** of the two schemes holds—protecting against both a future quantum computer breaking `X25519` AND a surprise classical attack breaking `ML-KEM-768`!
</details>

<details class="answer">
<summary>Why is QKD (BB84) NOT a drop-in replacement for post-quantum cryptography?</summary>

QKD requires specialized **point-to-point photon hardware** (cannot traverse normal IP routers), is vulnerable to physical detector attacks, and still requires **classical/PQC digital signatures** to authenticate who you are talking to!
</details>
