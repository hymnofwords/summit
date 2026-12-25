---
id: CRY-04.03
title: "Collisions come early: birthday attacks"
level: L3
hard: false
prereqs: [CRY-04.01]
cues: ["birthday attack", "birthday paradox", "hash collision", "why 256 bit hash", "cycle finding", "two contracts trick"]
---

A **hash** maps any data to a fixed number of bits ([[CRY-01.05]]). A **collision** is two inputs with the same output.

In a room of 23 people, two probably share a birthday, although there are 365 days. There are many **pairs**: 253 of them. In the same way, with $2^n$ outputs a collision appears after about $2^{n/2}$ random inputs. So an $n$-bit hash gives only $n/2$ bits against collisions. To get 128 bits you need a 256-bit hash.

Finding an input for **one given** output is a different task and still costs about $2^n$.

### The two-contract trick

Mallory prepares many harmless versions of a contract (extra spaces, small rewordings) and many harmful versions. About $2^{n/2}$ of each are enough for one harmless and one harmful to share a hash. Alice signs the harmless one. The signature also fits the harmful one. A defence: make a small change of your own before signing anything.

#### Example: a 32-bit collision

```python
import hashlib
seen = {}
i = 0
while True:
    h = hashlib.sha256(str(i).encode()).digest()[:4]
    if h in seen:
        print(seen[h], i, h.hex())
        break
    seen[h] = i
    i += 1
```

```output
69235 95303 c11eb5e6
```

About $2^{16}$ tries, not $2^{32}$. To save memory, **cycle finding** iterates the hash on its own output with two walkers, one twice as fast, until they meet. It needs almost no storage.

> [!watch] Using a 128-bit hash for signatures
> That is only 64 bits against collisions.

> [!watch] Signing text somebody else composed, unchanged
> They may hold its twin.

### Check yourself

<details class="answer">
<summary>How many tries for a collision in a 40-bit hash?</summary>

About $2^{20}$, a million.
</details>

<details class="answer">
<summary>Why is the birthday number so small?</summary>

The count of pairs grows with the square of the count of items.
</details>
