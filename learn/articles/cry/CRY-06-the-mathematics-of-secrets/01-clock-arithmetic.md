---
id: CRY-06.01
title: "Clock arithmetic with cryptographer's eyes"
level: L3
hard: false
prereqs: []
cues: ["square and multiply timing", "modular inverse", "large modulus", "modular exponentiation"]
---

You know remainders, greatest common divisors and inverses from [[NT-03]]. Three things change in cryptography.

1. **Size.** Moduli have thousands of bits. Never compute $g^x$ and then reduce; reduce at every step with **square-and-multiply**.
2. **Division** means multiplying by an inverse, which exists exactly when $\gcd(a, n) = 1$.
3. **Timing.** Square-and-multiply does an extra multiply for each 1 bit of the secret exponent. The time taken can leak those bits, so real libraries do the same work for both.

#### Example

```python
def power(b, e, m):
    result, multiplies = 1, 0
    for bit in bin(e)[2:]:
        result = result * result % m
        if bit == '1':
            result = result * b % m
            multiplies += 1
    return result, multiplies

m = 2**127 - 1
print(power(3, 0b1000000000000001, m)[1], power(3, 0b1111111111111111, m)[1])
print(power(3, 65537, m)[0] == pow(3, 65537, m))
print(17 * pow(17, -1, m) % m)
```

```output
2 16
True
1
```

Two exponents of the same length cost very different work. That difference is the leak.

> [!watch] Computing the full power first
> The number would not fit in any memory.

> [!watch] Writing your own for real keys
> Use constant-time library code.

### Check yourself

<details class="answer">
<summary>Does 6 have an inverse mod 15?</summary>

No, they share the factor 3.
</details>

<details class="answer">
<summary>Why can timing leak a key?</summary>

Work depends on the secret bits.
</details>
