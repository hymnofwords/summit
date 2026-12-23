Roads (town town length): 1 2 4, 1 3 1, 3 2 2, 2 4 1, 3 4 5, 4 5 3. Each heap entry is written distance:town.

| step | taken from the heap | what happens | heap afterwards (smallest first) |
|:---:|:---:|:---|:---|
| 1 | 0:1 | settled at 0: town 2 now 4; town 3 now 1 | 1:3 4:2 |
| 2 | 1:3 | settled at 1: town 2 now 3; town 4 now 6 | 3:2 4:2 6:4 |
| 3 | 3:2 | settled at 3: town 4 now 4 | 4:2 4:4 6:4 |
| 4 | 4:2 | stale: town 2 already has 3, skip | 4:4 6:4 |
| 5 | 4:4 | settled at 4: town 5 now 7 | 6:4 7:5 |
| 6 | 6:4 | stale: town 4 already has 4, skip | 7:5 |
| 7 | 7:5 | settled at 7, nothing improves | empty |

Final distances from town 1, towns 1 to 5: 0 3 1 4 7 
Town 2 was first reached at 4 along the direct road, then at 3 through town 3. Its old entry 4:2 stayed in the heap and was skipped when it came out. Town 4 had the same story with 6 and 4. Towns come out of the heap in order of distance: 0, 1, 3, 4, 7.
