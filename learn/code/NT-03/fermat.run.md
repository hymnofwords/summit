```output
modulus 17: a * a^(m-2) mod m for a = 1..16

| a | a^(m-2) mod m | a * that mod m | works? |
|---:|---:|---:|:---:|
| 1 | 1 | 1 | yes |
| 2 | 9 | 1 | yes |
| 3 | 6 | 1 | yes |
| 4 | 13 | 1 | yes |
| 5 | 7 | 1 | yes |
| 6 | 3 | 1 | yes |
| 7 | 5 | 1 | yes |
| 8 | 15 | 1 | yes |
| 9 | 2 | 1 | yes |
| 10 | 12 | 1 | yes |
| 11 | 14 | 1 | yes |
| 12 | 10 | 1 | yes |
| 13 | 4 | 1 | yes |
| 14 | 11 | 1 | yes |
| 15 | 8 | 1 | yes |
| 16 | 16 | 1 | yes |

16 of 16 values of a work

modulus 15: a * a^(m-2) mod m for a = 1..14

| a | a^(m-2) mod m | a * that mod m | works? |
|---:|---:|---:|:---:|
| 1 | 1 | 1 | yes |
| 2 | 2 | 4 | no |
| 3 | 3 | 9 | no |
| 4 | 4 | 1 | yes |
| 5 | 5 | 10 | no |
| 6 | 6 | 6 | no |
| 7 | 7 | 4 | no |
| 8 | 8 | 4 | no |
| 9 | 9 | 6 | no |
| 10 | 10 | 10 | no |
| 11 | 11 | 1 | yes |
| 12 | 12 | 9 | no |
| 13 | 13 | 4 | no |
| 14 | 14 | 1 | yes |

4 of 14 values of a work
```

Exit code: 0
