One till, customers in order of arrival:

| customer | arrives | takes | finishes | waited |
|---:|---:|---:|---:|---:|
| 1 | 0 | 4 | 4 | 0 |
| 2 | 1 | 2 | 6 | 3 |
| 3 | 2 | 3 | 9 | 4 |
| 4 | 10 | 1 | 11 | 0 |
| 5 | 11 | 5 | 16 | 0 |

Round robin with slice 3 on jobs needing 5 3 8 2 units:

| job | needs | finishes at |
|---:|---:|---:|
| 1 | 5 | 13 |
| 2 | 3 | 6 |
| 3 | 8 | 18 |
| 4 | 2 | 11 |

Fewest steps from 1 with "add 1" and "double":

| target | steps |
|---:|---:|
| 1 | 0 |
| 2 | 1 |
| 3 | 2 |
| 7 | 4 |
| 10 | 4 |
| 100 | 8 |

Train built with B B F F B and cars 1 2 3 4 5: 4 3 1 2 5

All four helpers matched an independent method on 4000 random cases each.
