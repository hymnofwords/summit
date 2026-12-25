---
id: PUB-05.02
title: "RSA signatures: v1.5 and PSS"
level: L5
hard: false
prereqs: [PUB-05.01]
cues: ["RSA signature forgery", "PKCS1 v1.5 signature", "PSS", "exponent 3 forgery"]
---

RSA signing is the private operation applied to a padded hash. **Version 1.5** pads as `00 01 FF FF ... FF 00 hash`. A lazy verifier that only checks the **start** can be fooled when $e = 3$: build a number whose cube begins correctly and leaves junk at the end (Bleichenbacher, 2006). **PSS** adds a random salt and has a security proof.

#### Example: forge against a lazy verifier

```python
import hashlib
n = (2**2203 - 1) * (2**2281 - 1)
k = (n.bit_length() + 7) // 8
def lazy_verify(msg, sig):
    block = pow(sig, 3, n).to_bytes(k, 'big')
    wanted = b'\x00\x01\xff\x00' + hashlib.sha256(msg).digest()
    return block.startswith(wanted)

def cube_root_up(x):
    lo, hi = 0, 1 << (x.bit_length() // 3 + 2)
    while lo < hi:
        mid = (lo + hi) // 2
        lo, hi = (mid + 1, hi) if mid**3 < x else (lo, mid)
    return lo

msg = b'update from vendor'
prefix = b'\x00\x01\xff\x00' + hashlib.sha256(msg).digest()
forged = cube_root_up(int.from_bytes(prefix + bytes(k - len(prefix)), 'big'))
print(lazy_verify(msg, forged))
```

```output
True
```

No private key was used. A correct verifier rebuilds the **whole** block and compares all of it.

> [!watch] Parsing padding instead of rebuilding it
> Loose parsing is the bug.

### Check yourself

<details class="answer">
<summary>What did the lazy verifier ignore?</summary>

Everything after the hash.
</details>

<details class="answer">
<summary>What does PSS add?</summary>

Randomised padding with a proof.
</details>
