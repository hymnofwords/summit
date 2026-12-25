---
id: SYM-05.05
title: "Misuse resistance and key wrapping"
level: L5
hard: false
prereqs: [SYM-05.04]
cues: ["SIV", "GCM-SIV", "key wrapping", "XChaCha", "key commitment"]
---

**SIV** modes make the nonce (or starting value) from the whole message and key. A repeated nonce then only reveals whether two messages were **identical**. The price is two passes over the data.

**Key wrapping** encrypts a key with another key, often deterministically, since keys are already random. **XChaCha** uses a 192-bit nonce, long enough to pick at random. **Key commitment** is a newer concern: with GCM or ChaCha20-Poly1305 it is possible to craft one ciphertext that opens validly under two different keys.

#### Example: repeated nonce, two designs

```python
import hashlib, hmac
def ks(seed, n):
    return hashlib.shake_256(seed).digest(n)

def xor(a, b):
    return bytes(i ^ j for i, j in zip(a, b))

def plain(key, nonce, m):
    return xor(m, ks(key + nonce, len(m)))

def siv(key, nonce, m):
    v = hmac.new(key, nonce + m, hashlib.sha256).digest()[:16]
    return xor(m, ks(key + v, len(m)))

a, b = b'transfer 100', b'transfer 999'
print(xor(plain(b'k', b'n', a), plain(b'k', b'n', b)) == xor(a, b))
print(xor(siv(b'k', b'n', a), siv(b'k', b'n', b)) == xor(a, b))
```

```output
True
False
```

> [!watch] Treating misuse resistance as permission to reuse nonces
> Use unique ones anyway.

### Check yourself

<details class="answer">
<summary>What still leaks with SIV and a repeated nonce?</summary>

Whether two messages are equal.
</details>

<details class="answer">
<summary>Why is a 192-bit nonce useful?</summary>

Random choices will not collide in practice.
</details>
