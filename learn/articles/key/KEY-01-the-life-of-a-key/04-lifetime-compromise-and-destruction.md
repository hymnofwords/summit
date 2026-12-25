---
id: KEY-01.04
title: "Lifetime, compromise and destruction"
level: L4
hard: false
prereqs: [KEY-01.03]
cues: ["cryptoperiod", "key compromise", "revocation", "secure deletion", "crypto erasure"]
---

Short-lived keys limit the damage. Session keys last one connection. Data keys rotate by date or volume. Long-term signing keys are few and well guarded.

**First hour of a leak:** revoke or disable the key, issue a replacement, find what it could reach, read the logs, re-encrypt or re-sign what needs it, then tell the people affected.

**Destroying** a key is harder than deleting a file: copies sit in backups, memory and flash storage that does not overwrite in place. **Crypto-erasure** turns this round: keep data encrypted from the start, and destroy the small key to make all copies of the data unreadable.

#### Example

```python
import hashlib, secrets
def crypt(data, key):
    return bytes(a ^ b for a, b in zip(data, hashlib.shake_256(key).digest(len(data))))

vault = {'user-7': secrets.token_bytes(32)}
backups = [crypt(b'medical notes', vault['user-7'])] * 3
del vault['user-7']
print(len(backups), 'user-7' in vault)
```

```output
3 False
```

Three copies remain and none can be read, provided no copy of the key survived.

> [!watch] Believing a delete removes the bytes
> Often only the name is removed.

### Check yourself

<details class="answer">
<summary>What is crypto-erasure?</summary>

Destroying the key so encrypted data becomes unreadable.
</details>

<details class="answer">
<summary>First action on a leaked key?</summary>

Disable it.
</details>
