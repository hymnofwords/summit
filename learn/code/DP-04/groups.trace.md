All non-empty submasks of 1011 (items 0, 1, 3), in the order the loop visits them.

| step | sub (binary) | items | what is left |
|:---:|:---:|:---|:---:|
| 1 | 1011 | 0, 1, 3 | 0000 |
| 2 | 1010 | 1, 3 | 0001 |
| 3 | 1001 | 0, 3 | 0010 |
| 4 | 1000 | 3 | 0011 |
| 5 | 0011 | 0, 1 | 1000 |
| 6 | 0010 | 1 | 1001 |
| 7 | 0001 | 0 | 1010 |

Seven steps for three items: 2 to the power 3, minus the empty set.
