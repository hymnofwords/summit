---
id: KEY-03.04
title: "The PKCS family and directory protocols"
level: L4
hard: false
prereqs: [KEY-03.03]
cues: ["PKCS", "PKCS 12", "PKCS 8", "CSR", "X.509 authentication exchanges"]
---

The **PKCS** standards came from RSA's company. Still alive: **#1** RSA, **#5** password-based encryption, **#7** signed data (now CMS), **#8** private keys, **#10** certificate requests, **#11** hardware tokens, **#12** bundles of key and certificate. **#3** (Diffie–Hellman) and several others are historic.

X.509 also described logins with **one, two or three** messages. One message needs a timestamp; adding a reply proves the other side; three messages let nonces replace synchronised clocks.

#### Example: identify files by their first bytes

```python
def kind(data):
    if data.startswith(b'-----BEGIN '):
        return data.split(b'-----')[1].decode()[6:]
    if data[:2] == b'\x30\x82':
        return 'DER structure (certificate, key or bundle)'
    if data.startswith(b'ssh-'):
        return 'SSH public key'
    return 'unknown'

for d in (b'-----BEGIN CERTIFICATE-----', b'-----BEGIN ENCRYPTED PRIVATE KEY-----',
          b'\x30\x82\x05\x00', b'ssh-ed25519 AAAA', b'PK\x03\x04'):
    print(kind(d))
```

```output
CERTIFICATE
ENCRYPTED PRIVATE KEY
DER structure (certificate, key or bundle)
SSH public key
unknown
```

> [!watch] Sharing a .p12 or .pfx file
> It usually contains the private key.

### Check yourself

<details class="answer">
<summary>Which standard is a certificate request?</summary>

PKCS #10.
</details>

<details class="answer">
<summary>Why add a third login message?</summary>

To avoid relying on synchronised clocks.
</details>
