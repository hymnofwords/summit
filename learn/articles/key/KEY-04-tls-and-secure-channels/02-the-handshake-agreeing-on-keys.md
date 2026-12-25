---
id: KEY-04.02
title: "The handshake: agreeing on keys"
level: L5
hard: false
prereqs: [KEY-04.01]
cues: ["ClientHello", "ServerHello", "key share", "cipher suite negotiation", "downgrade protection"]
---

**ClientHello:** versions, cipher suites, a random value, and key shares for likely groups. **ServerHello:** its choice and its own share. Both now compute a shared secret, and everything after ServerHello is encrypted.

If the guess of group is wrong the server asks again. **Downgrade protection:** the whole transcript is authenticated at the end, and a special mark in the server's random value flags an unwanted fallback. Fresh shares give **forward secrecy**. A common modern share is the hybrid X25519MLKEM768, which adds a post-quantum KEM.

#### Example: negotiate and detect tampering

```python
import hashlib
client = ['TLS1.3', 'TLS1.2']
server = ['TLS1.3', 'TLS1.2']

def negotiate(offered):
    return next(v for v in offered if v in server)

tampered = [v for v in client if v != 'TLS1.3']
chosen = negotiate(tampered)
mine = hashlib.sha256(repr((client, chosen)).encode()).hexdigest()
theirs = hashlib.sha256(repr((tampered, chosen)).encode()).hexdigest()
print(chosen, mine == theirs)
```

```output
TLS1.2 False
```

An attacker removed the best option. The two transcripts differ, so the final check fails.

> [!watch] Allowing every old option for compatibility
> That is what downgrade attacks use.

### Check yourself

<details class="answer">
<summary>From which point is the handshake encrypted?</summary>

After ServerHello.
</details>

<details class="answer">
<summary>What gives forward secrecy?</summary>

New Diffie–Hellman shares per connection.
</details>
