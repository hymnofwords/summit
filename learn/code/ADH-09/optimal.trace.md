### Floors settled by t drops and k phones

| drops t | k = 1 | k = 2 | k = 3 | no limit (2^t - 1) |
|---:|---:|---:|---:|---:|
| 1 | 1 | 1 | 1 | 1 |
| 2 | 2 | 3 | 3 | 3 |
| 3 | 3 | 6 | 7 | 7 |
| 4 | 4 | 10 | 14 | 15 |
| 5 | 5 | 15 | 25 | 31 |
| 6 | 6 | 21 | 41 | 63 |
| 7 | 7 | 28 | 63 | 127 |
| 8 | 8 | 36 | 92 | 255 |
| 9 | 9 | 45 | 129 | 511 |
| 10 | 10 | 55 | 175 | 1023 |
| 11 | 11 | 66 | 231 | 2047 |
| 12 | 12 | 78 | 298 | 4095 |
| 13 | 13 | 91 | 377 | 8191 |
| 14 | 14 | 105 | 469 | 16383 |

### Exact best worst case against the information bound

| floors n | information bound ceil(log2(n+1)) | two phones, exact | three phones, exact |
|---:|---:|---:|---:|
| 7 | 3 | 4 | 3 |
| 15 | 4 | 5 | 5 |
| 100 | 7 | 14 | 9 |
| 1000 | 10 | 45 | 19 |

### Guessing with only "is it x?"

| candidates n | information bound | best possible |
|---:|---:|---:|
| 4 | 2 | 3 |
| 8 | 3 | 7 |
| 20 | 5 | 19 |
