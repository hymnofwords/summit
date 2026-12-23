Flights 0 to 1, 0 to 2, 1 to 2, 2 to 1, 1 to 3, 2 to 3. Start 0, end 3.

| visited | ends at | routes |
|:---|:---:|:---:|
| {0} | 0 | 1 |
| {0, 1} | 1 | 1 |
| {0, 2} | 2 | 1 |
| {0, 1, 2} | 1 | 1 |
| {0, 1, 2} | 2 | 1 |
| {0, 1, 2, 3} | 1 | 0 |
| {0, 1, 2, 3} | 2 | 0 |
| {0, 1, 2, 3} | 3 | 2 |

There are 2 routes through every town once: 0 1 2 3 and 0 2 1 3.
