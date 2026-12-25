---
id: CRY-03.03
title: "Entropy: measuring uncertainty"
level: L3
hard: false
prereqs: [CRY-03.01]
cues: ["entropy", "bits of uncertainty", "redundancy of English", "password entropy"]
---

**Entropy** measures what you do not know, in bits. With $n$ equally likely choices it is $\log_2 n$. A yes/no answer has at most 1 bit, however many bytes you use to write it. With unequal chances, entropy is $H = -\sum p \log_2 p$, and it is smaller.

26 letters could carry $\log_2 26 \approx 4.7$ bits each. English carries only about 1.0 to 1.5, because it is predictable. The difference, about 3.4 bits a letter, is its **redundancy**, and redundancy is what analysts feed on. Compressing before encrypting reduces it, though compression can leak through sizes.

#### Example

```python
from collections import Counter
from math import log2

def entropy(s):
    return -sum(c / len(s) * log2(c / len(s)) for c in Counter(s).values())

print(round(entropy('to be or not to be that is the question'.replace(' ', '')), 2))
print(round(log2(26), 2))
print(round(4 * log2(7776), 1), 'bits: four random words from a list of 7776')
print(round(8 * log2(94), 1), 'bits: eight truly random symbols')
```

```output
3.26
4.7
51.7 bits: four random words from a list of 7776
52.4 bits: eight truly random symbols
```

Single-letter counting gives only an upper bound on a language's true rate, since it ignores context.

A password a person invents has far less entropy than its length suggests. A 64-bit key typed as words is not 64 bits of secret unless the words were chosen at random.

> [!watch] Computing entropy from the characters of one password
> Entropy belongs to the way it was chosen, not to the string.

### Check yourself

<details class="answer">
<summary>How many bits in a fair coin toss? In one of eight equal choices?</summary>

1 and 3.
</details>

<details class="answer">
<summary>Why does redundancy help an attacker?</summary>

It tells wrong decryptions from right ones.
</details>
