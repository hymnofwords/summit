numbers: 12 = 1100, 10 = 1010, 15 = 1111, 9 = 1001, 6 = 0110; pick k = 3

| bit | candidate | numbers containing it | count | enough (>= 3)? | answer after |
|---:|:---:|---|---:|:---:|:---:|
| 3 | 1000 | 12, 10, 15, 9 | 4 | yes | 1000 |
| 2 | 1100 | 12, 15 | 2 | no | 1000 |
| 1 | 1010 | 10, 15 | 2 | no | 1000 |
| 0 | 1001 | 15, 9 | 2 | no | 1000 |

biggest AND = 8 (for example 12 & 10 & 15 = 8)
