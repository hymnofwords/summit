| n | pairs | triples | subsets 2^n | orders n! |
|---:|---:|---:|---:|---:|
| 8 | 28 | 56 | 256 | 40320 |
| 10 | 45 | 120 | 1024 | 3628800 |
| 12 | 66 | 220 | 4096 | 479001600 |
| 15 | 105 | 455 | 32768 | 1.3e+12 |
| 20 | 190 | 1140 | 1048576 | 2.4e+18 |
| 25 | 300 | 2300 | 33554432 | 1.6e+25 |
| 30 | 435 | 4060 | 1073741824 | 2.7e+32 |

If checking one candidate costs n steps, does the whole search fit in one second?

| n | subsets (2^n times n) | orders (n! times n) |
|---:|:---:|:---:|
| 10 | yes | yes |
| 15 | yes | no |
| 18 | yes | no |
| 20 | yes | no |
| 22 | yes | no |
| 25 | no | no |

| n for orders | n! times n | fits |
|---:|---:|:---:|
| 8 | 322560 | yes |
| 9 | 3265920 | yes |
| 10 | 36288000 | yes |
| 11 | 439084800 | no |
| 12 | 5748019200 | no |

| n | subsets | additions, sum each subset | additions, carry the sum |
|---:|---:|---:|---:|
| 10 | 867 of 1024 | 5120 | 1023 |
| 14 | 8728 of 16384 | 114688 | 16383 |
| 18 | 60743 of 262144 | 2359296 | 262143 |

measured: 1048576 masks for n = 20, 40320 orders for n = 8, 435 pairs for n = 30
