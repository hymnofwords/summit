---
id: SYM-08.01
title: "Double encryption and meeting in the middle"
level: L5
hard: false
prereqs: []
cues: ["double encryption", "meet-in-the-middle", "MITM", "2^57", "time-memory tradeoff", "DES"]
---

Intuition says: if a 56-bit DES key is too short, encrypt twice with two independent 56-bit keys $(K_1, K_2)$:

$$C = E_{K_2}\bigl(E_{K_1}(P)\bigr)$$

Does that give $56 + 56 = 112$ bits of security? **No!** Diffie and Hellman showed in 1977 that a **meet-in-the-middle (MITM)** attack cuts the work from $2^{112}$ down to about **$2^{57}$**!

![Meet-in-the-middle attack against double encryption intersecting forward E(K1, P) table with backward D(K2, C) lookups](img/overview.svg)

> [!picture] Two teams tunneling from opposite ends
> Instead of one miner digging 112 feet, team A digs forward from the entrance ($P$) and team B digs backward from the exit ($C$). Whenever their tunnels share the same midpoint coordinate $M$, they have found a candidate key pair $(K_1, K_2)$.

### The meet-in-the-middle algorithm

Suppose an attacker knows just **two** (or three) plaintext–ciphertext pairs $(P_1, C_1), (P_2, C_2)$:

1. **Forward table:** For every possible 56-bit key $K_1 \in \{0,1\}^{56}$, compute $M = E_{K_1}(P_1)$ and store `(M -> K_1)` in a hash table.
   - Work: $2^{56}$ encryptions.
   - Memory: $2^{56}$ entries (~$2^{56} \times 16$ bytes $\approx 1$ exabyte—huge, though time–memory tradeoffs shrink it!).
2. **Backward match:** For every possible 56-bit key $K_2 \in \{0,1\}^{56}$, compute $M' = D_{K_2}(C_1)$ and look up $M'$ in the table.
   - Work: $2^{56}$ decryptions.
   - Expected false matches from a 64-bit block: $\frac{2^{56} \times 2^{56}}{2^{64}} = 2^{48}$ candidate pairs $(K_1, K_2)$.
3. **Filter false positives:** Test each candidate pair on $(P_2, C_2)$. Only $\frac{2^{48}}{2^{64}} = 2^{-16}$ false pairs survive—virtually leaving **only the true key pair** $(K_1, K_2)$!

Total encryption/decryption work: $2^{56} + 2^{56} = \mathbf{2^{57}}$ (only **one extra bit** of security over single DES!).

### Breaking Double Encryption in Python

```python
# For learning only: Meet-in-the-Middle attack on a 16-bit-key double cipher (2^32 -> ~2^17 work).
import hashlib

def toy_enc(key, block):
    # Tiny 32-bit block cipher stand-in built from SHA-256 truncation (NOT invertible in real life;
    # here we use a simple invertible Feistel with 16-bit key).
    L, R = (block >> 16) & 0xFFFF, block & 0xFFFF
    for r in range(4):
        f = int.from_bytes(hashlib.sha256(key.to_bytes(2, "big") + bytes([r]) + R.to_bytes(2, "big")).digest()[:2], "big")
        L, R = R, L ^ f
    return (L << 16) | R

def toy_dec(key, block):
    L, R = (block >> 16) & 0xFFFF, block & 0xFFFF
    for r in reversed(range(4)):
        f = int.from_bytes(hashlib.sha256(key.to_bytes(2, "big") + bytes([r]) + L.to_bytes(2, "big")).digest()[:2], "big")
        L, R = R ^ f, L
    return (L << 16) | R

k1_true, k2_true = 0x1A2B, 0x9F0E
P1, P2 = 0x11223344, 0xAABBCCDD
C1 = toy_enc(k2_true, toy_enc(k1_true, P1))
C2 = toy_enc(k2_true, toy_enc(k1_true, P2))

# Step 1: Forward table (2^16 = 65,536 entries)
table = {}
for k1 in range(65536):
    mid = toy_enc(k1, P1)
    table.setdefault(mid, []).append(k1)

# Step 2: Backward scan (2^16 steps) + filter on P2/C2
found = []
for k2 in range(65536):
    mid = toy_dec(k2, C1)
    if mid in table:
        for k1 in table[mid]:
            if toy_enc(k2, toy_enc(k1, P2)) == C2:
                found.append((hex(k1), hex(k2)))

print("Recovered key pairs:", found)
print("Work: 2^17 steps instead of 2^32 (32,768x faster!)")
```

```output
Recovered key pairs: [('0x1a2b', '0x9f0e')]
Work: 2^17 steps instead of 2^32 (32,768x faster!)
```

### Memoryless meet-in-the-middle?

In 1991, Paul van Oorschot and Michael Wiener showed you can trade memory for time using **parallel collision search** (Floyd/Brent-style cycle finding): even with modest storage, double DES falls far below $2^{112}$—which is why NIST never standardized Double-DES.

### Check yourself

<details class="answer">
<summary>How many plaintext–ciphertext pairs are needed to uniquely identify the true Double-DES key pair $(K_1, K_2)$?</summary>

**Two** pairs! With 112 key bits and a 64-bit block, one pair leaves $\approx 2^{112-64} = 2^{48}$ false collisions; checking a second pair slashes false survivors to $2^{48-64} = 2^{-16}$.
</details>

<details class="answer">
<summary>If someone replaces Double-DES with Double-AES-128, what is the MITM security level?</summary>

Roughly **$2^{129}$** work and **$2^{128}$** memory—only 1 bit stronger than single AES-128, which is why **AES-256** is always preferred over Double-AES-128!
</details>
