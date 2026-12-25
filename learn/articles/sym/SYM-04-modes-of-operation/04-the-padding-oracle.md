---
id: SYM-04.04
title: "The padding oracle"
level: L5
hard: true
prereqs: [SYM-04.03]
cues: ["padding oracle attack", "CBC padding", "PKCS7", "valid or invalid error"]
---

A server decrypts CBC and answers "bad padding" differently from other errors. That one bit reveals the whole message.

Attack one block $C$. Send a made-up previous block $R$ followed by $C$. The server computes $D(C) \oplus R$ and checks its padding. Try all 256 values of the last byte of $R$ until the padding is accepted: then the last byte of $D(C) \oplus R$ is very likely 1, so $D(C)$'s last byte is $R \oplus 1$. Set the tail to decrypt as 2 2, then 3 3 3, and walk leftward. XOR with the real previous block gives the plaintext.

#### Example: decrypt with only yes or no

```python
def dec(block):
    return bytes(((b ^ 0x3C) - 101) % 256 for b in block)

def enc(block):
    return bytes((b + 101) % 256 ^ 0x3C for b in block)

iv = bytes(range(8))
secret = b'PIN=42\x02\x02'
c = enc(bytes(a ^ b for a, b in zip(secret, iv)))

def oracle(prev, block):
    p = bytes(a ^ b for a, b in zip(dec(block), prev))
    n = p[-1]
    return 1 <= n <= 8 and p.endswith(bytes([n]) * n)

found = [0] * 8
for pad in range(1, 9):
    pos = 8 - pad
    r = bytearray(8)
    for j in range(pos + 1, 8):
        r[j] = found[j] ^ pad
    for g in range(256):
        r[pos] = g
        if oracle(r, c):
            if pad == 1:
                r[pos - 1] ^= 1
                real = oracle(r, c)
                r[pos - 1] ^= 1
                if not real:
                    continue
            found[pos] = g ^ pad
            break
print(bytes(a ^ b for a, b in zip(found, iv)))
```

```output
b'PIN=42\x02\x02'
```

At most 256 questions a byte. The repair: authenticate the ciphertext and check the seal **before** looking at padding, or use an authenticated mode.

> [!watch] Hiding the error text only
> Timing differences leak the same bit.

### Check yourself

<details class="answer">
<summary>About how many queries decrypt a 16-byte block at worst?</summary>

About 4096.
</details>

<details class="answer">
<summary>What is the real fix?</summary>

Verify integrity first.
</details>
