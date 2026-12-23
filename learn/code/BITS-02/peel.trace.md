| step | x | x - 1 | x & (x - 1) | bit removed (x & -x) |
|---:|:---:|:---:|:---:|---:|
| 1 | 101100 | 101011 | 101000 | 4 |
| 2 | 101000 | 100111 | 100000 | 8 |
| 3 | 100000 | 011111 | 000000 | 32 |

3 steps for 3 one-bits: the loop runs once per set bit, not once per bit position
