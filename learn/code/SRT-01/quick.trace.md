partition 5 9 2 7 1 8 3 6 around the last value (6):

| i | value | smaller than 6? | row afterwards |
|---:|---:|:---:|---|
| 0 | 5 | yes | 5 9 2 7 1 8 3 6 |
| 1 | 9 | no | 5 9 2 7 1 8 3 6 |
| 2 | 2 | yes | 5 2 9 7 1 8 3 6 |
| 3 | 7 | no | 5 2 9 7 1 8 3 6 |
| 4 | 1 | yes | 5 2 1 7 9 8 3 6 |
| 5 | 8 | no | 5 2 1 7 9 8 3 6 |
| 6 | 3 | yes | 5 2 1 3 9 8 7 6 |

after the last swap: 5 2 1 3 6 8 7 9 (pivot at position 4)

| n = 3000, input | pivot rule | comparisons |
|---|---|---:|
| shuffled | last value | 39570 |
| shuffled | random value | 40496 |
| already sorted | last value | 4498500 |
| already sorted | random value | 38096 |

reference: n log2 n = 34652, n(n-1)/2 = 4498500

smallest, 3rd smallest and largest of 8 3 5 1 9 2 7 by quickselect: 1 3 9
