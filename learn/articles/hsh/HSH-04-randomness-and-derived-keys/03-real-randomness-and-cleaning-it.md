---
id: HSH-04.03
title: "Real randomness and how to clean it"
level: L4
hard: false
prereqs: [HSH-04.02]
cues: ["von Neumann extractor", "bias", "dice for keys", "randomness extraction", "X9.17"]
---

Physical sources (dice, electronic noise, clock jitter, keystroke timing, old printed random tables) are often **biased** or **correlated**. A published table is not secret at all.

**Von Neumann's trick** removes bias from independent flips: take pairs, map 01 to 0, 10 to 1, discard 00 and 11. In practice, gather plenty of noise and **hash** it down. Older banking recipes such as **ANSI X9.17** ran timestamps and a seed through a block cipher; if its key leaks, all output follows.

#### Example

```python
import random
r = random.Random(1)
loaded = [int(r.random() < 0.8) for _ in range(20000)]
fair = [a for a, b in zip(loaded[::2], loaded[1::2]) if a != b]
print(round(sum(loaded) / len(loaded), 2), round(sum(fair) / len(fair), 2), len(fair) > 2500)
```

```output
0.8 0.5 True
```

The coin that showed heads 80% of the time now gives balanced bits, at the cost of most of the data. It only works if flips are independent. The toy source here is simulated.

> [!watch] Hashing a small secret to "add randomness"
> Hashing cannot create entropy.

### Check yourself

<details class="answer">
<summary>Which pairs does the trick throw away?</summary>

00 and 11.
</details>

<details class="answer">
<summary>Can a hash increase entropy?</summary>

No.
</details>
