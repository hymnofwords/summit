| after | real row | start index | storage row | cup 4 is at |
|---|---|---:|---|---:|
| (start) | 1 2 3 4 5 6 | 0 | 1 2 3 4 5 6 | 4 |
| S 1 4 | 4 2 3 1 5 6 | 0 | 4 2 3 1 5 6 | 1 |
| R 2 | 3 1 5 6 4 2 | 2 | 4 2 3 1 5 6 | 5 |
| S 2 6 | 3 2 5 6 4 1 | 2 | 4 1 3 2 5 6 | 5 |
| R 9 | 6 4 1 3 2 5 | 5 | 4 1 3 2 5 6 | 2 |
| S 3 3 | 6 4 1 3 2 5 | 5 | 4 1 3 2 5 6 | 2 |

random games where naive, offset, forward tracking and backward tracking agree: 3000 of 3000

after S 1 4, R 2, S 2 6, R 9 the cup at position 3 is 1 and cup 4 is at position 2
