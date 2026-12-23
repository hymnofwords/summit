start at time 10; P = (time 2, weight 3), Q = (time 6, weight 2)

| order | P finishes | Q finishes | cost |
|---|---:|---:|---:|
| P then Q | 12 | 18 | 72 |
| Q then P | 18 | 16 | 86 |

| a swap that follows the rule (time/weight) | pairs where it lowers the cost | pairs where it raises the cost |
|---|---:|---:|
| out-of-order neighbours put in order | 9660 | 0 |
| shorter-first swapped to longer-first | 1898 | 6848 |

in 20000 random pairs, fixing an out-of-order pair never made the cost worse
