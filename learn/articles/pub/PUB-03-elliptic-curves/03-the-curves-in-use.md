---
id: PUB-03.03
title: "The curves in use"
level: L5
hard: false
prereqs: [PUB-03.02]
cues: ["X25519", "Curve25519", "P-256", "secp256k1", "twist security", "RFC 7748"]
---

**P-256** is a NIST curve whose constant comes from a hashed seed that was never explained, which some distrust. **Curve25519** (used as **X25519**) picks small, justified constants, is twist-secure and accepts any 32-byte string safely. **secp256k1** is used by Bitcoin.

X25519 sends only the x coordinate and **clamps** the secret: clears the low 3 bits and sets a high bit.

#### Example: X25519, checked against RFC 7748

```python
P = 2**255 - 19

def x25519(k, u):
    k = int.from_bytes(k, 'little') & ~7 & ~(128 << 248) | 64 << 248
    u = int.from_bytes(u, 'little') & (1 << 255) - 1
    x2, z2, x3, z3 = 1, 0, u, 1
    swap = 0
    for t in range(254, -1, -1):
        bit = k >> t & 1
        if swap ^ bit:
            x2, x3, z2, z3 = x3, x2, z3, z2
        swap = bit
        a, b = x2 + z2, x2 - z2
        c, d = x3 + z3, x3 - z3
        da, cb = d * a, c * b
        aa, bb = a * a, b * b
        x3, z3 = (da + cb) ** 2 % P, u * (da - cb) ** 2 % P
        e = aa - bb
        x2, z2 = aa * bb % P, e * (aa + 121665 * e) % P
    if swap:
        x2, z2 = x3, z3
    return (x2 * pow(z2, P - 2, P) % P).to_bytes(32, 'little')

k = bytes.fromhex('a546e36bf0527c9d3b16154b82465edd62144c0ac1fc5a18506a2244ba449ac4')
u = bytes.fromhex('e6db6867583030db3594c1a424b15f7c726624ec26b3353b10a903a6d0ab1c4c')
print(x25519(k, u).hex() == 'c3da55379de9c6908e94ea4df28d084f32eccf03491c71f754b4075577a28552')
```

```output
True
```

Python integers are not constant time; use a library in real code.

> [!watch] Choosing a curve nobody else uses
> Use the well-studied ones.

### Check yourself

<details class="answer">
<summary>What is clamping?</summary>

Fixing certain bits of the secret scalar.
</details>

<details class="answer">
<summary>Which curve does Bitcoin use?</summary>

secp256k1.
</details>
