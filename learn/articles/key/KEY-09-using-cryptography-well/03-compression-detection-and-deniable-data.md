---
id: KEY-09.03
title: "Compression, detection and deniable data"
level: L4
hard: false
prereqs: [KEY-09.02]
cues: ["compress then encrypt", "detect encrypted data", "deniable encryption", "chaffing"]
---

Encrypted data cannot be compressed, so compress **first**, unless an attacker can mix their text with secrets ([[KEY-04.05]]). Encrypted data looks random, so its **presence** is easy to spot and compressed files look similar. It is possible to build one ciphertext that opens differently under two keys, so that a forced disclosure reveals something harmless. Its practical protection is limited.

#### Example: order matters, and two readings

```python
import zlib, os
text = b'the same words ' * 200
random_like = os.urandom(len(text))
print(len(text), len(zlib.compress(text)) < 100, len(zlib.compress(random_like)) > 2900)

def xor(a, b):
    return bytes(x ^ y for x, y in zip(a, b))
real, decoy = b'meet at the bridge', b'buy two loaves now'
cipher = xor(real, os.urandom(len(real)))
real_key, decoy_key = xor(cipher, real), xor(cipher, decoy)
print(xor(cipher, real_key).decode(), '|', xor(cipher, decoy_key).decode())
```

```output
3000 True True
meet at the bridge | buy two loaves now
```

A one-time pad can be "opened" to anything of the same length.

> [!watch] Relying on deniability under real pressure
> The adversary may not believe you.

### Check yourself

<details class="answer">
<summary>Compress before or after encrypting?</summary>

Before, if it is safe to compress at all.
</details>

<details class="answer">
<summary>Does encrypted data look ordinary?</summary>

No, it looks random.
</details>
