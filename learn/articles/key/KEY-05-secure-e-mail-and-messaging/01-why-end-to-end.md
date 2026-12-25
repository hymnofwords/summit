---
id: KEY-05.01
title: "Why end to end?"
level: L2
hard: false
prereqs: []
cues: ["end to end encryption", "metadata", "what can the server see"]
---

Ordinary TLS protects the road to the server, then the server reads everything. **End-to-end** encryption seals the message on your device and opens it on your friend's.

What stays visible: who, to whom, when, how often, how big, from which network address. That **metadata** can reveal a great deal. And the server hands out the public keys, so without a check it could substitute its own.

#### Example: what "only metadata" says

```python
log = [('ann', 'clinic', 9), ('ann', 'mum', 9), ('ann', 'clinic', 9), ('ann', 'employer', 17), ('ann', 'clinic', 8)]
from collections import Counter
print(Counter(to for who, to, hour in log).most_common(1))
```

```output
[('clinic', 3)]
```

No message was read, yet a pattern is plain.

> [!watch] "It is end-to-end, so nobody knows anything"
> The fact of communication usually shows.

> [!watch] Unencrypted cloud backups
> They can undo end-to-end protection.

### Check yourself

<details class="answer">
<summary>Who holds the keys?</summary>

Only the communicating devices.
</details>

<details class="answer">
<summary>Name two pieces of metadata.</summary>

Recipient and time.
</details>
