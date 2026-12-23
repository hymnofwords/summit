| a | b | anagrams? | deletions |
|---|---|:---:|---:|
| listen | silent | yes | 0 |
| cabbage | baggage | no | 4 |
| abc | xyz | no | 6 |
| aab | abb | no | 2 |

groups by sorted key:

| key | words |
|---|---|
| abt | bat |
| aet | tea ate eat |
| ant | tan nat |

text cbaebabacd, pattern abc

| window start | window | anagram? |
|---:|---|:---:|
| 0 | cba | yes |
| 1 | bae | no |
| 2 | aeb | no |
| 3 | eba | no |
| 4 | bab | no |
| 5 | aba | no |
| 6 | bac | yes |
| 7 | acd | no |

anagram windows: 2

window counting agrees with checking every window on 500 random cases

| text length n | pattern length m | rebuild each window | slide the window |
|---:|---:|---:|---:|
| 1000 | 1000 | 1026 | 28000 |
| 100000 | 1000 | 101575026 | 2800000 |
| 1000000 | 1000 | 1024975026 | 28000000 |
