Runner-up on the same roads. The cheapest tree uses 2-3, 1-2, 4-5, 5-6 and 3-4 (total 18). Add one road that is not in it, and drop the dearest road on the cycle that appears.

| added road | cost | tree path between its ends | dearest road on that path | new total | note |
|:---:|:---:|:---|:---:|:---:|:---|
| 1-3 | 3 | 1-2 + 2-3 | 3 | 18 | same cost: a second cheapest network |
| 3-5 | 6 | 3-4 + 4-5 | 5 | 19 |  |
| 2-4 | 7 | 2-3 + 3-4 | 5 | 20 |  |
| 4-6 | 9 | 4-5 + 5-6 | 4 | 23 |  |

The smallest new total is 18, so the runner-up (equal totals allowed) costs 18: swapping road 1-3 for road 1-2 gives a different network of the same cost. If the new total must be strictly larger, the road 1-3 ties with the dearest road 1-2 on its path, so the next smaller road 2-3 (cost 2) is dropped instead: 18 + 3 - 2 = 19. Road 3-5 gives 19 as well, so the strict answer is 19.
