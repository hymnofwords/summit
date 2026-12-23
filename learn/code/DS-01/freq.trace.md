| value | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| count | 1 | 1 | 1 | 3 | 0 | 1 | 0 | 3 | 0 | 0 |

Mode 3 appears 3 times; the smallest absent value is 4; 4 values appear exactly once.

| word | tiles | can spell | same letters |
|---|---|---|---|
| cab | abcc | yes | no |
| book | bokab | no | no |
| stone | notes | yes | yes |
| stone | tones | yes | yes |
| aab | ab | no | no |

| temperature | -5 | -4 | -3 | -2 | -1 | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| count | 0 | 0 | 3 | 0 | 1 | 2 | 0 | 1 | 0 | 1 | 0 |

| appears exactly k times | number of values |
|---:|---:|
| 0 | 4 |
| 1 | 4 |
| 2 | 0 |
| 3 | 2 |

| x | elements with value at most x |
|---:|---:|
| 0 | 1 |
| 2 | 3 |
| 3 | 6 |
| 5 | 7 |
| 9 | 10 |

1000 test cases of 20 values on an array of 1000001 counters: undoing only the touched entries took 20000 steps; clearing the whole array each time would have taken 1000001000.
