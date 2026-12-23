| step | recursion | next_permutation |
|---:|:---:|:---:|
| 1 | 0 1 2 | 0 1 2 |
| 2 | 0 2 1 | 0 2 1 |
| 3 | 1 0 2 | 1 0 2 |
| 4 | 1 2 0 | 1 2 0 |
| 5 | 2 0 1 | 2 0 1 |
| 6 | 2 1 0 | 2 1 0 |

the two methods give the same orders in the same sequence for every n from 0 to 7

items 1 1 2: next_permutation gives 3 different orders: [1 1 2] [1 2 1] [2 1 1] 
the recursion above treats the two 1s as different items and gives 6 orders

8 people, 6 pairs who dislike each other: 7160 good rows out of 40320 orders; the building search visited 25067 nodes, the generate-and-test version looked at 40320 complete orders

| route | length |
|---|---:|
| 0 1 2 3 0 | 26 |
| 0 1 3 2 0 | 23 |
| 0 2 1 3 0 | 29 |
| 0 2 3 1 0 | 23 |
| 0 3 1 2 0 | 29 |
| 0 3 2 1 0 | 26 |

shortest tour: 23
