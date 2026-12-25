---
id: CRY-02.06
title: "Repeating XOR, still sold as encryption"
level: L2
hard: false
prereqs: [CRY-02.03]
cues: ["XOR cipher", "repeating key XOR", "why XOR encryption is weak", "counting coincidences", "proprietary encryption"]
---

**XOR** compares two bits: the result is 1 when they differ. It undoes itself, since $p \oplus k \oplus k = p$. So the same function encrypts and decrypts.

Repeating-key XOR combines each byte with the next byte of a short key, over and over. It is the Vigenère cipher on bytes ([[CRY-02.03]]), and equally broken. Software claiming "proprietary fast encryption" has often been this.

### Breaking it

1. **Find the key length.** Compare the ciphertext with itself shifted by $n$. When $n$ is a multiple of the key length, the key cancels and you compare plaintext with plaintext, which matches far more often than random bytes.
2. **Solve each column.** For each key position try all 256 bytes and keep the one that gives the most likely text. In English, the space is the commonest byte.

#### Example

```python
from itertools import cycle
plain = (b'the quick brown fox jumps over the lazy dog and then the dog wakes up and chases the fox '
         b'around the garden until both of them are too tired to run any more and they sleep in the sun')
def xor(data, key):
    return bytes(d ^ k for d, k in zip(data, cycle(key)))
secret = xor(plain, b'SKY7')
for n in range(1, 9):
    print(n, sum(a == b for a, b in zip(secret, secret[n:])))
good = b' etaoinshrdlu'
def best(col):
    return max(range(256), key=lambda k: sum((c ^ k) in good for c in col))
key = bytes(best(secret[i::4]) for i in range(4))
print(key)
print(xor(secret, key)[:44])
```

```output
1 1
2 2
3 1
4 18
5 1
6 1
7 2
8 12
b'SKY7'
b'the quick brown fox jumps over the lazy dog '
```

The match counts jump at 4 and 8. The key falls out column by column.

A **known header** is even quicker. File formats start with fixed bytes, and ciphertext XOR known plaintext equals the key.

```python
header = b'%PDF-1.7'
ct = bytes(h ^ k for h, k in zip(header, b'mykeymyk'))
print(bytes(a ^ b for a, b in zip(ct, header)))
```

```output
b'mykeymyk'
```

> [!watch] XOR with a short key for real data
> It stops a casual glance only. Use a standard library cipher.

> [!watch] Believing XOR is the problem
> XOR is in every stream cipher. The problem is the short, repeating key.

### Check yourself

<details class="answer">
<summary>What is 1011 XOR 0110?</summary>

1101.
</details>

<details class="answer">
<summary>You know the first 5 plaintext bytes and the key is 5 bytes long. What do you learn?</summary>

The whole key.
</details>
