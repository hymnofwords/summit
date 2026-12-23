### Stepping by a fixed 10 with two phones

Worst case on 100 floors: 19 drops, when the first breaking floor is 99.

### Halving with only two phones

Halve while two phones remain, then walk: worst 51 drops on 100 floors, when the first breaking floor is 50.

### Ternary search on a plateau

heights `1 2 2 2 2 2 2 3 1`: probes 3 and 7 read 2 and 2; keep 1..6

heights `1 2 2 2 2 2 2 3 1`: probes 2 and 5 read 2 and 2; keep 1..4

heights `1 2 2 2 2 2 2 3 1`: probes 2 and 3 read 2 and 2; keep 1..2

The program answers place 2 (height 2). The true peak is place 8 (height 3).

### A loop that never ends

`while (hi - lo >= 2)` with `lo = m1; hi = m2;` on 1..3: (1, 3, probes 1 3) (1, 3, probes 1 3) (1, 3, probes 1 3) (1, 3, probes 1 3) and so on for ever.

### Asking the right half too

Asking both halves every time uses 17 questions on the 16-lamp row; deriving the right half uses 8. The limit is 13.

### Skipping the check of the candidate

Two people, nobody knows anybody: elimination keeps person 1, who is not a keyholder, because person 2 does not know person 1.
