Going down: divide until the second number is 0.

| call | division | next call |
|:---:|:---|:---:|
| (39, 15) | 39 = 2 x 15 + 9 | (15, 9) |
| (15, 9) | 15 = 1 x 9 + 6 | (9, 6) |
| (9, 6) | 9 = 1 x 6 + 3 | (6, 3) |
| (6, 3) | 6 = 2 x 3 + 0 | (3, 0) |

The last call is (3, 0), so the gcd is 3 with x = 1, y = 0.

Coming back up: new x = old y, new y = old x - quotient * old y.

| pair (a, b) | quotient | x | y | check a*x + b*y |
|:---:|:---:|:---:|:---:|:---:|
| (3, 0) | - | 1 | 0 | 3 |
| (6, 3) | 2 | 0 | 1 | 3 |
| (9, 6) | 1 | 1 | -1 | 3 |
| (15, 9) | 1 | -1 | 2 | 3 |
| (39, 15) | 2 | 2 | -5 | 3 |
