The same roads, Borůvka. In each round every group looks for its cheapest road to another group (equal costs: the road listed first).

**Round 1.** Groups at the start: {1} {2} {3} {4} {5} {6}

| group | cheapest road leaving it |
|:---|:---|
| {1} | 1-2 (cost 3) |
| {2} | 2-3 (cost 2) |
| {3} | 2-3 (cost 2) |
| {4} | 4-5 (cost 4) |
| {5} | 4-5 (cost 4) |
| {6} | 5-6 (cost 4) |

Roads added: 1-2, 2-3, 4-5, 5-6. Several groups chose the same road, so the list of roads is shorter than the list of groups.

**Round 2.** Groups at the start: {1,2,3} {4,5,6}

| group | cheapest road leaving it |
|:---|:---|
| {1,2,3} | 3-4 (cost 5) |
| {4,5,6} | 3-4 (cost 5) |

Roads added: 3-4. Several groups chose the same road, so the list of roads is shorter than the list of groups.

Two rounds, total cost 18. Each round at least halves the number of groups (6 groups became 2, then 2 became 1).
