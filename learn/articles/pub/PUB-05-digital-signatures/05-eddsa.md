---
id: PUB-05.05
title: "EdDSA"
level: L5
hard: false
prereqs: []
cues: ["Ed25519", "RFC 8032", "deterministic signature", "twisted Edwards curve"]
---

**Ed25519** is Schnorr on a twisted Edwards curve. The secret seed is hashed into two parts: the signing scalar and a secret used to **derive** each nonce from the message. No randomness is needed at signing, so the repeated-nonce disaster is avoided. Its addition formulas work for all inputs. Libraries still differ slightly in which edge-case signatures they accept.

#### Example: checked against RFC 8032 test 1

```python
import hashlib
p = 2**255 - 19
L = 2**252 + 27742317777372353535851937790883648493
d = -121665 * pow(121666, -1, p) % p
I = pow(2, (p - 1) // 4, p)

def recover_x(y, sign):
    x2 = (y * y - 1) * pow(d * y * y + 1, -1, p)
    x = pow(x2, (p + 3) // 8, p)
    if (x * x - x2) % p:
        x = x * I % p
    return p - x if x & 1 != sign else x

gy = 4 * pow(5, -1, p) % p
G = (recover_x(gy, 0), gy)

def add(P, Q):
    t = d * P[0] * Q[0] * P[1] * Q[1]
    return ((P[0] * Q[1] + Q[0] * P[1]) * pow(1 + t, -1, p) % p,
            (P[1] * Q[1] + P[0] * Q[0]) * pow(1 - t, -1, p) % p)

def mul(k, P):
    R = (0, 1)
    while k:
        if k & 1:
            R = add(R, P)
        P, k = add(P, P), k >> 1
    return R

def encode(P):
    return (P[1] | (P[0] & 1) << 255).to_bytes(32, 'little')

def sign(seed, msg):
    h = hashlib.sha512(seed).digest()
    a = int.from_bytes(h[:32], 'little') & (1 << 254) - 8 | 1 << 254
    A = encode(mul(a, G))
    r = int.from_bytes(hashlib.sha512(h[32:] + msg).digest(), 'little') % L
    R = encode(mul(r, G))
    k = int.from_bytes(hashlib.sha512(R + A + msg).digest(), 'little')
    return A, R + ((r + k * a) % L).to_bytes(32, 'little')

A, sig = sign(bytes.fromhex('9d61b19deffd5a60ba844af492ec2cc44449c5697b326919703bac031cae7f60'), b'')
print(A.hex() == 'd75a980182b10ab7d54bfed3c964073a0ee172f3daa62325af021a68f707511a')
print(sig.hex()[:32])
```

```output
True
e5564300c360ac729086e2cc806e828a
```

The signature begins e5564300c360ac72, as published.

> [!watch] Signing code that takes a public key from outside
> A wrong one can leak the secret. Derive it from the seed.

### Check yourself

<details class="answer">
<summary>Where does the nonce come from?</summary>

A hash of a secret part of the key and the message.
</details>

<details class="answer">
<summary>Is signing the same message twice identical?</summary>

Yes.
</details>
