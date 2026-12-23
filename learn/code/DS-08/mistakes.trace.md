| Mistake | Smallest array that breaks it | Question | Wrong tree says | Right answer |
|---|---|---|---|---|
| The best-run card keeps only "best" | {1, 1} | best(0, 1) | 1 | 2 |
| 0 as the outside value of a min tree | {1, 1} | min(0, 0) | 0 | 1 |
| -1 as the mark for "nothing", but -1 is a real value | {-1, 0} | min(0, 1) | 0 | -1 |
| 1 as the outside value of a gcd tree | {1, 2} | gcd(1, 1) | 1 | 2 |
| A node stores the average of its two children | {0, 0, 1} | average(0, 2) | 0.50 | 0.33 |
| A tie keeps only the left count | {1, 1} | min(0, 1) | 1 ×1 | 1 ×2 |
| Left and right swapped in the prefix and suffix rules | {-2, 1, 1} | best(0, 2) | 1 | 2 |
| (control) the correct four-number card | none up to length 6 | | | |
