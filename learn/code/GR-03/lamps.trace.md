The room (L lamp, # wall), rows 1 to 3 and columns 1 to 6:

    L..#..
    .#..#.
    ...#.L

| minute | cells that light up at this minute (row,column) | cells lit so far |
|:---:|:---|:---:|
| 0 | (1,1) (3,6) | 2 |
| 1 | (2,1) (1,2) (2,6) (3,5) | 6 |
| 2 | (3,1) (1,3) (1,6) | 9 |
| 3 | (3,2) (2,3) (1,5) | 12 |
| 4 | (3,3) (2,4) | 14 |

Distance from the nearest lamp:

     0 1 2 # 3 2
     1 # 3 4 # 1
     2 3 4 # 1 0

Both lamps were in the queue before the first step, so the wave from the left lamp and the wave from the right lamp advance together. Each open cell was queued once, by whichever wave reached it first, and the room is fully lit after 4 minutes.
