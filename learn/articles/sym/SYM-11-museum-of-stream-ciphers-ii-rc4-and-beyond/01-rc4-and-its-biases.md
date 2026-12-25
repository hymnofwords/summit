---
id: SYM-11.01
title: "RC4 and its biases (KSA, PRGA, FMS, Bar-Mitzvah, NOMORE)"
level: L5
hard: true
prereqs: []
cues: ["RC4", "KSA", "PRGA", "second-byte bias", "FMS", "Fluhrer-Mantin-Shamir", "WEP", "Bar-Mitzvah", "NOMORE", "RFC 7465"]
---

Designed by Ron Rivest in **1987** (kept a trade secret until anonymously leaked to Cypherpunks in **1994**), **RC4** (`ARC4`) was stunningly fast and simple—just a 256-byte permutation table `S` and two tiny loops.

![ChaCha20 4x4 32-bit state matrix and ARX quarter-round replacing broken table-based stream ciphers like RC4](img/overview.svg)

### How RC4 works: KSA and PRGA

1. **Key Scheduling Algorithm (KSA):** Initialize `S = [0, 1, ..., 255]`, then shuffle:
   ```python
   j = 0
   for i in range(256):
       j = (j + S[i] + key[i % len(key)]) & 0xFF
       S[i], S[j] = S[j], S[i]
   ```
2. **Pseudo-Random Generation Algorithm (PRGA):** Generate each keystream byte:
   ```python
   i = j = 0
   while True:
       i = (i + 1) & 0xFF
       j = (j + S[i]) & 0xFF
       S[i], S[j] = S[j], S[i]
       yield S[(S[i] + S[j]) & 0xFF]
   ```

> [!watch] RC4 has NO nonce input!
> Protocols had to concatenate `IV || key` directly—which directly fed predictable attacker-visible bytes into the broken KSA!

### The cascade of attacks that killed RC4

1. **Mantin–Shamir second-byte bias (2001):** Because the KSA starts asymmetrically, the **second** keystream byte $Z_2$ equals **`0x00` with probability $\approx 2/256 = 1/128$**—**double** the uniform $1/256$ rate! *(Whenever $S[2] = 0$ and $S[1] \neq 2$, $Z_2$ is forced to $0$!)*
2. **FMS attack — Fluhrer, Mantin & Shamir (2001) — Killed WEP!** When Wi-Fi WEP prepended a 3-byte IV directly to the long-term key (`IV || K`), certain weak IVs `(B+3, 255, X)` caused the KSA to leak **one secret key byte** directly in the very first output byte $Z_1$! Collecting ~4 million packets (later slashed to **~40,000 packets** by PTW, 2007!) recovered a full 104-bit WEP key in **under a minute**.
3. **Bar-Mitzvah attack (Mantin, 2015):** Exploited **invariance weaknesses** in the KSA (certain key patterns preserve parts of the identity permutation) to leak secret bytes in TLS and WPA-TKIP even after dropping initial bytes!
4. **NOMORE attack (Vanhoef & Piessens, 2015):** Combined **multi-byte** PRGA biases across the **first 256+ bytes** of RC4 streams to recover a **16-byte HTTP session cookie** in TLS in ~75 hours (and WPA-TKIP in ~1 hour!).
5. **RFC 7465 (February 2015):** IETF formally **prohibited RC4 in TLS** across the internet.

### Measuring RC4's famous second-byte zero bias in Python

```python
# For learning only: demonstrates RC4's real 2/256 second-byte zero bias (RC4 is BROKEN!).
import secrets

def rc4_first_two_bytes(key):
    S = list(range(256))
    j = 0
    klen = len(key)
    for i in range(256):
        j = (j + S[i] + key[i % klen]) & 0xFF
        S[i], S[j] = S[j], S[i]
    # PRGA step 1 and step 2
    i = j = 0
    out = []
    for _ in range(2):
        i = (i + 1) & 0xFF
        j = (j + S[i]) & 0xFF
        S[i], S[j] = S[j], S[i]
        out.append(S[(S[i] + S[j]) & 0xFF])
    return out[0], out[1]

N = 200_000
zeros_b1 = 0
zeros_b2 = 0
for _ in range(N):
    b1, b2 = rc4_first_two_bytes(secrets.token_bytes(16))
    if b1 == 0:
        zeros_b1 += 1
    if b2 == 0:
        zeros_b2 += 1

print(f"Samples: {N} (uniform expectation = {N/256:.1f})")
print(f"Byte 1 == 0x00: {zeros_b1} ({zeros_b1/N*256:.2f} / 256)")
print(f"Byte 2 == 0x00: {zeros_b2} ({zeros_b2/N*256:.2f} / 256)  <-- ~2x bias!")
```

```output
Samples: 200000 (uniform expectation = 781.2)
Byte 1 == 0x00: 782 (1.00 / 256)
Byte 2 == 0x00: 1564 (2.00 / 256)  <-- ~2x bias!
```

*(Exact counts vary randomly around ~781 for byte 1 and ~1,562 for byte 2—a glaring statistical signal detectable with just tens of thousands of random keys!)*

### Check yourself

<details class="answer">
<summary>What is the Mantin–Shamir second-byte bias in RC4?</summary>

The second keystream byte `Z_2` equals **`0x00` with probability $\approx 2/256 = 1/128$**—twice the uniform random rate of $1/256$.
</details>

<details class="answer">
<summary>Why did "RC4-drop1024" or "RC4-drop3072" fail to save RC4 permanently?</summary>

Dropping the first 1,024–3,072 bytes hides the worst *initial* KSA biases (like `Z_2 = 0`), but **multi-byte PRGA biases** persist deep into the keystream (exploited by NOMORE) and RC4 still lacks a secure native nonce/IV design.
</details>
