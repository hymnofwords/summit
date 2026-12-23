Roads: 1 2 2, 2 3 2, 1 3 5, 3 4 1. A trip may reuse roads. For each town the table keeps the best and the second-best price (best/second).

| step | taken | updates | best/second of towns 1 to 4 |
|:---:|:---:|:---|:---|
| 1 | 0 at town 1 | town 2 best 2; town 3 best 5 | 0/-  2/-  5/-  -/-   |
| 2 | 2 at town 2 | town 1 second 4; town 3 best 4 | 0/4  2/-  4/5  -/-   |
| 3 | 4 at town 1 | town 2 second 6 | 0/4  2/6  4/5  -/-   |
| 4 | 4 at town 3 | town 4 best 5 | 0/4  2/6  4/5  5/-   |
| 5 | 5 at town 3 | town 4 second 6 | 0/4  2/6  4/5  5/6   |
| 6 | 5 at town 4 | nothing | 0/4  2/6  4/5  5/6   |
| 7 | 6 at town 2 | nothing | 0/4  2/6  4/5  5/6   |
| 8 | 6 at town 4 | nothing | 0/4  2/6  4/5  5/6   |

The cheapest trip from 1 to 4 costs 5 (1-2-3-4). The second-best price is 6 (1-3-4 costs 6 as well). The towns 1 and 2 show how a second price can come from walking a road forth and back: town 1 gets second price 4, which is 1-2-1.
