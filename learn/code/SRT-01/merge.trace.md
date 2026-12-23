splitting 6 2 8 1 7 3 5 4:

    [6 2 8 1 7 3 5 4]
      [6 2 8 1]
        [6 2]
          [6]
          [2]
        [8 1]
          [8]
          [1]
      [7 3 5 4]
        [7 3]
          [7]
          [3]
        [5 4]
          [5]
          [4]

sorted: 1 2 3 4 5 6 7 8 after 17 comparisons

| n | comparisons | n * log2(n) |
|---:|---:|---:|
| 8 | 16 | 24 |
| 64 | 301 | 384 |
| 1024 | 8951 | 10240 |
| 100000 | 1536211 | 1660964 |

inversions of 4 7 1 9 3 5 2 counted by merging: 12 (checked against the double loop on 500 random arrays)
