Roads (town town cost): 1-2 3, 1-3 3, 2-3 2, 2-4 7, 3-4 5, 3-5 6, 4-5 4, 4-6 9, 5-6 4. Sorted by cost, equal costs in input order.

| step | road | cost | groups before | verdict | total so far |
|:---:|:---:|:---:|:---|:---|:---:|
| 1 | 2-3 | 2 | {1} {2} {3} {4} {5} {6} | take (joins two groups) | 2 |
| 2 | 1-2 | 3 | {1} {2,3} {4} {5} {6} | take (joins two groups) | 5 |
| 3 | 1-3 | 3 | {1,2,3} {4} {5} {6} | skip (both ends already together) | 5 |
| 4 | 4-5 | 4 | {1,2,3} {4} {5} {6} | take (joins two groups) | 9 |
| 5 | 5-6 | 4 | {1,2,3} {4,5} {6} | take (joins two groups) | 13 |
| 6 | 3-4 | 5 | {1,2,3} {4,5,6} | take (joins two groups) | 18 |
| 7 | 3-5 | 6 | {1,2,3,4,5,6} | not looked at: the tree is complete | 18 |
| 8 | 2-4 | 7 | {1,2,3,4,5,6} | not looked at: the tree is complete | 18 |
| 9 | 4-6 | 9 | {1,2,3,4,5,6} | not looked at: the tree is complete | 18 |

The tree has 5 roads and cost 18. After the fifth pick the last 3 roads are not even tested, which is why a real program stops at n - 1 picks. Road 1-3 was skipped although it costs the same as road 1-2: by then towns 1 and 3 were already linked through town 2.
