| Line | left | right | spare |
|---|---:|---:|---:|
| `int left = 4;` | 4 |  |  |
| `int right = 9;` | 4 | 9 |  |
| `left = right;` | 9 | 9 |  |
| `right = left;` | 9 | 9 |  |

| Line | left | right | spare |
|---|---:|---:|---:|
| `int left = 4, right = 9;` | 4 | 9 |  |
| `int spare = left;` | 4 | 9 | 4 |
| `left = right;` | 9 | 9 | 4 |
| `right = spare;` | 9 | 4 | 4 |
