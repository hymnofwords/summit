```output
| n = m | full table: cells stored, computed | two rows: cells stored, computed | divide and conquer: cells stored, computed | computed vs full table | same length? |
|---:|---:|:---|:---|---:|:---|
| 100 | 10201, 10000 | 202, 10000 | 404, 19857 | 1.99 times | yes |
| 500 | 251001, 250000 | 1002, 250000 | 2004, 499053 | 2.00 times | yes |
| 1000 | 1002001, 1000000 | 2002, 1000000 | 4004, 1998160 | 2.00 times | yes |
| 2000 | 4004001, 4000000 | 4002, 4000000 | 8004, 7996188 | 2.00 times | yes |
```

Exit code: 0
