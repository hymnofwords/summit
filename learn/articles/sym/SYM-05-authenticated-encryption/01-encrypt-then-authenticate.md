---
id: SYM-05.01
title: "Encrypt, then authenticate"
level: L4
hard: false
prereqs: []
cues: ["encrypt then MAC", "MAC then encrypt", "AES-CBC-HMAC", "generic composition"]
---

Secrecy alone invites tampering ([[SYM-04]]). There are three ways to add a MAC.

| order | what is tagged | verdict |
|---|---|---|
| **encrypt-then-MAC** | the ciphertext | safe by default: check before decrypting |
| MAC-then-encrypt | the plaintext, then all encrypted | must decrypt first, padding oracles appear |
| encrypt-and-MAC | the plaintext, tag sent openly | the tag can reveal equal messages |

Use two separate keys, and tag the IV too.

#### Example: the open tag leaks

```python
import hmac, hashlib
def tag(m):
    return hmac.new(b'mac-key', m, hashlib.sha256).hexdigest()[:16]

sent = [tag(b'attack'), tag(b'wait'), tag(b'attack')]
print(sent[0] == sent[2], sent[0] == sent[1])
```

```output
True False
```

A watcher learns that messages one and three are equal without decrypting anything.

> [!watch] Leaving the IV out of the MAC
> Then the first block can be altered freely.

### Check yourself

<details class="answer">
<summary>Which order rejects forgeries before decrypting?</summary>

Encrypt-then-MAC.
</details>

<details class="answer">
<summary>Why two keys?</summary>

So one use cannot weaken the other.
</details>
