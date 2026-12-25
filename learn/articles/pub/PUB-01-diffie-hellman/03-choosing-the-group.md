---
id: PUB-01.03
title: "Choosing the group"
level: L5
hard: false
prereqs: [PUB-01.02]
cues: ["safe prime", "Logjam", "standard groups", "forward secrecy", "ephemeral keys"]
---

Choose $p$ of at least 2048 bits, preferably a **safe prime** from a published standard. Because index calculus does most of its work per prime, a small prime used by millions is a single target. In the 2015 **Logjam** attack, servers could be pushed down to 512-bit groups that were precomputed once.

**Static** secrets reused for years mean one theft exposes all past traffic. **Ephemeral** secrets, thrown away after each connection, give **forward secrecy**.

#### Example: precompute once, break many

```python
from math import isqrt
p, g = 1000003, 2
m = isqrt(p) + 1
table = {pow(g, j, p): j for j in range(m)}
step = pow(g, -m, p)

def log(h):
    for i in range(m + 1):
        if h in table:
            return i * m + table[h]
        h = h * step % p

publics = [pow(g, s, p) for s in (31337, 271828, 999999)]
print(all(pow(g, log(h), p) == h for h in publics))
```

```output
True
```

One table serves every victim in that group.

> [!watch] Accepting whatever group the other side offers
> Allow only approved groups.

### Check yourself

<details class="answer">
<summary>What does forward secrecy protect?</summary>

Past sessions after a long-term key is stolen.
</details>

<details class="answer">
<summary>Why is a shared small prime dangerous?</summary>

One precomputation breaks all users.
</details>
