---
id: PUB-04.04
title: "Encryption by name: identity-based systems"
level: L6
hard: false
prereqs: [PUB-04.03]
cues: ["identity based encryption", "pairing", "Boneh Franklin", "key escrow"]
---

In **identity-based encryption** your public key **is** your name, such as an e-mail address. No certificate lookup is needed. A central **key issuer** holds a master secret and derives each private key. Shamir proposed the idea in 1984; a practical scheme using curve **pairings** came in 2001 (Boneh and Franklin). Signing by identity was possible earlier.

The catch: the issuer can compute **every** private key, so it can read everything. Revoking a name usually means adding a date to it.

#### Example: model the issuer

```python
import hashlib, hmac
master = b'issuer master secret'
def private_key(identity):
    return hmac.new(master, identity.encode(), hashlib.sha256).hexdigest()[:16]

print(private_key('ann@example.com') != private_key('bob@example.com'))
print(private_key('ann@example.com/2026-12') != private_key('ann@example.com/2027-01'))
```

```output
True
True
```

This shows only the trust shape. Real schemes let strangers encrypt using public parameters and the name, which needs the pairing mathematics.

> [!watch] Ignoring who runs the issuer
> That party has all the keys.

### Check yourself

<details class="answer">
<summary>What is the public key?</summary>

The identity string plus the system's public parameters.
</details>

<details class="answer">
<summary>What is the main risk?</summary>

The issuer can decrypt everything.
</details>
