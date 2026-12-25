---
id: KEY-07.01
title: "When the attacker holds the device"
level: L4
hard: false
prereqs: []
cues: ["white box attacker", "skimmer", "key in binary", "memory dump"]
---

If your program runs on the attacker's machine, they can read its files and memory, pause it and change it. A key hidden inside an application is **not hidden**: obscuring it buys days. Card **skimmers** copy what a magnetic stripe holds, which is why chips that compute replaced stripes that merely store.

#### Example: find a key in a memory image

```python
import os, math
from collections import Counter
key = os.urandom(32)
image = b'config: ' * 40 + key + b'end of data ' * 40

def entropy(chunk):
    return -sum(c / len(chunk) * math.log2(c / len(chunk)) for c in Counter(chunk).values())

best = max(range(len(image) - 32), key=lambda i: entropy(image[i:i + 32]))
print(abs(best - image.index(key)) <= 8)
```

```output
True
```

Random key bytes stand out against ordinary data. Attackers do exactly this.

> [!watch] Shipping a service key inside an app
> Every user has it. Keep it on your server.

### Check yourself

<details class="answer">
<summary>Can software alone hide a key from the machine's owner?</summary>

Not for long.
</details>

<details class="answer">
<summary>Why did chip cards replace stripes?</summary>

A chip computes a fresh answer; a stripe can be copied.
</details>
