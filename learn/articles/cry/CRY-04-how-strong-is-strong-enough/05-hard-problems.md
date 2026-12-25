---
id: CRY-04.05
title: "Hard problems and complexity classes"
level: L4
hard: false
prereqs: [CRY-04.04]
cues: ["P vs NP and cryptography", "NP complete knapsack", "average case hardness", "complexity classes", "would P equals NP break encryption"]
---

Complexity theory sorts problems by the work needed as inputs grow.

| class | meaning |
|---|---|
| P | solvable in polynomial time |
| NP | a proposed answer can be checked in polynomial time |
| NP-complete | the hardest problems in NP; solve one fast and all of NP follows |
| PSPACE | solvable with polynomial memory |
| EXPTIME | solvable in exponential time |

Breaking a cipher is in NP: a guessed key can be checked. So if P = NP, this kind of cryptography fails. But P ≠ NP would not prove anything safe.

The trap: NP-complete means **some** inputs are hard. A cipher needs **almost every** random key to be hard. Early knapsack public-key schemes rested on an NP-complete problem, yet their special instances were broken.

#### Example: hard in general, easy at random

Subset sum is NP-complete. When the numbers are small, random instances are easy:

```python
import random
random.seed(1)
items = [random.randint(1, 100) for _ in range(60)]
target = sum(random.sample(items, 30))
ways = {0: []}
for x in items:
    for s, chosen in list(ways.items()):
        if s + x <= target:
            ways.setdefault(s + x, chosen + [x])
print(sum(ways[target]) == target, len(ways))
```

```output
True 1487
```

A few thousand table entries instead of $2^{60}$ subsets. Real schemes need problems believed hard **on average**, such as factoring, discrete logarithms and certain lattice problems.

> [!watch] "Based on an NP-complete problem" as a safety claim
> It speaks about worst cases.

### Check yourself

<details class="answer">
<summary>What would P = NP mean for ciphers?</summary>

Keys could in principle be found in polynomial time, though perhaps still impractically.
</details>

<details class="answer">
<summary>Is factoring known to be NP-complete?</summary>

No, and most researchers think it is not.
</details>
