a has one value per 3-bit mask. Each column adds the version of the mask with one bit removed.

| mask | start | after bit 0 | after bit 1 | after bit 2 |
|:---:|:---:|:---:|:---:|:---:|
| 000 | 1 | 1 | 1 | 1 |
| 001 | 2 | 3 | 3 | 3 |
| 010 | 3 | 3 | 4 | 4 |
| 011 | 4 | 7 | 10 | 10 |
| 100 | 5 | 5 | 5 | 6 |
| 101 | 6 | 11 | 11 | 14 |
| 110 | 7 | 7 | 12 | 16 |
| 111 | 8 | 15 | 26 | 36 |

The last entry is the sum of all eight values, 36.
