A queue made of two stacks. Stacks are written bottom to top.

| operation | in | out | moves so far |
|:---|:---|:---|:---:|
| add 1 | 1 | - | 0 |
| add 2 | 1 2 | - | 0 |
| add 3 | 1 2 3 | - | 0 |
| remove, gives 1 | - | 3 2 | 3 |
| add 4 | 4 | 3 2 | 3 |
| remove, gives 2 | 4 | 3 | 3 |
| remove, gives 3 | 4 | - | 3 |
| remove, gives 4 | - | - | 4 |

Four elements, four moves: each element is carried across once.
