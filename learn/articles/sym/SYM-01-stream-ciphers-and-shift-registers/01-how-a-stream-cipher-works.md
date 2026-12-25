---
id: SYM-01.01
title: "How a stream cipher works"
level: L2
hard: false
prereqs: []
cues: ["how does a stream cipher work", "keystream", "synchronous stream cipher", "self-synchronising"]
---

A stream cipher keeps an internal **state**. A **next-state** function updates it and an **output** function turns it into keystream bits. The key, plus a fresh number for each message, sets the starting state. Encryption and decryption are the same XOR.

Two kinds differ in what feeds the state.

| kind | state depends on | flipped bit | lost or added bit |
|---|---|---|---|
| **synchronous** | key only | damages one bit | everything after it is garbage |
| **self-synchronising** | the last few ciphertext bits | damages a short stretch | recovers after that stretch |

The first is what modern ciphers use. Its weakness is the flip side of its strength: an attacker can flip chosen plaintext bits without knowing the key, so add a message seal.

#### Example

```python
def stream(seed, n):
    x, out = seed, []
    for _ in range(n):
        x = (x * 1103515245 + 12345) % 2**31
        out.append(x >> 16 & 255)
    return bytes(out)

def xor(a, b):
    return bytes(i ^ j for i, j in zip(a, b))

c = bytearray(xor(b'PAY 100', stream(9, 7)))
c[4] ^= ord('1') ^ ord('9')
print(xor(c, stream(9, 7)))
```

```output
b'PAY 900'
```

The amount changed and no error appeared. This toy generator is for learning only.

> [!watch] Reusing key and starting number
> The keystream repeats and messages can be pulled apart.

> [!watch] Trusting decryption without a seal
> Edits pass through unnoticed.

### Check yourself

<details class="answer">
<summary>One ciphertext bit is lost in a synchronous cipher. What happens?</summary>

All later plaintext is garbled.
</details>

<details class="answer">
<summary>Why are encrypt and decrypt the same operation?</summary>

XOR with the same keystream undoes itself.
</details>
