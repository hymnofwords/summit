Heights 1, 3, 6 with c = 2. Each earlier position j is a line with slope -2h[j] and intercept dp[j] + h[j]^2.

| i | h[i] | lines so far (m, b) | best m*h+b | dp[i] |
|:---:|:---:|:---|:---:|:---:|
| 0 | 1 | none | - | 0 |
| 1 | 3 | (-2, 1) | -5 | 6 |
| 2 | 6 | (-2, 1), (-6, 15) | -21 | 17 |
