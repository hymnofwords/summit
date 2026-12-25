---
id: SYM-05.03
title: "AES-GCM from the inside"
level: L6
hard: true
prereqs: [SYM-05.02]
cues: ["GCM", "GHASH", "nonce reuse", "forbidden attack", "GF(2^128)"]
---

GCM is **counter mode** plus **GHASH**. GHASH treats the associated data, ciphertext and lengths as coefficients of a polynomial in a secret value $H = E_K(0)$, computed in $GF(2^{128})$. The result is XORed with an encryption of the nonce block to give the tag.

Under one key, a **repeated nonce** does two kinds of damage. The keystream repeats, so plaintexts XOR together. And the two tags share the same mask, so XORing them leaves a polynomial equation in $H$. Solve it and you can forge.

Limits: a 96-bit nonce is standard; with random nonces, change the key well before $2^{32}$ messages. Short tags are much weaker than their length suggests.

#### Example: recover H in a toy field

One block, in $GF(2^8)$ in place of $GF(2^{128})$:

```python
def mul(a, b):
    out = 0
    while b:
        if b & 1:
            out ^= a
        a = a << 1 ^ (0x11B if a & 0x80 else 0)
        b >>= 1
    return out

H, mask = 0x9D, 0x4E
def tag(c):
    return mul(c, H) ^ mask

c1, c2 = 0x21, 0x7A
diff_t, diff_c = tag(c1) ^ tag(c2), c1 ^ c2
found = next(h for h in range(256) if mul(diff_c, h) == diff_t)
found_mask = tag(c1) ^ mul(c1, found)
print(found == H, (mul(0x55, found) ^ found_mask) == tag(0x55))
```

```output
True True
```

The mask cancelled, leaving one unknown. The last line forges a tag for a ciphertext never sent.

> [!watch] A nonce counter that resets
> Saved state, restored backups and cloned machines all repeat it.

### Check yourself

<details class="answer">
<summary>What leaks besides plaintext when a GCM nonce repeats?</summary>

Information that yields the authentication key.
</details>

<details class="answer">
<summary>What field does GHASH use?</summary>

GF(2^128).
</details>
