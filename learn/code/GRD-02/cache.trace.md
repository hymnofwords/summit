| request | hit or miss | evicted | next use of each cached page before the eviction | cache after |
|---:|---|---|---|---|
| 1 (page 1) | miss | - | - | 1  |
| 2 (page 2) | miss | - | - | 1 2  |
| 3 (page 3) | miss | - | - | 1 2 3  |
| 4 (page 4) | miss | 3 | 1: request 5; 2: request 6; 3: request 10;  | 1 2 4  |
| 5 (page 1) | hit | - | - | 1 2 4  |
| 6 (page 2) | hit | - | - | 1 2 4  |
| 7 (page 5) | miss | 4 | 1: request 8; 2: request 9; 4: request 11;  | 1 2 5  |
| 8 (page 1) | hit | - | - | 1 2 5  |
| 9 (page 2) | hit | - | - | 1 2 5  |
| 10 (page 3) | miss | 1 | 1: never; 2: never; 5: request 12;  | 3 2 5  |
| 11 (page 4) | miss | 3 | 3: never; 2: never; 5: request 12;  | 4 2 5  |
| 12 (page 5) | hit | - | - | 4 2 5  |

Misses: 7 out of 12 requests.
