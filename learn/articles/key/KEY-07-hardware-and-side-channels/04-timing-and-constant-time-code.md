---
id: KEY-07.04
title: "Timing and constant-time code"
level: L5
hard: false
prereqs: [KEY-07.03]
cues: ["constant time comparison", "cache timing", "power analysis", "secret dependent branch"]
---

What leaks: an **early exit** in a comparison, a **branch** on a secret bit, a **table index** from a secret byte, and on devices, the **power** drawn by each step. **Constant-time** code takes the same path and touches the same memory whatever the secret. Compilers can undo this, so use reviewed libraries.

#### Example: remove the leak

```python
secret = b'S3CR3T'
def leaky(guess):
    steps = 0
    for a, b in zip(secret, guess):
        steps += 1
        if a != b:
            break
    return steps

def steady(guess):
    steps, diff = 0, 0
    for a, b in zip(secret, guess):
        steps += 1
        diff |= a ^ b
    return steps

print(leaky(b'AAAAAA'), leaky(b'S3AAAA'), '|', steady(b'AAAAAA'), steady(b'S3AAAA'))
```

```output
1 3 | 6 6
```

The leaky version reports how much of the guess was right.

> [!watch] Adding random delays
> Averaging removes them.

> [!watch] `if secret_bit:` in crypto code
> Use arithmetic selection or a library.

### Check yourself

<details class="answer">
<summary>Name two sources of timing leaks.</summary>

Early exit and secret-indexed lookup.
</details>

<details class="answer">
<summary>Why do random delays fail?</summary>

Many measurements average them out.
</details>
