roads: 1-2, 2-3, 4-5, 6-7, 7-8, 8-6

| scan reaches | label so far | what happens | nodes found by the search |
|---:|:---|:---|:---|
| 1 | . . . . . . . . | new group 1: start a search | 1, 2, 3 |
| 2 | 1 1 1 . . . . . | already in group 1: skip | none |
| 3 | 1 1 1 . . . . . | already in group 1: skip | none |
| 4 | 1 1 1 . . . . . | new group 2: start a search | 4, 5 |
| 5 | 1 1 1 2 2 . . . | already in group 2: skip | none |
| 6 | 1 1 1 2 2 . . . | new group 3: start a search | 6, 7, 8 |
| 7 | 1 1 1 2 2 3 3 3 | already in group 3: skip | none |
| 8 | 1 1 1 2 2 3 3 3 | already in group 3: skip | none |

Final labels, node 1 to 8: 1 1 1 2 2 3 3 3 
3 groups. Two nodes are in the same group exactly when their labels are equal.
