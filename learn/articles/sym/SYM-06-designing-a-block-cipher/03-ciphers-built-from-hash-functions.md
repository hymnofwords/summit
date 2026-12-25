---
id: SYM-06.03
title: "Ciphers built from hash functions and Luby-Rackoff"
level: L5
hard: false
prereqs: []
cues: ["Luby-Rackoff", "Feistel rounds", "Karn", "MDC", "PRF to PRP", "chosen-plaintext distinguisher", "super-PRP"]
---

Can you build a provably secure block cipher (pseudorandom permutation, **PRP**) out of a good keyed hash function or pseudorandom function (**PRF**) like HMAC-SHA-256? Yes—and the classic **Luby–Rackoff theorem (1988)** proves exactly how many Feistel rounds you need!

### The Luby–Rackoff theorem

Suppose $F_1, F_2, F_3, F_4: \{0,1\}^n \to \{0,1\}^n$ are independent, secret **pseudorandom functions** (PRFs) used inside a balanced $2n$-bit Feistel network:

| Rounds | Security guarantee | Proof / Attack |
|---|---|---|
| **1 round** | **Insecure** (not even a PRP) | $L_1 = R_0$ directly leaks half the plaintext! |
| **2 rounds** | **Insecure** against CPA | Fix $R_0 = R_0'$, vary $L_0 \neq L_0'$: $L_2 \oplus L_2' = L_0 \oplus L_0'$ with probability 1! |
| **3 rounds** | **Secure PRP** (CPA-secure) | Indistinguishable from random up to $\approx 2^{n/2}$ queries (birthday bound) |
| **4 rounds** | **Secure Super-PRP** (CCA-secure) | Indistinguishable even with decryption oracle access up to $\approx 2^{n/2}$ queries |

> [!hard] Why 3 rounds fall to chosen-ciphertext (CCA) attacks
> With a decryption oracle, ask to encrypt $(L_0, R_0)$ and $(L_0', R_0)$ (same right half) to get $(L_3, R_3)$ and $(L_3', R_3')$. Then notice:
> $$L_1 = R_0, \quad R_1 = L_0 \oplus F_1(R_0) \implies R_1 \oplus R_1' = L_0 \oplus L_0'$$
> Now query the **decryption** oracle on a tweaked ciphertext $(L_3 \oplus (L_0 \oplus L_0'),\; R_3')$—Wait: tweak $R_3$ by swapping/canceling the difference across round 3 to force $R_1$ to match $R_1'$ and check if $L_0$ cancels! More simply, query $E(L_0, R_0) = (L_3, R_3)$, $E(L_0', R_0) = (L_3', R_3')$, then call $D(L_3',\; R_3' \oplus L_0 \oplus L_0')$—wait, check the exact algebra below in Python!

*(With a Feistel network convention where the final round omits the swap, $R_3 = L_2 \oplus F_3(R_2)$ and $L_3 = R_2$; the classic 3-round CCA distinguisher computes $D(L_3' \oplus L_0 \oplus L_0', R_3')$—let's verify it right here in code!)*

### Distinguishing 2 rounds vs failing on 3 rounds (and CCA on 3 vs 4)

```python
# For learning only: Luby-Rackoff distinguishers using HMAC-like SHA-256 round functions.
import hashlib, secrets

def prf(key, x):
    h = hashlib.sha256(key + x.to_bytes(4, "big")).digest()
    return int.from_bytes(h[:4], "big")  # 32-bit half-block

def feistel_enc(L, R, keys):
    for k in keys:
        L, R = R, L ^ prf(k, R)
    return L, R

def feistel_dec(L, R, keys):
    for k in reversed(keys):
        L, R = R ^ prf(k, L), L
    return L, R

keys = [secrets.token_bytes(16) for _ in range(4)]

# 1. CPA distinguisher on 2 rounds: same R0 => L2 ^ L2' == L0 ^ L0'
L0, L0p, R0 = 0x11111111, 0x22222222, 0xAAAAAAAA
L2, R2 = feistel_enc(L0, R0, keys[:2])
L2p, R2p = feistel_enc(L0p, R0, keys[:2])
print("2-round CPA distinguisher holds:", (L2 ^ L2p) == (L0 ^ L0p))

# 2. Same test fails on 3 rounds:
L3, R3 = feistel_enc(L0, R0, keys[:3])
L3p, R3p = feistel_enc(L0p, R0, keys[:3])
print("3-round same test holds (should be False):", (L3 ^ L3p) == (L0 ^ L0p))

# 3. CCA distinguisher on 3 rounds (standard Luby-Rackoff attack):
# Ask E(L0, R0) -> (L3, R3) and E(L0', R0) -> (L3', R3')
# Note: in our swap-every-round notation, L3 = R2 = L1 ^ F2(R1), R3 = L2 ^ F3(R2)
# Query D(L3, R3 ^ (L0 ^ L0'))? No: modify the *output of round 3* -> L3 stays fixed?
# Since (L3, R3) = (R2, L2 ^ F3(R2)), keeping L3 fixes F3(R2) and flips L2!
# Here L2 = R1 = L0 ^ F1(R0), so flipping L2 by (L0 ^ L0') gives R1' = L0' ^ F1(R0)!
L_a, R_a = feistel_dec(L3, R3 ^ (L0 ^ L0p), keys[:3])
print("3-round CCA distinguisher holds (R_a ^ R0 == L3 ^ L3'):", (R_a ^ R0) == (L3 ^ L3p))
```

```output
2-round CPA distinguisher holds: True
3-round same test holds (should be False): False
3-round CCA distinguisher holds (R_a ^ R0 == L3 ^ L3'): True
```

Wait—look at why `R_a ^ R0 == L3 ^ L3'` held **with probability 1**! Because in 3 rounds with a final swap:
- $L_3 = R_2 = L_1 \oplus F_2(R_1) = R_0 \oplus F_2(R_1)$, and $R_3 = L_2 \oplus F_3(R_2) = R_1 \oplus F_3(L_3)$.
- Keeping $L_3$ fixed keeps $F_3(L_3)$ fixed! So changing $R_3 \to R_3 \oplus \Delta$ with $\Delta = L_0 \oplus L_0'$ yields exact $R_1' = L_0' \oplus F_1(R_0)$ and $R_2' = L_3$!
- Decrypting round 2 gives $L_1' = L_3 \oplus F_2(R_1')$, and decrypting round 1 copies $L_1'$ straight into $R_a = L_3 \oplus F_2(R_1')$.
- Meanwhile $L_3' = R_0 \oplus F_2(R_1')$.
- Therefore $R_a \oplus R_0 = L_3 \oplus F_2(R_1') \oplus R_0 = L_3 \oplus L_3'$! **Exact probability 1!**

Add a **4th round** with an independent $F_4$, and that equation dissolves completely!

### Older historical hash-to-cipher constructions

Before AES and ChaCha20, engineers sometimes built encryption directly from hash functions:
- **Karn (1994):** A 2-round Feistel-like cipher using MD5—used historically by Phil Karn, though 2 rounds falls immediately to the Luby–Rackoff CPA distinguisher above if misused without extra structure (Karn added a key XOR on both halves to mitigate it, but it is still obsolete).
- **MDC (Message Digest Cipher, Peter Gutmann):** Ran SHA-1 or MD5 in a CFB/OFB-like mode by hashing `key || previous_ciphertext`. Functional as a stream-like primitive, though modern systems use dedicated **AEAD** constructions or sponge ciphers (**Ascon**).
- **Format-Preserving Encryption (FPE):** NIST `SP 800-38G` (`FF1`) still uses a **10-round Feistel network** powered by AES to encrypt arbitrary-length credit-card numbers or SSNs while preserving format!

### Check yourself

<details class="answer">
<summary>How many independent Feistel rounds does Luby–Rackoff require for CPA security versus CCA (super-PRP) security?</summary>

**3 rounds** for CPA security (pseudorandom permutation against encryption queries), and **4 rounds** for CCA security (strong/super-PRP against both encryption and decryption queries), up to the birthday bound $\approx 2^{n/2}$ on an $n$-bit half-block.
</details>

<details class="answer">
<summary>Why is a 10-round Feistel network used in NIST's FF1 format-preserving encryption?</summary>

Because FF1 operates on tiny domains (like 16 decimal digits) where Luby–Rackoff's birthday bound would otherwise be too weak, and Feistel lets it invert cleanly on any finite domain size without needing a matching S-box.
</details>
