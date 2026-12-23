| Mistake | Smallest array that breaks it | Question | Wrong walk says | Right answer |
|---|---|---|---:|---:|
| Going right without subtracting the left half | {0, 1, 1, 0} | kth(2) | 3 | 2 |
| No check that the whole array reaches k | {0} | kth(1) | 0 | -1 |
| kth on an array with negative values | {1, -1} | kth(1) | -1 | 0 |
| Trying the right half first | {0, 0} | first(0, from 0) | 1 | 0 |
| Rejecting a node whose maximum equals x | {0} | first(0, from 0) | -1 | 0 |
| Choosing one child and never coming back | {1, 0, 1} | first(1, from 1) | -1 | 2 |
| On a tie, going to the right child | {0, 0} | minpos | 1 | 0 |
| (control) the walks of descend.teach.cpp | none up to length 6 | | | |
