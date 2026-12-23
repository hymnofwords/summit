```output
| towns | roads | weights | heap pushes | stale pops | pushes per town | largest heap size |
|---:|---:|:---|---:|---:|---:|---:|
| 1000 | 3000 | random up to 10^6 | 1576 | 578 | 1.58 | 844 |
| 1000 | 3000 | all equal | 998 | 0 | 1.00 | 553 |
| 1000 | 10000 | random up to 10^6 | 2587 | 1587 | 2.59 | 1861 |
| 1000 | 10000 | all equal | 1000 | 0 | 1.00 | 797 |
| 100000 | 300000 | random up to 10^6 | 157740 | 57986 | 1.58 | 83573 |
| 100000 | 300000 | all equal | 99743 | 0 | 1.00 | 53586 |
| 100000 | 1000000 | random up to 10^6 | 262828 | 162828 | 2.63 | 189590 |
| 100000 | 1000000 | all equal | 100000 | 0 | 1.00 | 80093 |
```

Exit code: 0
