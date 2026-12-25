---
id: HSH-01.04
title: "Merkle trees"
level: L4
hard: false
prereqs: [HSH-01.03]
cues: ["Merkle tree", "Merkle root", "inclusion proof", "domain separation"]
---

Hash each item, then hash pairs, then pairs of those, up to one **root**. To prove an item is in the list, give the sibling digests along its path: about $\log_2 n$ of them. A million items need 20.

Leaves and inner nodes must be hashed **differently** (a prefix byte), or an inner node can be presented as an item.

#### Example

```python
import hashlib
def H(b):
    return hashlib.sha256(b).digest()

def build(items):
    levels = [[H(b'\0' + x) for x in items]]
    while len(levels[-1]) > 1:
        row = levels[-1] + levels[-1][-1:] * (len(levels[-1]) % 2)
        levels.append([H(b'\1' + row[i] + row[i + 1]) for i in range(0, len(row), 2)])
    return levels

def proof(levels, i):
    out = []
    for row in levels[:-1]:
        row = row + row[-1:] * (len(row) % 2)
        out.append(row[i ^ 1])
        i //= 2
    return out

def verify(item, i, path, root):
    h = H(b'\0' + item)
    for sib in path:
        h = H(b'\1' + (sib + h if i & 1 else h + sib))
        i //= 2
    return h == root

items = [b'entry %d' % i for i in range(1000)]
lv = build(items)
p = proof(lv, 613)
print(len(p), verify(items[613], 613, p, lv[-1][0]), verify(b'fake', 613, p, lv[-1][0]))
```

```output
10 True False
```

Duplicating a lone last node, as here, lets two different lists share a root in some designs; published standards define the odd case more carefully.

> [!watch] Same hashing for leaves and nodes
> A forged "item" can be an inner node.

### Check yourself

<details class="answer">
<summary>Proof length for 1024 items?</summary>

10 digests.
</details>

<details class="answer">
<summary>What must the verifier already trust?</summary>

The root.
</details>
