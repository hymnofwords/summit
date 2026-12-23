| Index i | Value temps[i] | Bytes from the start of the array | Bytes ÷ sizeof(int) |
|---:|---:|---:|---:|
| 0 | 18 | 0 | 0 |
| 1 | 21 | 4 | 1 |
| 2 | 19 | 8 | 2 |
| 3 | 24 | 12 | 3 |
| 4 | 25 | 16 | 4 |
| 5 | 22 | 20 | 5 |
| 6 | 17 | 24 | 6 |

sizeof(int) on this machine: 4 bytes. sizeof(temps): 28 bytes. Length computed as sizeof(temps) / sizeof(temps[0]): 7.
