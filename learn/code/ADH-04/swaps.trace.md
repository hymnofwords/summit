start 3 1 2: out-of-order pairs = 2

Exactly 4 moves: 2 to sort it, then swap a neighbouring pair and swap it back.

| move | swap positions | numbers after | out-of-order pairs | parity |
|---:|---|---|---:|---|
| 1 | 1 and 2 | 1 3 2 | 1 | odd |
| 2 | 2 and 3 | 1 2 3 | 0 | even |
| 3 | 1 and 2 | 2 1 3 | 1 | odd |
| 4 | 1 and 2 | 1 2 3 | 0 | even |

The pair count went 2, 1, 0, 1, 0: odd and even take turns, so after k moves its parity is the parity of k plus the start.
