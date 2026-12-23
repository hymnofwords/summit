Part 1. One-way roads in the order they are checked: 3>4 (1), 2>3 (-3), 1>3 (2), 1>2 (4). Start at town 1.

| round | distances of towns 1 to 4 after the round | roads that improved something |
|:---:|:---|:---|
| 0 | 0 inf inf inf  | start |
| 1 | 0 4 2 inf  | 1>3 1>2  |
| 2 | 0 4 1 3  | 3>4 2>3  |
| 3 | 0 4 1 2  | 3>4  |
| 4 | 0 4 1 2  | none: stop |

The distances settle after round 3: the roads were listed against the flow, so each round moves the news one road further. No improvement in the last round, so there is no negative cycle (answer: none).

Part 2. The same roads plus 3>2 (1). The loop 2 > 3 > 2 costs -3 + 1 = -2 each time round.

| round | distances of towns 1 to 4 after the round | roads that improved something |
|:---:|:---|:---|
| 0 | 0 inf inf inf  | start |
| 1 | 0 3 2 inf  | 1>3 1>2 3>2  |
| 2 | 0 1 0 3  | 3>4 2>3 3>2  |
| 3 | 0 -1 -2 1  | 3>4 2>3 3>2  |
| 4 | 0 -3 -4 -1  | 3>4 2>3 3>2  |

Nothing stops: in round 4 (round n) something still improves, so a negative cycle can be reached from town 1 (answer: cycle).
