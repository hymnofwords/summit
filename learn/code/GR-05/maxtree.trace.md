The same roads, but the *largest* total: heaviest road first. Costs 9, 7, 6, 5, 4, 4, 3, 3, 2.

| step | road | cost | groups before | verdict | total so far |
|:---:|:---:|:---:|:---|:---|:---:|
| 1 | 4-6 | 9 | {1} {2} {3} {4} {5} {6} | take | 9 |
| 2 | 2-4 | 7 | {1} {2} {3} {4,6} {5} | take | 16 |
| 3 | 3-5 | 6 | {1} {2,4,6} {3} {5} | take | 22 |
| 4 | 3-4 | 5 | {1} {2,4,6} {3,5} | take | 27 |
| 5 | 4-5 | 4 | {1} {2,3,4,5,6} | skip (a cycle) | 27 |
| 6 | 5-6 | 4 | {1} {2,3,4,5,6} | skip (a cycle) | 27 |
| 7 | 1-2 | 3 | {1} {2,3,4,5,6} | take | 30 |
| 8 | 1-3 | 3 | {1,2,3,4,5,6} | not looked at: the tree is complete | 30 |
| 9 | 2-3 | 2 | {1,2,3,4,5,6} | not looked at: the tree is complete | 30 |

The heaviest spanning tree costs 30; the cheapest costs 18. If the costs were all negated, the cheapest tree of the negated costs would be exactly this tree.
