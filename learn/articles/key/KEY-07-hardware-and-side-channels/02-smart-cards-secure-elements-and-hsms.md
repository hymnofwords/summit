---
id: KEY-07.02
title: "Smart cards, secure elements and HSMs"
level: L4
hard: false
prereqs: [KEY-07.01]
cues: ["smart card", "secure element", "HSM", "FIPS 140", "electronic wallet"]
---

A **smart card** or phone **secure element** holds keys and performs operations; the key does not leave. A payment card answers the terminal's challenge with a cryptogram the bank checks. Early electronic wallets (such as UEPS) kept balances on the card. A **hardware security module** does the same for servers: banks hold PIN and card keys in them. They are certified to levels (FIPS 140) by how strongly they resist tampering.

Hardware narrows what an attacker can do. It does not stop a compromised program **asking** the module to sign.

#### Example: a card that never gives up its key

```python
import hmac, hashlib
class Card:
    def __init__(self, key):
        self._key, self.counter = key, 0
    def pay(self, amount):
        self.counter += 1
        data = b'%d|%d' % (amount, self.counter)
        return data, hmac.new(self._key, data, hashlib.sha256).hexdigest()[:12]

card = Card(b'issuer key')
first, second = card.pay(5), card.pay(5)
print(first != second, first[0], second[0])
```

```output
True b'5|1' b'5|2'
```

The counter makes each payment unique, so a recorded one is rejected. (Python hides nothing; the chip does.)

> [!watch] "The key is in an HSM, so we are safe"
> Control who may ask it to act, and log it.

### Check yourself

<details class="answer">
<summary>What leaves a secure element?</summary>

Results of operations, not the key.
</details>

<details class="answer">
<summary>Why a transaction counter?</summary>

To stop replays.
</details>
