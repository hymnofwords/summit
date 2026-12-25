---
id: CRY-07.03
title: "The number field sieve and the records"
level: L6
hard: false
prereqs: [CRY-07.02]
cues: ["number field sieve", "factoring records", "RSA-250", "sub-exponential"]
---

The **general number field sieve** is the fastest known for large general numbers. In outline: choose polynomials, sieve for numbers that factor over small primes on two sides at once, solve a huge system of linear equations over 0 and 1, then take square roots. Its cost grows **sub-exponentially**: faster than any polynomial, slower than $2^{bits}$.

Records: 829 bits (RSA-250) in 2020. In September 2026 larger challenges, RSA-260 and RSA-896, were reported factored with the same method (from secondary reports).

#### Example: read the cost formula

```python
from math import exp, log
def cost_bits(n):
    L = n * log(2)
    return (64 / 9 * L) ** (1 / 3) * log(L) ** (2 / 3) / log(2)

for n in (512, 829, 1024, 2048, 3072, 4096):
    print(n, round(cost_bits(n)))
```

```output
512 64
829 79
1024 87
2048 117
3072 139
4096 156
```

Constants are dropped, so read differences, not absolute values. Going from 829 to 2048 bits adds about 2^37 in work.

> [!watch] Reading a record as "RSA is broken"
> Records are well below 2048 bits.

> [!watch] Assuming no better method will come
> It has improved before.

### Check yourself

<details class="answer">
<summary>What does sub-exponential mean here?</summary>

Cost grows more slowly than 2 to the number of bits.
</details>

<details class="answer">
<summary>Is 1024-bit RSA still recommended?</summary>

No.
</details>
