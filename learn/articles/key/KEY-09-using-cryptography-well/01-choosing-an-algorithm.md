---
id: KEY-09.01
title: "Choosing an algorithm"
level: L3
hard: false
prereqs: []
cues: ["which algorithm should I use", "standard vs new", "symmetric or public key"]
---

Prefer what has had **long public review**, sits in a **current standard** and ships in **maintained libraries**. Speed rarely decides: modern choices are fast. Use **symmetric** methods when both sides can share a secret, **public-key** methods to set one up or to let anyone verify.

#### Example: twelve cases

```python
cases = {
    'website traffic': 'TLS 1.3', 'file for one person': 'their public key (age or HPKE)',
    'disk of a laptop': 'full-disk encryption', 'stored passwords': 'Argon2id',
    'software updates': 'Ed25519 signature', 'API request from a trusted server': 'HMAC',
    'check a download': 'SHA-256 from a trusted page', 'session tokens': 'random 128 bits or more',
    'database field': 'AEAD with a managed key', 'team chat': 'a Signal-based or MLS messenger',
    'keys from one secret': 'HKDF', 'login without passwords': 'passkeys'}
for need, choice in cases.items():
    print(f'{need:34} {choice}')
```

```output
website traffic                    TLS 1.3
file for one person                their public key (age or HPKE)
disk of a laptop                   full-disk encryption
stored passwords                   Argon2id
software updates                   Ed25519 signature
API request from a trusted server  HMAC
check a download                   SHA-256 from a trusted page
session tokens                     random 128 bits or more
database field                     AEAD with a managed key
team chat                          a Signal-based or MLS messenger
keys from one secret               HKDF
login without passwords            passkeys
```

> [!watch] Picking by key length alone
> The whole construction matters.

### Check yourself

<details class="answer">
<summary>Server and server with a shared secret: what proves a request?</summary>

A MAC.
</details>

<details class="answer">
<summary>What does public review give?</summary>

Confidence that many skilled people failed to break it.
</details>
