---
id: SYM-10.05
title: "Additive generators, Gifford, Algorithm M and PKZIP"
level: L6
hard: false
prereqs: []
cues: ["Fish", "Pike", "Mush", "Gifford", "Algorithm M", "PKZIP", "ZipCrypto", "Biham-Kocher"]
---

Not every pre-AES stream cipher used single-bit LFSRs. Several tried **lagged Fibonacci (additive) word generators**, byte shuffling, or **CRC-32 state machines**—and nearly all fell quickly to known-plaintext cryptanalysis.

- **Additive / Lagged Fibonacci generators (Fish, Pike, Mush):** Compute $X_n = (X_{n-r} + X_{n-s}) \bmod 2^{32}$. **Fish** (Siemens, 1991) fell rapidly to Anderson (1994) using a few thousand known words; **Pike** added carry-based irregular clocking (later also weakened); **Mush** tweaked feedback. *Lesson:* Additive word generators are nearly linear in their lowest bits and leak easily.
- **Gifford (1985):** Combined a 64-bit LFSR byte filter with key-controlled XORs; broken once a handful of known-plaintext bytes are observed.
- **Algorithm M (Knuth / MacLaren–Marsaglia):** Shuffles outputs of two weak generators using a small buffer table (`T[0..k-1]`). Good for improving statistical quality in **simulations** (non-crypto PRNGs!), **insecure** against cryptanalysis.
- **PKZIP ("ZipCrypto", Roger Schlafly, 1990) — COMPLETELY BROKEN:**
  - **State:** Just **three 32-bit words** `(key0, key1, key2)` = 96 bits total!
  - **Update:** `key0` updates via `CRC32(key0, pt_byte)`; `key1` multiplies `(key1 + (key0 & 0xFF)) * 134775813 + 1 mod 2^32`; `key2` updates via `CRC32(key2, key1 >> 24)`.
  - **Output byte:** `t = (key2 & 0xFFFF) | 2; k = ((t * (t ^ 1)) >> 8) & 0xFF`.
  - **Fatal break — Biham & Kocher (1994):** Using **just 12–13 bytes of known plaintext** (like a standard PDF, PNG, or HTML header inside a `.zip`!), the attacker recovers the **entire internal `(key0, key1, key2)` state** in seconds/minutes on a laptop and decrypts **every file** in the archive sharing that password—without ever cracking the password!
  - **Modern status:** **Never use ZipCrypto!** Always use **AES-256 ZIP** (`WinZip AES`) or **7-Zip AES-256** (or `age` / `gpg`).

### Toy PKZIP update check in Python

```python
# For learning only: demonstrates how PKZIP's 3-word state leaks keystream bytes directly.
MASK = 0xFFFFFFFF

def pkzip_keystream_byte(key2):
    t = (key2 | 2) & 0xFFFF
    return ((t * (t ^ 1)) >> 8) & 0xFF

# Notice the fatal 2-to-1 / tiny ambiguity of t = (key2 | 2) & 0xFFFF:
# Only 14 bits of key2 affect the output byte, giving ~64 candidate low-16-bit halves!
target = 0xAB
candidates = [t for t in range(0, 0x10000, 4) if (((t | 2) * ((t | 2) ^ 1)) >> 8) & 0xFF == target]
print(f"For keystream byte 0x{target:02x}, only {len(candidates)} candidate (key2 & 0xFFFC) values exist!")
```

```output
For keystream byte 0xab, only 64 candidate (key2 & 0xFFFC) values exist!
```

That tiny 64-entry preimage list for each byte is the exact lever **Biham & Kocher** used to chain backward through `CRC32` and recover the entire 96-bit state from 12 known bytes!

### Check yourself

<details class="answer">
<summary>How many bytes of known plaintext does the Biham–Kocher attack need to break legacy PKZIP encryption?</summary>

Roughly **12–13 bytes** (easily supplied by a known file header like `%PDF-`, `\x89PNG`, or standard archive content)—recovering the internal 96-bit state directly without guessing the password.
</details>

<details class="answer">
<summary>What is Algorithm M good for, and what is it NOT good for?</summary>

Shuffling two generators (MacLaren–Marsaglia) improves statistical uniformity for **simulations and games**, but provides **no cryptographic security** against adversaries.
</details>
