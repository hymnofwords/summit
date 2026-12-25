---
id: HSH-02.03
title: "The sponge and SHA-3"
level: L5
hard: true
prereqs: [HSH-02.02]
cues: ["SHA-3 algorithm", "Keccak", "rate and capacity", "sponge construction"]
---

SHA-3 keeps a state of 1600 bits, split into the **rate** (touched by input and output) and the **capacity** (never touched directly). **Absorb:** XOR a block into the rate and permute. **Squeeze:** read the rate, permute, read more. SHA3-256 uses a rate of 136 bytes and a capacity of 512 bits. The hidden capacity is why length extension fails.

The permutation, **Keccak**, repeats five steps 24 times: theta (mix columns), rho (rotate lanes), pi (move lanes), chi (the non-linear step) and iota (add a round constant).

#### Example: SHA3-256, checked against the library

```python
import hashlib
M = (1 << 64) - 1
def rol(v, n):
    n %= 64
    return (v << n | v >> 64 - n) & M

def keccak(a):
    lfsr = 1
    for _ in range(24):
        c = [a[x] ^ a[x + 5] ^ a[x + 10] ^ a[x + 15] ^ a[x + 20] for x in range(5)]
        a = [v ^ c[(i + 4) % 5] ^ rol(c[(i + 1) % 5], 1) for i, v in enumerate(a)]
        x, y, cur = 1, 0, a[1]
        for t in range(24):
            x, y = y, (2 * x + 3 * y) % 5
            cur, a[x + 5 * y] = a[x + 5 * y], rol(cur, (t + 1) * (t + 2) // 2)
        a = [a[i] ^ ~a[(i + 1) % 5 + i - i % 5] & a[(i + 2) % 5 + i - i % 5] for i in range(25)]
        for j in range(7):
            lfsr = (lfsr << 1 ^ (lfsr >> 7) * 0x71) % 256
            if lfsr & 2:
                a[0] ^= 1 << (1 << j) - 1
    return a

def sha3_256(msg):
    rate = 136
    pad = bytearray(msg) + bytearray(rate - len(msg) % rate)
    pad[len(msg)] ^= 0x06
    pad[-1] ^= 0x80
    state = [0] * 25
    for o in range(0, len(pad), rate):
        for i in range(rate // 8):
            state[i] ^= int.from_bytes(pad[o + 8 * i:o + 8 * i + 8], 'little')
        state = keccak(state)
    return b''.join(v.to_bytes(8, 'little') for v in state[:4])

print(all(sha3_256(bytes(n)) == hashlib.sha3_256(bytes(n)).digest() for n in (0, 5, 135, 136, 300)))
```

```output
True
```

> [!watch] Treating SHA-3 as SHA-2 with a new name
> The structure and properties differ.

### Check yourself

<details class="answer">
<summary>Which part of the state is never output directly?</summary>

The capacity.
</details>

<details class="answer">
<summary>Which step is non-linear?</summary>

chi.
</details>
