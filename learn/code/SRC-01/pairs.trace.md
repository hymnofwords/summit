pairs i < j for n = 5: 01 02 03 04 12 13 14 23 24 34 
triples i < j < k for n = 5: 012 013 014 023 024 034 123 124 134 234 

| loops | pair iterations | triple iterations |
|---|---:|---:|
| n = 5, every index from 0 to n-1 | 25 | 125 |
| n = 5, i != j (ordered pairs) | 20 | |
| n = 5, i < j (pairs), i < j < k (triples) | 10 | 10 |
| n = 10, every index from 0 to n-1 | 100 | 1000 |
| n = 10, i != j (ordered pairs) | 90 | |
| n = 10, i < j (pairs), i < j < k (triples) | 45 | 120 |
| n = 100, every index from 0 to n-1 | 10000 | 1000000 |
| n = 100, i != j (ordered pairs) | 9900 | |
| n = 100, i < j (pairs), i < j < k (triples) | 4950 | 161700 |

array 2 3 4 5 10: pairs with sum divisible by 3 = 4, triangle triples = 3

| n | triples i < j < k | checks with the sorted early stop | same count |
|---:|---:|---:|:---:|
| 20 | 1140 | 607 | yes |
| 60 | 34220 | 18621 | yes |
| 200 | 1313400 | 678728 | yes |
ordered loops divided by 2 and by 6 agree on 2000 random arrays
