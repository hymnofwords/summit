---
id: SYM-05.04
title: "ChaCha20-Poly1305"
level: L5
hard: false
prereqs: []
cues: ["ChaCha20", "Poly1305", "quarter round", "RFC 8439"]
---

**ChaCha20** keeps a 4 by 4 grid of 32-bit words: constants, key, counter and nonce. Twenty rounds of **quarter rounds** (add, XOR, rotate) mix it, and adding the starting grid gives 64 bytes of keystream. **Poly1305** evaluates a polynomial modulo $2^{130} - 5$ with a one-time key taken from the first keystream block. Only additions, XORs and rotations: fast and hard to leak without special hardware.

#### Example: both halves, checked against RFC 8439

```python
def rotl(v, n):
    return (v << n | v >> 32 - n) & 0xFFFFFFFF

def qr(s, a, b, c, d):
    for x, y, z, n in ((a, b, d, 16), (c, d, b, 12), (a, b, d, 8), (c, d, b, 7)):
        s[x] = (s[x] + s[y]) & 0xFFFFFFFF
        s[z] = rotl(s[z] ^ s[x], n)

def block(key, counter, nonce):
    words = lambda b: [int.from_bytes(b[i:i + 4], 'little') for i in range(0, len(b), 4)]
    start = words(b'expand 32-byte k') + words(key) + [counter] + words(nonce)
    s = start[:]
    for _ in range(10):
        for q in ((0,4,8,12), (1,5,9,13), (2,6,10,14), (3,7,11,15),
                  (0,5,10,15), (1,6,11,12), (2,7,8,13), (3,4,9,14)):
            qr(s, *q)
    return b''.join(((a + b) & 0xFFFFFFFF).to_bytes(4, 'little') for a, b in zip(s, start))

def poly(msg, key):
    r = int.from_bytes(key[:16], 'little') & 0x0ffffffc0ffffffc0ffffffc0fffffff
    acc = 0
    for i in range(0, len(msg), 16):
        acc = (acc + int.from_bytes(msg[i:i + 16] + b'\x01', 'little')) * r % (2**130 - 5)
    return ((acc + int.from_bytes(key[16:], 'little')) % 2**128).to_bytes(16, 'little')

key = bytes(range(0x80, 0xa0))
nonce = bytes.fromhex('070000004041424344454647')
ad = bytes.fromhex('50515253c0c1c2c3c4c5c6c7')
pt = (b"Ladies and Gentlemen of the class of '99: If I could offer you only one tip "
      b"for the future, sunscreen would be it.")
ks = b''.join(block(key, i + 1, nonce) for i in range(len(pt) // 64 + 1))
ct = bytes(a ^ b for a, b in zip(pt, ks))
pad = lambda b: b + bytes(-len(b) % 16)
data = pad(ad) + pad(ct) + len(ad).to_bytes(8, 'little') + len(ct).to_bytes(8, 'little')
print(ct[:8].hex())
print(poly(data, block(key, 0, nonce)[:32]).hex())
```

```output
d31a8d34648e60db
1ae10b594f09e26a7e902ecbd0600691
```

The tag matches the RFC: 1ae10b594f09e26a7e902ecbd0600691.

> [!watch] Reusing a Poly1305 key
> It is a one-time MAC; the nonce gives a new key each message.

### Check yourself

<details class="answer">
<summary>Which three operations does ChaCha use?</summary>

Add, rotate, XOR.
</details>

<details class="answer">
<summary>What is Poly1305's modulus?</summary>

2^130 - 5.
</details>
