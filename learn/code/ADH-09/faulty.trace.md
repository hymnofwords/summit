Sixteen lamps. Lamps 3, 14 and 15 are broken, and the program does not know that.

| question | range | reply | derived for the other half |
|---:|---|---:|---|
| 1 | 1..16 | 3 | the whole row |
| 2 | 1..8 | 1 | 9..16 holds 3 - 1 = 2 |
| 3 | 1..4 | 1 | 5..8 holds 1 - 1 = 0 |
| 4 | 1..2 | 0 | 3..4 holds 1 - 0 = 1 |
| 5 | 3..3 | 1 | 4..4 holds 1 - 1 = 0 |
| 6 | 9..12 | 0 | 13..16 holds 2 - 0 = 2 |
| 7 | 13..14 | 1 | 15..16 holds 2 - 1 = 1 |
| 8 | 13..13 | 0 | 14..14 holds 1 - 0 = 1 |
| 9 | 15..15 | 1 | 16..16 holds 1 - 1 = 0 |

Broken: 3 14 15. Questions: 9, and the limit 1 + 3 x 4 = 13.
