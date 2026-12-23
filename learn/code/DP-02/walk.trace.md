Corridor of squares 0 to 4, walker starts on square 2, each step goes right or left with probability 1/2. Squares 0 and 4 are walls. The table shows the probability of each square times 2^t after t steps.

| t | 2^t | square 0 | square 1 | square 2 | square 3 | square 4 |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 0 | 1 | 0 | 0 | 1 | 0 | 0 |
| 1 | 2 | 0 | 1 | 0 | 1 | 0 |
| 2 | 4 | 1 | 0 | 2 | 0 | 1 |
| 3 | 8 | 2 | 2 | 0 | 2 | 2 |
| 4 | 16 | 6 | 0 | 4 | 0 | 6 |
| 5 | 32 | 12 | 4 | 0 | 4 | 12 |
| 6 | 64 | 28 | 0 | 8 | 0 | 28 |

A wall keeps its mass, so its numerator doubles when the denominator doubles. After 6 steps the walker is on square 4 with probability 28/64, on square 0 with probability 28/64 and still in the middle (square 2) with probability 8/64.
