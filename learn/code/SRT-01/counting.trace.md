values 3 1 4 1 5 2 6 2 5 3 5 (all in 0..6)

| value | how many |
|---:|---:|
| 0 | 0 |
| 1 | 2 |
| 2 | 2 |
| 3 | 2 |
| 4 | 1 |
| 5 | 3 |
| 6 | 1 |

sorted: 1 1 2 2 3 3 4 5 5 5 6 

records (key, id): (2,1) (0,2) (2,3) (1,4) (0,5) (2,6) (1,7)

| key | first output place |
|---:|---:|
| 0 | 0 |
| 1 | 2 |
| 2 | 4 |

stable result (key, id): (0,2) (0,5) (1,4) (1,7) (2,1) (2,3) (2,6)

radix sort of 507 38 214 9 382 77 450 123, one digit at a time:

| pass | sorting by | row after the pass |
|---:|---|---|
| 1 | digit worth 1 | 450 382 123 214 507 77 38 9 |
| 2 | digit worth 10 | 507 9 214 123 38 450 77 382 |
| 3 | digit worth 100 | 9 38 77 123 214 382 450 507 |

checked against std::sort on 300 random arrays

| n | largest value | counting sort steps (n + max) | n log2 n |
|---:|---:|---:|---:|
| 1000000 | 100 | 1000100 | 19931569 |
| 1000000 | 1000000 | 2000000 | 19931569 |
| 1000 | 1000000000 | 1000001000 | 9966 |
