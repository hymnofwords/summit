---
id: HSH-01.02
title: "Three promises: pre-image, second pre-image, collision"
level: L3
hard: false
prereqs: [HSH-01.01]
cues: ["preimage resistance", "second preimage", "collision resistance", "output length"]
---

| promise | the attacker is given | and must find |
|---|---|---|
| pre-image resistance | a digest | any input producing it |
| second pre-image resistance | an input | a different one with the same digest |
| collision resistance | nothing | any two matching inputs |

Collision resistance implies second pre-image resistance. Because of the birthday effect ([[CRY-04.03]]), collisions cost about $2^{n/2}$, so SHA-256 gives 128 bits.

None of this helps if the input is guessable: hashing a 4-digit PIN hides nothing.

#### Example: break a tiny digest, and a tiny input

```python
import hashlib
def h(x):
    return hashlib.sha256(x).hexdigest()[:4]

target = h(b'hello')
tries = next(i for i in range(10**7) if h(b'x%d' % i) == target)
seen, i = {}, 0
while h(b'%d' % i) not in seen:
    seen[h(b'%d' % i)] = i
    i += 1
print(tries > 1000, i < 2000)

pin = hashlib.sha256(b'4931').hexdigest()
print(next(p for p in range(10000) if hashlib.sha256(b'%04d' % p).hexdigest() == pin))
```

```output
True True
4931
```

With a 16-bit digest a second input takes thousands of tries, a collision only hundreds. The PIN fell though the hash is strong.

> [!watch] Hashing phone numbers to "anonymise" them
> Every number can be tried.

### Check yourself

<details class="answer">
<summary>Which is easiest to attack, at equal length?</summary>

Collision.
</details>

<details class="answer">
<summary>Bits of collision security for a 384-bit digest?</summary>

192.
</details>
