---
id: KEY-08.01
title: "Kerberos: tickets instead of passwords"
level: L4
hard: false
prereqs: []
cues: ["how Kerberos works", "TGT", "authenticator", "session key", "KDC"]
---

Two roles at the centre. The **authentication server** gives a **ticket-granting ticket** (TGT), sealed with a key only the centre knows, plus a session key sealed for you with your password-derived key. The **ticket-granting server** accepts the TGT and gives a **service ticket**, sealed with that service's key.

With each ticket you send an **authenticator**: your name and the time, sealed under the session key. A thief with only the ticket cannot make one.

#### Example: a three-part toy

```python
import hashlib, json, secrets
def seal(key, obj):
    data = json.dumps(obj).encode()
    pad = hashlib.shake_256(key).digest(len(data))
    return bytes(a ^ b for a, b in zip(data, pad))

def unseal(key, blob):
    pad = hashlib.shake_256(key).digest(len(blob))
    return json.loads(bytes(a ^ b for a, b in zip(blob, pad)))

kdc, files, ann = b'kdc-master', b'file-server', b'ann-password-key'
s1 = secrets.token_hex(8)
tgt = seal(kdc, {'user': 'ann', 'key': s1, 'until': 900})
s2 = secrets.token_hex(8)
ticket = seal(files, {'user': unseal(kdc, tgt)['user'], 'key': s2, 'until': 600})
authenticator = seal(s2.encode(), {'user': 'ann', 'time': 100})

t = unseal(files, ticket)
a = unseal(t['key'].encode(), authenticator)
print(a['user'] == t['user'] and a['time'] < t['until'])
```

```output
True
```

The file server never saw Ann's password or spoke to the centre. The XOR seal is a stand-in and gives no integrity.

> [!watch] Treating a ticket as harmless
> With its session key it is as good as a login until it expires.

### Check yourself

<details class="answer">
<summary>Who can open a service ticket?</summary>

The service and the centre.
</details>

<details class="answer">
<summary>What does the authenticator add?</summary>

Proof of holding the session key now.
</details>
