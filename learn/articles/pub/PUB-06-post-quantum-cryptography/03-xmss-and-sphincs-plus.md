---
id: PUB-06.03
title: "Many signatures: XMSS, LMS and SPHINCS+ (SLH-DSA)"
level: L6
hard: false
prereqs: []
cues: ["XMSS", "LMS", "Merkle signature", "SPHINCS+", "SLH-DSA", "FIPS 205", "stateful", "stateless", "FORS"]
---

How do you turn a **one-time** signature (Lamport/WOTS+) into a key that signs **millions** of messages? Pack $2^h$ one-time public keys into a **Merkle tree**!

### Stateful hash-based signatures: XMSS (`RFC 8391`) & LMS (`RFC 8554`)
- Generate $2^h$ WOTS+ key pairs and hash their public keys up a binary **Merkle tree** to produce **one tiny 32-byte root** = your long-term public key!
- Each signature includes: the leaf index $i$, the WOTS+ signature, and the **$h$ sibling hashes** (authentication path) leading up to the root.
- **Pros:** Tiny public key (32–64 bytes), small signatures (~2.5 KB), fast verification, rock-solid hash-only assumptions! Approved by NIST (`SP 800-208`) for **firmware signing / code signing**.
- **Fatal hazard — STATE!** You **must never reuse leaf index $i$**! Cloning a VM snapshot, restoring a backup, or crashing before writing the incremented counter **instantly destroys the private key**!

### Stateless hash-based signatures: SPHINCS+ / **SLH-DSA (`FIPS 205`, Aug 2024)**
How does **SLH-DSA** (*Stateless Hash-Based Digital Signature Algorithm*) eliminate the deadly state counter forever?

1. **Hypertree of Merkle trees:** A giant virtual tree of height $h \approx 64$ (so $2^{64}$ leaves—impossible to store, generated on demand deterministically from a secret seed `SK.seed`!).
2. **Few-Time Signatures (`FORS` — Forest of Random Subsets):** Every message hashes to a **random leaf index** among $2^{64}$ leaves! Unlike WOTS+, each leaf holds a **FORS few-time signature** that stays safe even if two messages *accidentally* collide on the same leaf (negligible chance up to $2^{64}$ signatures!).
3. **Zero state needed!** Just hash the message + randomness to pick the leaf and recompute only the authentication path along that branch.

| SLH-DSA-128 variant | Security | Public key | Signature size | Speed |
|---|---|---|---|---|
| **`SLH-DSA-SHA2-128s`** (*small*) | 128-bit PQ | **32 B** | **7,856 B** | Slower signing |
| **`SLH-DSA-SHA2-128f`** (*fast*) | 128-bit PQ | **32 B** | **17,088 B** | Fast signing |

*(SLH-DSA is the ultimate **conservative backup**: even if lattices completely collapsed tomorrow, SLH-DSA stands as long as SHA-256 or SHAKE256 holds!)*

### Mini Merkle signature scheme in Python

```python
# For learning only: 4-leaf Merkle tree authenticating 4 one-time keys.
import hashlib

def H(x: bytes) -> bytes:
    return hashlib.sha256(x).digest()[:16]

# 4 toy OTS public keys (leaves)
leaves = [H(f"ots-pk-{i}".encode()) for i in range(4)]
# Build Merkle tree bottom-up
n01 = H(leaves[0] + leaves[1])
n23 = H(leaves[2] + leaves[3])
root = H(n01 + n23)

# Authentication path for leaf 2: sibling leaf 3, then sibling n01
auth_path = [(leaves[3], "R"), (n01, "L")]

def verify_merkle(leaf, path, expected_root):
    cur = leaf
    for sibling, side in path:
        cur = H(cur + sibling) if side == "R" else H(sibling + cur)
    return cur == expected_root

print("Merkle root (public key):", root.hex())
print("Leaf 2 verified against root:", verify_merkle(leaves[2], auth_path, root))
print("Tampered leaf rejected:      ", verify_merkle(H(b"fake"), auth_path, root))
```

```output
Merkle root (public key): ...
Leaf 2 verified against root: True
Tampered leaf rejected:       False
```

### Check yourself

<details class="answer">
<summary>What catastrophic mistake breaks stateful hash-based schemes like XMSS or LMS?</summary>

Reusing a leaf index—for example, by restoring a server backup, cloning a VM, or failing to persist the leaf counter across a crash—which causes a WOTS+ one-time key to sign two different messages and expose secret hash chain values.
</details>

<details class="answer">
<summary>How does SLH-DSA (SPHINCS+) achieve statelessness without storing $2^{64}$ keys?</summary>

Every leaf key is derived **deterministically** on the fly from a single short secret seed, and each message picks a leaf **pseudorandomly** inside a gigantic virtual hypertree topped by **FORS** few-time signatures—so collisions are negligible and zero mutable counter state is stored.
</details>
