---
id: SYM-03.04
title: "AES on real machines"
level: L4
hard: false
prereqs: []
cues: ["AES-NI", "cache timing attack", "T-tables", "bitslicing"]
---

Fast software combines SubBytes and MixColumns into **table lookups**. Which table entries are read depends on secret bytes, and the processor's cache makes some reads faster than others. An attacker who measures time, perhaps another program on the same machine, can learn key bits.

Two defences: processors with **AES instructions** do a round in hardware, and **bit slicing** rewrites AES as pure logic operations with no secret-dependent lookups.

#### Example: what leaks

```python
secret = 0x5A
for plain in (0x00, 0x13, 0x5A):
    index = plain ^ secret
    print(hex(plain), 'reads table line', index // 16)
```

```output
0x0 reads table line 5
0x13 reads table line 4
0x5a reads table line 0
```

The plaintext is known to the attacker, so learning which line was read narrows the key byte to 16 values.

The lesson: use the library. A good one picks the hardware instructions automatically.

> [!watch] Copying table-based AES into a product
> It works and leaks.

### Check yourself

<details class="answer">
<summary>Why do table lookups leak?</summary>

Cache timing depends on which entry was read, which depends on the key.
</details>

<details class="answer">
<summary>Name one defence.</summary>

Hardware AES instructions or bit slicing.
</details>
