Binary strings of length up to 5. The state is (number of equal neighbouring pairs so far e, last bit b). Each cell shows the count of strings ending in 0 / ending in 1.

| length | e = 0 | e = 1 | e = 2 | e = 3 | e = 4 |
|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | 1 / 1 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 |
| 2 | 1 / 1 | 1 / 1 | 0 / 0 | 0 / 0 | 0 / 0 |
| 3 | 1 / 1 | 2 / 2 | 1 / 1 | 0 / 0 | 0 / 0 |
| 4 | 1 / 1 | 3 / 3 | 3 / 3 | 1 / 1 | 0 / 0 |
| 5 | 1 / 1 | 4 / 4 | 6 / 6 | 4 / 4 | 1 / 1 |

All 32 strings of length 5 are counted (2^5 = 32). Exactly 2 equal pairs: 12 strings.
