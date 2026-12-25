---
id: KEY-06.04
title: "Passwords the server never sees"
level: L7
hard: true
prereqs: [KEY-06.03]
cues: ["PAKE", "EKE", "SRP", "OPAQUE", "oblivious PRF"]
---

A **password-authenticated key exchange** proves both sides know the password, gives a strong key, and lets an attacker test only **one guess per conversation**. The line runs from **EKE** (1992) through augmented forms (the server holds a verifier, not the password) to **OPAQUE** (RFC 9807, 2025).

OPAQUE uses an **oblivious function**: the server applies its secret to your blinded input and learns neither the input nor the result.

#### Example: an oblivious function

```python
import hashlib, secrets
q = 1019
p = 2 * q + 1
def to_group(pw):
    return pow(int.from_bytes(hashlib.sha256(pw).digest(), 'big') % p, 2, p)

server_key = 777
x = to_group(b'hunter2')
r = secrets.randbelow(q - 1) + 1
blinded = pow(x, r, p)
answer = pow(blinded, server_key, p)
output = pow(answer, pow(r, -1, q), p)
print(output == pow(x, server_key, p))
```

```output
True
```

The server saw only a blinded value; you got $x^k$. The group here is far too small for real use. Stolen server data still allows offline guessing, but no table can be built beforehand.

> [!watch] Building a PAKE from hashes and Diffie–Hellman by hand
> Subtle mistakes allow offline guessing. Use a standard.

### Check yourself

<details class="answer">
<summary>How many guesses per interaction?</summary>

One.
</details>

<details class="answer">
<summary>What does the server learn from the blinded value?</summary>

Nothing about the password.
</details>
