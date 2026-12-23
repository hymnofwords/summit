| n | shift r | rotated | fixed points | cycles | gcd(n, r) |
|---:|---:|---|---:|---:|---:|
| 6 | 1 | 2 3 4 5 6 1 | 0 | 1 | 1 |
| 6 | 2 | 3 4 5 6 1 2 | 0 | 2 | 2 |
| 6 | 3 | 4 5 6 1 2 3 | 0 | 3 | 3 |
| 7 | 3 | 4 5 6 7 1 2 3 | 0 | 1 | 1 |
| 8 | 4 | 5 6 7 8 1 2 3 4 | 0 | 4 | 4 |

| n = 6, k ascents | smallest permutation |
|---:|---|
| 0 | 6 5 4 3 2 1 |
| 1 | 1 6 5 4 3 2 |
| 2 | 1 2 6 5 4 3 |
| 3 | 1 2 3 6 5 4 |
| 4 | 1 2 3 4 6 5 |
| 5 | 1 2 3 4 5 6 |

At most 3 neighbour swaps on 5 3 4 1 2: 1 5 3 4 2 

Smallest-with-k-ascents matched a scan of every permutation up to n = 8, the swap greedy matched a full search, and rotations are permutations with gcd(n, r) cycles.
