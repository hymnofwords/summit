## The 60-second version

Cryptographic hashing evolved in three acts. **Act 1 (MD family & SHA-0/SHA-1):** Merkle–Damgård ARX designs fell one by one to modular differential cryptanalysis—**MD4** in milliseconds, **MD5** (Wang 2004, **Flame** 2012 forged Microsoft CA cert!), **SHA-0** (2004), and **SHA-1** (**SHAttered**, 2017). **Act 2 (hardened alternatives & block-cipher hashes):** **RIPEMD-160**, **Whirlpool**, **Tiger**, and **PGV/Davies–Meyer/MDC-2**. **Act 3 (modern champions):** **SHA-3/Keccak**'s **sponge construction** (`FIPS 202`, 2015, immune to length extension!) and **BLAKE / BLAKE2 / BLAKE3** (Merkle-tree parallelism at gigabytes per second).

## Use this when

- You encounter an older hash name (**MD2**, **MD4**, **MD5**, **SHA-0**, **SHA-1**, **Snefru**, **Tiger**, **HAVAL**, **RIPEMD-160**, **Whirlpool**) and need its exact security status.
- You want to understand how block ciphers become hash functions (**Davies–Meyer**, **PGV's 12 secure schemes**, **MDC-2**).
- You are choosing between **SHA-256**, **SHA-3**, **BLAKE2**, and **BLAKE3**.

### Why an old checksum still appears

A library catalogue contains an old digest beside every scanned page. A team is moving the scans into a new archive. Should the old field vanish when a new digest is added?

The old value can still help match a scan to a historical catalogue entry. Record the algorithm alongside each value so future readers know how to interpret it. Establish a trusted copy during migration and record a modern digest for future integrity checks. Historical identification and present-day verification serve different purposes.

## When you're stuck on a problem like this

Check three facts:

1. **Collision resistance:** Under **160 bits** or MD/SHA-1 family? Assume **chosen-prefix collisions are broken or dangerously cheap**!
2. **Length extension:** Merkle–Damgård hashes (`MD5`, `SHA-1`, `SHA-256`) allow `H(m || pad || ext)` from `H(m)` alone unless wrapped in **HMAC**! **SHA-3**, **SHA-512/256**, **BLAKE2**, and **BLAKE3** are immune.
3. **Speed vs standards:** Need universal compliance? **SHA-256 / SHA-3-256**. Need raw software throughput? **BLAKE3** (or **BLAKE2b**).

<details class="answer">
<summary>A catalogue records a digest but leaves its algorithm blank. Why is the length alone a poor label?</summary>

Different algorithms can return outputs of the same length. A verifier needs the precise algorithm and the exact bytes covered. Record both so a later reader can repeat the original check unambiguously.
</details>

## Cheat card

| Hash | Year | Digest (bits) | Design | Best collision attack | Status (2026) |
|---|---|---|---|---|---|
| **Snefru / N-Hash / HAVAL** | 1990–92 | 128–256 | Early multi-pass | Practical collisions (Biham–Shamir, Wang) | **Broken** |
| **MD2** | 1989 | 128 | 8-bit S-box ($\pi$) | $2^{63}$ (below birthday); preimage $2^{73}$ | **Deprecated / broken** |
| **MD4** | 1990 | 128 | 3-round ARX | **Milliseconds** (Wang 2004; Dobbertin 1996) | **Completely broken** |
| **MD5** | 1991 | 128 | 4-round ARX | **Seconds**! Chosen-prefix forged CA (**Flame**, 2012) | **BROKEN — never use** |
| **SHA-0** | 1993 | 160 | Merkle–Damgård | Practical (Chabaud–Joux, Wang 2004) | **BROKEN** |
| **SHA-1** | 1995 | 160 | SHA-0 + 1-bit rotate | **SHAttered** (2017); chosen-prefix **SHA-1 is a Shambles** (2020) | **BROKEN** (HMAC-SHA1 only legacy) |
| **RIPEMD-160** | 1996 | 160 | Dual parallel lanes | No full collision (80-bit birthday bound!) | **Legacy** (Bitcoin addresses) |
| **Whirlpool** | 2000 | 512 | AES-like Miyaguchi–Preneel | No full collision | **Sound** (ISO/IEC), slower |
| **Tiger** | 1995 | 192 | 64-bit word S-boxes | Full unweakened; 19/24 rounds attacked | **Legacy** (avoid new use) |
| **SHA-256 / SHA-512** | 2001 | 256 / 512 | Merkle–Damgård (ARX) | No full break (note length extension!) | **Gold standard** (`FIPS 180-4`) |
| **SHA-3 / Keccak** | 2015 | 224–512 | **Sponge** permutation | No break; length-ext. immune | **Gold standard** (`FIPS 202`) |
| **BLAKE2 / BLAKE3** | 2012 / 2020 | 256–512 | HAIFA / Merkle tree (ChaCha) | No break; blazing fast | **Gold standard** for speed |
