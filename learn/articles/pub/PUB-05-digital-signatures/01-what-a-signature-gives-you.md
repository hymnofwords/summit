---
id: PUB-05.01
title: "What a signature gives you"
level: L3
hard: false
prereqs: []
cues: ["what is a digital signature", "sign and verify", "signed key exchange", "certificate chain"]
---

Generate a key pair. **Sign** with the private key, **verify** with the public one. Success means: the holder of the private key signed exactly these bytes.

It is used for software updates, for signing the public values in a key exchange, and in **certificates**, where one key vouches for another in a chain up to keys your system already trusts. A MAC cannot do this, since the checker could forge it.

#### Example: change one bit

```python
import hashlib
p, q = 2**521 - 1, 2**607 - 1
n, d = p * q, pow(65537, -1, (p - 1) * (q - 1))
digest = lambda data: int.from_bytes(hashlib.sha256(data).digest(), 'big')

contract = b'pay 100 to Ann'
sig = pow(digest(contract), d, n)
print(pow(sig, 65537, n) == digest(contract))
print(pow(sig, 65537, n) == digest(b'pay 900 to Ann'))
```

```output
True
False
```

This bare form has no padding and uses a guessable modulus: it shows the interface only.

> [!watch] Reading "signature valid" as "trustworthy"
> First ask whose key it is.

### Check yourself

<details class="answer">
<summary>Who can verify?</summary>

Anyone with the public key.
</details>

<details class="answer">
<summary>Does signing hide the message?</summary>

No.
</details>
