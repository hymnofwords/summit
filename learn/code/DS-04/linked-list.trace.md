| operation | next | prev | reading the list from the sentinel |
|---|---|---|---|
| start: only the sentinel | 0 | 0 | |
| insert 10 after the sentinel (place 1) | 1 0 | 1 0 | 10 |
| insert 30 after place 1 (place 2) | 1 2 0 | 2 0 1 | 10 30 |
| insert 20 after place 1 (place 3) | 1 3 0 2 | 2 0 3 1 | 10 20 30 |
| erase place 2 (the value 30) | 1 3 0 0 | 3 0 3 1 | 10 20 |
| erase place 1 (the value 10) | 3 3 0 0 | 3 0 3 0 | 20 |
