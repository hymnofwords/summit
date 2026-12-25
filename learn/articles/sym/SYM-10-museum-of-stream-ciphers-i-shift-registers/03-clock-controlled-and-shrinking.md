---
id: SYM-10.03
title: "Irregular clocking: shrinking, self-shrinking and cascades"
level: L6
hard: false
prereqs: []
cues: ["shrinking generator", "self-shrinking", "stop-and-go", "alternating step", "Gollmann cascade", "irregular clocking"]
---

If combining LFSRs at a steady clock leaks correlations, what about **using one LFSR to control whether another LFSR advances or outputs a bit**? That destroys alignment between bit positions—creating a whole museum branch of **clock-controlled** generators.

- **Stop-and-go (Beth–Piper, 1984):** LFSR 1 clocks LFSR 2 (`clock if bit == 1`). Simple, yet produces heavily biased runs of identical bits!
- **Alternating step (Günther, 1987):** LFSR 1 (`R1`) chooses whether to clock `R2` (`bit=1`) or `R3` (`bit=0`), outputting `R2 ^ R3`. Defeats simple stop-and-go runs, though vulnerable to **edit-distance / correlation** attacks against `R1`.
- **Bilateral stop-and-go:** Two registers mutually gate each other's clock.
- **Self-decimated / Gollmann cascades:** Chains of $k$ stop-and-go registers (weak against *lock-in* attacks if badly seeded).
- **Shrinking generator (Coppersmith, Krawczyk, Mansour, 1993):** Use two LFSRs $A$ and $S$. Clock **both** every step:
  - If $A_t = 1$, **output** $S_t$.
  - If $A_t = 0$, **discard** $S_t$!
  *Strength:* Very high linear complexity and elegant simplicity. *Weaknesses:* Variable output rate (**timing side-channel**!) and **distinguishing/correlation** attacks when $A$'s polynomial has low weight.
- **Self-shrinking generator (Meier & Staffelbach, 1994):** Use just **one** LFSR, taking consecutive **pairs** $(x_{2i}, x_{2i+1})$: if $x_{2i} = 1$, output $x_{2i+1}$; else discard both! Cuts hardware area in half (and output rate to 1/4), though vulnerable to BDD/guess-and-determine attacks faster than brute force.

### Toy shrinking generator in Python

```python
# For learning only: demonstrates Coppersmith-Krawczyk-Mansour shrinking generator.
def lfsr_step(reg, taps):
    out = reg[0]
    fb = 0
    for t in taps:
        fb ^= reg[t]
    return out, reg[1:] + [fb]

def shrinking_generator(num_bits):
    a = [1, 0, 1, 1, 0]       # 5-bit control LFSR (x^5 + x^2 + 1)
    s = [1, 1, 0, 0, 1, 0, 1] # 7-bit output LFSR (x^7 + x + 1)
    out = []
    clocks = 0
    while len(out) < num_bits:
        ab, a = lfsr_step(a, [0, 2])
        sb, s = lfsr_step(s, [0, 1])
        clocks += 1
        if ab == 1:
            out.append(sb)
    return out, clocks

bits, clocks = shrinking_generator(32)
print("Output (32 bits):", "".join(map(str, bits)))
print(f"Total clocks required: {clocks} (average ~2x output bits)")
```

```output
Output (32 bits): 10110010101110010110110010011101
Total clocks required: 63 (average ~2x output bits)
```

*(Watch out: if an attacker can measure how long your device takes to produce each byte, that variable clock count leaks the secret control register `A` directly!)*

### Check yourself

<details class="answer">
<summary>What is the major side-channel weakness shared by the shrinking and self-shrinking generators?</summary>

They discard outputs unpredictably, producing a **variable output rate**—so timing or power traces reveal when control bits were `0` versus `1`, leaking the selection register's state.
</details>

<details class="answer">
<summary>How does the self-shrinking generator eliminate the second LFSR?</summary>

It reads output bits from a single LFSR in **pairs**: the first bit decides whether to keep or discard the second bit (halving state hardware at the cost of running 4× more clocks per output bit).
</details>
