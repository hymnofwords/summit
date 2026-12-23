Roads (town town length): 1 2 1, 1 3 1, 2 4 1, 3 4 1, 4 5 2, 2 5 4, 3 5 5. Start at town 1.

| step | settled | look at each road | distance and number of cheapest routes afterwards (towns 1 to 5) |
|:---:|:---:|:---|:---|
| 1 | 1 (at 0) | 1-2 better, ways = 1; 1-3 better, ways = 1 | 0/1  1/1  1/1  inf/0  inf/0 |
| 2 | 2 (at 1) | 2-1 worse; 2-4 better, ways = 1; 2-5 better, ways = 1 | 0/1  1/1  1/1  2/1  5/1 |
| 3 | 3 (at 1) | 3-1 worse; 3-4 tie, ways = 2; 3-5 worse | 0/1  1/1  1/1  2/2  5/1 |
| 4 | 4 (at 2) | 4-2 worse; 4-3 worse; 4-5 better, ways = 2 | 0/1  1/1  1/1  2/2  4/2 |
| 5 | 5 (at 4) | 5-4 worse; 5-2 worse; 5-3 worse | 0/1  1/1  1/1  2/2  4/2 |

Each entry is distance/ways. Town 4 is reached at distance 2 along two equal routes, through town 2 and through town 3, so it ends with 2 ways. Town 5 is then reached from town 4 at distance 4 with 2 ways, and the direct roads (cost 5 and 6) are worse. The answer for town 5 is 4 with 2 cheapest routes.
