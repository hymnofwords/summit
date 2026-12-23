Ring of piles 8 1 1 2 6 (the last pile is next to the first). The doubled row is 8 1 1 2 6 8 1 1 2 6 (positions 0 to 9).

Every way to cut the ring open is a window of 5 piles in the doubled row:

| start | window | least merge cost |
|:---:|:---:|:---:|
| 0 | 8 1 1 2 6 | 34 |
| 1 | 1 1 2 6 8 | 34 |
| 2 | 1 2 6 8 1 | 39 |
| 3 | 2 6 8 1 1 | 38 |
| 4 | 6 8 1 1 2 | 36 |

The best start is 0, with cost 34. The merges, from the stored choices (each line: the two parts that join, and the cost of that join):

- join piles 0..0 (sum 8) with piles 1..4 (sum 10): cost 18
-   join piles 1..3 (sum 4) with piles 4..4 (sum 6): cost 10
-     join piles 1..2 (sum 2) with piles 3..3 (sum 2): cost 4
-       join piles 1..1 (sum 1) with piles 2..2 (sum 1): cost 2
