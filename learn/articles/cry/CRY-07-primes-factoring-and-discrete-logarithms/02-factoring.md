---
id: CRY-07.02
title: "Factoring, from trial division to the sieve"
level: L6
hard: true
prereqs: [CRY-07.01]
cues: ["factoring algorithms", "Pollard rho", "Pollard p-1", "quadratic sieve", "difference of squares"]
---

| method | good when |
|---|---|
| trial division | tiny factor |
| Pollard rho | small factor, about $\sqrt{p}$ steps |
| Pollard p−1 | $p-1$ has only small factors |
| elliptic curve method | one factor much smaller |
| continued fractions, quadratic sieve | two large factors |

The big methods share one idea. Find $x^2 \equiv y^2 \pmod n$ with $x \ne \pm y$. Then $\gcd(x-y, n)$ is a factor. The **quadratic sieve** collects many squares whose remainders have only small factors, and multiplies a subset so that every exponent becomes even.

#### Example: three shortcuts

```python
from math import gcd, isqrt
def rho(n):
    for c in range(1, 20):
        x = y = 2
        d = 1
        while d == 1:
            x = (x * x + c) % n
            y = ((y * y + c) ** 2 + c) % n
            d = gcd(abs(x - y), n)
        if d != n:
            return d

def p_minus_1(n, bound=2000):
    a = 2
    for k in range(2, bound):
        a = pow(a, k, n)
    return gcd(a - 1, n)

def fermat(n):
    x = isqrt(n) + 1
    while isqrt(x * x - n) ** 2 != x * x - n:
        x += 1
    return x - isqrt(x * x - n)

print(rho(1000003 * 1000000007))
print(p_minus_1(65537 * 1000000007))
print(fermat(1000003 * 1000033))
```

```output
1000003
65537
1000003
```

The last one finds primes that are close together at once. That is why RSA primes are chosen independently at random.

> [!watch] Primes near each other
> Difference of squares finds them.

> [!watch] One small factor
> Rho finds it quickly.

### Check yourself

<details class="answer">
<summary>From x² ≡ y² with x ≠ ±y, what do you compute?</summary>

gcd(x − y, n).
</details>

<details class="answer">
<summary>Which method exploits a smooth p−1?</summary>

Pollard p−1.
</details>
