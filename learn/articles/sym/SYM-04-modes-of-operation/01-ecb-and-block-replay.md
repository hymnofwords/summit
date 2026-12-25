---
id: SYM-04.01
title: "ECB, the penguin and block replay"
level: L3
hard: false
prereqs: []
cues: ["ECB mode", "why ECB is bad", "ECB penguin", "block replay", "padding", "ciphertext stealing"]
---

**ECB** encrypts every block on its own. Equal plaintext blocks give equal ciphertext blocks, so patterns show. The famous picture of a penguin encrypted with ECB is still recognisably a penguin.

Blocks can also be **moved, repeated or removed**, and each still decrypts correctly.

Messages rarely fit exactly, so a mode needs **padding** (commonly: add $n$ bytes each of value $n$) or **ciphertext stealing**, which borrows bytes from the previous block to avoid growth.

#### Example: rearrange a bank message

```python
import hashlib
book = {}
def enc(block):
    c = hashlib.sha256(b'key' + block).digest()[:8]
    book[c] = block
    return c

msg = [b'FROM:EVE', b'TO:BOB  ', b'AMT:0001', b'FROM:BOB', b'TO:EVE  ']
ct = [enc(b) for b in msg]
forged = [ct[3], ct[4], ct[2]]
print(b'|'.join(book[c] for c in forged))
```

```output
b'FROM:BOB|TO:EVE  |AMT:0001'
```

Without the key, old blocks were stitched into a new valid message. The "cipher" here is a stand-in table, only to show the mode.

> [!watch] ECB for anything with structure
> Records, images and tables all repeat.

### Check yourself

<details class="answer">
<summary>Two ciphertext blocks are identical in ECB. What do you learn?</summary>

The plaintext blocks are identical.
</details>

<details class="answer">
<summary>Pad a 13-byte message to 16. Which bytes are added?</summary>

Three bytes of value 3.
</details>
