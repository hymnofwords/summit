---
id: SYM-02.05
title: "Patching DES"
level: L4
hard: false
prereqs: [SYM-02.04]
cues: ["DESX", "independent subkeys", "key dependent S-boxes", "triple DES variants"]
---

People tried to stretch DES's life. The results show that a change which looks stronger can be weaker.

| variant | idea | outcome |
|---|---|---|
| independent subkeys | a separate 48-bit key per round, 768 bits | known attacks make it far weaker than 768 bits suggests |
| **DESX** | XOR extra key material before and after | cheap, and greatly raises brute-force cost |
| other S-boxes | swap or replace them | usually **weaker** against differential attacks |
| key-dependent S-boxes | tables chosen by key | hides the tables from analysis, design needs care |
| triple DES | encrypt, decrypt, encrypt | strong for its time, slow, now retired |

#### Example: whitening as in DESX

```python
def toy(x, k):
    for _ in range(4):
        x = ((x ^ k) * 167 + 13) % 65536
    return x

def toyx(x, k, k1, k2):
    return toy(x ^ k1, k) ^ k2

print(toyx(1000, 7, 0, 0) == toy(1000, 7))
print(toyx(1000, 7, 0x5A5A, 0x0F0F) != toy(1000, 7))
```

```output
True
True
```

The attacker can no longer test a guessed cipher key without also knowing the whitening values.

> [!watch] Improving a cipher by hand
> Changes interact with the attacks the designers planned for.

### Check yourself

<details class="answer">
<summary>Which patch changes least and helps much against brute force?</summary>

DESX-style whitening.
</details>

<details class="answer">
<summary>Why can new S-boxes make DES weaker?</summary>

The originals were chosen to resist differential attacks.
</details>
