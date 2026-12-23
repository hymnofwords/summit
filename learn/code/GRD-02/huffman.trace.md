| step | two rarest | weights | new node | weight |
|---:|---|---|---|---:|
| 1 | f and e | 5 and 9 | (fe) | 14 |
| 2 | c and b | 12 and 13 | (cb) | 25 |
| 3 | (fe) and d | 14 and 16 | ((fe)d) | 30 |
| 4 | (cb) and ((fe)d) | 25 and 30 | ((cb)((fe)d)) | 55 |
| 5 | a and ((cb)((fe)d)) | 45 and 55 | (a((cb)((fe)d))) | 100 |

| letter | frequency | code | length | frequency x length |
|---|---:|---|---:|---:|
| a | 45 | 0 | 1 | 45 |
| b | 13 | 101 | 3 | 39 |
| c | 12 | 100 | 3 | 36 |
| d | 16 | 111 | 3 | 48 |
| e | 9 | 1101 | 4 | 36 |
| f | 5 | 1100 | 4 | 20 |

Total: 224 bits for 100 letters, against 300 bits with a fixed 3-bit code.
