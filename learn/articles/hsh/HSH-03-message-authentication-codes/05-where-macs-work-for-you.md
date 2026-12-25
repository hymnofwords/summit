---
id: HSH-03.05
title: "Where MACs work for you"
level: L3
hard: false
prereqs: []
cues: ["key derivation with HMAC", "hash flooding", "SipHash", "keyed hash table"]
---

MACs protect network traffic, sign cookies and tokens, derive further keys ([[HSH-04]]) and defend **hash tables**. If an attacker can predict bucket numbers, they send keys that all land together, and lookups become a linear scan. A keyed hash with a secret per process stops that. Python randomises string hashing for this reason.

#### Example: flood, then defend

```python
import hmac, hashlib
def weak(s):
    return sum(map(ord, s)) % 64

words = [''.join(p) for p in __import__('itertools').permutations('abcde')][:40]
print(len({weak(w) for w in words}))

def keyed(s):
    return hmac.new(b'per-process', s.encode(), hashlib.sha256).digest()[0] % 64

print(len({keyed(w) for w in words}) > 20)
```

```output
1
True
```

All forty anagrams share one bucket under the weak function, and spread out under the keyed one.

> [!watch] A public hash for untrusted keys
> Collisions can be prepared in advance.

### Check yourself

<details class="answer">
<summary>Why must the table's hash key be secret?</summary>

Otherwise the attacker computes colliding inputs.
</details>

<details class="answer">
<summary>Name two uses of a MAC.</summary>

Protecting traffic and signing cookies.
</details>
