---
id: HSH-02.01
title: "Merkle–Damgård and SHA-2"
level: L4
hard: true
prereqs: []
cues: ["SHA-256 algorithm", "compression function", "Davies-Meyer", "padding with length"]
---

Pad the message with a 1 bit, zeros and its length, cut into 512-bit blocks, and feed them one at a time to a **compression function** that updates a 256-bit state. The final state is the digest. If the compression function resists collisions, so does the whole.

The compression function is **Davies–Meyer**: encrypt the state using the message block as the key, then add the old state back, so it cannot be run backwards.

#### Example: SHA-256, checked against the library

```python
import hashlib
def primes(n):
    out, k = [], 2
    while len(out) < n:
        if all(k % p for p in out):
            out.append(k)
        k += 1
    return out

def root_bits(p, r):
    lo, hi = 0, 1 << 40
    while lo < hi - 1:
        mid = (lo + hi) // 2
        lo, hi = (mid, hi) if mid ** r <= p << 32 * r else (lo, mid)
    return lo & 0xFFFFFFFF

K = [root_bits(p, 3) for p in primes(64)]
H0 = [root_bits(p, 2) for p in primes(8)]

def rot(x, n):
    return (x >> n | x << 32 - n) & 0xFFFFFFFF

def sha256(msg):
    m = msg + b'\x80' + bytes((55 - len(msg)) % 64) + (8 * len(msg)).to_bytes(8, 'big')
    h = H0[:]
    for o in range(0, len(m), 64):
        w = [int.from_bytes(m[o + i:o + i + 4], 'big') for i in range(0, 64, 4)]
        for i in range(16, 64):
            s0 = rot(w[i - 15], 7) ^ rot(w[i - 15], 18) ^ w[i - 15] >> 3
            s1 = rot(w[i - 2], 17) ^ rot(w[i - 2], 19) ^ w[i - 2] >> 10
            w.append((w[i - 16] + s0 + w[i - 7] + s1) & 0xFFFFFFFF)
        a, b, c, d, e, f, g, x = h
        for i in range(64):
            t1 = x + (rot(e, 6) ^ rot(e, 11) ^ rot(e, 25)) + (e & f ^ ~e & g) + K[i] + w[i]
            t2 = (rot(a, 2) ^ rot(a, 13) ^ rot(a, 22)) + (a & b ^ a & c ^ b & c)
            a, b, c, d, e, f, g, x = (t1 + t2) & 0xFFFFFFFF, a, b, c, (d + t1) & 0xFFFFFFFF, e, f, g
        h = [(p + q) & 0xFFFFFFFF for p, q in zip(h, (a, b, c, d, e, f, g, x))]
    return b''.join(v.to_bytes(4, 'big') for v in h)

print(all(sha256(bytes(n)) == hashlib.sha256(bytes(n)).digest() for n in (0, 3, 55, 56, 64, 200)))
```

```output
True
```

The constants come from roots of small primes, so nobody can hide a trick in them.

> [!watch] Assuming the digest hides the state
> The digest **is** the state, which allows length extension ([[HSH-03]]).

### Check yourself

<details class="answer">
<summary>Why include the length in padding?</summary>

It stops messages of different lengths from padding to the same blocks.
</details>

<details class="answer">
<summary>Block size of SHA-256?</summary>

512 bits.
</details>
