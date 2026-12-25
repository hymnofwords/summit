---
id: CRY-05.03
title: "One-way functions and trapdoors"
level: L2
hard: false
prereqs: [CRY-05.01]
cues: ["one way function", "trapdoor", "Merkle puzzles", "first public key agreement"]
---

A **one-way function** is easy to compute and hard to reverse. Nobody has proved that any exists, but several functions behave that way. A **trapdoor** one-way function can be reversed by someone holding a secret. That is the seed of public-key methods.

A **one-way hash** adds a fixed output size. Storing the hash of a password lets a server check it without keeping the password (real systems add salt and a slow function, see [[CRY-04.03]] on hash sizes).

### Merkle's puzzles

In the 1970s Ralph Merkle showed that strangers can agree a secret in public. Bob makes many small puzzles, each hiding a number and a key, and sends all of them. Alice picks one, solves it by brute force and announces the number. Both now share that key. Eve must solve puzzles until she hits the same one, about half of all of them on average.

#### Example

```python
import hashlib, random
random.seed(7)
def pad(secret):
    return hashlib.sha256(b'%d' % secret).digest()
N = 200
puzzles = []
for i in range(N):
    s = random.randrange(N)
    puzzles.append(bytes(a ^ b for a, b in zip(b'ID%04d' % i, pad(s))))

def solve(p):
    for tries in range(N):
        plain = bytes(a ^ b for a, b in zip(p, pad(tries)))
        if plain.startswith(b'ID') and plain[2:].isdigit():
            return int(plain[2:]), tries + 1

pick = random.randrange(N)
ident, alice_work = solve(puzzles[pick])
eve_work = 0
for p in puzzles:
    found, w = solve(p)
    eve_work += w
    if found == ident:
        break
print(ident, alice_work, eve_work)
```

```output
102 143 9889
```

Alice works on one puzzle, Eve on many: a gap that grows with the square. That is too small a gap for real use, but the idea led onwards to Diffie–Hellman.

> [!watch] Calling a function one-way because you cannot reverse it
> Confidence comes from long public study.

### Check yourself

<details class="answer">
<summary>What does a trapdoor add?</summary>

A secret that makes reversal easy.
</details>

<details class="answer">
<summary>With a million puzzles, about how many must Eve solve?</summary>

About half a million.
</details>
