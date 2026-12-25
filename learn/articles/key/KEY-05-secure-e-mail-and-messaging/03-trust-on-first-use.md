---
id: KEY-05.03
title: "Trust on first use"
level: L3
hard: false
prereqs: []
cues: ["TOFU", "safety number", "fingerprint", "key transparency", "SSH host key warning"]
---

**Trust on first use:** accept the key the first time, remember it, and warn if it changes. SSH does this. The first contact is the weak moment.

Messengers show a **safety number**, derived from both keys; compare it in person or over another channel. **Key transparency** publishes keys in an append-only log that clients check automatically.

#### Example

```python
import hashlib
def safety_number(a, b):
    h = hashlib.sha256(b'|'.join(sorted([a, b]))).hexdigest()
    return str(int(h[:12], 16))[:10]

ann, bob, mallory = b'ann-public', b'bob-public', b'mallory-public'
print(safety_number(ann, bob) == safety_number(bob, ann))
print(safety_number(ann, mallory) == safety_number(bob, ann))
```

```output
True
False
```

Ann, holding Mallory's key in place of Bob's, reads out a number that does not match Bob's.

> [!watch] Clicking past a changed-key warning
> Find out why it changed.

### Check yourself

<details class="answer">
<summary>Why compare numbers on another channel?</summary>

The attacker controlling one channel cannot easily control both.
</details>

<details class="answer">
<summary>When is trust on first use weakest?</summary>

At the first contact.
</details>
