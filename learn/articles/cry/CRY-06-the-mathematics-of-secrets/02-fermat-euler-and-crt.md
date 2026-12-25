---
id: CRY-06.02
title: "Fermat, Euler and the Chinese remainder theorem at work"
level: L4
hard: false
prereqs: [CRY-06.01]
cues: ["Fermat little theorem", "Euler totient", "CRT speed", "RSA-CRT fault"]
---

**Fermat:** for a prime $p$ and $a$ not divisible by $p$, $a^{p-1} \equiv 1$. So exponents may be reduced mod $p-1$. **Euler** extends this to any $n$: exponents reduce mod $\varphi(n)$, the count of numbers below $n$ sharing no factor with it.

**Chinese remainder theorem:** with coprime $p$ and $q$, knowing $x \bmod p$ and $x \bmod q$ fixes $x \bmod pq$. Computing in the two halves with smaller numbers is about four times faster.

#### Example: and why one wrong half is fatal

```python
p, q, d = 1000003, 1000033, 65537
n, m = p * q, 123456789

def crt(a, b):
    return (a + p * ((b - a) * pow(p, -1, q) % q)) % n

a = pow(m, d % (p - 1), p)
b = pow(m, d % (q - 1), q)
good = crt(a, b)
print(good == pow(m, d, n))

from math import gcd
bad = crt(a, (b + 1) % q)
print(gcd(good - bad, n) in (p, q))
```

```output
True
True
```

A single fault in one half makes the right and wrong answers agree mod one prime only, and a gcd reveals that prime. Signing devices therefore check their result before releasing it.

> [!watch] Reducing exponents mod n
> Use $p-1$ or $\varphi(n)$.

### Check yourself

<details class="answer">
<summary>What is φ(15)?</summary>

8.
</details>

<details class="answer">
<summary>7 to the power 100 mod 11?</summary>

7^10 is 1, so the answer is 7^0 = 1.
</details>
