---
id: SYM-11.03
title: "Salsa20, ChaCha20 and XChaCha20"
level: L5
hard: false
prereqs: []
cues: ["Salsa20", "ChaCha20", "XChaCha20", "HChaCha20", "quarter-round", "ARX", "RFC 8439", "nonce", "constant-time"]
---

Daniel J. Bernstein designed **Salsa20 (2005)** for eSTREAM and refined it into **ChaCha20 (2008)**. Together with **Poly1305** (`RFC 8439`), ChaCha20 is the modern software stream cipher champion—powering **TLS 1.3**, **WireGuard**, **OpenSSH**, **Signal**, **Android**, and **`libsodium`**.

### State layout: 16 × 32-bit words (512 bits = 64 bytes)

ChaCha20 fills a $4 \times 4$ matrix of 32-bit little-endian words:

```text
[ "expa" ] [ "nd 3" ] [ "2-by" ] [ "te k" ]   <- Row 0: fixed ASCII constant
[  key0  ] [  key1  ] [  key2  ] [  key3  ]   <- Row 1: 256-bit key (first half)
[  key4  ] [  key5  ] [  key6  ] [  key7  ]   <- Row 2: 256-bit key (second half)
[ counter] [ nonce0 ] [ nonce1 ] [ nonce2 ]   <- Row 3: 32-bit counter + 96-bit nonce
```

### The ChaCha20 quarter-round (pure ARX!)

Unlike Salsa20, ChaCha20 updates each word **twice per quarter-round**, doubling diffusion per round:

```text
a += b;  d ^= a;  d <<<= 16;
c += d;  b ^= c;  b <<<= 12;
a += b;  d ^= a;  d <<<= 8;
c += d;  b ^= c;  b <<<= 7;
```

One **double-round** applies 4 **column** quarter-rounds followed by 4 **diagonal** quarter-rounds. **ChaCha20** runs **10 double-rounds (20 rounds total)**, then **adds the original input matrix word-by-word** mod $2^{32}$ so the function is **non-invertible** (preventing an attacker who learns one keystream block from inverting back to the secret key!).

### Salsa20 vs ChaCha20 vs XChaCha20

| Variant | Nonce size | Counter size | Max data per nonce | Best use |
|---|---|---|---|---|
| **Salsa20** | **64-bit** | 64-bit | $2^{70}$ bytes | Original eSTREAM winner; legacy NaCl |
| **ChaCha20** (`RFC 8439`) | **96-bit** | 32-bit | **256 GB** ($2^{32} \times 64$ B) | Sequential/counter nonces (TLS 1.3, WireGuard, SSH) |
| **XChaCha20** | **192-bit** | 64-bit | Essentially infinite | **Random nonces** generated statelessly! |

> [!why] How XChaCha20 safely expands a 96-bit nonce to 192 bits
> Split the 24-byte (192-bit) nonce into `n1` (16 bytes) and `n2` (8 bytes). Run **`HChaCha20(key, n1)`** (ChaCha20 *without* the final feed-forward addition, taking rows 0 and 3) to derive a fresh 256-bit **subkey**. Then run standard ChaCha20 with that subkey and nonce `0x00000000 || n2`! With 192 random nonce bits, collision probability stays negligible even after trillions of messages.

### Verified ChaCha20 block function in Python (matches RFC 8439!)

```python
# For learning only: pure-Python ChaCha20 block function (RFC 8439 §2.3).
# For production, use `cryptography` or `libsodium` (ChaCha20-Poly1305 / XChaCha20-Poly1305).
import struct

MASK = 0xFFFFFFFF

def rotl32(x, n):
    return ((x << n) | (x >> (32 - n))) & MASK

def qround(s, a, b, c, d):
    s[a] = (s[a] + s[b]) & MASK; s[d] = rotl32(s[d] ^ s[a], 16)
    s[c] = (s[c] + s[d]) & MASK; s[b] = rotl32(s[b] ^ s[c], 12)
    s[a] = (s[a] + s[b]) & MASK; s[d] = rotl32(s[d] ^ s[a], 8)
    s[c] = (s[c] + s[d]) & MASK; s[b] = rotl32(s[b] ^ s[c], 7)

def chacha20_block(key: bytes, counter: int, nonce: bytes) -> bytes:
    assert len(key) == 32 and len(nonce) == 12
    const = [0x61707865, 0x3320646E, 0x79622D32, 0x6B206574]
    k = list(struct.unpack("<8I", key))
    n = list(struct.unpack("<3I", nonce))
    init = const + k + [counter & MASK] + n
    x = init[:]
    for _ in range(10):  # 10 double-rounds = 20 rounds
        qround(x, 0, 4,  8, 12); qround(x, 1, 5,  9, 13)
        qround(x, 2, 6, 10, 14); qround(x, 3, 7, 11, 15)
        qround(x, 0, 5, 10, 15); qround(x, 1, 6, 11, 12)
        qround(x, 2, 7,  8, 13); qround(x, 3, 4,  9, 14)
    out = [(x[i] + init[i]) & MASK for i in range(16)]
    return struct.pack("<16I", *out)

# Official RFC 8439 §2.3.2 test vector:
test_key = bytes(range(32))
test_nonce = bytes.fromhex("000000090000004a00000000")
block = chacha20_block(test_key, 1, test_nonce)
print("First 16 bytes:", block[:16].hex())
print("Matches RFC 8439:", block[:4].hex() == "10f1e7e4")
```

```output
First 16 bytes: 10f1e7e4d13b5915500fdd1fa32071c4
Matches RFC 8439: True
```

*(Never forget: reusing a `(key, nonce)` pair with ChaCha20 collapses instantly into a **two-time pad**, leaking `P1 ^ P2` and destroying Poly1305's one-time authentication key!)*

### Check yourself

<details class="answer">
<summary>Why does ChaCha20 add the original input state back into the output at the end of 20 rounds?</summary>

Each individual quarter-round is invertible! Without the final **feed-forward addition** (`x[i] + init[i] mod 2^32`), anyone observing a single 64-byte keystream block could run all 20 rounds backward and read the secret 256-bit key directly!
</details>

<details class="answer">
<summary>When is XChaCha20 safer than standard ChaCha20?</summary>

Whenever nonces are chosen **randomly** (or across uncoordinated servers/devices): XChaCha20's **192-bit nonce** makes accidental reuse vanishingly improbable, whereas ChaCha20's 96-bit nonce risks collisions after $\approx 2^{48}$ random messages.
</details>
