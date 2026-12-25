---
id: SYM-03.02
title: "Inside a round"
level: L4
hard: true
prereqs: [SYM-03.01]
cues: ["AES internals", "SubBytes", "ShiftRows", "MixColumns", "AES key schedule"]
---

The 16 bytes form a 4 by 4 grid, filled column by column.

- **SubBytes** replaces each byte: take its inverse in $GF(2^8)$ ([[CRY-06.05]]), then apply a fixed bit transformation.
- **ShiftRows** rotates row $r$ left by $r$.
- **MixColumns** multiplies each column by a fixed matrix in the field.
- **AddRoundKey** XORs the round key.

There is one AddRoundKey before the first round, and the last round skips MixColumns. The **key schedule** grows the key into 11 round keys for AES-128.

#### Example: AES-128, checked

```python
def mul(a, b):
    out = 0
    while b:
        if b & 1:
            out ^= a
        a = a << 1 ^ (0x11B if a & 0x80 else 0)
        b >>= 1
    return out

def sbox(x):
    inv = next((y for y in range(256) if mul(x, y) == 1), 0)
    out = 0x63
    for s in range(5):
        out ^= (inv << s | inv >> 8 - s) & 255
    return out
S = [sbox(x) for x in range(256)]

def expand(key):
    words = [list(key[i:i + 4]) for i in range(0, 16, 4)]
    rc = 1
    for i in range(4, 44):
        t = words[-1]
        if i % 4 == 0:
            t = [S[b] for b in t[1:] + t[:1]]
            t[0] ^= rc
            rc = mul(rc, 2)
        words.append([a ^ b for a, b in zip(words[i - 4], t)])
    return [sum(words[i:i + 4], []) for i in range(0, 44, 4)]

def encrypt(block, key):
    keys = expand(key)
    s = [b ^ k for b, k in zip(block, keys[0])]
    for r in range(1, 11):
        s = [S[b] for b in s]
        s = [s[(c + row) % 4 * 4 + row] for c in range(4) for row in range(4)]
        if r < 10:
            out = []
            for c in range(4):
                col = s[4 * c:4 * c + 4]
                for i in range(4):
                    out.append(mul(col[i], 2) ^ mul(col[(i + 1) % 4], 3) ^ col[(i + 2) % 4] ^ col[(i + 3) % 4])
            s = out
        s = [b ^ k for b, k in zip(s, keys[r])]
    return bytes(s)

key = bytes.fromhex('2b7e151628aed2a6abf7158809cf4f3c')
block = bytes.fromhex('3243f6a8885a308d313198a2e0370734')
print(encrypt(block, key).hex())
```

```output
3925841d02dc09fbdc118597196a0b32
```

This matches the worked example in the AES standard (FIPS 197): 3925841d02dc09fbdc118597196a0b32. Study code only: it leaks timing.

> [!watch] Filling the grid row by row
> AES fills columns first.

### Check yourself

<details class="answer">
<summary>Which step uses the key?</summary>

AddRoundKey.
</details>

<details class="answer">
<summary>Which step is non-linear?</summary>

SubBytes.
</details>
