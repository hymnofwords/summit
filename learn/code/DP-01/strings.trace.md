A state is (last bit, length of the final run). By symmetry the two bits give equal counts, so the table shows one bit.

| length | strings ending ...0 with run 1 | ... with run 2 | all valid strings of this length |
|---:|---:|---:|---:|
| 1 | 1 | 0 | 2 |
| 2 | 1 | 1 | 4 |
| 3 | 2 | 1 | 6 |
| 4 | 3 | 2 | 10 |
| 5 | 5 | 3 | 16 |
| 6 | 8 | 5 | 26 |
| 7 | 13 | 8 | 42 |

Rule: the strings that end with a new run of 1 come from the other bit's strings of any run (one + two); those that end with a run of 2 come from this bit's strings with a run of 1.
Check by listing length 4: 0010 0011 0100 0101 0110 1001 1010 1011 1100 1101 (10 strings).
