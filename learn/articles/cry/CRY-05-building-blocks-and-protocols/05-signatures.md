---
id: CRY-05.05
title: "Signatures, stamps and saying \"not me\""
level: L2
hard: false
prereqs: [CRY-05.04]
cues: ["digital signature", "non repudiation", "timestamp", "double spending a signed cheque", "sign a hash"]
---

A good signature is authentic, cannot be forged, cannot be moved to another document, cannot be altered and cannot be denied. Ink manages these only roughly.

With a **shared key** you need a trusted arbiter who knows everyone's keys and vouches for each message. With **public keys** the signer uses the private key and anyone checks with the public key. In practice you sign the **hash** of the document, which is short and fast. Several people can each sign the same hash.

#### Example: the cheque paid twice

A signed message can be copied, signature and all. A bank that only checks the signature pays again.

```python
import hashlib
paid = set()
def cash(cheque, signature_ok=True):
    mark = hashlib.sha256(cheque).hexdigest()
    if not signature_ok or mark in paid:
        return 'refused'
    paid.add(mark)
    return 'paid'

c = b'pay Bob 10 pounds, number 0001, 2026-12-24'
print(cash(c), cash(c))
```

```output
paid refused
```

The serial number and date make each cheque unique, and the bank remembers it. A **timestamp** from a trusted service also shows when something was signed.

**Non-repudiation has limits.** A signer may claim the private key was stolen and backdate the loss. Timestamps and quick revocation help. Law decides the rest.

> [!watch] A valid signature means a fresh request
> It may be a replay. Check serial and time.

### Check yourself

<details class="answer">
<summary>Why sign a hash?</summary>

It is short and fast to sign, and any change to the document changes it.
</details>

<details class="answer">
<summary>Why can a shared key alone not give signatures?</summary>

Both sides can create the same seal.
</details>
