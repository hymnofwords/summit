---
id: HSH-03.02
title: "Forgery, tag length, replay and timing"
level: L4
hard: false
prereqs: [HSH-03.01]
cues: ["MAC forgery", "tag length", "replay attack", "constant time compare", "timing attack on MAC"]
---

The test of a MAC: the attacker may get tags for messages they choose, and must produce a tag for a **new** one. A $t$-bit tag can be guessed with chance $2^{-t}$ a try, so short tags need a limit on attempts. 128 bits is normal.

A valid message sent twice is still valid. Include a **counter** or time inside what is tagged.

Comparing tags byte by byte and stopping at the first difference takes longer the more bytes are right.

#### Example: recover a tag from a simulated timer

```python
import hmac, hashlib
real = hmac.new(b'k', b'pay 5', hashlib.sha256).digest()[:6]

def check(guess):
    steps = 0
    for a, b in zip(real, guess):
        steps += 1
        if a != b:
            return False, steps
    return True, steps

found = bytearray(6)
for i in range(6):
    for v in range(256):
        found[i] = v
        ok, steps = check(found)
        if ok or steps > i + 1:
            break
print(bytes(found) == real)
```

```output
True
```

About 1500 tries, not $2^{48}$. Use `hmac.compare_digest`.

> [!watch] Using == on secret values
> It may stop early.

### Check yourself

<details class="answer">
<summary>Chance of guessing a 32-bit tag in one try?</summary>

About 1 in 4 billion.
</details>

<details class="answer">
<summary>What stops replay?</summary>

A checked counter, nonce or time inside the tagged data.
</details>
