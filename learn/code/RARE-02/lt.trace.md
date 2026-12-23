| w | edges into w from | semi(w) | linked under | bucket emptied |
|---:|---|---:|---:|---|
| 7 | 6 | 6 | 6 | 7: u=7, idom 6 |
| 6 | 5, 3 | 3 | 5 | nothing waiting |
| 5 | 4, 7 | 3 | 4 | nothing waiting |
| 4 | 3, 2 | 2 | 3 | 6: u=4, same as u; 5: u=4, same as u |
| 3 | 2 | 2 | 2 | 4: u=4, idom 2; 3: u=3, idom 2 |
| 2 | 1 | 1 | 1 | 2: u=2, idom 1 |

| vertex | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| semi | - | 1 | 2 | 2 | 3 | 3 | 6 | - |
| final idom | - | 1 | 2 | 2 | 2 | 2 | 6 | - |
