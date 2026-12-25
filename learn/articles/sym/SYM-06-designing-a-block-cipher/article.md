## The 60-second version

A secure block cipher is an iterated **keyed pseudorandom permutation** built by repeating a simple, fast round function until every output bit depends unpredictably on every input and key bit. Designers combine **confusion** (non-linear S-boxes or modular additions) and **diffusion** (permutations, MDS matrices, rotations) inside one of four main architectures: **Feistel**, **Substitution–Permutation Network (SPN)**, **Lai–Massey**, or **ARX**. The wide-trail strategy proves low differential and linear probabilities without trusting mystery S-boxes.

## Use this when

- You want to analyze why a cipher resists (or falls to) differential, linear, slide, or related-key attacks.
- You are comparing Feistel (DES, Blowfish, Camellia), SPN (AES, Serpent, PRESENT), Lai–Massey (IDEA), and ARX (ChaCha20, Speck) designs.
- You need to choose a modern symmetric cipher and block size for an actual engineering system.

### Why every step needs a way back

Imagine shuffling sixteen numbered cards according to a fixed seating chart. If you know where each card went, you can put them back. What if two positions are both told to put their card in the same slot?

One card could disappear and two starting arrangements could lead to the same result. A block cipher with a fixed key needs a unique way back for every block. This explains the word permutation in a design description. Reversibility is necessary for decryption and by itself says nothing about secrecy.

## When you're stuck on a problem like this

Inspect the cipher **layer by layer**:

1. **Architecture:** Does decryption need an inverse round function (SPN) or just reversed subkeys (Feistel)?
2. **Non-linearity:** Compute the S-box's **DDT** (differential distribution table) and **LAT** (linear approximation table), or check modular addition carry chains in ARX.
3. **Diffusion / Branch number:** How many S-boxes turn active across two consecutive rounds?
4. **Key schedule:** Are round keys asymmetric (blocking slide attacks), free of equivalent/weak keys, and resistant to related-key differentials?
5. **Round count:** Full diffusion usually takes 2–4 rounds; secure ciphers add a large margin (e.g., AES-128 uses 10 rounds; AES-256 uses 14).

<details class="answer">
<summary>If you put on socks and then shoes, which operation do you undo first?</summary>

Remove the shoes first. A sequence of reversible steps is undone in reverse order because the last step produced the state you currently have. That is why a decryption diagram may look like a reversed schedule.
</details>

## Cheat card

| Family | Decryption cost | Non-linear step | Diffusion step | Famous examples |
|---|---|---|---|---|
| **Feistel** | Identical to encryption (reversed keys) | Round function $F$ (need not be invertible) | Half-block swap + mixing inside $F$ | DES, Blowfish, Twofish, Camellia, KASUMI, Simon |
| **SPN** | Requires inverse S-box & inverse linear layer | Bijective S-box layer | Bit permutation or MDS matrix | AES, Serpent, PRESENT, Kuznyechik |
| **Lai–Massey** | Identical structure with tweaked $\sigma$ | Round function $F(L - R)$ | Group operation combining both halves | IDEA |
| **ARX** | Inverse add/rotate/XOR (or stream mode) | Modular addition ($+$ mod $2^w$) | Bit rotations & XOR | Speck, Salsa20/ChaCha20, TEA/XTEA |

**Default choice in 2026:** Use **AES-GCM** (or **AES-GCM-SIV**) where AES hardware exists; use **ChaCha20-Poly1305** in software-only environments. Never invent a custom block cipher for production data.
