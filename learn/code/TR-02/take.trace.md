Town values: 1:5, 2:4, 3:3, 4:6, 5:2, 6:5, 7:3, 8:4, 9:6. Choose towns, no two joined by a road, with the largest total value. `take` = best total in the subtree when the town is chosen, `skip` = best total when it is not.

| town | value | take (own value + skip of each child) | skip (best of take or skip for each child) |
|:---:|:---:|:---|:---|
| 9 | 6 | 6 = 6 | 0 |
| 7 | 3 | 3 = 3 | 0 |
| 6 | 5 | 5 = 5 | 0 |
| 8 | 4 | 4 + 0 = 4 | 6 = 6 |
| 5 | 2 | 2 + 0 + 0 = 2 | 5 + 3 = 8 |
| 4 | 6 | 6 = 6 | 0 |
| 3 | 3 | 3 + 6 = 9 | 6 = 6 |
| 2 | 4 | 4 + 0 + 8 = 12 | 6 + 8 = 14 |
| 1 | 5 | 5 + 14 + 6 = 25 | 14 + 9 = 23 |

At the root the larger of take (25) and skip (23) is 25. The set behind it is towns 1, 4, 6, 7 and 9: values 5 + 6 + 5 + 3 + 6 = 25. No two of them share a road.

Now lamps: the fewest lamps so that every town has a lamp or a neighbour with a lamp. Three situations for each town: `lamp` = it has a lamp, `below` = no lamp but a child has one, `hungry` = no lamp and no child has one (its parent must light it). 'inf' means impossible.

| town | children | lamp | below | hungry |
|:---:|:---|:---:|:---:|:---:|
| 9 | none | 1 | inf | 0 |
| 7 | none | 1 | inf | 0 |
| 6 | none | 1 | inf | 0 |
| 8 | 9 | 1 | 1 | inf |
| 5 | 6, 7 | 1 | 2 | inf |
| 4 | none | 1 | inf | 0 |
| 3 | 8 | 2 | 1 | 1 |
| 2 | 4, 5 | 2 | 2 | inf |
| 1 | 2, 3 | 4 | 3 | 3 |

At the root the root is lit either by its own lamp (4) or from below (3), so the fewest lamps is 3. One choice: lamps at towns 2, 5 and 8.
