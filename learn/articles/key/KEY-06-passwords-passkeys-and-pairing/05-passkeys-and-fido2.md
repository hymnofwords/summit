---
id: KEY-06.05
title: "Passkeys and FIDO2"
level: L4
hard: false
prereqs: []
cues: ["passkey", "WebAuthn", "FIDO2", "security key", "origin binding"]
---

A **passkey** is a key pair made for one site. The site stores the public key. To log in it sends a random challenge; your device, after a touch, face or PIN, signs it **together with the site's address as the browser sees it**. A look-alike site gets a signature for the wrong address. Keys may stay on a hardware token or sync between your devices.

Plan recovery: register two devices.

#### Example: reject a look-alike

```python
import hashlib
p, q = 2**521 - 1, 2**607 - 1
n, d = p * q, pow(65537, -1, (p - 1) * (q - 1))
H = lambda b: int.from_bytes(hashlib.sha256(b).digest(), 'big')

def authenticator(origin, challenge):
    return pow(H(origin + b'|' + challenge), d, n)

def server_accepts(sig, challenge):
    return pow(sig, 65537, n) == H(b'bank.example|' + challenge)

c = b'nonce-8812'
print(server_accepts(authenticator(b'bank.example', c), c))
print(server_accepts(authenticator(b'bank-example.help', c), c))
```

```output
True
False
```

The person did not have to notice anything.

> [!watch] Leaving a password reset weaker than the passkey
> Attackers use the weakest route.

### Check yourself

<details class="answer">
<summary>What does the server store?</summary>

The public key.
</details>

<details class="answer">
<summary>Why does phishing fail?</summary>

The signature covers the real address the browser is on.
</details>
