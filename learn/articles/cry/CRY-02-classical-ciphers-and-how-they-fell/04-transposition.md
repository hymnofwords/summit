---
id: CRY-02.04
title: "Transposition: moving instead of replacing"
level: L2
hard: false
prereqs: [CRY-02.02]
cues: ["transposition cipher", "columnar transposition", "ADFGVX", "permutation cipher", "product cipher", "scramble the order of letters"]
---

A **transposition cipher** keeps the letters and changes their order.

In **columnar transposition** you write the message in rows under a keyword, then read the columns in the alphabetical order of the keyword's letters.

#### Example: key ZEBRA

```text
Z E B R A
W E A R E
D I S C O
V E R E D
```

Read column A, then B, E, R, Z: EOD, ASR, EIE, RCE, WDV.

```python
def encrypt(msg, key):
    order = sorted(range(len(key)), key=lambda i: key[i])
    return ''.join(msg[i::len(key)] for i in order)

def decrypt(ct, key):
    n = len(key)
    out, pos = [''] * len(ct), 0
    for col in sorted(range(n), key=lambda i: key[i]):
        size = len(ct[col::n])
        out[col::n] = ct[pos:pos + size]
        pos += size
    return ''.join(out)

c = encrypt('WEAREDISCOVERED', 'ZEBRA')
print(c)
print(decrypt(c, 'ZEBRA'))
```

```output
EODASREIERCEWDV
WEAREDISCOVERED
```

### Breaking it

Count the letters first. If they look exactly like English (lots of E and T) but the text is nonsense, it is probably a transposition. Then guess the number of columns and try to place them side by side so that common pairs such as TH and ER appear. For a few columns, try every order.

**Double transposition** (do it twice) is much stronger by hand. The German **ADFGVX** cipher of 1918 first substituted each character with a pair of letters, then transposed. A French analyst, Georges Painvin, broke it.

### Why it still matters

Substitution hides what each symbol is. Transposition spreads symbols apart. Each is weak alone. Alternated many times they become strong, and that is exactly how modern block ciphers such as AES work.

> [!watch] Stacking two substitutions and expecting strength
> Two substitutions are one substitution. Mix different kinds of operation.

### Check yourself

<details class="answer">
<summary>How can you tell transposition from substitution?</summary>

Transposition keeps normal letter frequencies. Substitution moves them to other letters.
</details>

<details class="answer">
<summary>How many column orders does a 5-letter key allow?</summary>

5! = 120.
</details>
