Looking for a pair that adds up to 30:

| step | i | j | a[i] | a[j] | sum | move |
|---:|---:|---:|---:|---:|---:|---|
| 1 | 0 | 7 | 3 | 25 | 28 | i moves right |
| 2 | 1 | 7 | 5 | 25 | 30 | found |

A pair exists.

Looking for a pair that adds up to 31:

| step | i | j | a[i] | a[j] | sum | move |
|---:|---:|---:|---:|---:|---:|---|
| 1 | 0 | 7 | 3 | 25 | 28 | i moves right |
| 2 | 1 | 7 | 5 | 25 | 30 | i moves right |
| 3 | 2 | 7 | 8 | 25 | 33 | j moves left |
| 4 | 2 | 6 | 8 | 21 | 29 | i moves right |
| 5 | 3 | 6 | 11 | 21 | 32 | j moves left |
| 6 | 3 | 5 | 11 | 16 | 27 | i moves right |
| 7 | 4 | 5 | 14 | 16 | 30 | i moves right |

The pointers met: no pair.

Sorted values: 1 2 4 4 7 8 9 

| step | i | j | a[i] + a[j] | pairs added | running total |
|---:|---:|---:|---:|---:|---:|
| 1 | 0 | 6 | 10 | 6 | 6 |
| 2 | 1 | 6 | 11 | 0 | 6 |
| 3 | 1 | 5 | 10 | 4 | 10 |
| 4 | 2 | 5 | 12 | 0 | 10 |
| 5 | 2 | 4 | 11 | 0 | 10 |
| 6 | 2 | 3 | 8 | 1 | 11 |

Pairs with a total of at most 10: 11

Value pairs with sum 8 in 1 2 2 3 4 4 4 5 6 6: (2,6) (3,5) (4,4)

Closest total to 31 on the shelf is off by 1, and to 100 it is off by 54.

Gap 13 exists: 1, gap 1 exists: 0, gap 3: 1.

All five routines matched a double loop on 3000 random arrays.
