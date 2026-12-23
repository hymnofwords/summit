Words a = BANANA (rows) and b = ATANA (columns). Cell (i, j) holds the length of a longest common subsequence of the first i letters of a and the first j letters of b.

| |  | A | T | A | N | A | 
|:---|:---:|:---:|:---:|:---:|:---:|:---:|
| (empty) | 0 | 0 | 0 | 0 | 0 | 0 |
| B | 0 | 0 | 0 | 0 | 0 | 0 |
| A | 0 | 1 | 1 | 1 | 1 | 1 |
| N | 0 | 1 | 1 | 1 | 2 | 2 |
| A | 0 | 1 | 1 | 2 | 2 | 3 |
| N | 0 | 1 | 1 | 2 | 3 | 3 |
| A | 0 | 1 | 1 | 2 | 3 | 4 |

The length is 4, in the bottom-right cell. Walking back from that cell:

- (6,5) letters match: take A
- (5,4) letters match: take N
- (4,3) letters match: take A
- (3,2) no match: go up
- (2,2) no match: go left
- (2,1) letters match: take A

The letters taken, read forwards, are AANA.
