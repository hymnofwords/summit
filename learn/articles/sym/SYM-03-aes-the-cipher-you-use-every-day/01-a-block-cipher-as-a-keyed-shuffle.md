---
id: SYM-03.01
title: "A block cipher as a keyed shuffle"
level: L3
hard: false
prereqs: []
cues: ["what is a block cipher", "pseudorandom permutation", "how AES was chosen", "key sizes"]
---

A **block cipher** is a keyed **permutation**: for each key it rearranges all possible blocks, so every ciphertext decrypts to exactly one plaintext. AES blocks are 128 bits. A good cipher looks, to anyone without the key, like a random permutation. "128-bit security" means no attack much cheaper than $2^{128}$ tries.

AES was picked by an open competition run by NIST from 1997. The winner, Rijndael, by Joan Daemen and Vincent Rijmen, became the standard in 2001.

#### Example: a tiny cipher as a table

```python
import random
def table(key):
    order = list(range(8))
    random.Random(key).shuffle(order)
    return order

for key in (1, 2):
    print(key, table(key))
```

```output
1 [3, 6, 1, 5, 7, 0, 4, 2]
2 [5, 3, 4, 1, 2, 6, 7, 0]
```

Each key is one shuffle of 8 values. AES shuffles $2^{128}$ values, far too many to write down, so it computes the shuffle from the key. The toy uses a non-secure random source, only to show the idea.

> [!watch] Thinking one block cipher call encrypts a message
> It encrypts 16 bytes. A mode does the rest.

> [!watch] Using a password as the key
> Derive the key first ([[HSH-04]]).

### Check yourself

<details class="answer">
<summary>How big is an AES block?</summary>

16 bytes.
</details>

<details class="answer">
<summary>Why must a block cipher be a permutation?</summary>

So each ciphertext has one plaintext.
</details>
