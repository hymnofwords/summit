Pushed in this order:

| arrival | name | priority |
|---:|---|---:|
| 0 | print | 2 |
| 1 | backup | 5 |
| 2 | email | 5 |
| 3 | tidy | 1 |
| 4 | alarm | 5 |

Popped:

| pop | name | priority | arrival |
|---:|---|---:|---:|
| 1 | backup | 5 | 1 |
| 2 | email | 5 | 2 |
| 3 | alarm | 5 | 4 |
| 4 | print | 2 | 0 |
| 5 | tidy | 1 | 3 |
