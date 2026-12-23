A 2 by 3 floor, cells filled in reading order. A mask bit c means column c is already covered for the next visit (bits written column 2, 1, 0).

| after deciding cell | states (mask: ways) |
|:---:|:---|
| (0, 0) | 001: 1, 010: 1 |
| (0, 1) | 000: 1, 011: 1, 101: 1 |
| (0, 2) | 001: 1, 100: 1, 111: 1 |
| (1, 0) | 000: 1, 110: 2 |
| (1, 1) | 100: 3 |
| (1, 2) | 000: 3 |

The answer is the count in state 000 at the end: 3.
