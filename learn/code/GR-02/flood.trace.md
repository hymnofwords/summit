the grid ('.' is water, '#' is rock):

    ..#...
    ..#.#.
    ###.#.
    .#..#.
    .##...

| lake | first cell found by the scan (row, column) | cells | area |
|:---:|:---:|:---|---:|
| A | (0, 0) | (0,0) (0,1) (1,0) (1,1) | 4 |
| B | (0, 3) | (0,3) (0,4) (0,5) (1,3) (1,5) (2,3) (2,5) (3,2) (3,3) (3,5) (4,3) (4,4) (4,5) | 13 |
| C | (3, 0) | (3,0) (4,0) | 2 |

The grid with every lake marked by its letter:

    AA#BBB
    AA#B#B
    ###B#B
    C#BB#B
    C##BBB

19 water cells in 3 lakes. The largest has area 13.
