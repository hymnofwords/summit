All 8 subsets of {1, 2, 3} in the order of the search (skip first, then take):

- {}
- {3}
- {2}
- {2, 3}
- {1}
- {1, 3}
- {1, 2}
- {1, 2, 3}

Picking 3 of 1..5 (10 ways):

- {1, 2, 3}
- {1, 2, 4}
- {1, 2, 5}
- {1, 3, 4}
- {1, 3, 5}
- {1, 4, 5}
- {2, 3, 4}
- {2, 3, 5}
- {2, 4, 5}
- {3, 4, 5}

Number of combinations, from the search and from Pascal's triangle:

| n | k = 0 | k = 1 | k = 2 | k = 3 | k = 4 |
|---:|---:|---:|---:|---:|---:|
| 4 | 1 | 4 | 6 | 4 | 1 |
| 5 | 1 | 5 | 10 | 10 | 5 |
| 6 | 1 | 6 | 15 | 20 | 15 |
| 7 | 1 | 7 | 21 | 35 | 35 |
| 8 | 1 | 8 | 28 | 56 | 70 |

Triples from 1..10 with a sum divisible by 5: 24 of them, the first is {1, 2, 7}.

The recursion matched the mask loop for every n up to 12 and every k (91 pairs), including the divisible-sum counts.
