---
id: SYM-10.01
title: "LFSRs, primitive polynomials, Berlekamp-Massey and correlation attacks"
level: L6
hard: true
prereqs: []
cues: ["LFSR", "primitive polynomial", "Berlekamp-Massey", "linear complexity", "correlation attack", "Siegenthaler", "correlation immunity"]
---

A **Linear Feedback Shift Register (LFSR)** shifts an $L$-bit state one step per clock, computing a new feedback bit as the XOR of tapped positions:

$$s_{t+L} = \bigoplus_{i=1}^{L} c_i s_{t+L-i} \pmod 2$$

When its **connection polynomial** $C(x) = 1 + \sum_{i=1}^L c_i x^i$ is **primitive** over $\text{GF}(2)$, any non-zero initial state cycles through all **$2^L - 1$** possible states before repeating!

![Four-bit linear feedback shift register with XOR feedback taps generating a periodic keystream](img/overview.svg)

### Why bare LFSRs collapse: Berlekamp–Massey

The **linear complexity** $\Lambda$ of a sequence is the length of the **shortest LFSR** capable of generating it. The **Berlekamp–Massey algorithm (1969)** recovers that exact shortest LFSR and its tap polynomial in $O(n^2)$ time from just **$2L$ consecutive keystream bits**! Knowing 128 bits of plaintext (a single JSON header!) destroys a 64-bit LFSR immediately.

### Implementing Berlekamp–Massey in Python

```python
# For learning only: Berlekamp-Massey recovers the shortest LFSR from 2L output bits.
def berlekamp_massey(bits):
    n = len(bits)
    c = [1]  # current connection polynomial
    b = [1]  # previous polynomial
    L, m, bb = 0, -1, 1
    for i in range(n):
        d = bits[i]
        for j in range(1, L + 1):
            d ^= c[j] & bits[i - j]
        if d == 1:
            t = c[:]
            shift = i - m
            while len(c) < len(b) + shift:
                c.append(0)
            for j in range(len(b)):
                c[j + shift] ^= b[j]
            if 2 * L <= i:
                L = i + 1 - L
                m = i
                b = t
    return L, c

# Generate 24 bits from a 4-bit LFSR with primitive polynomial x^4 + x + 1:
# s[t+4] = s[t] ^ s[t+1]  (taps at indices 3 and 4 => C(x) = 1 + x^3 + x^4)
state = [1, 0, 0, 1]
seq = []
for _ in range(24):
    seq.append(state[0])
    nxt = state[0] ^ state[1]
    state = state[1:] + [nxt]

L, poly = berlekamp_massey(seq)
print("Sequence (first 16 bits):", "".join(map(str, seq[:16])))
print("Recovered length L:", L, "Connection poly coeffs:", poly)
```

```output
Sequence (first 16 bits): 1001101011110001
Recovered length L: 4 Connection poly coeffs: [1, 0, 0, 1, 1]
```

*(Note the polynomial order: `[1, 0, 0, 1, 1]` encodes $1 + x^3 + x^4$, matching $s_i = s_{i-3} \oplus s_{i-4}$!)*

### Siegenthaler's correlation attack (1985)

To stop Berlekamp–Massey, designers combined $k$ independent LFSRs through a non-linear Boolean combining function $z_t = f(x_{1,t}, x_{2,t}, \dots, x_{k,t})$.

**The fatal trap:** If $f$'s output equals any single input register $x_i$ with probability $p \neq 0.5$ (for example, **75%** in Geffe!), an attacker does **NOT** have to brute-force all $k$ LFSRs together ($2^{L_1 + L_2 + L_3}$)! They simply brute-force **register $i$ alone** ($2^{L_i}$):

- The **true** initial state of LFSR $i$ matches the observed keystream **~75%** of the time.
- Every **wrong** state matches **~50%** of the time!

So complexity drops from **product** ($2^{L_1} \cdot 2^{L_2} \cdot 2^{L_3}$) down to **sum** ($2^{L_1} + 2^{L_2} + 2^{L_3}$)!

> [!why] The correlation-immunity vs non-linearity tradeoff
> Siegenthaler proved you cannot maximize both **non-linearity** and **correlation immunity** simultaneously in a balanced Boolean function of $n$ variables: a $m$-th order correlation-immune balanced function has algebraic degree at most $n - m - 1$. That fundamental theorem forced stream ciphers away from simple LFSR combiners!

### Check yourself

<details class="answer">
<summary>How many consecutive keystream bits does Berlekamp–Massey need to completely recover an L-bit LFSR?</summary>

At most **$2L$ consecutive bits** (for example, 256 bits for a 128-bit LFSR)—a trivial known-plaintext header!
</details>

<details class="answer">
<summary>How does a correlation attack turn multiplying key spaces into adding them?</summary>

If the combiner output agrees with an individual LFSR with probability $p \neq 0.5$, the attacker guesses each correlated LFSR independently and checks statistical agreement with the keystream, cutting work from $2^{L_1 + L_2 + L_3}$ to $2^{L_1} + 2^{L_2} + 2^{L_3}$.
</details>
