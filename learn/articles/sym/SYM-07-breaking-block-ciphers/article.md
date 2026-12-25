## The 60-second version

Modern symmetric cryptanalysis replaces blind brute force with **statistical leaks** that survive across cipher rounds. **Differential cryptanalysis** tracks how input differences ($\Delta P$) propagate to output differences ($\Delta C$) across chosen plaintext pairs. **Linear cryptanalysis** (Matsui) finds biased parity equations between plaintext, ciphertext, and key bits from known plaintexts alone. Later families—**boomerang**, **impossible differential**, **integral/square**, **slide**, **meet-in-the-middle**, **biclique**, and **algebraic** attacks—squeeze even more rounds, while **side-channel attacks** bypass the math entirely via timing or power leaks.

## Use this when

- You are reading a cryptanalysis paper quoting data/time/memory complexities like "$2^{43}$ KP" or "$2^{47}$ CP".
- You need to distinguish a **theoretical break** (faster than brute force by a tiny factor, e.g., biclique on AES-128 at $2^{126.1}$) from a **practical break** (FEAL-4, DES, weak S-boxes).
- You want to verify how last-round subkey recovery works on a toy cipher.

### Reading a retirement notice

A course archive mentions an old cipher that a software library has retired. A student asks whether every old document must now be unreadable. Which two questions have become tangled together?

Being able to read historical records and choosing protection for new records are separate decisions. An archive may need a controlled migration plan while new documents use a supported format. A useful inventory records the format, the responsible owner and whether a verified copy exists in the replacement format.

## When you're stuck on a problem like this

Pick the attack family matching what the attacker controls and what leaks:

1. **Can choose pairs $(P, P \oplus \Delta P)$?** Try **differential**, **impossible differential**, **boomerang**, or **integral/square**.
2. **Only have random $(P, C)$ pairs?** Try **linear cryptanalysis** or **slide** (if round keys repeat).
3. **Can query related keys $(K, K \oplus \Delta K)$?** Check **related-key differentials** (deadly against weak key schedules like TEA/WEP).
4. **Cipher has a clean algebraic structure or small S-boxes?** Check **algebraic / interpolation** attacks.
5. **Implementation runs on real hardware?** Check **cache-timing**, **power analysis (DPA)**, and **fault injection**.

<details class="answer">
<summary>A headline announces a research result. What should an archivist record before changing a catalogue label?</summary>

Record the publication, the exact version discussed, its date and the relevant standards body's guidance. A headline alone rarely identifies the precise object on display. Historical provenance and a current use recommendation belong in separate fields.
</details>

## Cheat card

| Attack | Model | Core signal | Landmark result |
|---|---|---|---|
| **Differential** (Biham–Shamir) | Chosen plaintext (CP) | $\Pr[\Delta X \to \Delta Y] = p \gg 2^{-n}$ | Full DES: $2^{47}$ CP; FEAL-4: ~20 CP |
| **Linear** (Matsui) | Known plaintext (KP) | $\Pr[\langle a,P\rangle \oplus \langle b,C\rangle = \langle c,K\rangle] = \tfrac12 + \varepsilon$ | Full DES: $2^{43}$ KP (1993) |
| **Boomerang** (Wagner) | Adaptive CP/CC (ACPC) | Glue two short differentials $p$ and $q$ ($p^2 q^2$) | Breaks reduced AES, KASUMI, full COCONUT98 |
| **Impossible diff.** | Chosen plaintext (CP) | Eliminate keys matching a **probability-0** trail | 7-round AES-128, 31-round Skipjack |
| **Integral / Square** | Chosen plaintext (CP) | XOR sum over structured active sets = 0 | 6-round AES (Square, 1997) |
| **Slide** (Biryukov–Wagner) | KP / CP | Self-similarity of identical round functions | Breaks TREYFER, reduced DES-X/Feistel |
| **Biclique / MITM** | Various | Split cipher + independent biclique rounds | Full AES-128: $2^{126.1}$ (theoretical only!) |
| **Algebraic** | Few KP | Solve sparse polynomial system (XL / Gröbner) | Theoretical threat to low-degree ciphers |
| **Side-channel** | Physical access | Timing, cache hits, power traces, EM, faults | Breaks constant-time-free AES in milliseconds |
