One-way roads (from to cost): 1 2 4, 1 3 2, 3 2 -3, 2 4 2, 3 4 6, 4 5 -1, 3 5 5.

Topological order found by removing towns with no incoming road: 1 3 2 4 5 

| step | town | roads relaxed | distances of towns 1 to 5 |
|:---:|:---:|:---|:---|
| 1 | 1 | 1>2=4 1>3=2  | 0 4 2 inf inf  |
| 2 | 3 | 3>2=-1 3>4=8 3>5=7  | 0 -1 2 8 7  |
| 3 | 2 | 2>4=1  | 0 -1 2 1 7  |
| 4 | 4 | 4>5=0  | 0 -1 2 1 0  |
| 5 | 5 | nothing improves | 0 -1 2 1 0  |

Each town is processed once, after every road into it has been relaxed. Town 2 is first set to 4 by town 1 and improved to -1 by town 3 before town 2 is processed, because town 3 comes earlier in the order. The cheapest cost to town 5 is 0, through towns 1, 3, 2, 4, 5 (2 - 3 + 2 - 1).
