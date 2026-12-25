---
id: PUB-05.04
title: "DSA and ECDSA"
level: L6
hard: true
prereqs: [PUB-05.03]
cues: ["DSA", "ECDSA", "nonce reuse attack", "repeated k", "PlayStation signature"]
---

NIST proposed **DSA** in 1991 amid argument: patents, the small initial key size, the choice over RSA and suspicion of the NSA's part. **ECDSA** is the curve version.

Signing: pick a secret number $k$, compute $r$ from $kG$, then $s = k^{-1}(z + rd) \bmod n$, where $z$ is the message hash and $d$ the private key.

If two signatures use the same $k$: $k = (z_1 - z_2)/(s_1 - s_2)$, then $d = (sk - z)/r$. This exposed the signing key of a games console. Even a few leaked bits of $k$, over many signatures, are enough. DSA is no longer allowed for new signatures (FIPS 186-5, 2023).

#### Example: recover the key

```python
import hashlib
p = 2**256 - 2**32 - 977
n = 0xFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEBAAEDCE6AF48A03BBFD25E8CD0364141
G = (0x79BE667EF9DCBBAC55A06295CE870B07029BFCDB2DCE28D959F2815B16F81798,
     0x483ADA7726A3C4655DA4FBFC0E1108A8FD17B448A68554199C47D08FFB10D4B8)
def add(P, Q):
    if P is None or Q is None:
        return P or Q
    if P[0] == Q[0] and (P[1] + Q[1]) % p == 0:
        return None
    m = 3 * P[0]**2 * pow(2 * P[1], -1, p) if P == Q else (Q[1] - P[1]) * pow(Q[0] - P[0], -1, p)
    x = (m * m - P[0] - Q[0]) % p
    return x, (m * (P[0] - x) - P[1]) % p

def mul(k, P):
    R = None
    while k:
        if k & 1:
            R = add(R, P)
        P, k = add(P, P), k >> 1
    return R

H = lambda m: int.from_bytes(hashlib.sha256(m).digest(), 'big')
d, k = 0xC0FFEE1234567890, 987654321987654321
def sign(m):
    r = mul(k, G)[0] % n
    return r, pow(k, -1, n) * (H(m) + r * d) % n

(r1, s1), (r2, s2) = sign(b'one'), sign(b'two')
found_k = (H(b'one') - H(b'two')) * pow(s1 - s2, -1, n) % n
found_d = (s1 * found_k - H(b'one')) * pow(r1, -1, n) % n
print(r1 == r2, found_d == d)
```

```output
True True
```

The giveaway is visible: the two signatures have the same $r$.

> [!watch] Weak randomness at signing time
> Use deterministic nonces (RFC 6979) or Ed25519.

### Check yourself

<details class="answer">
<summary>How do you spot a repeated nonce?</summary>

Two signatures with the same r.
</details>

<details class="answer">
<summary>Is DSA approved for new signatures?</summary>

No.
</details>
