The same roads, Prim started at town 1. Each heap entry is written cost:town (the cost of the link and the town it would bring in).

| step | taken from the heap | what happens | heap afterwards (smallest first) |
|:---:|:---:|:---|:---|
| 1 | 0:1 | town 1 joins (the start); pushes 3:2, 3:3 | 3:2 3:3 |
| 2 | 3:2 | town 2 joins at cost 3; pushes 2:3, 7:4 | 2:3 3:3 7:4 |
| 3 | 2:3 | town 3 joins at cost 2; pushes 5:4, 6:5 | 3:3 5:4 6:5 7:4 |
| 4 | 3:3 | stale: town 3 is already in, skip | 5:4 6:5 7:4 |
| 5 | 5:4 | town 4 joins at cost 5; pushes 4:5, 9:6 | 4:5 6:5 7:4 9:6 |
| 6 | 4:5 | town 5 joins at cost 4; pushes 4:6 | 4:6 6:5 7:4 9:6 |
| 7 | 4:6 | town 6 joins at cost 4 | 6:5 7:4 9:6 |
| 8 | 6:5 | stale: town 5 is already in, skip | 7:4 9:6 |
| 9 | 7:4 | stale: town 4 is already in, skip | 9:6 |
| 10 | 9:6 | stale: town 6 is already in, skip | empty |

Total cost 18, the same as Kruskal. The towns joined in the order 1, 2, 3, 4, 5, 6. Entries such as 3:3 were pushed when town 1 joined, then outdated by the cheaper link 2:3 that came from town 2; they were skipped when they came out.
