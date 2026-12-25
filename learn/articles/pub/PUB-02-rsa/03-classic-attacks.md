---
id: PUB-02.03
title: "Classic attacks"
level: L6
hard: true
prereqs: [PUB-02.02]
cues: ["common modulus attack", "Hastad broadcast", "Wiener attack", "RSA blinding attack"]
---

- **Chosen ciphertext:** send $c \cdot 2^e$, get back $2m$.
- **Common modulus:** the same $m$ under $e_1$ and $e_2$ with one $n$ gives $m$ by Bézout.
- **Small e, broadcast:** $m^3$ to three receivers, combine by CRT, take the cube root.
- **Small d:** continued fractions of $e/n$ reveal it (Wiener).
- **Sign with your encryption key:** "please sign this" can decrypt.

#### Example: three attacks

```python
n, e, d = (2**521 - 1) * (2**607 - 1), 65537, pow(65537, -1, (2**521 - 2) * (2**607 - 2))
m = 424242424242
c = pow(m, e, n)
reply = pow(c * pow(2, e, n) % n, d, n)
print(reply // 2 == m)

c1, c2 = pow(m, 17, n), pow(m, 65537, n)
a = pow(17, -1, 65537)
b = (1 - a * 17) // 65537
print(pow(c1, a, n) * pow(c2, b, n) % n == m)

ns = [(2**89 - 1) * (2**107 - 1), (2**127 - 1) * (2**61 - 1), (2**31 - 1) * (2**521 - 1)]
x, mod = 0, 1
for k in ns:
    x += mod * ((pow(m, 3, k) - x) * pow(mod, -1, k) % k)
    mod *= k
lo, hi = 0, 1 << 100
while lo < hi:
    mid = (lo + hi) // 2
    lo, hi = (mid + 1, hi) if mid**3 < x else (lo, mid)
print(lo == m)
```

```output
True
True
True
```

#### Example: Wiener's attack

```python
from math import isqrt
p, q = 2**127 - 1, 162259276829213363391578010288127
n, phi = p * q, (p - 1) * (q - 1)
d = 65539
e = pow(d, -1, phi)
a, b, k0, k1, d0, d1 = e, n, 0, 1, 1, 0
found = None
while b and not found:
    t = a // b
    a, b = b, a - t * b
    k0, k1 = k1, t * k1 + k0
    d0, d1 = d1, t * d1 + d0
    if k1 and (e * d1 - 1) % k1 == 0:
        s = n - (e * d1 - 1) // k1 + 1
        disc = s * s - 4 * n
        if disc >= 0 and isqrt(disc) ** 2 == disc:
            found = d1
print(found == d)
```

```output
True
```

> [!watch] Making d small to speed decryption
> It leaks the key. Use CRT instead.

> [!watch] Sharing one modulus between users
> Each can factor it.

### Check yourself

<details class="answer">
<summary>Why does e = 3 fail without padding?</summary>

If m³ is smaller than the combined moduli, a cube root recovers m.
</details>

<details class="answer">
<summary>What property lets the chosen-ciphertext trick work?</summary>

RSA is multiplicative.
</details>
