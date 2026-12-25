---
id: SYM-09.04
title: "MMB, CA-1.1 and Skipjack"
level: L5
hard: false
prereqs: []
cues: ["MMB", "CA-1.1", "Skipjack", "unbalanced Feistel", "Rule A", "Rule B", "Clipper", "impossible differential"]
---

These three designs showcase unusual structures—32-bit multiplication, cellular automata, and an asymmetric **unbalanced Feistel network** designed by the NSA.

### MMB (Modular Multiplication based Block cipher, Daemen, Govaerts, Vandewalle, 1993)
- **Block / Key:** 128-bit block, 128-bit key, 6 rounds.
- **Idea:** Replace IDEA's 16-bit multiplication mod $2^{16}+1$ with 32-bit multiplication mod **$2^{32}-1$** (`0xFFFFFFFF`).
- **Best attack:** Biham found differential attacks against early MMB (`1.0`); Daemen tweaked constants (`2.0`), though the cipher was abandoned in favor of **Rijndael/AES** (by the same lead designer, Joan Daemen!).
- **Lesson:** Composite moduli like $2^{32}-1$ leak factors cleanly compared to primes.

### CA-1.1 (Howard Gutowitz, 1993)
- **Block / Key:** 64-bit block, 128-bit key (early cellular automata block cipher).
- **Idea:** Use reversible/non-linear **1D cellular automaton** rules (`Rule 30` / local neighborhood transforms) for mixing.
- **Best attack:** Quickly broken by differential/backward tracing analysis; showed naive cellular rules lack full block diffusion and uniform differential properties.
- **Status:** **Obsolete / broken.**

### Skipjack (NSA, 1993; declassified June 1998)
- **Block / Key / Rounds:** **64-bit block**, **80-bit key**, **32 rounds**.
- **Structure:** **Unbalanced Feistel network** splitting 64 bits into four 16-bit words `(w1, w2, w3, w4)`.
- **Core idea:** Alternates **8 rounds of Rule A**, **8 rounds of Rule B**, **8 rounds of Rule A**, and **8 rounds of Rule B** (`A-B-A-B`), calling a 4-round mini-Feistel `G` permutation powered by a single fixed 8-bit `F-table` S-box!
- **Key schedule:** Astonishingly simple—just **cycles straight through the 10 key bytes** (`cv[0..9]`) sequentially with no round constants or mixing!
- **Best attack:** Just weeks after declassification in 1998, Biham, Biryukov & Shamir discovered **impossible differential cryptanalysis** and broke **31 out of 32 rounds** (just 1 round short of the full cipher!). Full 32-round Skipjack remains unbroken theoretically beyond brute force, though its **80-bit key** and **64-bit block** make it completely obsolete today.
- **Fate:** Remembered from the **Clipper chip** controversy (see [[CRY-08.02]]). `FIPS 185` withdrawn; **avoid** for any real security.

### Skipjack's Rule A vs Rule B at a glance

```text
Rule A (rounds 1-8, 17-24):
  w1' = G(w1) ^ w4 ^ counter
  w2' = G(w1)
  w3' = w2
  w4' = w3

Rule B (rounds 9-16, 25-32):
  w1' = w4
  w2' = G(w1)
  w3' = w1 ^ w2 ^ counter
  w4' = w3
```

Notice the **exact 16-bit `G` call** reads only **one** word (`w1`) and updates two outputs—meaning each round shifts the 4-word ring slowly, which is why **impossible differentials** spanned **24+ rounds** before colliding!

### Check yourself

<details class="answer">
<summary>What famous cryptanalytic technique was invented immediately after Skipjack was declassified in 1998?</summary>

**Impossible differential cryptanalysis** (Biham, Biryukov, and Shamir), which broke **31 of Skipjack's 32 rounds** by exploiting probability-0 transitions across the Rule A / Rule B boundary.
</details>

<details class="answer">
<summary>Why is Skipjack obsolete today even though all 32 rounds resisted the 1998 attack?</summary>

An **80-bit key** is below modern 128-bit security floors, and a **64-bit block** is vulnerable to Sweet32 birthday collisions.
</details>
