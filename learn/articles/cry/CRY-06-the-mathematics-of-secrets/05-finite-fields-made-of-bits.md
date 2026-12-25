---
id: CRY-06.05
title: "Finite fields made of bits"
level: L5
hard: false
prereqs: [CRY-06.04]
cues: ["GF(2^8)", "Galois field", "irreducible polynomial", "AES field multiplication"]
---

A **field** lets you add, subtract, multiply and divide. The remainders mod a prime form one. Bytes can form one too, $GF(2^8)$.

Read a byte as a polynomial with 0/1 coefficients: 0x53 is $x^6 + x^4 + x + 1$. **Addition is XOR.** Multiplication is polynomial multiplication, reduced by an **irreducible** polynomial (one that does not factor). AES uses $x^8 + x^4 + x^3 + x + 1$, written 0x11B. Hardware likes it: no carries.

#### Example: multiply and find every inverse

```python
def mul(a, b):
    out = 0
    while b:
        if b & 1:
            out ^= a
        a <<= 1
        if a & 0x100:
            a ^= 0x11B
        b >>= 1
    return out

print(hex(mul(0x57, 0x83)))
inverse = {a: b for a in range(1, 256) for b in range(1, 256) if mul(a, b) == 1}
print(len(inverse), hex(inverse[0x53]))
```

```output
0xc1
255 0xca
```

All 255 non-zero bytes have an inverse, so this is a field. AES uses exactly this inverse inside its S-box.

> [!watch] Using ordinary addition or multiplication
> In this field addition is XOR and overflow is reduced by the polynomial.

### Check yourself

<details class="answer">
<summary>What is 0x0F plus 0xF0 here?</summary>

0xFF.
</details>

<details class="answer">
<summary>What is any element added to itself?</summary>

Zero.
</details>
