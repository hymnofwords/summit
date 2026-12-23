Array 1 2 3 4, rebuild after 2 changes.

| operation | prefix sums | pending list | answer |
|:---|:---|:---|:---:|
| start | 0 1 3 6 10 | empty | - |
| add 10 at position 1 | 0 1 3 6 10 | (1,+10) | - |
| sum 0..3 | 0 1 3 6 10 | (1,+10) | 20 |
| add 5 at position 3 | rebuilt: 0 1 13 16 25 | empty | - |
| sum 1..2 | 0 1 13 16 25 | empty | 15 |
