## The 60-second version

Between DES (1977) and AES (2001)—and into the IoT era—cryptographers built dozens of block ciphers exploring every design trick imaginable: mixed arithmetic (**IDEA**), key-dependent S-boxes (**Blowfish**, **Twofish**), data-dependent rotations (**RC5**, **RC6**), bitsliced SPNs (**Serpent**), cellular automata (**CA-1.1**), provable nested Feistels (**MISTY1/KASUMI**), and ultra-tiny hardware/ARX designs (**PRESENT**, **Simon**, **Speck**). Most **64-bit** designs are retired due to **Sweet32**, and several early designs fell to differential or related-key breaks—but **Twofish**, **Serpent**, and **Camellia** remain unbroken mathematically, while **Blowfish** lives on inside **bcrypt**.

## Use this when

- You encounter an unfamiliar legacy, telecom, regional, or lightweight cipher name in a codebase, audit, CTF, or RFC.
- You need to know **immediately** whether a cipher is broken, limited by a 64-bit block, or still cryptographically sound.
- You want concrete implementation references (**IDEA**, **Blowfish**, **RC5**, **TEA** related-key flaw).

### Comparing two museum cards

One exhibit lists a block size in bits. Another lists a key size in bytes. Before comparing the numbers, ask which objects those labels measure.

Block size tells you how much data enters one block operation. Key size describes the secret input. Convert bytes to bits by multiplying by eight, then place like quantities in the same column. Include the date and intended platform too. A design for a small historical device may reflect very different engineering constraints.

## When you're stuck on a problem like this

Check three facts first:

1. **Block size:** 64 bits? Assume **Sweet32** birthday limits ($\approx 32$ GB max)—avoid for new encryption!
2. **Era & pedigree:** Pre-1992 (before public differential/linear cryptanalysis)? Almost certainly vulnerable (Lucifer, Madryga, NewDES, RC2, FEAL).
3. **Key schedule & rotations:** Weak/related keys (TEA, GOST 28147-89, KASUMI, RC2) or cache-timing table lookups (Blowfish)?

<details class="answer">
<summary>A museum card says 64-bit blocks. How many bytes should you draw in a single row?</summary>

Draw eight bytes. Each byte accounts for eight bits. Keep any key information on a separate line so the drawing shows the width of one data block without implying a particular key length.
</details>

## Cheat card

| Cipher | Year | Block / Key (bits) | Structure | Status (2026) |
|---|---|---|---|---|
| **Lucifer / Madryga / NewDES** | 1971–85 | 64–128 / 64–128 | Early SPN/Feistel | **Broken — history only** |
| **RC2 / LOKI89–91 / Khufu** | 1987–91 | 64 / 40–512 | Feistel | **Legacy / broken** |
| **IDEA** | 1991 | 64 / 128 | Lai–Massey | **Avoid** (64-bit block, weak keys; patent expired 2012) |
| **Skipjack** | 1993 | 64 / 80 | Unbalanced Feistel | **Avoid** (80-bit key, 64-bit block; declassified 1998) |
| **GOST 28147-89 (Magma)** | 1989 | 64 / 256 | 32-round Feistel | **Avoid** (64-bit block, related-key/reflection flaws) |
| **CAST-128 / CAST-256** | 1996–98 | 64 / 128 (or 128 / 256) | Feistel | CAST-128: **Avoid** (64b); CAST-256: unbroken, unused |
| **Blowfish** | 1993 | 64 / 32–448 | 16-round Feistel | **Avoid** for bulk encryption (Sweet32); **bcrypt** lives on |
| **SAFER / MISTY1 / KASUMI** | 1993–99 | 64 / 64–128 | SPN / Nested Feistel | **Avoid** (KASUMI broken w/ related keys; 64-bit block) |
| **RC5 / RC6** | 1994–98 | 32–128 / var | ARX w/ data rotations | RC5: legacy; RC6: unbroken AES finalist, patent expired |
| **Twofish / Serpent** | 1998 | 128 / 128–256 | Feistel / SPN | **Sound** AES finalists; rare outside VeraCrypt/OpenPGP |
| **Camellia** | 2000 | 128 / 128–256 | Feistel (FL/FL⁻¹) | **Sound** ISO/CRYPTREC standard; AES-class strength |
| **PRESENT / Simon / Speck** | 2007–13 | 32–128 / 64–256 | Lightweight SPN/Feistel/ARX | **Specialized** IoT; ISO/IEC (PRESENT), Ascon preferred for new AEAD |
| **TEA / XTEA** | 1994–97 | 64 / 128 | 64-round ARX Feistel | **Avoid** (TEA has 2-bit related-key flaw; 64-bit block) |
