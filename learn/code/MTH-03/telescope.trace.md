| n | sum of 1/(i(i+1)) | n / (n + 1) |
|---:|---|---|
| 1 | 1/2 | 1/2 |
| 2 | 2/3 | 2/3 |
| 3 | 3/4 | 3/4 |
| 4 | 4/5 | 4/5 |
| 10 | 10/11 | 10/11 |
| 20 | 20/21 | 20/21 |

Each term is 1/i - 1/(i+1), so the sum collapses to 1 - 1/(n+1).

| n | product of (1 + 1/i) | n + 1 |
|---:|---|---:|
| 1 | 2/1 | 2 |
| 2 | 3/1 | 3 |
| 3 | 4/1 | 4 |
| 5 | 6/1 | 6 |
| 10 | 11/1 | 11 |

| n | sum of i * i! | (n + 1)! - 1 |
|---:|---:|---:|
| 1 | 1 | 1 |
| 2 | 5 | 5 |
| 3 | 23 | 23 |
| 4 | 119 | 119 |
| 5 | 719 | 719 |
| 15 | 20922789887999 | 20922789887999 |

Sum of i(i+1) equals n(n+1)(n+2)/3 for every n up to 300: use i(i+1) = [i(i+1)(i+2) - (i-1)i(i+1)] / 3.

List 7 2 9 4 4 10: sum of neighbour differences = 3 = last - first = 3
After sorting, the gaps add up to max - min = 8.

| l | r | a[l] + ... + a[r] | P[r+1] - P[l] |
|---:|---:|---:|---:|
| 0 | 5 | 36 | 36 |
| 1 | 3 | 15 | 15 |
| 2 | 2 | 9 | 9 |
| 4 | 5 | 14 | 14 |

Range sums from prefix differences matched direct sums on 500 random lists.
