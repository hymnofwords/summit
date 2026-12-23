```output
| places / coins n | top of the hill: worst case measured | spoiled jars: worst case measured | light coin: worst case measured | bound for 2 replies: ceil(log2 n) | bound for the jars: ceil(log2 (n + 1)) | bound for 3 replies: ceil(log3 n) |
|---:|---:|---:|---:|---:|---:|---:|
| 1 | 0 | 1 | 0 | 0 | 1 | 0 |
| 2 | 1 | 2 | 1 | 1 | 2 | 1 |
| 3 | 2 | 2 | 1 | 2 | 2 | 1 |
| 5 | 3 | 3 | 2 | 3 | 3 | 2 |
| 8 | 3 | 4 | 2 | 3 | 4 | 2 |
| 9 | 4 | 4 | 2 | 4 | 4 | 2 |
| 10 | 4 | 4 | 3 | 4 | 4 | 3 |
| 27 | 5 | 5 | 3 | 5 | 5 | 3 |
| 100 | 7 | 7 | 5 | 7 | 7 | 5 |
| 1000 | 10 | 10 | 7 | 10 | 10 | 7 |
| 5000 | 13 | 13 | 8 | 13 | 13 | 8 |

Every measured column equals its bound: the searches use exactly as many questions as the information bound says is unavoidable. The jar search has n + 1 possible answers, so it is compared with ceil(log2 (n + 1)).
```

Exit code: 0
