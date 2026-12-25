---
id: CRY-02.03
title: "Vigenère: many alphabets, one weakness"
level: L2
hard: false
prereqs: [CRY-02.02]
cues: ["Vigenere cipher", "polyalphabetic cipher", "index of coincidence", "Kasiski", "find the key length", "running key cipher", "break Vigenere"]
---

A **polyalphabetic** cipher uses several substitution alphabets in turn. The **Vigenère** cipher uses a keyword: each key letter gives a shift, and the key repeats. With key KEY the shifts are 10, 4, 24, 10, 4, 24 and so on. The length of the repeating part is the **period**.

One plaintext letter now becomes different ciphertext letters in different places, so simple counting fails. For three centuries this was thought very strong.

### The weakness: repetition

Every letter at positions 0, $n$, $2n$, ... was shifted by the same amount. So if you know the period $n$, the text splits into $n$ Caesar ciphers, each broken as in [[CRY-02.02]].

To find $n$, use the **index of coincidence**: the chance that two letters picked from a text are equal. English is uneven, so it is about 0.066. Random letters give about 0.038. Split the text into columns for each candidate $n$. When $n$ is right, each column is a shifted English text and the score jumps.

#### Example: break it without the key

```python
from collections import Counter
plain = ('THEOLDLIGHTHOUSEKEEPERCLIMBEDTHESTAIRSEVERYEVENINGTOLIGHTTHELAMPWHILETHEWIND'
         'HOWLEDAROUNDTHETOWERANDTHESEACRASHEDAGAINSTTHEROCKSBELOWHEWATCHEDTHESHIPSPASS'
         'INTHEDARKNESSANDWROTETHEIRNAMESINASMALLBOOKTHATHEKEPTBESIDETHEDOOR')
def vig(s, key, sign=1):
    return ''.join(chr((ord(c) - 65 + sign * (ord(key[i % len(key)]) - 65)) % 26 + 65) for i, c in enumerate(s))
secret = vig(plain, 'LAMP')
def ioc(s):
    n = len(s)
    return sum(v * (v - 1) for v in Counter(s).values()) / (n * (n - 1))
for n in range(1, 9):
    print(n, round(sum(ioc(secret[i::n]) for i in range(n)) / n, 3))
english = dict(zip('ETAOINSHRDLU', [12.7, 9.1, 8.2, 7.5, 7, 6.7, 6.3, 6.1, 6, 4.3, 4, 2.8]))
def best(col):
    return max('ABCDEFGHIJKLMNOPQRSTUVWXYZ', key=lambda k: sum(english.get(c, 0) for c in vig(col, k, -1)))
key = ''.join(best(secret[i::4]) for i in range(4))
print(key)
print(vig(secret, key, -1)[:30])
```

```output
1 0.055
2 0.063
3 0.057
4 0.07
5 0.055
6 0.063
7 0.063
8 0.069
LAMP
THEOLDLIGHTHOUSEKEEPERCLIMBEDT
```

The score peaks at 4 and again at 8, which is a multiple. The smallest peak is the period. Then each column gives one key letter.

An older method, from Kasiski, finds repeated groups of letters in the ciphertext. The distances between them are usually multiples of the period.

### Longer keys

A **running-key** cipher uses another book's text as the key, so it never repeats. It still falls, because the key itself is English: both halves have patterns. Only a key that is random, as long as the message and used once is safe ([[CRY-03.01]]).

> [!watch] Thinking a long keyword is enough
> Longer periods need more ciphertext to break, nothing more. Any repeat is a handle.

> [!watch] Reusing a key across messages
> Messages under one key line up and are attacked together.

### Check yourself

<details class="answer">
<summary>With period 5, which positions share the first key letter?</summary>

0, 5, 10, 15 and so on.
</details>

<details class="answer">
<summary>Why does the index of coincidence jump at the right period?</summary>

Each column is then one shift of English, which keeps English's unevenness.
</details>
