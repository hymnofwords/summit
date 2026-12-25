---
id: CRY-06.03
title: "Squares, Legendre, Jacobi and Blum integers"
level: L5
hard: false
prereqs: [CRY-06.02]
cues: ["quadratic residue", "Legendre symbol", "Jacobi symbol", "Blum integer", "square roots modulo n"]
---

$a$ is a **quadratic residue** mod $n$ if some $x$ has $x^2 \equiv a$. Mod an odd prime $p$, half the non-zero numbers are squares, and $a^{(p-1)/2}$ tells which: it is 1 for squares and $-1$ for the rest (the **Legendre** symbol).

The **Jacobi** symbol multiplies Legendre symbols over the factors of $n$. It can be computed without knowing them. But for composite $n$, a value of 1 does **not** promise a square. Telling which is believed hard without the factors.

Mod $n = pq$, a square usually has **four** roots. A **Blum integer** has both primes 3 mod 4, and then roots mod each prime are just $a^{(p+1)/4}$.

#### Example: a square-root finder factors n

```python
from math import gcd
p, q = 1000003, 1000039
n = p * q
x = 123456
a = x * x % n
rp, rq = pow(a, (p + 1) // 4, p), pow(a, (q + 1) // 4, q)

def crt(u, v):
    return (u + p * ((v - u) * pow(p, -1, q) % q)) % n

roots = sorted({crt(s * rp % p, t * rq % q) for s in (1, -1) for t in (1, -1)})
print(len(roots), all(r * r % n == a for r in roots))
other = next(r for r in roots if r not in (x, n - x))
print(gcd(x - other, n) in (p, q))
```

```output
4 True
True
```

Pick $x$, ask for a root of $x^2$, and half the time you get one that exposes a factor. So taking square roots mod $n$ is as hard as factoring $n$.

> [!watch] Reading Jacobi 1 as "is a square"
> Only for a prime modulus.

### Check yourself

<details class="answer">
<summary>Is 2 a square mod 7?</summary>

Yes, 3 squared is 9, which is 2.
</details>

<details class="answer">
<summary>How many roots can a square have mod pq?</summary>

Four.
</details>
