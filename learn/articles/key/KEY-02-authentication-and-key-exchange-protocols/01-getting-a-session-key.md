---
id: KEY-02.01
title: "Getting a session key"
level: L3
hard: false
prereqs: []
cues: ["session key", "key distribution center", "trusted third party protocol"]
---

Two ways to give Alice and Bob a fresh key.

- **Trusted centre:** each shares a long-term key with the centre. The centre creates a session key and sends it to each, encrypted under that person's key.
- **Public keys:** Alice creates the session key and sends it encrypted to Bob's public key, signed so he knows it is from her, or both run Diffie–Hellman with signatures.

A listener learns who talked and when, not the key.

#### Example

```python
import hashlib, secrets
def box(key, data):
    return bytes(a ^ b for a, b in zip(data, hashlib.shake_256(key).digest(len(data))))

ka, kb = b'alice long term', b'bob long term'
session = secrets.token_bytes(16)
to_alice, to_bob = box(ka, session), box(kb, session)
print(box(ka, to_alice) == box(kb, to_bob) == session)
print(to_alice == to_bob, box(b'eve', to_alice) == session)
```

```output
True
False False
```

The XOR box stands in for real authenticated encryption, which a real protocol must use.

> [!watch] A centre that can read everything
> That is the price of this design.

### Check yourself

<details class="answer">
<summary>Who can read the session key with a centre?</summary>

Alice, Bob and the centre.
</details>

<details class="answer">
<summary>What does a listener learn?</summary>

Who communicated, and when.
</details>
