---
id: KEY-07.05
title: "Masking, blinding and faults"
level: L6
hard: false
prereqs: [KEY-07.04]
cues: ["masking", "RSA blinding", "fault attack", "Bellcore attack", "glitching"]
---

**Masking:** split a secret into random shares and compute on the shares, so no single value in the chip relates to the secret. **Blinding:** multiply the input by a random factor before the private operation and remove it after, so timing no longer follows the input.

**Faults:** a voltage glitch during RSA with the Chinese remainder theorem gives a signature correct mod $p$ and wrong mod $q$. Then $\gcd(s^e - m, n) = p$. Defence: verify the signature before releasing it.

#### Example

```python
from math import gcd
import secrets
p, q, e = 1000003, 1000033, 65537
n = p * q
d = pow(e, -1, (p - 1) * (q - 1))
m = 55555

def sign(glitch=False, check=True):
    sp, sq = pow(m, d % (p - 1), p), pow(m, d % (q - 1), q)
    if glitch:
        sq ^= 1
    s = (sp + p * ((sq - sp) * pow(p, -1, q) % q)) % n
    return None if check and pow(s, e, n) != m else s

bad = sign(glitch=True, check=False)
print(gcd(pow(bad, e, n) - m, n) == p, sign(glitch=True))

r = secrets.randbelow(n - 2) + 2
blinded = m * pow(r, e, n) % n
print(pow(blinded, d, n) * pow(r, -1, n) % n == pow(m, d, n))
```

```output
True None
True
```

> [!watch] Releasing an unverified signature
> One fault gives away the key.

### Check yourself

<details class="answer">
<summary>How many faulty signatures are needed?</summary>

One.
</details>

<details class="answer">
<summary>What does blinding hide?</summary>

The relation between the input and the computation.
</details>
