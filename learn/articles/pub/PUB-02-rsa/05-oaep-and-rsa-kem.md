---
id: PUB-02.05
title: "OAEP and RSA-KEM"
level: L5
hard: false
prereqs: []
cues: ["OAEP", "RSA KEM", "mask generation", "randomised encryption"]
---

**OAEP** mixes the message with a random seed through two hash-based masks before the RSA step. Equal messages look different, and a changed ciphertext fails to unpad. **RSA-KEM** is simpler: pick a random number below $n$, encrypt it, derive a symmetric key from it with a KDF, and encrypt the data with that key.

#### Example: the OAEP mixing

```python
import hashlib, secrets
def mgf(seed, n):
    out = b''.join(hashlib.sha256(seed + i.to_bytes(4, 'big')).digest() for i in range(n // 32 + 1))
    return out[:n]

def xor(a, b):
    return bytes(i ^ j for i, j in zip(a, b))

def pad(msg, k=128):
    data = hashlib.sha256(b'').digest() + bytes(k - len(msg) - 66) + b'\x01' + msg
    seed = secrets.token_bytes(32)
    masked = xor(data, mgf(seed, len(data)))
    return b'\x00' + xor(seed, mgf(masked, 32)) + masked

def unpad(block):
    masked = block[33:]
    seed = xor(block[1:33], mgf(masked, 32))
    data = xor(masked, mgf(seed, len(masked)))
    if block[0] or data[:32] != hashlib.sha256(b'').digest():
        return None
    return data[32:].lstrip(b'\x00')[1:]

a, b = pad(b'yes'), pad(b'yes')
print(a != b, unpad(a), unpad(b))
print(unpad(a[:-1] + bytes([a[-1] ^ 1])))
```

```output
True b'yes' b'yes'
None
```

Study code: real implementations check everything in constant time.

> [!watch] Implementing padding yourself
> Use the library's OAEP.

### Check yourself

<details class="answer">
<summary>Why do equal messages encrypt differently?</summary>

A fresh random seed each time.
</details>

<details class="answer">
<summary>What does RSA-KEM encrypt with RSA?</summary>

A random value, not the message.
</details>
