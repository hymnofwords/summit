---
id: SYM-03.03
title: "What each step is for"
level: L5
hard: false
prereqs: [SYM-03.02]
cues: ["why SubBytes", "why ShiftRows", "why MixColumns", "AES design", "wide trail"]
---

Each step covers a weakness the others leave.

| remove | what happens |
|---|---|
| SubBytes | everything is XOR-linear; a few known pairs solve for the key |
| ShiftRows | each column never meets the others: four separate 32-bit ciphers |
| MixColumns | a byte only ever affects one byte: sixteen 8-bit ciphers |
| AddRoundKey | no secret at all |

The design idea, the **wide trail**, is that after two rounds one changed byte affects all sixteen, so any difference an attacker traces must pass through many S-boxes.

#### Example: without mixing, bytes never spread

```python
def rounds(block, mix):
    s = list(block)
    for r in range(6):
        s = [(b * 7 + r) % 256 for b in s]
        if mix:
            s = [s[i] ^ s[(i + 1) % 16] for i in range(16)]
    return s

a = bytes(16)
b = bytes([1] + [0] * 15)
for mix in (False, True):
    print(mix, sum(x != y for x, y in zip(rounds(a, mix), rounds(b, mix))))
```

```output
False 1
True 4
```

Without mixing, one changed input byte changes one output byte, forever. An attacker then solves each byte on its own.

> [!watch] Judging a cipher by how random one output looks
> A broken variant also looks random. Compare related inputs.

### Check yourself

<details class="answer">
<summary>Without SubBytes, what kind of function is AES?</summary>

Linear over bits (affine).
</details>

<details class="answer">
<summary>Which two steps spread differences?</summary>

ShiftRows and MixColumns.
</details>
