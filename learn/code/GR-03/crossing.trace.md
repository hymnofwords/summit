A state is a mask of four bits: wolf, goat, cabbage and farmer, each 0 (left bank) or 1 (right bank). Of the 16 masks, some break a rule. The search from 0000 reaches the goal 1111 through these states:

| crossings | state | bits (wolf goat cabbage farmer) |
|:---:|:---|:---:|
| 0 | left: {wolf goat cabbage} right: {} farmer left | 0000 |
| 1 | left: {wolf cabbage} right: {goat} farmer right | 0101 |
| 2 | left: {wolf cabbage} right: {goat} farmer left | 0100 |
| 3 | left: {cabbage} right: {wolf goat} farmer right | 1101 |
| 4 | left: {goat cabbage} right: {wolf} farmer left | 1000 |
| 5 | left: {goat} right: {wolf cabbage} farmer right | 1011 |
| 6 | left: {goat} right: {wolf cabbage} farmer left | 1010 |
| 7 | left: {} right: {wolf goat cabbage} farmer right | 1111 |

Answer: 7 crossings. Of the 16 masks, 10 are legal, and the search reaches 10 of them. The surprising step is crossing 4, where the goat is brought back to the left bank: the shortest plan has to move backwards once.
