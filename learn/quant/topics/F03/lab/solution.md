# Lab solution

```python
import random

def run(seed, m=100):
    r = random.Random(seed)
    p = sorted(r.random() for _ in range(m))
    plain = sum(x < 0.05 for x in p)
    bonferroni = sum(x < 0.05 / m for x in p)
    bh = max((i + 1 for i, x in enumerate(p) if x <= 0.05 * (i + 1) / m), default=0)
    return plain, bonferroni, bh

plain, bonf, bh = zip(*(run(s) for s in range(1, 1001)))
print("plain: average", sum(plain) / 1000, " smallest", min(plain), " largest", max(plain))
print("runs with any Bonferroni find:", sum(b > 0 for b in bonf) / 1000)
print("runs with any Benjamini-Hochberg find:", sum(b > 0 for b in bh) / 1000)
print("runs with 5 plain finds exactly:", sum(x == 5 for x in plain) / 1000)
```

```text
plain: average 5.1  smallest 0  largest 13
runs with any Bonferroni find: 0.045
runs with any Benjamini-Hochberg find: 0.049
runs with 5 plain finds exactly: 0.179
```

1. The guess: 100 × 0.05 = **5** finds, although none of the signals works.
2. The average is 5.1, close to the guess. But single runs range from 0 to 13.
3. Each corrected method reports something in only about **5%** of the runs. That is what they promise. Since no signal works, every one of those finds is false.
4. The count is a sum of 100 yes-or-no results. Its spread is √(100 × 0.05 × 0.95) = 2.2. Exactly 5 turned up in only 18% of the runs. So someone who tries 100 useless signals and proudly shows 9 good ones has not been especially lucky.
