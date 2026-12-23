Cards: 3 9 1 2 7 (positions 0 to 4). lead[l][r] = the mover's best (own total - other's total) on cards l..r.

| length | cards | take left 1 | take right 1 | take left 2 | take right 2 | lead |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | 3 | 3 | 3 | - | - | **3** |
| 1 | 9 | 9 | 9 | - | - | **9** |
| 1 | 1 | 1 | 1 | - | - | **1** |
| 1 | 2 | 2 | 2 | - | - | **2** |
| 1 | 7 | 7 | 7 | - | - | **7** |
| 2 | 3 9 | -6 | 6 | 12 | 12 | **12** |
| 2 | 9 1 | 8 | -8 | 10 | 10 | **10** |
| 2 | 1 2 | -1 | 1 | 3 | 3 | **3** |
| 2 | 2 7 | -5 | 5 | 9 | 9 | **9** |
| 3 | 3 9 1 | -7 | -11 | 11 | 7 | **11** |
| 3 | 9 1 2 | 6 | -8 | 8 | -6 | **8** |
| 3 | 1 2 7 | -8 | 4 | -4 | 8 | **8** |
| 4 | 3 9 1 2 | -5 | -9 | 9 | -9 | **9** |
| 4 | 9 1 2 7 | 1 | -1 | 1 | -1 | **1** |
| 5 | 3 9 1 2 7 | 2 | -2 | 4 | -2 | **4** |

The lead of the first player is 4. The cards sum to 22, so the first player ends with 13 and the second with 9.
