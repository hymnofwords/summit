---
id: HSH-04.01
title: "Pseudo-random and truly unpredictable"
level: L3
hard: false
prereqs: []
cues: ["CSPRNG", "statistical tests", "next bit test", "forward secrecy of generator"]
---

A **pseudo-random generator** stretches a seed into many numbers. For cryptography it must pass the **next-bit test**: seeing any amount of output gives no useful way to guess the next bit. Good statistics are not enough. After a state leak a good generator also protects **past** output (backtracking resistance) and, after fresh noise is added, **future** output.

#### Example: passes a count, still predicted

```python
import random
r = random.Random(2026)
bits = [r.getrandbits(1) for _ in range(10000)]
print(4800 < sum(bits) < 5200)
clone = random.Random(2026)
print(all(clone.getrandbits(1) == b for b in bits))
```

```output
True
True
```

Balanced, and completely reproducible from a small seed. (This generator can also be rebuilt from 624 outputs, with no seed.)

> [!watch] "It looks random"
> Looks say nothing about guessing.

### Check yourself

<details class="answer">
<summary>What does the next-bit test ask?</summary>

That earlier output gives no advantage in guessing the next bit.
</details>

<details class="answer">
<summary>Is Python's random module for secrets?</summary>

No.
</details>
