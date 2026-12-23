Subsets of {3, 34, 4, 12, 5, 2} with sum 9:

| method | answer | calls |
|---|---:|---:|
| plain | 2 | 127 |
| pruned | 2 | 31 |

First subset found (in the order the search tries things): 3 4 2

The same search on 20 numbers, in the order given and sorted from large to small (target = half the total):

| numbers | answer | plain calls | pruned calls |
|---|---:|---:|---:|
| random set 1, as given | 5714 | 2097151 | 590267 |
| random set 1, large first | 5714 | 2097151 | 260819 |
| random set 2, as given | 7473 | 2097151 | 768041 |
| random set 2, large first | 7473 | 2097151 | 109261 |
| random set 3, as given | 6398 | 2097151 | 397123 |
| random set 3, large first | 6398 | 2097151 | 130795 |

Plain, pruned and the mask loop gave the same count on 3000 random inputs, and pruning never made more calls.
