---
id: SYM-01.04
title: "Linear complexity and the Berlekamp–Massey attack"
level: L5
hard: true
prereqs: [SYM-01.03]
cues: ["Berlekamp Massey", "linear complexity", "recover LFSR taps", "nonlinear combiner"]
---

The **linear complexity** of a bit sequence is the length of the shortest LFSR that produces it. The **Berlekamp–Massey** algorithm finds that register from the bits. If the true register has $n$ bits, $2n$ output bits are enough. Then every later bit is known.

It keeps a candidate set of taps. For each new bit it checks the prediction. If wrong, it repairs the taps using the last version that changed the length.

#### Example: steal a register from 32 bits

```python
def bm(s):
    c, b, L, m = [1], [1], 0, 1
    for n in range(len(s)):
        d = s[n]
        for i in range(1, L + 1):
            d ^= c[i] & s[n - i]
        if d:
            t = c[:]
            c += [0] * (len(b) + m - len(c))
            for i, v in enumerate(b):
                c[i + m] ^= v
            if 2 * L <= n:
                L, b, m = n + 1 - L, t, 0
        m += 1
    return c, L

state, out = 0xACE1, []
for _ in range(200):
    out.append(state & 1)
    bit = (state ^ state >> 2 ^ state >> 3 ^ state >> 5) & 1
    state = state >> 1 | bit << 15

c, L = bm(out[:32])
guess = out[:32]
for n in range(32, 200):
    bit = 0
    for i in range(1, L + 1):
        bit ^= c[i] & guess[n - i]
    guess.append(bit)
print(L, guess == out)
```

```output
16 True
```

So real designs add **non-linear** parts: combine several registers with a non-linear function, or let one register clock another. Even these need care, since statistical leaks from the combiner allow further attacks.

> [!watch] Making a longer linear register
> Doubling it only doubles the bits the attacker needs.

> [!watch] XORing two registers
> The result is still linear.

### Check yourself

<details class="answer">
<summary>How many bits break a 64-bit register?</summary>

128.
</details>

<details class="answer">
<summary>What property must a design add?</summary>

Non-linearity.
</details>
