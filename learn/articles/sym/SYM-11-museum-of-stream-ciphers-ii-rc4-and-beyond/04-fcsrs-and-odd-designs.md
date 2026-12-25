---
id: SYM-11.04
title: "Carry registers (FCSRs) and odd historical designs"
level: L6
hard: false
prereqs: []
cues: ["FCSR", "2-adic", "carry register", "Pless", "cellular automata", "Rule 30", "1/p generator", "crypt(1)"]
---

Besides LFSRs and ARX, cryptographers explored several fascinating detours—some illuminating rich algebra, others falling apart fast!

### FCSRs (Feedback with Carry Shift Registers — Klapper & Goresky, 1993)
- **Idea:** Exactly like an LFSR, except taps are summed with **integer addition + a carry register $m$** instead of XOR!
- **Algebra:** Governed by **2-adic numbers** and a **connection integer** $q = 1 - \sum c_i 2^i$. Maximal period occurs when $q$ is prime and $2$ is a primitive root mod $q$ (period $q - 1$).
- **Attack:** Just as Berlekamp–Massey breaks LFSRs from $2L$ bits, the **2-adic rational approximation algorithm** breaks bare FCSRs in polynomial time! Non-linear combinations (`F-FCSR` in eSTREAM) faced cryptanalytic breaks in 2008.

### Odd historical designs

| Generator | Idea | Fatal flaw / Fate |
|---|---|---|
| **Pless (1977)** | 8 LFSRs paired through J–K flip-flops with cycling selector | Vulnerable to divide-and-conquer attacks (Rubin 1979) |
| **Cellular Automata (`Rule 30`)** | Wolfram (1985): 1D automaton $s_i' = s_{i-1} \oplus (s_i \lor s_{i+1})$ | Broken by Meier & Staffelbach (1991) using known outputs |
| **$1/p$ generator (Blum–Blum–Shub ancestor)** | Output binary expansion digits of $1/p$ (or $b/p$) | Completely predictable from $O(\log p)$ digits via continued fractions! |
| **Unix `crypt(1)`** | Rotor-like machine (similar to 1-rotor Enigma!) | Trivial ciphertext-only break in seconds; long dead |

### Worked FCSR trace in Python (seeing the carry register in action!)

Take connection integer $q = 19$ ($2$ is a primitive root mod $19$, so maximal period is **$q - 1 = 18$**!). Writing $q + 1 = 20 = 2^2 + 2^4$ gives feedback taps at indices matching the binary expansion of `q + 1`:

```python
# For learning only: tiny 4-bit FCSR with connection integer q = 19 (period = 18).
# Recurrence: sigma = sum(q_i * a_{t-i}) + carry;  a_t = sigma % 2;  carry = sigma // 2
taps = [0, 1, 0, 1]  # q = 2*0 + 4*1 + 8*0 + 16*1 - 1 = 19  (for q + 1 = 20 = 4 + 16)
state = [1, 0, 0, 1]
carry = 0
out = []
for _ in range(20):
    out.append(state[0])
    sigma = sum(t * s for t, s in zip(taps, reversed(state))) + carry
    new_bit = sigma & 1
    carry = sigma >> 1
    state = state[1:] + [new_bit]

print("FCSR output (20 bits):", "".join(map(str, out)))
print("Compare 1/19 period:   18 bits before repeating")
```

```output
FCSR output (20 bits): 10011110101100001010
Compare 1/19 period:   18 bits before repeating
```

*(Note the striking algebraic duality: the output bit sequence of an FCSR with connection integer $q$ is literally the reversed **2-adic expansion** of a rational fraction $-p/q$ — which is why 2-adic rational approximation breaks a bare FCSR just as swiftly as Berlekamp–Massey breaks an LFSR!)*

### Why `Rule 30` still matters (just NOT for crypto!)

Stephen Wolfram's `Rule 30` cellular automaton produces astonishingly chaotic patterns from a single `1` cell—making it famous in mathematics and even used briefly in *Mathematica*'s non-crypto RNG. Yet chaos ≠ cryptography: **Meier & Staffelbach (1991)** exploited the asymmetric linearity in $s_{i-1} \oplus (s_i \lor s_{i+1})$ (notice flipping $s_{i-1}$ always flips $s_i'$ unconditionally!) to solve backwards for the initial state cleanly.

### Check yourself

<details class="answer">
<summary>What mathematical tool plays the role of Berlekamp–Massey against a bare FCSR?</summary>

The **2-adic rational approximation** algorithm (extended Euclidean-style algorithm over 2-adic integers), recovering the connection integer $q$ and initial state from $O(\log q)$ bits.
</details>

<details class="answer">
<summary>Why is the $1/p$ decimal/binary expansion generator trivially broken?</summary>

Because $1/p$ is a rational number with bounded denominator $p$; observing roughly $2 \log_2 p$ consecutive bits lets an attacker recover the exact fraction $a/p$ uniquely via continued fractions / rational reconstruction.
</details>
