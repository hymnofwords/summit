---
id: CRY-02.02
title: "Substitution ciphers and counting letters"
level: L1
hard: false
prereqs: [CRY-01.02]
cues: ["substitution cipher", "Caesar cipher", "ROT13", "frequency analysis", "monoalphabetic", "homophonic cipher", "Playfair", "Hill cipher", "codes and ciphers"]
---

A **substitution cipher** replaces each letter with another. The receiver reverses the replacement.

| kind | idea |
|---|---|
| monoalphabetic (simple) | one fixed letter for each letter |
| homophonic | common letters get several possible symbols |
| polygram | letters are swapped in groups, as in **Playfair** (pairs) or **Hill** (matrix arithmetic) |
| polyalphabetic | several alphabets used in turn, see [[CRY-02.03]] |

The **Caesar** cipher shifts every letter by 3. **ROT13** shifts by 13, so applying it twice restores the text. It hides spoilers, not secrets.

Older writing also says **code**: whole words or phrases are replaced using a book. A **cipher** works on letters or bits.

### Why counting breaks it

A simple substitution has 26! keys, about $4 \times 10^{26}$. Trying them all is hopeless. Counting is not. A fixed replacement keeps the pattern of the language: English is rich in E, T, A, O and poor in Q, X, Z. The commonest ciphertext letter is probably E or T. Pairs help too (TH, HE, IN), and so do guessed words. A few dozen letters are often enough.

The picture: swapping the colours of a stained-glass window. Every colour changes, the shapes stay.

#### Example: break a shift by counting

```python
from collections import Counter
english = {'E': 12.7, 'T': 9.1, 'A': 8.2, 'O': 7.5, 'I': 7.0, 'N': 6.7, 'S': 6.3, 'H': 6.1, 'R': 6.0}
def shift(s, k):
    return ''.join(chr((ord(c) - 65 + k) % 26 + 65) for c in s)
secret = shift('THETREASUREISUNDERTHEOLDOAKTREENEARTHESTONEWALL', 9)
print(secret)
print(Counter(secret).most_common(3))
best = max(range(26), key=lambda k: sum(english.get(c, 0) for c in shift(secret, -k)))
print(best, shift(secret, -best))
```

```output
CQNCANJBDANRBDWMNACQNXUMXJTCANNWNJACQNBCXWNFJUU
[('N', 10), ('C', 6), ('A', 5)]
9 THETREASUREISUNDERTHEOLDOAKTREENEARTHESTONEWALL
```

The program tries all 26 shifts and keeps the one whose letters look most like English. For a full substitution, the same scoring drives a search: start with a guessed alphabet, swap two letters, keep the swap if the score of letter pairs improves.

### Harder versions

Homophonic ciphers flatten single-letter counts by giving E many symbols. Pair counts still leak. With **known plaintext** ([[CRY-01.04]]) they fall at once. Playfair and Hill hide single letters by working on pairs or blocks. Hill is pure matrix multiplication, so a few known pairs solve it as linear equations.

> [!watch] Counting keys and feeling safe
> 26! keys did not help. A shortcut around the keyspace is what breaks ciphers.

> [!watch] Trusting frequency on very short texts
> Ten letters may not look like English at all. Score all candidates.

### Check yourself

<details class="answer">
<summary>Why does ROT13 twice give the original?</summary>

13 + 13 = 26, a full turn.
</details>

<details class="answer">
<summary>What does a homophonic cipher hide, and what still leaks?</summary>

It hides single-letter frequencies. Patterns between neighbouring letters still leak.
</details>
