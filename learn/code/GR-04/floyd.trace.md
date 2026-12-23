One-way roads (from to cost): 1 2 3, 2 3 -1, 3 4 2, 1 4 9, 4 2 5. A dash means no route yet.

Start: only single roads.

| from \ to | 1 | 2 | 3 | 4 |
|:---:|:---:|:---:|:---:|:---:|
| 1 | 0 | 3 | - | 9 |
| 2 | - | 0 | -1 | - |
| 3 | - | - | 0 | 2 |
| 4 | - | 5 | - | 0 |

After round 1 (town 1 allowed as a stop). Improved: nothing

| from \ to | 1 | 2 | 3 | 4 |
|:---:|:---:|:---:|:---:|:---:|
| 1 | 0 | 3 | - | 9 |
| 2 | - | 0 | -1 | - |
| 3 | - | - | 0 | 2 |
| 4 | - | 5 | - | 0 |

After round 2 (town 2 allowed as a stop). Improved: 1>3=2 4>3=4 

| from \ to | 1 | 2 | 3 | 4 |
|:---:|:---:|:---:|:---:|:---:|
| 1 | 0 | 3 | 2 | 9 |
| 2 | - | 0 | -1 | - |
| 3 | - | - | 0 | 2 |
| 4 | - | 5 | 4 | 0 |

After round 3 (town 3 allowed as a stop). Improved: 1>4=4 2>4=1 

| from \ to | 1 | 2 | 3 | 4 |
|:---:|:---:|:---:|:---:|:---:|
| 1 | 0 | 3 | 2 | 4 |
| 2 | - | 0 | -1 | 1 |
| 3 | - | - | 0 | 2 |
| 4 | - | 5 | 4 | 0 |

After round 4 (town 4 allowed as a stop). Improved: 3>2=7 

| from \ to | 1 | 2 | 3 | 4 |
|:---:|:---:|:---:|:---:|:---:|
| 1 | 0 | 3 | 2 | 4 |
| 2 | - | 0 | -1 | 1 |
| 3 | - | 7 | 0 | 2 |
| 4 | - | 5 | 4 | 0 |

The best route from town 1 to town 4 costs 4: first to 2 (3), then to 3 (-1), then to 4 (2). It needed towns 2 and 3 as stops, and round 3 is the one that found it, because by then 1>3 was known from round 2. The diagonal entries are all 0, so there is no negative cycle. The loop 2>3>4>2 costs 6.
