---
id: PUB-04.02
title: "KEM and hybrid encryption"
level: L5
hard: false
prereqs: [PUB-04.01]
cues: ["key encapsulation mechanism", "hybrid encryption", "multiple recipients"]
---

A **KEM** has: encapsulate(public key) giving a fresh key and a capsule, and decapsulate(private key, capsule) giving the same key. Then an AEAD encrypts the data.

For several readers, encrypt the data **once** with a random content key and wrap that key separately for each reader.

#### Example: one file, three readers

```python
import hashlib, secrets
p, g = 2**127 - 1, 3

def keypair():
    x = secrets.randbelow(p - 2) + 1
    return x, pow(g, x, p)

def kdf(n):
    return hashlib.sha256(n.to_bytes(16, 'big')).digest()

def xor(data, key):
    return bytes(a ^ b for a, b in zip(data, hashlib.shake_256(key).digest(len(data))))

readers = [keypair() for _ in range(3)]
content = secrets.token_bytes(32)
body = xor(b'the whole report', content)
boxes = []
for _, public in readers:
    r, R = keypair()
    boxes.append((R, xor(content, kdf(pow(public, r, p)))))

for (x, _), (R, wrapped) in zip(readers, boxes):
    print(xor(body, xor(wrapped, kdf(pow(R, x, p)))))
```

```output
b'the whole report'
b'the whole report'
b'the whole report'
```

The group and the XOR cipher are toys, and there is no seal. A real design uses a standard KEM and an AEAD.

> [!watch] Encrypting the whole body once per reader
> Waste, and copies can differ.

### Check yourself

<details class="answer">
<summary>What is in the capsule?</summary>

What the private key holder needs to recover the key.
</details>

<details class="answer">
<summary>How many body encryptions for 50 readers?</summary>

One.
</details>
