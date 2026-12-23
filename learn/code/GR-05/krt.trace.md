The Kruskal reconstruction tree of the same roads: towns are leaves 1 to 6, every merge makes a new node above the two groups it joins and carries the cost of the road.

| new node | made by road | cost | children | towns below |
|:---:|:---:|:---:|:---|:---:|
| 7 | 2-3 | 2 | 2 and 3 | 2 |
| 8 | 1-2 | 3 | 1 and 7 | 3 |
| 9 | 4-5 | 4 | 4 and 5 | 2 |
| 10 | 5-6 | 4 | 6 and 9 | 3 |
| 11 | 3-4 | 5 | 8 and 10 | 6 |

Parents: 1->8, 2->7, 3->7, 4->9, 5->9, 6->10, 7->8, 8->11, 9->10, 10->11. Values only grow on the way up: 2, 3, 4, 4, 5.

| query | climb | answer |
|:---|:---|:---|
| from town 1 with limit 0 | 1 | 1 towns |
| from town 1 with limit 3 | 1 -> 8 | 3 towns |
| from town 4 with limit 4 | 4 -> 9 -> 10 | 3 towns |
| from town 6 with limit 4 | 6 -> 10 | 3 towns |
| from town 6 with limit 5 | 6 -> 10 -> 11 | 6 towns |

The climb stops at the first parent whose cost is above the limit. For two towns a and b the minimax cost is the value at the lowest common ancestor: towns 1 and 6 have it at node 11 with value 5; towns 4 and 6 at node 10 with value 4.
