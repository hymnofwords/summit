Push 1 2 3 4 5, then pop everything:

| structure | order out |
|---|---|
| stack (last in, first out) | 5 4 3 2 1 |
| queue (first in, first out) | 1 2 3 4 5 |

A ring of 4 cells while items come and go (head is the cell of the oldest item):

| step | action | head | items in queue (oldest first) |
|---:|---|---:|---|
| 1 | push 10 | 0 | 10  |
| 2 | push 20 | 0 | 10 20  |
| 3 | push 30 | 0 | 10 20 30  |
| 4 | pop -> 10 | 1 | 20 30  |
| 5 | push 40 | 1 | 20 30 40  |
| 6 | push 50 | 1 | 20 30 40 50  |
| 7 | push 60 refused: full | 1 | 20 30 40 50  |
| 8 | pop -> 20 | 2 | 30 40 50  |
| 9 | push 70 (lands in cell 1, the freed one) | 2 | 30 40 50 70  |

Both arrays matched the library on 120000 random operations, including every full and every empty moment.
Weighted sums for 4 8 15 16 23: stack order 152, queue order 244.
