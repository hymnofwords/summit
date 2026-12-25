---
id: HSH-02.04
title: "Any length you like: SHAKE, cSHAKE and TupleHash"
level: L4
hard: false
prereqs: []
cues: ["SHAKE", "extendable output function", "cSHAKE", "TupleHash", "ambiguous encoding"]
---

A sponge can squeeze as long as you like: **SHAKE128** and **SHAKE256** are extendable-output functions. **cSHAKE** adds a customisation string, so different uses give unrelated outputs. **TupleHash** hashes a list so that the boundaries between items count.

#### Example: the moving boundary

```python
import hashlib
def bad(*fields):
    return hashlib.sha3_256(''.join(fields).encode()).hexdigest()[:16]

def good(*fields):
    h = hashlib.sha3_256()
    for f in fields:
        h.update(len(f).to_bytes(4, 'big') + f.encode())
    return h.hexdigest()[:16]

print(bad('pay', 'bob', '1', '00') == bad('pay', 'bob', '10', '0'))
print(good('pay', 'bob', '1', '00') == good('pay', 'bob', '10', '0'))
print(hashlib.shake_128(b'seed').hexdigest(8), len(hashlib.shake_128(b'seed').digest(100)))
```

```output
True
False
2562934758924276 100
```

A signature over the first kind of digest covers both payments. Prefix each field with its length, or use TupleHash.

> [!watch] Joining fields before hashing
> Different lists become the same bytes.

### Check yourself

<details class="answer">
<summary>What does a customisation string do?</summary>

Separates uses so their outputs are unrelated.
</details>

<details class="answer">
<summary>How do you make a list unambiguous?</summary>

Encode each item's length.
</details>
