---
id: SEC-08.04
title: "Safe languages and testing"
level: L3
hard: false
prereqs: []
cues: ["Rust", "bounds checking", "garbage collection", "AddressSanitizer", "fuzzing"]
---

Python, Java, Go and C# check bounds and manage memory; **Rust** does so largely at compile time. Unsafe blocks and native libraries remain risks. In C and C++ use bounded functions, containers that track size, **AddressSanitizer** in tests and **fuzzing**: feeding masses of odd input to find crashes.

#### Example: fuzz a small parser

```python
import random
def parse(msg):
    n = msg[0]
    return msg[1 + n - 1] if n else 0

random.seed(1)
for trial in range(1000):
    data = bytes(random.randrange(256) for _ in range(random.randrange(1, 8)))
    try:
        parse(data)
    except IndexError:
        print('crash found after', trial + 1, 'inputs; claimed length', data[0], 'actual', len(data) - 1)
        break
```

```output
crash found after 1 inputs; claimed length 32 actual 1
```

Python raised an error. C would have read whatever lay there.

> [!watch] Rewriting everything at once
> Start with code that faces untrusted input.

### Check yourself

<details class="answer">
<summary>What does fuzzing look for?</summary>

Inputs that crash or misbehave.
</details>

<details class="answer">
<summary>Is a memory-safe language free of security bugs?</summary>

No. Logic and access flaws remain.
</details>
