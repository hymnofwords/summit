Keys with # as backspace:

| keys | text |
|---|---|
| `ab#c` | ac |
| `###a` | a |
| `abc###` | (empty) |
| `x#y#z` | z |

An editing session (T = type, B = backspace, U = undo, R = redo):

| step | command | text | undo stack | redo stack |
|---:|---|---|---:|---:|
| 1 | Ta | a | 1 | 0 |
| 2 | Tb | ab | 2 | 0 |
| 3 | Tc | abc | 3 | 0 |
| 4 | B | ab | 4 | 0 |
| 5 | U | abc | 3 | 1 |
| 6 | U | ab | 2 | 2 |
| 7 | R | abc | 3 | 1 |
| 8 | Tx | abcx | 4 | 0 |
| 9 | R | abcx | 4 | 0 |
| 10 | U | abc | 3 | 1 |
| 11 | U | ab | 2 | 2 |
| 12 | U | a | 1 | 3 |
| 13 | U | (empty) | 0 | 4 |

The two-stack editor matched the list-of-snapshots editor on 120000 random commands.
