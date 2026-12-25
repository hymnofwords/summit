---
id: SYM-01.03
title: "Linear feedback shift registers"
level: L4
hard: false
prereqs: [SYM-01.02]
cues: ["LFSR", "taps", "primitive polynomial", "maximal period", "Galois LFSR"]
---

A **shift register** is a row of bits. Each step it shifts one place and puts a new bit at the empty end. In an **LFSR** the new bit is the XOR of chosen positions, the **taps**. It is tiny and fast in hardware.

A register of $n$ bits has $2^n - 1$ non-zero states. With taps matching a **primitive polynomial** it visits all of them before repeating (the all-zero state stays zero forever). The **Galois** form XORs the output into several positions at once and suits software.

#### Example: check a 16-bit register

```python
def period(taps, bits=16):
    s, n = 1, 0
    while True:
        bit = 0
        for t in taps:
            bit ^= s >> t & 1
        s = s >> 1 | bit << bits - 1
        n += 1
        if s == 1:
            return n

print(period((0, 2, 3, 5)), 2**16 - 1)
print(period((0, 1)))
```

```output
65535 65535
255
```

The first set of taps reaches the full 65 535. The second is far shorter.

> [!watch] Equating a long period with strength
> An LFSR is linear, so it falls to algebra.

> [!watch] Loading all zeros
> The register never leaves that state.

### Check yourself

<details class="answer">
<summary>Longest period of a 5-bit register?</summary>

31.
</details>

<details class="answer">
<summary>Why are taps chosen from primitive polynomials?</summary>

Only they give the full period.
</details>
