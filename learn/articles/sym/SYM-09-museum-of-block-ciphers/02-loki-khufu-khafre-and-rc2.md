---
id: SYM-09.02
title: "LOKI, Khufu, Khafre and RC2"
level: L5
hard: false
prereqs: []
cues: ["LOKI89", "LOKI91", "Khufu", "Khafre", "RC2", "40-bit export", "related-key"]
---

These late-1980s and early-1990s designs tried to beat DES with bigger S-boxes, algebraic functions over $\text{GF}(2^{12})$, or variable-length keys—and taught sharp lessons about key schedules and export politics.

### LOKI89 and LOKI91 (Brown, Pieprzyk, Seberry, 1990–1991)
- **Block / Key:** 64-bit block, 64-bit key, 16-round Feistel.
- **Idea:** DES-like Feistel using a single 12-to-8-bit S-box built from **polynomial cubing** in $\text{GF}(2^{12})$ ($x^3 \bmod \text{irreducible}$).
- **Best attack:** Biham & Shamir quickly broke **LOKI89** ($2^{24}$ chosen plaintexts) and found a complementation/self-similarity weakness. **LOKI91** tweaked the S-box and added key rotation, eliminating trivial breaks—yet Knudsen broke LOKI91 faster than brute force using a chosen-key/related-key attack.
- **Status:** **Obsolete.** A 64-bit block and 64-bit key offer zero modern margin.

### Khufu and Khafre (Ralph Merkle, 1990)
- **Block / Key:** 64-bit block, 512-bit key (Khufu) or 64/128-bit key (Khafre), 16–32 rounds.
- **Idea:** Very fast software **octet-oriented Feistel** using **large 8-to-32-bit S-boxes**. **Khufu** kept the S-box *secret and key-dependent*; **Khafre** used fixed public random S-boxes.
- **Best attack:** Biham & Shamir broke 16-round **Khafre** using just **1,500 chosen plaintexts** (differential cryptanalysis), showing fixed random tables aren't automatically safe. Khufu (16 rounds) resisted basic differential attacks longer because its S-boxes were hidden, though Gilbert & Chauvaud broke 16-round Khufu with $2^{43}$ chosen plaintexts.
- **Status:** **Obsolete** (64-bit block, legacy history).

### RC2 (Ron Rivest, 1987 / leaked 1996)
- **Block / Key:** 64-bit block, variable 8–1024-bit key (often **crippled to 40 bits** for US export!).
- **Idea:** Originally a proprietary secret cipher ("Ron's Code 2") built for Lotus Notes, anonymously posted to Usenet in 1996. Uses 16 `MIXING` rounds (ARX + bit masks) interleaved with 2 `MASHING` rounds indexing into the expanded key table.
- **Best attack:** Knudsen, Rijmen, Rivest & Wagner (1998) broke full RC2 with a **related-key attack** using $2^{34}$ chosen plaintexts. Worse, 40-bit export RC2 was brute-forced in hours!
- **Status:** **Broken / deprecated** (still lurks in ancient S/MIME, PKCS#12 `.pfx` files—always migrate away!).

### Side-by-side summary table

| Cipher | Year | Block / Key (bits) | Structure / S-boxes | Best known attack | Status |
|---|---|---|---|---|---|
| **LOKI89** | 1990 | 64 / 64 | 16-rd Feistel, $\text{GF}(2^{12})$ $x^3$ S-box | Differential ($2^{24}$ CP) + complementation | **Broken** |
| **LOKI91** | 1991 | 64 / 64 | Tweaked LOKI89 + key rotation | Related-key / chosen-key (Knudsen) | **Obsolete** |
| **Khufu** | 1990 | 64 / 512 | 16–32 rd Feistel, **secret** 8→32-bit S-box | Differential on 16-rd ($2^{43}$ CP) | **Obsolete** |
| **Khafre** | 1990 | 64 / 64–128 | 16–32 rd Feistel, **public** 8→32-bit S-box | Differential on 16-rd (**1,500 CP!**) | **Broken** |
| **RC2** | 1987 | 64 / 8–1024 (40 exp) | 16 `MIXING` + 2 `MASHING` ARX rounds | Related-key ($2^{34}$ CP); 40-bit brute force | **Broken / deprecated** |

### Three lasting design lessons from these ciphers

1. **Key-dependent S-boxes trade agility for secrecy (Khufu vs Khafre):** Hiding the S-box makes offline DDT construction harder, *yet* forces expensive key setup (slowing TLS servers that open millions of short connections per second) and risks cache-timing side channels! Modern ciphers use **fixed, mathematically analyzed S-boxes** (like AES's inverse in $\text{GF}(2^8)$) or **no tables at all** (ARX!).
2. **Export-weakened keys destroy real security (`RC2-40`):** Under 1990s US ITAR rules, software exported outside the US capped RC2 and RC4 at **40 bits**—only $2^{40} \approx 1.1 \times 10^{12}$ keys, easily swept by a single modern GPU in **seconds**! (Legacy `.pfx` / `PKCS#12` bundles often still default to RC2-40 unless explicitly upgraded to `AES-256-CBC` + `PBKDF2-SHA256`!)
3. **Algebraic elegance isn't enough alone (`LOKI89`):** Using $x^3$ in $\text{GF}(2^{12})$ sounded mathematically clean, yet weak key rotation and complementation symmetries cut brute-force work and opened fast differential trails immediately.

### Check yourself

<details class="answer">
<summary>What is the main structural difference between Ralph Merkle's Khufu and Khafre?</summary>

**Khufu** uses **secret, key-dependent** 8-to-32-bit S-boxes (requiring slower key setup), whereas **Khafre** uses **fixed, public** randomly generated S-boxes for instant key setup—making Khafre far more vulnerable to differential cryptanalysis.
</details>

<details class="answer">
<summary>Why is RC2 notable in the history of US cryptography export controls?</summary>

RC2 was widely exported with keys crippled to **40 bits** under ITAR, and remained hidden as a trade secret until anonymously leaked in 1996 (echoing RC4). Today it is broken and deprecated.
</details>
