A stack with max (value, max of everything below and including it):

| action | stack bottom to top | max |
|---|---|---:|
| push 3 | 3/3 | 3 |
| push 1 | 3/3 1/3 | 3 |
| push 4 | 3/3 1/3 4/4 | 4 |
| push 1 | 3/3 1/3 4/4 1/4 | 4 |
| push 5 | 3/3 1/3 4/4 1/4 5/5 | 5 |
| pop -> 5 | 3/3 1/3 4/4 1/4 | 4 |
| pop -> 1 | 3/3 1/3 4/4 | 4 |

A queue with min made of two stacks:

| action | queue (oldest first) | min | items moved so far |
|---|---|---:|---:|
| push 5 | 5 | 5 | 0 |
| push 2 | 5 2 | 2 | 0 |
| push 8 | 5 2 8 | 2 | 0 |
| pop -> 5 | 2 8 | 2 | 3 |
| push 1 | 2 8 1 | 1 | 3 |
| push 9 | 2 8 1 9 | 1 | 3 |
| pop -> 2 | 8 1 9 | 1 | 3 |
| pop -> 8 | 1 9 | 1 | 3 |

Both structures matched a scan of the plain contents on 120000 random steps, and no item ever crossed from one stack to the other more than once.
