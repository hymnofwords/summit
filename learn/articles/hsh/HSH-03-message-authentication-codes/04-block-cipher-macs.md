---
id: HSH-03.04
title: "Block-cipher MACs and the older family"
level: L5
hard: false
prereqs: [HSH-03.03]
cues: ["CBC-MAC", "CMAC", "variable length forgery", "Jueneman", "RIPE-MAC"]
---

**CBC-MAC** runs CBC with a zero IV and keeps the last block. It is secure only for messages of **one fixed length**.

#### Example: forge a longer message

```python
def E(x):
    return (x * 1103515245 + 99991) % 2**32

def cbc_mac(blocks):
    s = 0
    for b in blocks:
        s = E(s ^ b)
    return s

m = [111, 222]
t = cbc_mac(m)
forged = m + [m[0] ^ t, m[1]]
print(cbc_mac(forged) == t, forged != m)
```

```output
True True
```

The tag of the short message is valid for the longer one. **CMAC** repairs this by XORing a key-derived value into the last block.

Older designs you may meet: the **Message Authenticator Algorithm** (MAA), a 32-bit banking MAC; **bidirectional MAC** (CBC forwards and backwards); **Jueneman's** methods; **RIPE-MAC**; **IBC-Hash**; and MACs built from stream ciphers. Several have weaknesses and none is the choice today.

> [!watch] CBC-MAC with variable lengths
> Use CMAC or HMAC.

> [!watch] One key for encryption and CBC-MAC
> It opens further forgeries. Use separate keys.

### Check yourself

<details class="answer">
<summary>When is plain CBC-MAC safe?</summary>

When every message has the same fixed length.
</details>

<details class="answer">
<summary>What fixes it?</summary>

CMAC's special last block.
</details>
