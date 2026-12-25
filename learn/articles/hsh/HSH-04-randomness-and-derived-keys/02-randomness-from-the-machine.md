---
id: HSH-04.02
title: "Getting randomness from the machine"
level: L3
hard: false
prereqs: [HSH-04.01]
cues: ["urandom", "getrandom", "entropy at boot", "VM snapshot randomness", "Debian OpenSSL bug"]
---

The system gathers noise from hardware and timing events, mixes it and feeds a secure generator. Call it: `getrandom` or `/dev/urandom` on Linux, the system API on Windows, `secrets` in Python.

Trouble comes at the edges. Just after **boot** little noise has been gathered, so many devices have made equal keys. A **fork** or a restored **virtual machine** can copy a generator's state. In 2008 a change to Debian's OpenSSL removed most of its input, leaving about 32 thousand possible keys. The **Dual EC** generator was built so that whoever knew a hidden value could predict it.

#### Example: audit two generators

```python
import random, secrets, time
def weak_token(now):
    return random.Random(now).randrange(10**8)

issued = weak_token(1_700_000_123)
print(next(t for t in range(1_700_000_000, 1_700_001_000) if weak_token(t) == issued))
print(len(secrets.token_urlsafe(32)) >= 32)
```

```output
1700000123
True
```

The attacker only had to guess when the token was made.

> [!watch] Seeding from time, process id or serial number
> Small search space.

> [!watch] Building your own mixer
> The system's is better studied.

### Check yourself

<details class="answer">
<summary>Why is boot time risky?</summary>

Little unpredictable input exists yet.
</details>

<details class="answer">
<summary>Which module in Python?</summary>

secrets.
</details>
