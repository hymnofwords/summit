| step | row after inserting the value (the sorted part ends at the semicolon) | shifts so far |
|---:|---|---:|
| 1 | 3 7 ; 9 4 8 2 | 1 |
| 2 | 3 7 9 ; 4 8 2 | 1 |
| 3 | 3 4 7 9 ; 8 2 | 3 |
| 4 | 3 4 7 8 9 ; 2 | 4 |
| 5 | 2 3 4 7 8 9 | 9 |

shifts equal inversions on 500 random arrays; inserting one by one into a sorted vector gives the same row

| n = 2000, the input is | shifts | compared with n(n-1)/2 = 1999000 |
|---|---:|---:|
| already sorted | 0 | 0.0% |
| sorted, then 20 random swaps | 27176 | 1.4% |
| shuffled | 984420 | 49.2% |
| reversed | 1999000 | 100.0% |
