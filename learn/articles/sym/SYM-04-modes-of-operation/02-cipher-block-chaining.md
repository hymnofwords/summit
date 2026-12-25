---
id: SYM-04.02
title: "Cipher block chaining"
level: L4
hard: false
prereqs: [SYM-04.01]
cues: ["CBC mode", "initialisation vector", "bit flipping attack", "error propagation"]
---

**CBC** XORs each plaintext block with the previous ciphertext block before encrypting:
$$C_i = E_K(P_i \oplus C_{i-1}), \quad C_0 = IV$$
Decryption is $P_i = D_K(C_i) \oplus C_{i-1}$. The **IV** must be fresh and unpredictable. A damaged ciphertext block spoils that block and flips matching bits in the next, then the chain recovers.

The formula shows the attack: whoever changes $C_{i-1}$ (or the IV) changes $P_i$ bit for bit.

#### Example: "user" becomes "admin"

```python
def enc(block, key=0x5B):
    return bytes((b * 1 + key) % 256 ^ 0xA7 for b in block)

def dec(block, key=0x5B):
    return bytes(((b ^ 0xA7) - key) % 256 for b in block)

def xor(a, b):
    return bytes(i ^ j for i, j in zip(a, b))

iv = bytes([9, 4, 200, 7, 33, 81, 5, 6])
ct = enc(xor(b'role=usr', iv))
evil = xor(iv, xor(b'role=usr', b'role=adm'))
print(xor(dec(ct), evil))
```

```output
b'role=adm'
```

No key was needed, only knowledge of the original text. The block function is a toy.

> [!watch] A fixed or predictable IV
> Equal starts of messages show, and chosen-plaintext guesses become possible.

> [!watch] Trusting decrypted data
> Check a seal before using it.

### Check yourself

<details class="answer">
<summary>Which plaintext block does flipping a bit of C3 cleanly control?</summary>

Block 4.
</details>

<details class="answer">
<summary>Does CBC decryption need earlier plaintext?</summary>

No, only the previous ciphertext block.
</details>
