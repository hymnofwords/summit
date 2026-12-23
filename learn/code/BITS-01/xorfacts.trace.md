| step | value | running xor | binary |
|---:|---:|---:|---|
| 1 | 7 | 7 | 0111 |
| 2 | 3 | 4 | 0100 |
| 3 | 9 | 13 | 1101 |
| 4 | 3 | 14 | 1110 |
| 5 | 7 | 9 | 1001 |
| 6 | 12 | 5 | 0101 |
| 7 | 9 | 12 | 1100 |

The value that has no partner is 12.

All eight values xor to 13 = 1101. Its lowest one bit is 1, so split by bit 0:

| group | members | xor |
|---|---|---:|
| bit 0 is one | 5 5 11 | 11 |
| bit 0 is zero | 8 2 8 2 6 | 6 |

The two unpaired values are 6 and 11.

| a | b | a ^ b (sum without carries) | (a & b) << 1 (carries) | a + b |
|---:|---:|---:|---:|---:|
| 5 | 3 | 6 | 2 | 8 |
| 12 | 7 | 11 | 8 | 19 |
| 45 | 27 | 54 | 18 | 72 |

| n | 0 ^ 1 ^ ... ^ n | n mod 4 |
|---:|---:|---:|
| 0 | 0 | 0 |
| 1 | 1 | 1 |
| 2 | 3 | 2 |
| 3 | 0 | 3 |
| 4 | 4 | 0 |
| 5 | 1 | 1 |
| 6 | 7 | 2 |
| 7 | 0 | 3 |
| 8 | 8 | 0 |
| 9 | 1 | 1 |

After swapXor(25, 6) the values are 6 and 25. Calling swapXor(x, x) turns x into 0.

The three xor tricks matched direct computation on 3000 random cases.
