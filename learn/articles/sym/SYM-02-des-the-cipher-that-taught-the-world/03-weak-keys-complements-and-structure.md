---
id: SYM-02.03
title: "Weak keys, complements and structure"
level: L4
hard: false
prereqs: [SYM-02.02]
cues: ["DES weak keys", "complement property", "is DES a group", "number of rounds"]
---

**Weak keys.** If both key halves are all zeros or all ones, every round key is the same, so encrypting twice returns the plaintext. There are four such keys, and six pairs of **semi-weak** keys that undo each other. Avoid them: they are a tiny fraction.

**Complement property.** Flip every bit of key and plaintext and the ciphertext flips too:
$$E_{\bar K}(\bar P) = \overline{E_K(P)}$$
In a chosen-plaintext search it halves the work.

**Not a group.** Encrypting with one key then another is not the same as one encryption with some third key. That was proved in 1992, so using DES more than once really does add strength.

**Rounds.** Five rounds make every output bit depend on every input and key bit. With fewer than 16, differential cryptanalysis beats brute force, so 16 was enough, and not by much.

#### Example: double encryption is not double strength

Trying to encrypt twice with two keys meets a **meet-in-the-middle** attack: encrypt forward from the plaintext for every first key, decrypt backward from the ciphertext for every second, and match. Toy version with 12-bit keys:

```python
def enc(x, k):
    for _ in range(3):
        x = (x * 5 + k) % 4096
        x ^= x >> 6
    return x

def dec(y, k):
    for _ in range(3):
        y ^= y >> 6
        y = (y - k) * pow(5, -1, 4096) % 4096
    return y

pt = [7, 100, 2000]
ct = [enc(enc(x, 1234), 3210) for x in pt]
middle = {}
for k in range(4096):
    middle.setdefault(enc(pt[0], k), []).append(k)
found = [(k1, k2) for k2 in range(4096) for k1 in middle.get(dec(ct[0], k2), [])
         if all(enc(enc(x, k1), k2) == c for x, c in zip(pt, ct))]
print((1234, 3210) in found)
```

```output
True
```

The table costs memory, but the work is about $2 \times 2^{12}$, not $2^{24}$. This is why **triple** DES was used.

> [!watch] Assuming two keys give twice the bits
> Meet-in-the-middle gives back almost all of it.

### Check yourself

<details class="answer">
<summary>What happens when you encrypt twice under a weak key?</summary>

You get the plaintext back.
</details>

<details class="answer">
<summary>Why does DES not being a group matter?</summary>

If it were, multiple encryption would add nothing.
</details>
