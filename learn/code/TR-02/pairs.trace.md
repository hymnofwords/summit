Pairs of towns whose path goes through a town (ends included). Remove the town and look at the pieces left: pairs in different pieces, plus the 8 pairs that have the town as an end.

| town | piece sizes after removing it | pairs in different pieces | plus 8 | pairs through the town |
|:---:|:---|:---:|:---:|:---:|
| 1 | 5, 3 | 15 | 8 | 23 |
| 2 | 4, 1, 3 | 19 | 8 | 27 |
| 3 | 6, 2 | 12 | 8 | 20 |
| 4 | 8 | 0 | 8 | 8 |
| 5 | 6, 1, 1 | 13 | 8 | 21 |
| 6 | 8 | 0 | 8 | 8 |
| 7 | 8 | 0 | 8 | 8 |
| 8 | 7, 1 | 7 | 8 | 15 |
| 9 | 8 | 0 | 8 | 8 |

The busiest town is 2 with 27 pairs.

Now pairs whose distance is a multiple of 3. For each town the table keeps three counts: towns in its subtree at distance 0, 1, 2 (mod 3) from it. Children are merged one at a time (in increasing order of the child's number, parent processed after all children).

| step | child c merged into parent v | counts of v before (r=0,1,2) | counts of c as seen from v | pairs found | counts of v after |
|:---:|:---|:---|:---|:---:|:---|
| 1 | 9 into 8 | 1, 0, 0 | 0, 1, 0 | 0 | 1, 1, 0 |
| 2 | 7 into 5 | 1, 0, 0 | 0, 1, 0 | 0 | 1, 1, 0 |
| 3 | 6 into 5 | 1, 1, 0 | 0, 1, 0 | 0 | 1, 2, 0 |
| 4 | 8 into 3 | 1, 0, 0 | 0, 1, 1 | 0 | 1, 1, 1 |
| 5 | 5 into 2 | 1, 0, 0 | 0, 1, 2 | 0 | 1, 1, 2 |
| 6 | 4 into 2 | 1, 1, 2 | 0, 1, 0 | 2 | 1, 2, 2 |
| 7 | 3 into 1 | 1, 0, 0 | 1, 1, 1 | 1 | 2, 1, 1 |
| 8 | 2 into 1 | 2, 1, 1 | 2, 1, 2 | 7 | 4, 2, 3 |

The pairs found add up to 10. (The distances 3 and 6 occur: for example towns 4 and 3 are 3 roads apart, and 6 and 9 are 6 apart.)
