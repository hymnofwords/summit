---
id: KEY-01.03
title: "Changing, storing and backing up"
level: L4
hard: false
prereqs: [KEY-01.02]
cues: ["key rotation", "key versioning", "key escrow", "secrets manager", "key storage"]
---

**Updating:** derive the next key from the current one with a one-way function, so both sides move on without sending anything. A thief of today's key can compute later ones but not earlier ones.

**Storage:** never in the source code or beside the data it protects. Use an operating system keystore, a secrets manager or hardware. **Backups** of data keys matter when losing a key means losing the data; keys for signing should usually not be copied. **Escrow** lets an organisation recover when a person leaves, and creates a target.

#### Example: rotate with no downtime

```python
import hmac, hashlib
keys = {1: b'old key'}
current = 1

def sign(msg):
    return current, hmac.new(keys[current], msg, hashlib.sha256).hexdigest()[:12]

def verify(msg, token):
    version, tag = token
    return version in keys and hmac.compare_digest(tag, hmac.new(keys[version], msg, hashlib.sha256).hexdigest()[:12])

old = sign(b'session')
keys[2], current = b'new key', 2
new = sign(b'session')
print(verify(b'session', old), verify(b'session', new), new[0])
del keys[1]
print(verify(b'session', old), verify(b'session', new))
```

```output
True True 2
False True
```

Add the new key, switch signing to it, wait for old tokens to expire, then remove the old key.

> [!watch] Committing a key to a repository
> History keeps it. Revoke it; deleting the line is not enough.

### Check yourself

<details class="answer">
<summary>Why label tokens with a key version?</summary>

So old and new keys can work side by side.
</details>

<details class="answer">
<summary>What does a one-way update protect?</summary>

Past keys.
</details>
