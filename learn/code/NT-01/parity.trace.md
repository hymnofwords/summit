parity rules for a + b and a * b hold for every pair in -20..20

Flip exactly two of n coins at a time, starting from all tails.

| coins | masks that can be reached | masks in total | heads counts seen |
|---:|---:|---:|---|
| 2 | 2 | 4 | 0, 2 |
| 3 | 4 | 8 | 0, 2 |
| 4 | 8 | 16 | 0, 2, 4 |
| 5 | 16 | 32 | 0, 2, 4 |
| 6 | 32 | 64 | 0, 2, 4, 6 |
| 7 | 64 | 128 | 0, 2, 4, 6 |
| 8 | 128 | 256 | 0, 2, 4, 6, 8 |

The reachable masks are exactly the ones with an even number of heads.

Sorting by swapping neighbours.

| list | inversions | swaps used | same parity |
|---|---:|---:|:---:|
| 2 1 3 | 1 | 1 | yes |
| 3 2 1 | 3 | 3 | yes |
| 2 3 1 | 2 | 2 | yes |
| 4 1 3 2 | 4 | 4 | yes |
| 1 2 3 4 | 0 | 0 | yes |

On 400 random lists, swapping any two entries flipped the parity of the inversion count.

A knight starts on (0, 0) of a 6 by 6 board. Colour of a square is (row + column) mod 2.

| moves | squares reachable | colour of every one of them |
|---:|---:|:---:|
| 0 | 1 | even |
| 1 | 2 | odd |
| 2 | 10 | even |
| 3 | 18 | odd |
| 4 | 18 | even |
| 5 | 18 | odd |
| 6 | 18 | even |

After an odd number of moves the knight is on the other colour, so a round trip needs an even number of moves.

Handshakes: how many vertices have an odd degree?

| vertices | edges | odd-degree vertices |
|---:|---:|---:|
| 3 | 2 | 2 |
| 2 | 1 | 2 |
| 2 | 0 | 0 |
| 7 | 8 | 6 |
| 4 | 2 | 2 |

The count of odd-degree vertices was even on all 400 random graphs.
