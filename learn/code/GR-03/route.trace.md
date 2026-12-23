Cables laid so far: 1-2, 2-3, 2-4, 4-5, 6-7. The next cable joins rooms 5 and 3. Search from room 5, writing down who discovered whom.

| take from queue | rooms it discovers | parent array after (rooms 1 to 7, 0 = not reached) |
|:---:|:---|:---|
| 5 | 4 | 0 0 0 5 5 0 0 |
| 4 | 2 | 0 4 0 5 5 0 0 |
| 2 | 1, 3 | 2 4 2 5 5 0 0 |
| 1 | none | 2 4 2 5 5 0 0 |
| 3 | none | 2 4 2 5 5 0 0 |

Room 3 was reached, so rooms 5 and 3 were already connected and the new cable closes a loop. Walking back from room 3 through the parents gives: 3, 2, 4, 5. Turned round, the route is: 5, 4, 2, 3. The new cable 5-3 joins its last room back to its first, so the loop has 4 rooms. Room 1 hangs off the loop, and rooms 6 and 7 are in a separate piece, so none of them is on the loop.
