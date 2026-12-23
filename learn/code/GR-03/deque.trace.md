Edges (from to cost): 1 2 1, 1 3 0, 3 2 0, 2 4 1, 3 4 1, 4 5 0, 3 5 1. Start at node 1.

| step | node taken from the front | what it does | deque after (front on the left) |
|:---:|:---:|:---|:---|
| 1 | 1 (dist 0) | node 2 now 1 (back); node 3 now 0 (front) | 3:0 2:1 |
| 2 | 3 (dist 0) | node 2 now 0 (front); node 4 now 1 (back); node 5 now 1 (back) | 2:0 2:0 4:1 5:1 |
| 3 | 2 (dist 0) | nothing improves | 2:0 4:1 5:1 |
| 4 | 2 (dist 0) | nothing improves | 4:1 5:1 |
| 5 | 4 (dist 1) | nothing improves | 5:1 |
| 6 | 5 (dist 1) | nothing improves | empty |

Final distances from node 1, nodes 1 to 5: 0 0 0 1 1 
Node 2 was first reached at cost 1 from node 1 and later improved to 0 through node 3, so it sits in the deque twice: the new copy at the front and the old copy that is now out of date. When the old copy reaches the front, its distance is already 0 and nothing improves. The deque never held more than two different distances at once.
