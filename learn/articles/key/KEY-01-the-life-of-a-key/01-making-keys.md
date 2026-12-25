---
id: KEY-01.01
title: "Making keys"
level: L3
hard: false
prereqs: []
cues: ["key generation", "weak keys", "passphrase entropy", "human chosen keys"]
---

A key is only as strong as the number of values it could plausibly have been. A 64-bit key typed as eight lower-case letters has $26^8$ values, about 38 bits. Names, dates and words shrink it far more.

Generate keys with the system's secure generator. If a person must remember the secret, use a **passphrase** of randomly chosen words and stretch it with a slow function ([[KEY-06.01]]). Some devices have gone further and made most keys weak on purpose, so that a thief who copies the design gets poor security. It is a fragile idea: the few strong keys can be learned.

#### Example: the real size

```python
from math import log2
print(round(8 * log2(256)), 'bits: eight random bytes')
print(round(8 * log2(95)), 'bits: eight random printable characters')
print(round(8 * log2(26)), 'bits: eight random lower-case letters')
print(round(log2(100_000 * 10_000)), 'bits: a common word and four digits')
```

```output
64 bits: eight random bytes
53 bits: eight random printable characters
38 bits: eight random lower-case letters
30 bits: a common word and four digits
```

The last pattern is how people actually choose.

> [!watch] Turning a password straight into a key
> Use a password KDF with a salt.

> [!watch] Making a key from a phrase in a book
> Attackers try quotations too.

### Check yourself

<details class="answer">
<summary>How many words from a list of 7776 give about 77 bits?</summary>

Six.
</details>

<details class="answer">
<summary>Why are human-chosen keys weak?</summary>

People choose from a small, predictable set.
</details>
