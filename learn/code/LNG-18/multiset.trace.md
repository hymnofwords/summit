| step | call | contents afterwards | size | returned |
|---:|---|---|---:|---|
| 1 | `insert(5)` | {5} | 1 | - |
| 2 | `insert(7)` | {5 7} | 2 | - |
| 3 | `insert(5)` | {5 5 7} | 3 | - |
| 4 | `insert(5)` | {5 5 5 7} | 4 | - |
| 5 | `erase(find(5))` | {5 5 7} | 3 | - |
| 6 | `erase(5)` | {7} | 1 | 2 removed |
| 7 | `insert(9) twice` | {7 9 9} | 3 | - |

