---
id: CRY-03.05
title: "Confusion and diffusion"
level: L3
hard: false
prereqs: [CRY-03.03, CRY-02.04]
cues: ["confusion and diffusion", "avalanche effect", "substitution permutation network"]
---

Shannon named two tools for hiding redundancy.

- **Confusion** makes the link between key, plaintext and ciphertext complicated. Substitution does this.
- **Diffusion** spreads each plaintext bit's influence over many ciphertext bits. Permutation and mixing do this.

A good block cipher alternates both for many **rounds**. Stream ciphers rely mainly on confusion, block ciphers use both. The sign of success is the **avalanche effect**: flip one input bit and about half the output bits change.

#### Example: watch a change spread

A 16-bit toy: substitute each 4-bit group, then scatter the bits.

```python
S = [0xE, 4, 0xD, 1, 2, 0xF, 0xB, 8, 3, 0xA, 6, 0xC, 5, 9, 0, 7]
def rnd(x, k):
    x ^= k
    x = sum(S[(x >> 4 * i) & 15] << 4 * i for i in range(4))
    return sum(((x >> i) & 1) << ((i % 4) * 4 + i // 4) for i in range(16))

a, b = 0x1234, 0x1235
for r, k in enumerate((0x3A94, 0xD63F, 0x9C2B, 0x51E7), 1):
    a, b = rnd(a, k), rnd(b, k)
    print(r, bin(a ^ b).count('1'))
```

```output
1 2
2 6
3 5
4 12
```

The count of differing bits grows over the rounds. One round changes only a few. This toy is not secure.

> [!watch] One strong round instead of several
> Influence needs rounds to spread.

### Check yourself

<details class="answer">
<summary>Which tool does a transposition give?</summary>

Diffusion.
</details>

<details class="answer">
<summary>About how many of 128 output bits should change after one input bit flips?</summary>

About 64.
</details>
