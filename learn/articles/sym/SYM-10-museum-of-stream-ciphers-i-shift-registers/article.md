## The 60-second version

A single **Linear Feedback Shift Register (LFSR)** with a primitive polynomial of degree $L$ produces a maximal period of $2^L - 1$, yet **Berlekamp–Massey** recovers the entire LFSR from just **$2L$ output bits**! Designers tried to add non-linearity by **combining** several LFSRs (Geffe, summation, Bluetooth **E0**), **filtering** one LFSR, or **irregularly clocking** them (alternating step, shrinking, self-shrinking, GSM **A5/1** and **A5/2**). Nearly all classic combiners fell to **correlation** and **algebraic** attacks—while modern eSTREAM hardware winners (**Trivium** and **Grain-128AEAD**) combine shift-register ideas with strong non-linear feedback.

## Use this when

- You need to break a weak LFSR combiner using **Berlekamp–Massey** or **Siegenthaler correlation attacks**.
- You are auditing legacy radio/wireless ciphers (**A5/1**, **A5/2**, **E0**, **PKZIP**) or choosing a hardware stream cipher (**Trivium**, **Grain-128AEAD**).
- You want to understand primitive polynomials and linear complexity.

### Reading a register snapshot

A diagram shows five boxes at one instant and another five below them after a clock tick. Has the device acquired five extra storage cells?

Both rows show the same cells at different times. Trace one stored value along its arrow to the next row. The new incoming value occupies the place opened by the shift. Labelling the rows before and after helps distinguish how much information the device currently stores from how many values it has produced over time.

## When you're stuck on a problem like this

Ask these three questions about any shift-register cipher:

1. **Is the output linear over $\text{GF}(2)$?** Run **Berlekamp–Massey** on $2L$ bits—instant total break!
2. **Does the output correlate with one component LFSR ($p \neq 0.5$)?** Attack that register **alone** (divide-and-conquer correlation attack!).
3. **Is the state too small ($< 128$ bits)?** A5/1's 64-bit state falls to time–memory tradeoff rainbow tables in seconds!

<details class="answer">
<summary>A register has eight cells and the diagram shows twelve ticks. How many cells exist after the last tick?</summary>

Still eight. The twelve ticks describe changes over time. You might draw twelve snapshots on paper, but the device reuses the same eight positions as its state evolves.
</details>

## Cheat card

| Design | Era | Core idea | Best attack | Status (2026) |
|---|---|---|---|---|
| **Bare LFSR** | Classical | Primitive feedback polynomial, period $2^L - 1$ | **Berlekamp–Massey** ($2L$ bits!) | **Completely broken** |
| **Geffe generator** | 1973 | 3 LFSRs: $(x_1 \land x_2) \oplus (\neg x_1 \land x_3)$ | Correlation: matches $x_2, x_3$ **75%** of the time! | **Broken** (textbook demo) |
| **Shrinking / Self-shrinking** | 1993–94 | Output $B$ only when $A = 1$ | Correlation / timing leaks / BDD attacks | **Obsolete** |
| **A5/1 (GSM)** | 1987 | 3 LFSRs (19/22/23b), majority clocking | Rainbow tables (Nohl, 2009): **seconds**! | **Broken** |
| **A5/2 (GSM export)** | 1989 | 4th clocking LFSR (weakened) | Barkan–Biham–Keller (2003): **milliseconds**, ciphertext-only | **Banned / Broken** |
| **E0 (Bluetooth BR/EDR)** | 1999 | 4 LFSRs + 2-bit carry FSM (128-bit state) | Lu–Meier–Vaudenay (2005): $2^{38}$ time | **Legacy** (AES-CCM used in LE/SC) |
| **Trivium** (eSTREAM HW) | 2005 | 288-bit state, 3 coupled NLFSRs, 1152 warmup | No full practical break (only weak reduced rounds) | **Sound** HW stream cipher |
| **Grain-128AEAD** (NIST LWC) | 2019 | 128-bit LFSR + 128-bit NLFSR + MAC | No practical break; NIST LWC finalist | **Sound** HW AEAD |
| **PKZIP (ZipCrypto)** | 1990 | 3×32-bit CRC-like words | Biham–Kocher (1994): **12 known bytes**! | **Broken** (use AES-256 ZIP) |
