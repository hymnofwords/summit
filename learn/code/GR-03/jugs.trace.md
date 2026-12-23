States are (litres in the 3-litre jug, litres in the 5-litre jug). The search stops at the first state with 4 litres in a jug.

| level | states first reached at this level |
|:---:|:---|
| 0 | (0,0) |
| 1 | (3,0) (0,5) |
| 2 | (3,5) (0,3) (3,2) |
| 3 | (3,3) (0,2) |
| 4 | (1,5) (2,0) |
| 5 | (1,0) (2,5) |
| 6 | (0,1) (3,4) |

The way back from the goal through the parents:

| operation | state after it |
|:---|:---:|
| start | (0,0) |
| fill the 5-litre jug | (0,5) |
| pour 5 into 3 | (3,2) |
| empty the 3-litre jug | (0,2) |
| pour 5 into 3 | (2,0) |
| fill the 5-litre jug | (2,5) |
| pour 5 into 3 | (3,4) |

The answer is 6 operations. Two situations with different litres are different states, even though they may sit in the same cell of the picture; the number of states is (3 + 1) * (5 + 1) = 24 at most.
