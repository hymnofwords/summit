| a | b | a & b | a \| b | a ^ b |
|:-:|:-:|:-:|:-:|:-:|
| 0 | 0 | 0 | 0 | 0 |
| 0 | 1 | 0 | 1 | 1 |
| 1 | 0 | 0 | 1 | 1 |
| 1 | 1 | 1 | 1 | 0 |

| expression | bits | value |
|---|---|---:|
| x = 45 | 101101 | 45 |
| y = 27 | 011011 | 27 |
| x & y | 001001 | 9 |
| x \| y | 111111 | 63 |
| x ^ y | 110110 | 54 |
| x << 2 | 10110100 | 180 |
| x >> 2 | 001011 | 11 |
| ~x (low 6 bits) | 010010 | 18 |

| x | x & 1 | even? | x mod 8 | x & 7 | x >> 3 | x / 8 |
|---:|---:|:-:|---:|---:|---:|---:|
| 0 | 0 | yes | 0 | 0 | 0 | 0 |
| 13 | 1 | no | 5 | 5 | 1 | 1 |
| 44 | 0 | yes | 4 | 4 | 5 | 5 |
| 45 | 1 | no | 5 | 5 | 5 | 5 |
| 1000 | 0 | yes | 0 | 0 | 125 | 125 |

The date 2026-12-20 packs into 1037716 = 011111101010110010100 (year 12 bits, month 4 bits, day 5 bits). Unpacked: 2026-12-20.

Swapping the 16-bit halves of 0x12345678 gives 0x56781234.

Identities, masks and the packed dates matched plain arithmetic on 3000 random cases.
