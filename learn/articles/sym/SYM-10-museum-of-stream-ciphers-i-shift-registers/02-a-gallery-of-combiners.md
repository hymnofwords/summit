---
id: SYM-10.02
title: "A gallery of LFSR combiners (Geffe, Summation, Threshold)"
level: L6
hard: false
prereqs: []
cues: ["Geffe generator", "generalized Geffe", "Jennings", "threshold generator", "inner-product", "summation generator", "DNRSG"]
---

Every combiner in this room takes multiple independent LFSRs and tries to hide them behind a Boolean function—without escaping correlation or algebraic attacks.

| Combiner | Combining rule | Linear complexity | Fatal weakness |
|---|---|---|---|
| **Geffe generator** (1973) | $z = (x_1 \land x_2) \oplus (\neg x_1 \land x_3)$ (multiplexer!) | $L_1 L_2 + L_1 L_3 + L_2 L_3$ | **75% correlation** with *both* $x_2$ and $x_3$! |
| **Threshold generator** | Majority of 3 (or $k$) LFSRs | High polynomial in $L_i$ | **75% correlation** with *every* single LFSR (for 3 inputs)! |
| **Generalized Geffe** | Multiple selection LFSRs | Higher degree | Correlation still leaks individual inputs |
| **Jennings generator** | Multiplexer selecting from state taps | Moderate | Weak against divide-and-conquer / known tap attacks |
| **Inner-product generator** | $x_1 y_1 \oplus x_2 y_2 \oplus \dots \oplus x_k y_k$ | High | Correlation-immune up to $k-1$, yet vulnerable to fast correlation/linear attacks for small $k$ |
| **Summation generator** (Rueppel, 1985) | Add $k$ LFSR bits **plus carry memory** $c_t$ | Near-maximum ($\approx$ period) | **2-bit carry attack** (Meier–Staffelbach 1991) & algebraic attacks |
| **DNRSG / Multispeed** | Clock one LFSR faster than another | Complex | Fast correlation & clock-recovery leaks |

### Breaking the Geffe generator in Python

```python
# For learning only: breaks a 3-LFSR Geffe generator in milliseconds via correlation!
def lfsr_gen(seed, taps, n):
    # taps: indices from MSB=0 (Fibonacci shift left/right)
    reg = seed[:]
    out = []
    for _ in range(n):
        out.append(reg[0])
        fb = 0
        for t in taps:
            fb ^= reg[t]
        reg = reg[1:] + [fb]
    return out

def geffe(s1, s2, s3, n):
    x1 = lfsr_gen(s1, [0, 2], n)      # 5-bit LFSR (x^5 + x^2 + 1)
    x2 = lfsr_gen(s2, [0, 1], n)      # 7-bit LFSR (x^7 + x + 1)
    x3 = lfsr_gen(s3, [0, 1], n)      # 6-bit LFSR (x^6 + x + 1)
    return [(x2[i] if x1[i] else x3[i]) for i in range(n)]

def bits_from_int(val, width):
    return [(val >> (width - 1 - i)) & 1 for i in range(width)]

# True secret seeds (never all zeros)
s1_true = bits_from_int(0b10110, 5)
s2_true = bits_from_int(0b1100101, 7)
s3_true = bits_from_int(0b011011, 6)
stream = geffe(s1_true, s2_true, s3_true, 200)

# Brute-force LFSR #2 ALONE (127 tries instead of 31 * 127 * 63 = 248,031!)
best_s2 = max(range(1, 128), key=lambda s: sum(a == b for a, b in zip(lfsr_gen(bits_from_int(s, 7), [0, 1], 200), stream)))
score2 = sum(a == b for a, b in zip(lfsr_gen(bits_from_int(best_s2, 7), [0, 1], 200), stream))

best_s3 = max(range(1, 64), key=lambda s: sum(a == b for a, b in zip(lfsr_gen(bits_from_int(s, 6), [0, 1], 200), stream)))
score3 = sum(a == b for a, b in zip(lfsr_gen(bits_from_int(best_s3, 6), [0, 1], 200), stream))

print(f"True s2={0b1100101:07b}, Recovered={best_s2:07b} (match={score2}/200 = {score2/2:.1f}%)")
print(f"True s3={0b011011:06b},  Recovered={best_s3:06b}  (match={score3}/200 = {score3/2:.1f}%)")
```

```output
True s2=1100101, Recovered=1100101 (match=154/200 = 77.0%)
True s3=011011,  Recovered=011011  (match=152/200 = 76.0%)
```

Once `s2` and `s3` are recovered, finding `s1` takes only 31 more tries—total work: $127 + 63 + 31 = \mathbf{221}$ instead of $248{,}031$!

### Check yourself

<details class="answer">
<summary>Why does the Geffe generator agree with LFSR #2 exactly 75% of the time?</summary>

Half the time $x_1 = 1$, so the output *is* $x_2$ (100% match). The other half $x_1 = 0$, so the output is $x_3$ (matches $x_2$ 50% of the time by chance). Total match: $0.5 \times 1 + 0.5 \times 0.5 = 0.75$.
</details>

<details class="answer">
<summary>What happens when you replace Geffe's multiplexer with a 3-input majority gate (threshold generator)?</summary>

The symmetry actually makes it **even worse** for correlation resistance: **all three** LFSRs individually match the output **75%** of the time!
</details>
