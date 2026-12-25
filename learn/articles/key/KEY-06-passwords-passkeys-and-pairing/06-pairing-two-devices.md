---
id: KEY-06.06
title: "Pairing two devices"
level: L5
hard: false
prereqs: [KEY-06.05]
cues: ["Bluetooth pairing", "short authentication string", "commitment", "CPace", "pre-shared key"]
---

Two devices with no certificates can use a **pre-shared key**, a **password-based exchange** such as CPace on a short code, or plain Diffie–Hellman followed by **comparing a short number** on both screens.

With short numbers, a middleman who can choose keys **after** seeing yours tries many until the numbers match. A **commitment** forces each side to fix its value before seeing the other's, leaving one chance in a million for 6 digits.

#### Example: beat a 4-digit code with no commitment

```python
import hashlib
def code(a, b):
    return int.from_bytes(hashlib.sha256(b'%d|%d' % (a, b)).digest()[:4], 'big') % 10000

alice, bob, mallory_to_bob = 111111, 222222, 333333
target = code(mallory_to_bob, bob)
fake = next(m for m in range(1_000_000) if code(alice, m) == target)
print(code(alice, fake) == code(mallory_to_bob, bob))
```

```output
True
```

About 10 000 tries and the two screens agree. With a commitment Mallory gets one attempt.

> [!watch] Skipping the comparison
> Without it there is no authentication.

### Check yourself

<details class="answer">
<summary>Chance of success against a 6-digit code with commitment?</summary>

One in a million per attempt.
</details>

<details class="answer">
<summary>What does a commitment prevent?</summary>

Choosing your value after seeing the other's.
</details>
