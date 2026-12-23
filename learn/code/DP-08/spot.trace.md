Values 2, 2, 3 with c = 5: the prefix sums are the query points.

| i | prefix P | best over j of (dp[j] + (P - P[j])^2) + 5 |
|:---:|:---:|:---:|
| 1 | 2 | 9 |
| 2 | 4 | 18 |
| 3 | 7 | 32 |
