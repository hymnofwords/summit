---
id: SYM-04.03
title: "Feedback and counter modes"
level: L4
hard: false
prereqs: [SYM-04.02]
cues: ["CTR mode", "OFB", "CFB", "counter mode", "random access", "nonce reuse"]
---

These turn a block cipher into a stream.

| mode | keystream from | note |
|---|---|---|
| **CFB** | encrypting the previous ciphertext | recovers after a lost unit |
| **OFB** | encrypting the previous keystream | errors do not spread; short cycles possible with small feedback |
| **CTR** | encrypting nonce plus counter | any position directly, parallel |

All allow chosen bit flips, and a repeated IV or nonce under one key repeats the keystream ([[CRY-03.02]]).

#### Example: read byte one million directly

```python
import hashlib
def keystream_block(key, nonce, i):
    return hashlib.sha256(key + nonce + i.to_bytes(8, 'big')).digest()[:16]

def crypt(data, offset=0):
    return bytes(b ^ keystream_block(b'k', b'n1', (offset + j) // 16)[(offset + j) % 16]
                 for j, b in enumerate(data))

plain = bytes(1_000_000) + b'needle'
secret = crypt(plain)
print(crypt(secret[1_000_000:], offset=1_000_000))
```

```output
b'needle'
```

Only the needed blocks were computed. SHA-256 stands in for the block cipher here.

> [!watch] A counter that restarts
> That repeats the keystream.

### Check yourself

<details class="answer">
<summary>Which mode can encrypt blocks in parallel?</summary>

CTR.
</details>

<details class="answer">
<summary>A nonce is used twice in CTR. What leaks?</summary>

The XOR of the two plaintexts.
</details>
