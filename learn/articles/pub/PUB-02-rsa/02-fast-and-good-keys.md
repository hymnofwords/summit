---
id: PUB-02.02
title: "Making it fast and making good keys"
level: L5
hard: false
prereqs: [PUB-02.01]
cues: ["65537", "RSA CRT", "shared primes", "ROCA", "RSA performance"]
---

$e = 65537$ has only two 1 bits, so public operations are cheap. Private operations use the Chinese remainder theorem ([[CRY-06.02]]) for about four times the speed. Even so, RSA is far slower than symmetric ciphers.

Good keys need two large, independent, random primes. Studies of public keys on the internet found many that **share a prime**, made by devices with poor randomness. The 2017 **ROCA** flaw came from a chip library that built primes of a special form, which could then be factored.

#### Example: two keys, one shared prime

```python
from math import gcd
p, q1, q2 = 2**107 - 1, 2**127 - 1, 2**89 - 1
n1, n2 = p * q1, p * q2
shared = gcd(n1, n2)
print(shared == p, n1 // shared == q1, n2 // shared == q2)
```

```output
True True True
```

No factoring needed, only a gcd. With millions of keys a tree method does all pairs quickly.

> [!watch] Generating keys at first boot
> Randomness may be poor ([[HSH-04.02]]).

> [!watch] Home-made prime shortcuts
> Structure is what attackers exploit.

### Check yourself

<details class="answer">
<summary>Why is 65537 popular?</summary>

It is fast and avoids the problems of tiny exponents.
</details>

<details class="answer">
<summary>What breaks two keys sharing a prime?</summary>

A gcd of the two moduli.
</details>
