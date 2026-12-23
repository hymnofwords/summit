Keep S = sum of count x count x value while the window grows and shrinks over 3 1 3 3.

| step | value | count before | change to S | S |
|:---|:---:|:---:|:---:|:---:|
| add | 3 | 0 | +3 | 3 |
| add | 1 | 0 | +1 | 4 |
| add | 3 | 1 | +9 | 13 |
| add | 3 | 2 | +15 | 28 |
| remove | 3 | 3 | -15 | 13 |
| remove | 1 | 1 | -1 | 12 |
