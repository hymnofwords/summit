---
id: CRY-04.02
title: "Strange ways to find a key"
level: L2
hard: false
prereqs: [CRY-04.01]
cues: ["distributed key search", "botnet cracking", "GPU cracking", "Chinese lottery", "DNA computing keys"]
---

Brute force splits perfectly: give each machine a different range. So the question is how many machines an attacker can get. Schneier's 1996 list includes volunteers' idle computers, a virus that quietly uses other people's machines, a "lottery" in which millions of televisions each test some keys and one wins, and computing with biology (DNA) or neural networks.

The ideas differ in flavour. What they change is only the number of tries per second. None makes the space smaller. Neural networks learn patterns, and a good cipher has none to learn.

The modern versions are real: rented GPUs by the hour, and **botnets** of hijacked machines. Both turn money or crime into speed.

#### Example: an hour of a million phones

```python
phones, per_phone = 1_000_000, 50_000_000
tries = phones * per_phone * 3600
from math import log2
print(f'{tries:.2e} tries, about 2^{log2(tries):.1f}')
```

```output
1.80e+17 tries, about 2^57.3
```

About $2^{57}$: enough for a 56-bit key, and nowhere near 80 bits. A year would add only about 13 bits more.

> [!watch] Assuming your attacker has one computer
> Price the attack in rented machines, not your laptop.

### Check yourself

<details class="answer">
<summary>What do a thousand times more machines add in bits?</summary>

About 10 bits.
</details>

<details class="answer">
<summary>Why can a search be shared so easily?</summary>

Each key can be tested on its own, with no communication.
</details>
