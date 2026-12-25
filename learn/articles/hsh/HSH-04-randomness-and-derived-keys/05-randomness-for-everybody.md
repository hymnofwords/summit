---
id: HSH-04.05
title: "Randomness for everybody"
level: L5
hard: false
prereqs: [HSH-04.04]
cues: ["randomness beacon", "commit and reveal", "verifiable random function", "fair lottery"]
---

Sometimes the number must be public and provably fair. A **beacon** publishes signed random values on a schedule. A group can use **commit and reveal**: everyone commits to a number, then opens it, and the sum or XOR is the result. The weakness: the **last** to reveal sees the outcome and can refuse. A **verifiable random function** gives an output plus a proof that it came from a certain key and input, with no freedom to choose.

#### Example: the last player cheats

```python
import hashlib
def commit(v, salt):
    return hashlib.sha256(salt + v.to_bytes(4, 'big')).hexdigest()

a, b = 1111, 2222
promises = [commit(a, b'sa'), commit(b, b'sb')]
result = a ^ b
reveals = result % 2 == 0
print(result % 2, 'B reveals' if reveals else 'B stays silent')
print(promises[1] == commit(b, b'sb'))
```

```output
1 B stays silent
True
```

B could not change the number, only choose whether it counts. Repairs: fines for silence, secret sharing so others can open it, or delay functions.

> [!watch] Assuming commit and reveal is fair
> Refusing to reveal is a choice too.

### Check yourself

<details class="answer">
<summary>Who has the advantage in commit and reveal?</summary>

The last to reveal.
</details>

<details class="answer">
<summary>What does a VRF's proof show?</summary>

That the output was computed correctly for that key and input.
</details>
