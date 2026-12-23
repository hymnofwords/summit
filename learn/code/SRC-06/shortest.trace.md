| r | a[r] | what happens | segment [l..r] | sum | shortest so far |
|---:|---:|---|---|---:|---:|
| 0 | 4 | grow | [0..0] | 4 | none |
| 1 | 1 | grow | [0..1] | 5 | none |
| 2 | 1 | grow | [0..2] | 6 | none |
| 3 | 3 | enough, length 4, drop 4 | [0..3] | 9 | 4 |
| 4 | 2 | grow | [1..4] | 7 | 4 |
| 5 | 5 | enough, length 5, drop 1; enough, length 4, drop 1; enough, length 3, drop 3 | [1..5] | 12 | 3 |
| 6 | 1 | enough, length 3, drop 2 | [4..6] | 8 | 3 |
