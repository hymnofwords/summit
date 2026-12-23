```output
| cities n | order of joins | naive | by size | by rank | log2 n |
|---:|:---|---:|---:|---:|---:|
| 1024 | chain: (1,2), (2,3), ... | 1023 | 1 | 1 | 10 |
| 1024 | random pairs | 193 | 5 | 5 | 10 |
| 1024 | balanced pairing | 10 | 10 | 10 | 10 |
| 8192 | chain: (1,2), (2,3), ... | 8191 | 1 | 1 | 13 |
| 8192 | random pairs | 1457 | 6 | 6 | 13 |
| 8192 | balanced pairing | 13 | 13 | 13 | 13 |
| 32768 | chain: (1,2), (2,3), ... | 32767 | 1 | 1 | 15 |
| 32768 | random pairs | 5685 | 6 | 6 | 15 |
| 32768 | balanced pairing | 15 | 15 | 15 | 15 |
```

Exit code: 0
