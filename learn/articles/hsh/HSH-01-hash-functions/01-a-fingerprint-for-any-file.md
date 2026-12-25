---
id: HSH-01.01
title: "A fingerprint for any file"
level: L2
hard: false
prereqs: []
cues: ["what is a hash", "checksum vs hash", "message digest", "detect changed file"]
---

A **hash function** takes any input and returns a fixed-size output. Same input, same output. Change one bit and about half the output bits change. Names in older books: message digest, fingerprint, one-way hash.

It differs from a **checksum** (catches accidents, easy to fake) and from the hash used in **hash tables** (fast, with no security promise).

#### Example: find the changed file

```python
import hashlib
files = {'a.txt': b'alpha', 'b.txt': b'bravo'}
before = {n: hashlib.sha256(d).hexdigest() for n, d in files.items()}
files['b.txt'] = b'bravo!'
for n, d in files.items():
    print(n, 'changed' if hashlib.sha256(d).hexdigest() != before[n] else 'same')
```

```output
a.txt same
b.txt changed
```

This only helps if the old list of digests is somewhere the attacker cannot rewrite.

> [!watch] Publishing a file and its digest in the same place
> Whoever changes one can change both.

### Check yourself

<details class="answer">
<summary>Can a hash be reversed to the file?</summary>

No.
</details>

<details class="answer">
<summary>Why is a CRC not enough against attackers?</summary>

It is easy to adjust data to keep it.
</details>
