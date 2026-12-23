floors 1..15, start 2, goal 14, up 5, down 3 (the down button is tried first)

| take from queue | found now (floor: found from) |
|:---:|:---|
| 2 | 7: 2 |
| 7 | 4: 7, 12: 7 |
| 4 | 1: 4, 9: 4 |
| 12 | nothing new |
| 1 | 6: 1 |
| 9 | 14: 9 |

Goal 14 has a parent, so the search stops. Walk back from the goal:

    14 <- 9 <- 4 <- 7 <- 2

Reversed, the route is 2 > 7 > 4 > 9 > 14: 4 presses.
