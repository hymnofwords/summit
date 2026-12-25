---
id: CRY-03.01
title: "The one-time pad"
level: L2
hard: false
prereqs: [CRY-02.06]
cues: ["one time pad", "unbreakable encryption", "Vernam cipher", "perfect encryption"]
---

Take a key that is **truly random**, **as long as the message** and **used once**. Combine them letter by letter (add modulo 26) or bit by bit (XOR). That is the **one-time pad**, from 1917, and it cannot be broken, even with unlimited computing.

Why: for any ciphertext, every message of the same length is produced by some key, and all keys are equally likely. The ciphertext gives no reason to prefer one.

#### Example: a key for any message you like

```python
def sub(a, b):
    return ''.join(chr((ord(x) - ord(y)) % 26 + 65) for x, y in zip(a, b))
def add(a, b):
    return ''.join(chr((ord(x) + ord(y) - 130) % 26 + 65) for x, y in zip(a, b))

cipher = add('ONETIMEPAD', 'TBFRGFARFM')
print(cipher)
for guess in ('ONETIMEPAD', 'SALMONEGGS', 'GREENFLUID'):
    key = sub(cipher, guess)
    print(key, sub(cipher, key))
```

```output
HOJKOREGFP
TBFRGFARFM ONETIMEPAD
POYYAEAAZX SALMONEGGS
BXFGBMTMXM GREENFLUID
```

The attacker can "decrypt" the ciphertext to any of these, and cannot tell which is right.

### Why it is rarely used

The key is as big as the traffic, must be delivered secretly beforehand and must be destroyed after use. A computer's ordinary random generator does not count: it stretches a short seed, so only computing keeps it secret. That is a **stream cipher**, useful but not perfect.

The pad also gives **no integrity**. Flipping a ciphertext bit flips the same plaintext bit.

> [!watch] Calling a generated keystream a one-time pad
> Perfect secrecy needs real randomness the length of the message.

> [!watch] Expecting tamper detection
> Add a message seal; secrecy is not integrity.

### Check yourself

<details class="answer">
<summary>Name the three conditions.</summary>

Truly random, as long as the message, used once.
</details>

<details class="answer">
<summary>Why can brute force not work?</summary>

Trying all keys yields every possible message.
</details>
