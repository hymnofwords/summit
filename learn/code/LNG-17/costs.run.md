```output
n = 1000000 random numbers per list

How many numbers of list b also occur in list a?
| way | seconds |
|---|---:|
| set | 1.04 |
| unordered_set | 0.24 |
| sort both, then walk | 0.11 |

How often does the most frequent value occur? (values in 1 .. 1000000)
| way | seconds |
|---|---:|
| map | 0.41 |
| unordered_map | 0.10 |
| array | 0.00 |

Push n numbers, then n times: take the smallest out and push a new number.
| way | seconds |
|---|---:|
| multiset | 1.20 |
| priority_queue | 0.07 |
```

Exit code: 0
