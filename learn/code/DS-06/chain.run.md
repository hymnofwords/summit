```output
| cities n | calls | no compression | full compression | path halving |
|---:|:---|---:|---:|---:|
| 1000 | find(1) n times | 999000 | 1998 | 1991 |
| 1000 | find(1) ... find(n) | 499500 | 1997 | 2452 |
| 10000 | find(1) n times | 99990000 | 19998 | 19991 |
| 10000 | find(1) ... find(n) | 49995000 | 19997 | 24701 |
| 30000 | find(1) n times | 899970000 | 59998 | 59989 |
| 30000 | find(1) ... find(n) | 449985000 | 59997 | 74152 |
```

Exit code: 0
