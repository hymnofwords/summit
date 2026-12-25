---
id: CRY-03.04
title: "Perfect secrecy and unicity distance"
level: L4
hard: true
prereqs: [CRY-03.03]
cues: ["perfect secrecy proof", "Shannon theorem", "unicity distance", "why key must be as long as message"]
---

**Perfect secrecy** means the ciphertext tells nothing about the message: $\Pr[M \mid C] = \Pr[M]$ for every message and ciphertext.

**The pad has it.** For a given $C$ and any $M$ there is exactly one key, $K = C \oplus M$, with probability $2^{-n}$. So $\Pr[C \mid M]$ is the same for every message, and Bayes' rule gives $\Pr[M \mid C] = \Pr[M]$.

**It needs at least as many keys as messages.** Fix a ciphertext. Each key decrypts it to one message, so at most as many messages as keys are reachable. If keys are fewer, some message is impossible, its probability drops to zero, and something has leaked.

![With as many keys as messages every message stays possible; with fewer keys some are ruled out.](img/secrecy.svg)

### Unicity distance

With a short key, how much ciphertext leaves only one sensible key? Roughly $U = H(K) / D$, with $H(K)$ the key's bits and $D$ the redundancy per character. It is an estimate, and it says nothing about how hard the search is.

#### Example

```python
for bits in (56, 128):
    print(bits, round(bits / 6.8, 1), 'characters of 8-bit English')

def shift(s, k):
    return ''.join(chr((ord(c) - 65 + k) % 26 + 65) for c in s)
words = {'THE', 'CAT', 'SAT', 'ON', 'MAT', 'A'}
def readable(s):
    return s == '' or any(w.startswith(s) or (s.startswith(w) and readable(s[len(w):])) for w in words)

ct = shift('THECAT', 3)
for n in (1, 2, 3, 6):
    left = [k for k in range(26) if readable(shift(ct[:n], -k))]
    print(n, len(left))
```

```output
56 8.2 characters of 8-bit English
128 18.8 characters of 8-bit English
1 6
2 3
3 1
6 1
```

The redundancy of English written in 8-bit characters is about 6.8 bits each, so a 56-bit key is pinned down by about 8 characters. In the toy, surviving keys fall as more text appears. More redundancy means a shorter distance; perfectly random plaintext would make it infinite.

> [!watch] Reading unicity distance as "safe below this many characters"
> It only says when one answer becomes likely.

> [!watch] Claiming perfect secrecy for a short key
> Impossible, by the counting above.

### Check yourself

<details class="answer">
<summary>Why must the key space be at least the message space?</summary>

Otherwise some messages cannot produce that ciphertext, which leaks information.
</details>

<details class="answer">
<summary>What happens to unicity distance if redundancy is halved?</summary>

It doubles.
</details>
