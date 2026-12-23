start: lamps 10100, lit = 2

| move | toggled lamps | lamps after | lit | lit is even? |
|---:|---|---|---:|---|
| 1 | 1 and 2 | 01100 | 2 | yes |
| 2 | 2 and 3 | 00000 | 0 | yes |

All dark after 2 moves.

Now start from 1 1 1 (three lit). Every reachable arrangement, found by trying all moves:

| lamps | lit |
|---|---:|
| 001 | 1 |
| 010 | 1 |
| 100 | 1 |
| 111 | 3 |

Every reachable arrangement has an odd number of lit lamps, so 0 0 0 can never be reached.
