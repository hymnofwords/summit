Turning cat into at. The expected answer is 1 (delete the c). Left: the buggy program. Right: the correct table.

| row | buggy: j = 0, 1, 2 | correct: j = 0, 1, 2 | same? |
|:---:|:---|:---|:---:|
| 0 | 0 1 2 | 0 1 2 | yes |
| 1 | 0 1 2 | 1 1 2 | no |
| 2 | 0 0 1 | 2 1 2 | no |
| 3 | 0 1 0 | 3 2 1 | no |

The buggy program answers 0, the right answer is 1. Reading the tables row by row, the first cell that differs is row 1, column 0: it is in the first column, whose value should be 1 (delete that many letters) but is 0. Every wrong cell below and to the right comes from that one.
