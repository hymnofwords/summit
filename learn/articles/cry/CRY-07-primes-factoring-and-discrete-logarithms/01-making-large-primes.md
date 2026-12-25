---
id: CRY-07.01
title: "Making large primes"
level: L4
hard: false
prereqs: []
cues: ["how to generate primes", "Miller-Rabin", "Solovay-Strassen", "safe prime", "probable prime"]
---

Near $n$, about one number in $\ln n$ is prime. For 1024 bits that is one in 710, or one odd number in 355. So pick random odd numbers and **test** them. Testing is far easier than factoring.

**Miller–Rabin** writes $n-1 = 2^s d$ and checks how powers of a random base behave. A prime always passes. A composite passes one random base with chance at most 1/4, so 40 rounds are plenty. Older tests, **Solovay–Strassen** (uses the Jacobi symbol) and **Lehmann**, err with chance up to 1/2.

Divide by small primes first: it rejects most candidates cheaply. **Safe** primes ($p = 2q+1$) matter for Diffie–Hellman. Special "strong" primes are not needed for large random RSA keys.

#### Example: a 512-bit prime

```python
import random
def is_prime(n, rounds=40):
    small = (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37)
    if n < 38:
        return n in small
    if any(n % p == 0 for p in small):
        return False
    d, s = n - 1, 0
    while d % 2 == 0:
        d, s = d // 2, s + 1
    for _ in range(rounds):
        x = pow(random.randrange(2, n - 1), d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True

random.seed(5)
tried = 0
while True:
    n = random.getrandbits(512) | 1 << 511 | 1
    tried += 1
    if is_prime(n):
        break
print(n.bit_length(), tried > 1)
print(is_prime(561), pow(2, 560, 561))
```

```output
512 True
False 1
```

561 fools the simple Fermat test with base 2 and fails Miller–Rabin. The seeded generator is for repeatable study; real keys need `secrets`.

> [!watch] Testing with Fermat only
> Some composites pass it.

### Check yourself

<details class="answer">
<summary>Can Miller–Rabin reject a prime?</summary>

No.
</details>

<details class="answer">
<summary>Why sieve with small primes first?</summary>

It is much cheaper than a full test.
</details>
