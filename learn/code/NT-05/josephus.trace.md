Every third person leaves. w is the survivor position counted from 0.

| people | (previous w + 3) mod people | survivor counted from 1 |
|:---:|:---:|:---:|
| 1 | 0 | 1 |
| 2 | (0 + 3) mod 2 = 1 | 2 |
| 3 | (1 + 3) mod 3 = 1 | 2 |
| 4 | (1 + 3) mod 4 = 0 | 1 |
| 5 | (0 + 3) mod 5 = 3 | 4 |
| 6 | (3 + 3) mod 6 = 0 | 1 |
| 7 | (0 + 3) mod 7 = 3 | 4 |

With 7 people, person 4 survives.
