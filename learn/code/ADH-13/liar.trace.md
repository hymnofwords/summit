| question | asked | reply | clean values | one-lie values |
|---|---|---|---|---|
| 1 | x <= 6 ? | no | 7 8 9 10 11 12 | 1 2 3 4 5 6 |
| 2 | x <= 9 ? | no (false) | 10 11 12 | 7 8 9 |
| 3 | x <= 10 ? | yes | 10 | 7 8 9 11 12 |
| 4 | x <= 9 ? | yes | none | 7 8 9 10 |
| 5 | x <= 8 ? | no | none | 9 10 |
| 6 | x <= 9 ? | yes | none | 9 |

Survivor: 9.

| n | counting bound | weighted rule, worst case | best threshold strategy | ask twice |
|---|---|---|---|---|
| 2 | 3 | 3 | 3 | 3 |
| 3 | 4 | 5 | 5 | 5 |
| 4 | 5 | 5 | 5 | 5 |
| 6 | 6 | 6 | 6 | 7 |
| 8 | 6 | 7 | 7 | 7 |
| 12 | 7 | 7 | 7 | 9 |
| 16 | 7 | 8 | 8 | 9 |
| 24 | 8 | 9 | 9 | 11 |
| 64 | 10 | 10 | not computed | 13 |
| 100 | 11 | 11 | not computed | 15 |
| 128 | 11 | 12 | not computed | 15 |
| 500 | 13 | 14 | not computed | 19 |
| 1000 | 14 | 15 | not computed | 21 |

For every n from 2 to 600 the weighted rule needs at most 1 question(s) above the counting bound.
