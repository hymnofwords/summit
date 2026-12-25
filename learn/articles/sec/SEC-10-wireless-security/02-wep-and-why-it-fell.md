---
id: SEC-10.02
title: "WEP and why it fell"
level: L4
hard: false
prereqs: [SEC-10.01]
cues: ["wired equivalent privacy", "initialisation vector", "keystream reuse", "ARP replay", "CRC"]
---

**WEP** encrypts with RC4 using a shared key plus a 24-bit **IV** sent in the clear. About 16.7 million IVs run out on a busy network and repeat, giving the same keystream. Weaknesses in RC4's key set-up let the key be computed from enough frames, and an attacker can replay captured requests to make traffic quickly. Its integrity check is a CRC, which anyone can adjust. It falls in minutes.

#### Example: reuse reveals, CRC does not protect

```python
import zlib
stream = bytes([61, 200, 9, 77, 150, 33, 8, 91, 14, 250])
xor = lambda a, b: bytes(x ^ y for x, y in zip(a, b))
c1, c2 = xor(b'PAY BOB 10', stream), xor(b'HELLO THEM', stream)
print(xor(c1, c2) == xor(b'PAY BOB 10', b'HELLO THEM'))

a, b, zero = b'PAY BOB 10', b'PAY EVE 99', bytes(10)
diff = xor(a, b)
print(zlib.crc32(b) == zlib.crc32(a) ^ zlib.crc32(diff) ^ zlib.crc32(zero))
```

```output
True
True
```

The key drops out of the first line. The second shows the checksum of an altered message can be worked out without the key.

> [!watch] A longer WEP key
> The design is broken, not the length.

### Check yourself

<details class="answer">
<summary>How long is the IV?</summary>

24 bits.
</details>

<details class="answer">
<summary>Why is a CRC no integrity protection?</summary>

It has no key and changes predictably.
</details>
