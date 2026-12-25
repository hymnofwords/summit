---
id: PUB-04.03
title: "ECIES and HPKE"
level: L5
hard: false
prereqs: [PUB-04.02]
cues: ["ECIES", "HPKE", "RFC 9180", "ephemeral static Diffie Hellman"]
---

**ECIES:** make a temporary key pair, compute a Diffie–Hellman secret with the receiver's public key, run a KDF, encrypt with an AEAD, and send the temporary public key with the ciphertext.

**HPKE** (RFC 9180) standardises this with a KEM interface, careful context labels and optional sender authentication. It also fits post-quantum KEMs.

#### Example: the message layout

```python
import hashlib, hmac, secrets
p, g = 2**127 - 1, 3

def derive(shared, context):
    material = hashlib.sha512(shared.to_bytes(16, 'big') + context).digest()
    return material[:32], material[32:]

def seal(public, msg, info):
    r = secrets.randbelow(p - 2) + 1
    R = pow(g, r, p).to_bytes(16, 'big')
    ek, mk = derive(pow(public, r, p), R + info)
    ct = bytes(a ^ b for a, b in zip(msg, hashlib.shake_256(ek).digest(len(msg))))
    return R + ct + hmac.new(mk, R + ct, hashlib.sha256).digest()[:16]

def open_(x, blob, info):
    R, ct, tag = blob[:16], blob[16:-16], blob[-16:]
    ek, mk = derive(pow(int.from_bytes(R, 'big'), x, p), R + info)
    if not hmac.compare_digest(tag, hmac.new(mk, R + ct, hashlib.sha256).digest()[:16]):
        return None
    return bytes(a ^ b for a, b in zip(ct, hashlib.shake_256(ek).digest(len(ct))))

x = 123456789
blob = seal(pow(g, x, p), b'meet at six', b'v1')
print(len(blob), open_(x, blob, b'v1'), open_(x, blob, b'v2'))
```

```output
43 b'meet at six' None
```

Every byte is accounted for: 16 for the temporary key, 11 of ciphertext, 16 of tag. The context label stops reuse under another purpose. Toy group, not for real data.

> [!watch] Reusing the temporary key pair
> Each message needs its own.

### Check yourself

<details class="answer">
<summary>Why send the temporary public key?</summary>

The receiver needs it to compute the shared secret.
</details>

<details class="answer">
<summary>Does basic ECIES identify the sender?</summary>

No.
</details>
