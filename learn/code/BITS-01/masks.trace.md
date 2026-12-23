Order forms with 8 dishes (numbered 0 to 7):

| set | items | bits | number |
|---|---|---|---:|
| A | {0, 2, 3, 6} | 01001101 | 77 |
| B | {2, 3, 4, 7} | 10011100 | 156 |
| A \| B (union) | {0, 2, 3, 4, 6, 7} | 11011101 | 221 |
| A & B (common) | {2, 3} | 00001100 | 12 |
| A without B | {0, 6} | 01000001 | 65 |
| not A | {1, 4, 5, 7} | 10110010 | 178 |

Five guests; pairs 0-1, 1-2 and 3-4 cannot sit together. Valid guest lists (including the empty one): 15 out of 32.

| person | skills |
|---:|---|
| 0 | {0, 1} |
| 1 | {1, 2} |
| 2 | {2, 3} |
| 3 | {3, 4} |
| 4 | {0, 4} |
| 5 | {2} |

Smallest team covering all 5 skills: 3 people, in 6 different ways.

Set operations, valid lists and the smallest cover matched std::set and plain loops on 2000 random cases.
