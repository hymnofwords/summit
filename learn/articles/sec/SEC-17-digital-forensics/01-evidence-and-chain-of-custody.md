---
id: SEC-17.01
title: "Evidence and chain of custody"
level: L3
hard: false
prereqs: []
cues: ["chain of custody", "order of volatility", "hash verification", "write blocker", "ISO 27037"]
---

Order of volatility (RFC 3227): processor and memory, network state, running processes, disk, remote logs, backups and archives. For each item record who, when, where, how, and every handover. Hash images so any change shows. Get authority first. ISO/IEC 27037 and NIST SP 800-86 describe good practice.

#### Example: prove a copy is unchanged

```python
import hashlib
image = bytearray(b'disk contents ' * 1000)
at_seizure = hashlib.sha256(image).hexdigest()
print(hashlib.sha256(image).hexdigest() == at_seizure)
image[5000] ^= 1
print(hashlib.sha256(image).hexdigest() == at_seizure)
```

```output
True
False
```

> [!watch] Browsing the original "just to look"
> Times and files change.

### Check yourself

<details class="answer">
<summary>Memory or disk first?</summary>

Memory.
</details>

<details class="answer">
<summary>What is chain of custody?</summary>

The record of who held the evidence and when.
</details>
