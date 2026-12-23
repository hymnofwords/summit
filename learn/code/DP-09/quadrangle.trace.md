Prefix sums 0 2 3 6 and w(j,i) = (p[i] - p[j])^2. Each small square must satisfy near + near <= far + short.

| j | i | w(j,i) + w(j+1,i+1) | w(j,i+1) + w(j+1,i) | holds |
|:---:|:---:|:---:|:---:|:---:|
| 0 | 1 | 5 | 9 | yes |
| 0 | 2 | 25 | 37 | yes |
| 1 | 2 | 10 | 16 | yes |
