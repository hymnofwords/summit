---
id: KEY-04.03
title: "The handshake: proving identity"
level: L5
hard: false
prereqs: [KEY-04.02]
cues: ["CertificateVerify", "Finished message", "client certificate", "session resumption", "pre-shared key"]
---

The server sends its **certificate**, then **CertificateVerify**: a signature over a hash of the whole conversation so far. That ties its identity to these exact key shares. Then **Finished**, a MAC over the transcript, confirms both saw the same messages. A server may ask the client for a certificate too.

**Resumption:** after a connection the server gives a ticket. Next time the two use a **pre-shared key** from it and skip the certificate.

#### Example: why the signature covers the transcript

```python
import hashlib
p, q = 2**521 - 1, 2**607 - 1
n, d = p * q, pow(65537, -1, (p - 1) * (q - 1))
H = lambda x: int.from_bytes(hashlib.sha256(x).digest(), 'big')
sign = lambda x: pow(H(x), d, n)
valid = lambda x, s: pow(s, 65537, n) == H(x)

real = b'client share A | server share B'
seen_by_client = b'client share A | server share MALLORY'
sig = sign(real)
print(valid(real, sig), valid(seen_by_client, sig))
```

```output
True False
```

Mallory can swap a share but cannot produce the server's signature over the swapped version. Remove this step and the middle attack of [[PUB-01.02]] returns.

> [!watch] Signing only the server's own share
> An old signature could be replayed.

### Check yourself

<details class="answer">
<summary>What does Finished confirm?</summary>

Both sides saw the same handshake and hold the keys.
</details>

<details class="answer">
<summary>What does a resumption ticket save?</summary>

The certificate exchange.
</details>
