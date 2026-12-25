---
id: SYM-02.02
title: "Inside DES, round by round"
level: L4
hard: true
prereqs: [SYM-02.01]
cues: ["how DES works", "Feistel network", "DES S-box", "key schedule", "initial permutation"]
---

A **Feistel** round splits the block into halves and computes
$$L' = R, \qquad R' = L \oplus f(R, K_i)$$
To reverse it you never need to reverse $f$: run the same rounds with the keys in reverse order.

The function $f$: **expand** $R$ from 32 to 48 bits, XOR the 48-bit round key, feed six bits at a time to eight **S-boxes** (each gives four bits), then shuffle with the **P-box**. The key schedule splits 56 bits into two halves, rotates them and picks 48 bits per round. A fixed permutation at the start and end adds no security.

#### Example: a full DES, checked

```python
def p(v, width, table):
    return sum((v >> width - t & 1) << len(table) - 1 - i for i, t in enumerate(table))
IP = [c - r for c in (58, 60, 62, 64, 57, 59, 61, 63) for r in range(0, 64, 8)]
FP = [IP.index(i) + 1 for i in range(1, 65)]
E = [(4 * i + j - 1) % 32 + 1 for i in range(8) for j in range(6)]
P = [16,7,20,21,29,12,28,17,1,15,23,26,5,18,31,10,2,8,24,14,32,27,3,9,19,13,30,6,22,11,4,25]
PC1 = [57,49,41,33,25,17,9,1,58,50,42,34,26,18,10,2,59,51,43,35,27,19,11,3,60,52,44,36,
       63,55,47,39,31,23,15,7,62,54,46,38,30,22,14,6,61,53,45,37,29,21,13,5,28,20,12,4]
PC2 = [14,17,11,24,1,5,3,28,15,6,21,10,23,19,12,4,26,8,16,7,27,20,13,2,
       41,52,31,37,47,55,30,40,51,45,33,48,44,49,39,56,34,53,46,42,50,36,29,32]
S = ['E4D12FB83A6C59070F74E2D1A6CB953841E8D62BFC973A50FC8249175B3EA06D',
     'F18E6B34972DC05A3D47F28EC01A69B50E7BA4D158C6932FD8A13F42B67C05E9',
     'A09E63F51DC7B428D709346A285ECBF1D6498F30B12C5AE71AD069874FE3B52C',
     '7DE3069A1285BC4FD8B56F03472C1AE9A690CB7DF13E52843F06A1D8945BC72E',
     '2C417AB6853FD0E9EB2C47D150FA3986421BAD78F9C5630EB8C71E2D6F09A453',
     'C1AF92680D34E75BAF427C9561DE0B389EF528C3704A1DB6432C95FABE17608D',
     '4B2EF08D3C975A61D0B7491AE35C2F8614BDC37EAF6805926BD814A7950FE23C',
     'D2846FB1A93E50C71FD8A374C56B0E927B419CE206ADF35821E74A8DFC90356B']
def keys(key):
    k = p(key, 64, PC1)
    c, d, out = k >> 28, k & 0xFFFFFFF, []
    for s in (1,1,2,2,2,2,2,2,1,2,2,2,2,2,2,1):
        c = (c << s | c >> 28 - s) & 0xFFFFFFF
        d = (d << s | d >> 28 - s) & 0xFFFFFFF
        out.append(p(c << 28 | d, 56, PC2))
    return out
def f(r, k):
    x, y = p(r, 32, E) ^ k, 0
    for i in range(8):
        six = x >> 42 - 6 * i & 63
        row, col = (six >> 4 & 2) | (six & 1), six >> 1 & 15
        y = y << 4 | int(S[i][row * 16 + col], 16)
    return p(y, 32, P)
def des(block, key, decrypt=False):
    v = p(block, 64, IP)
    l, r = v >> 32, v & 0xFFFFFFFF
    for k in keys(key)[::-1 if decrypt else 1]:
        l, r = r, l ^ f(r, k)
    return p(r << 32 | l, 64, FP)

c = des(0x0123456789ABCDEF, 0x133457799BBCDFF1)
print(f'{c:016X}')
print(des(0x8000000000000000, 0x0101010101010101) == 0x95F8A5E5DD31D900)
print(des(c, 0x133457799BBCDFF1, True) == 0x0123456789ABCDEF)
```

```output
85E813540F0AB405
True
True
```

The first line matches the well-known worked value 85E813540F0AB405. This is study code. It is slow and leaks timing.

> [!watch] Thinking the outer permutations add strength
> They are public and fixed.

### Check yourself

<details class="answer">
<summary>Why can a Feistel cipher use a one-way f?</summary>

Decryption recomputes f and XORs it away.
</details>

<details class="answer">
<summary>Which part is non-linear?</summary>

The S-boxes.
</details>
