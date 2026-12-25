---
id: SYM-02.04
title: "Key length, S-boxes and the final verdict"
level: L4
hard: false
prereqs: [SYM-02.03]
cues: ["DES key length", "DES cracker", "S-box design criteria", "is DES secure"]
---

Critics argued from the start that $2^{56}$ keys were too few. In 1998 a purpose-built public machine found a DES key in days. The algorithm itself had not fallen: brute force had.

The **S-boxes** follow published rules. No output bit is close to a linear function of the inputs. Each row contains every value 0 to 15 once. Changing one input bit changes at least two output bits.

#### Example: check two rules on the first S-box

```python
s = 'E4D12FB83A6C59070F74E2D1A6CB953841E8D62BFC973A50FC8249175B3EA06D'
def box(x):
    row, col = (x >> 4 & 2) | (x & 1), x >> 1 & 15
    return int(s[row * 16 + col], 16)

print(all(len(set(s[r * 16:r * 16 + 16])) == 16 for r in range(4)))
print(min(bin(box(x) ^ box(x ^ 1 << b)).count('1') for x in range(64) for b in range(6)))
```

```output
True
2
```

**Verdict then:** well designed, key marginal. **Now:** withdrawn in 2005. Three-key triple DES was disallowed for new encryption after 2023 (checked December 2026). Its 64-bit block is also a problem: after a few billion blocks under one key, repeats start to leak.

> [!watch] Using triple DES in new work
> Use AES.

### Check yourself

<details class="answer">
<summary>What broke DES in practice?</summary>

Searching all keys.
</details>

<details class="answer">
<summary>Why is a 64-bit block a risk?</summary>

Ciphertext blocks start repeating after about 2^32 blocks.
</details>
