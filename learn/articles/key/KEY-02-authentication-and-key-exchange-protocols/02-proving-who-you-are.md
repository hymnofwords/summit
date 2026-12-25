---
id: KEY-02.02
title: "Proving who you are to a machine"
level: L3
hard: false
prereqs: [KEY-02.01]
cues: ["challenge response authentication", "SKID", "signing oracle", "authentication with one way function"]
---

Sending a password proves knowledge and gives it away. **Challenge and response:** the machine sends a fresh random number and you return a value that only the key holder can compute, a MAC or a signature. **SKID** is an early MAC-based version with nonces and names.

**The trap:** if you sign any number you are sent, an attacker sends you the hash of a document and collects a valid signature on it.

#### Example: trick a careless signer

```python
import hashlib
p, q = 2**521 - 1, 2**607 - 1
n, d = p * q, pow(65537, -1, (p - 1) * (q - 1))
def login_sign(challenge):
    return pow(challenge, d, n)

def document_valid(doc, sig):
    return pow(sig, 65537, n) == int.from_bytes(hashlib.sha256(doc).digest(), 'big')

evil = b'I give Mallory my savings'
fake_challenge = int.from_bytes(hashlib.sha256(evil).digest(), 'big')
print(document_valid(evil, login_sign(fake_challenge)))
```

```output
True
```

Repair: sign a structure that names its purpose, the server and both nonces, and use a different key for logins.

> [!watch] Signing bare numbers
> Label what you sign.

### Check yourself

<details class="answer">
<summary>Why must the challenge be fresh?</summary>

Otherwise an old answer can be replayed.
</details>

<details class="answer">
<summary>Why include the server's name?</summary>

So the answer cannot be relayed to another server.
</details>
