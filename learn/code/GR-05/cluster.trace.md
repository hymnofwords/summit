Clustering the same six towns by Kruskal (single linkage). Each merge lowers the number of groups by one; the cost of the merge is the gap between the two groups.

| merge | road | cost | groups after |
|:---:|:---:|:---:|:---|
| 1 | 2-3 | 2 | {1} {2,3} {4} {5} {6} |
| 2 | 1-2 | 3 | {1,2,3} {4} {5} {6} |
| 3 | 4-5 | 4 | {1,2,3} {4,5} {6} |
| 4 | 5-6 | 4 | {1,2,3} {4,5,6} |
| 5 | 3-4 | 5 | {1,2,3,4,5,6} |

Want k groups? Stop after N - k merges. With k = 3 stop after merge 3 (groups {1,2,3} {4,5} {6}); the next merge costs 4, so the spacing is 4. With k = 2 stop after merge 4: groups {1,2,3} {4,5,6} and spacing 5. With k = 6 nothing is merged: the spacing is the cheapest road, 2.
