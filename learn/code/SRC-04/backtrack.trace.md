Binary strings of length 4 with no two neighbouring 1s, in the order the search finds them:

- `0000`
- `0001`
- `0010`
- `0100`
- `0101`
- `1000`
- `1001`
- `1010`

That is 8 strings, found with 19 calls of build().

How the number of answers grows:

| length | answers | calls of build() | all strings (2^n) |
|---:|---:|---:|---:|
| 1 | 2 | 3 | 2 |
| 2 | 3 | 6 | 4 |
| 3 | 5 | 11 | 8 |
| 4 | 8 | 19 | 16 |
| 5 | 13 | 32 | 32 |
| 6 | 21 | 53 | 64 |
| 7 | 34 | 87 | 128 |
| 8 | 55 | 142 | 256 |
| 9 | 89 | 231 | 512 |
| 10 | 144 | 375 | 1024 |

Without the undo step the same search counts 1 complete string(s) of length 4, and the right count is 8.
The checked builder, the counting version and the 2^n loop agree for every length from 1 to 10.
