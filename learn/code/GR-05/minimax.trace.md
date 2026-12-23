Minimax paths on the same roads. Kruskal merges two groups; every pair with one town in each group gets the cost of the merging road as its answer.

| road | cost | groups merged | pairs finished | pairs x cost | running sum |
|:---:|:---:|:---|:---:|:---:|:---:|
| 2-3 | 2 | {2} + {3} | 1 | 2 | 2 |
| 1-2 | 3 | {1} + {2,3} | 2 | 6 | 8 |
| 4-5 | 4 | {4} + {5} | 1 | 4 | 12 |
| 5-6 | 4 | {4,5} + {6} | 2 | 8 | 20 |
| 3-4 | 5 | {1,2,3} + {4,5,6} | 9 | 45 | 65 |

The pair counts 1, 2, 1, 2 and 9 add up to 15, which is every pair of six towns. The sum is 65. Example: towns 1 and 6 meet only when road 3-4 (cost 5) joins {1,2,3} with {4,5,6}, so their bottleneck is 5. Roads such as 1-3 or 3-5 never merge two groups, so they never decide any pair.
