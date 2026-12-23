| step | what happens | array (heap part / sorted part) |
|---:|---|---|
| 0 | start | 4 10 3 5 1 8 7 / |
| 1 | build the max-heap | 10 5 8 4 1 3 7 / |
| 2 | move the largest to place 6, repair | 8 5 7 4 1 3 / 10  |
| 3 | move the largest to place 5, repair | 7 5 3 4 1 / 8 10  |
| 4 | move the largest to place 4, repair | 5 4 3 1 / 7 8 10  |
| 5 | move the largest to place 3, repair | 4 1 3 / 5 7 8 10  |
| 6 | move the largest to place 2, repair | 3 1 / 4 5 7 8 10  |
| 7 | move the largest to place 1, repair | 1 / 3 4 5 7 8 10  |
