---
id: NET-02.03
title: "Framing and error detection: parity, checksums and CRC"
level: L2
hard: true
prereqs: ["NET-02.01"]
cues: ["error detection", "CRC", "CRC-32", "polynomial division", "GF(2)", "parity bit", "Hamming distance", "byte stuffing", "bit stuffing", "Internet checksum"]
---

Physical wires and radio waves corrupt bits through thermal noise, crosstalk, and lightning spikes. Before a switch or host trusts an incoming frame, it must solve two problems: find where the frame begins and ends (**framing**), and verify that no bits flipped in transit (**error detection**).

### Framing techniques

| Method | Mechanism | Used by |
|---|---|---|
| Byte count | Prefix each frame with its byte length | Rare alone (corrupt length loses sync) |
| Byte stuffing | Special `FLAG` byte (`0x7E`); escape `FLAG`/`ESC` inside data | PPP, SLIP |
| Bit stuffing | `FLAG = 01111110`; insert a `0` after any five consecutive `1`s | HDLC, USB, CAN |
| Preamble + IFG | Clock-sync preamble, SFD, then silent Interframe Gap | Ethernet (802.3) |

**Bit stuffing** guarantees the flag sequence `01111110` can never occur in the payload. For example, payload `011111110` becomes `0111110110` on the wire; the receiver automatically removes the `0` following five `1`s.

### Hamming distance and detection bounds

The **Hamming distance** $d(x, y)$ between two codewords is the number of bit positions in which they differ. A code whose minimum distance between any two valid codewords is $d_{\min}$ can:
- **Detect** up to $d_{\min} - 1$ arbitrary bit errors.
- **Correct** up to $\lfloor (d_{\min} - 1)/2 \rfloor$ bit errors.

Adding a single **even parity bit** yields $d_{\min} = 2$: it detects any odd number of bit flips (1, 3, 5, …), but misses *every* 2-bit error. Two-dimensional parity (rows + columns) raises $d_{\min}$ to 4, catching any 3 errors and pinpointing any 1-bit error, at the cost of extra overhead.

### Internet checksum vs CRC

IP, UDP, and TCP use the **16-bit one's-complement checksum** because it is fast in software and incrementally updatable when a router decrements TTL. However, it misses compensating errors — swapping two 16-bit words or adding $+1$ to one word and $-1$ to another yields the same sum!

Link layers demand far stronger detection against **burst errors** (where noise wipes out several adjacent bits at once). They use **Cyclic Redundancy Checks (CRC)**.

### CRC math over GF(2)

A CRC treats a $k$-bit message $M$ as a binary polynomial $M(x)$ over $\text{GF}(2)$ — the field where both addition and subtraction are **bitwise XOR** (no carries or borrows). Sender and receiver agree on a degree-$r$ **generator polynomial** $G(x)$ having $r + 1$ bits (leading and trailing bits must be `1`).

1. Shift $M(x)$ left by $r$ bits (append $r$ zero bits) to form $x^r M(x)$.
2. Compute the remainder $R(x) = x^r M(x) \bmod G(x)$ via XOR long division.
3. Transmit the frame $T(x) = x^r M(x) \oplus R(x)$.

Because $T(x)$ is constructed to be exactly divisible by $G(x)$, the receiver divides the received frame $T'(x) = T(x) \oplus E(x)$ by $G(x)$. Any non-zero remainder proves an error occurred. An error pattern $E(x)$ goes undetected **if and only if** $G(x)$ divides $E(x)$.

#### Worked example: computing a 4-bit CRC

Suppose message $M = \text{1101011011}$ and generator $G = \text{10011}$ ($x^4 + x + 1$, degree $r = 4$).

```text
Append 4 zeros:  1101011011 0000
Divide by 10011 (XOR whenever leading bit is 1):
11010110110000
10011
-----
010011
 10011
 -----
 0000010110000
      10011
      -----
      00101000   (shifted past leading zeros)
        10011
        -----
        001110   -> remainder R = 1110
```

We can verify the exact same XOR division in Python:

```python
def crc_remainder(data_bits: str, gen_bits: str) -> str:
    r = len(gen_bits) - 1
    work = list(map(int, data_bits + "0" * r))
    gen = list(map(int, gen_bits))
    for i in range(len(data_bits)):
        if work[i] == 1:
            for j in range(len(gen)):
                work[i + j] ^= gen[j]
    return "".join(map(str, work[-r:]))

rem = crc_remainder("1101011011", "10011")
print("CRC:", rem)  # 1110
assert crc_remainder("1101011011" + rem, "10011") == "0000"
```

Transmitting `11010110111110` gives remainder `0000` at the receiver. Flipping *any* single bit makes $E(x) = x^i$, which cannot be divisible by $G(x)$ (since $G(x)$ has at least two nonzero terms).

### What CRC guarantees

If $G(x)$ has degree $r$, leading and trailing coefficients `1`, and contains the factor $(x + 1)$ (true for **CRC-32 IEEE 802.3**, **CRC-16-CCITT**, and **CRC-32C**), it is mathematically guaranteed to detect:
1. **All single-bit errors** ($E(x) = x^i$).
2. **All double-bit errors** ($E(x) = x^i(x^j + 1)$), provided $G(x)$ does not divide $x^j + 1$ for any $j$ smaller than the frame length.
3. **All odd numbers of bit errors** (because $(x+1)$ divides $G(x)$ but never divides a polynomial with an odd number of terms).
4. **All burst errors of length $\le r$** (since $E(x) = x^i B(x)$ with $\deg B < r$).
5. A fraction $1 - 2^{-r}$ of longer burst errors — for **CRC-32**, only 1 in $2^{32} \approx 4.3 \times 10^9$ corrupt frames can escape detection!

> [!hard] Why CRC is NOT cryptographic security
> CRC is **linear** over $\text{GF}(2)$: $\text{CRC}(A \oplus B) = \text{CRC}(A) \oplus \text{CRC}(B)$. An attacker can alter any payload bits and cheaply compute the exact CRC tweak needed to pass verification. Integrity against adversaries requires cryptographic MACs or AEAD (such as AES-GCM or ChaCha20-Poly1305) at the TLS or WPA3 layer.

<details class="answer">
<summary>Check: Why did Ethernet pick CRC-32 rather than a 32-bit additive checksum?</summary>

Additive checksums miss compensating flips and struggle with shifted burst errors in aligned words. CRC-32 guarantees 100% detection of every single-bit, double-bit, odd-count, and $\le 32$-bit burst error, and hardware shift-register or lookup-table circuits compute it at 100+ Gbps with minimal gates.
</details>
