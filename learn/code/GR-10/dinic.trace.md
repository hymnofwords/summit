The same network. Layers are distances from the source in the residual graph.

| phase | layers of 1, 2, 3, 4 | paths pushed | total |
|:---:|:---:|:---|:---:|
| 1 | 0, 1, 1, 2 | 1-2-4 by 2, 1-3-4 by 2 | 4 |
| 2 | 0, 1, 2, 3 | 1-2-3-4 by 1 | 5 |
| 3 | sink unreachable | - | 5 |
