---
id: KEY-05.04
title: "Starting a chat with someone offline: X3DH"
level: L6
hard: false
prereqs: [KEY-05.03]
cues: ["X3DH", "prekey bundle", "signed prekey", "one time prekey", "PQXDH"]
---

Bob uploads in advance: an **identity key**, a **signed prekey** (changed now and then) and a stack of **one-time prekeys**. Alice fetches a bundle and does up to four Diffie–Hellman operations: her identity with his signed prekey, her temporary key with his identity, her temporary with his signed prekey, and her temporary with a one-time prekey. All results go into a KDF.

The first two authenticate both people; the third and fourth give forward secrecy. Signal now adds a post-quantum KEM (**PQXDH**).

#### Example: the set-up with a toy group

```python
import hashlib
p, g = 2**127 - 1, 3
pub = lambda x: pow(g, x, p)
def kdf(parts):
    return hashlib.sha256(b''.join(v.to_bytes(16, 'big') for v in parts)).hexdigest()[:16]

IKa, EKa = 1001, 2002
IKb, SPKb, OPKb = 3003, 4004, 5005
alice = kdf([pow(pub(SPKb), IKa, p), pow(pub(IKb), EKa, p), pow(pub(SPKb), EKa, p), pow(pub(OPKb), EKa, p)])
bob = kdf([pow(pub(IKa), SPKb, p), pow(pub(EKa), IKb, p), pow(pub(EKa), SPKb, p), pow(pub(EKa), OPKb, p)])
print(alice == bob)
```

```output
True
```

Bob was offline while Alice computed this. The real protocol uses X25519 and checks the signature on the signed prekey.

> [!watch] Skipping the prekey signature
> The server could insert its own prekey.

### Check yourself

<details class="answer">
<summary>Why prekeys?</summary>

So a chat can start while Bob is offline.
</details>

<details class="answer">
<summary>What does a one-time prekey add?</summary>

Extra forward secrecy and replay protection for the first message.
</details>
