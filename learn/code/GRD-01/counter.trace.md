random search for a case where 'most valuable first' loses: found after 75 small cases

weight limit 10, items (weight, value): (3,5) (4,4) (2,6) (6,7)

| rule | total value |
|---|---:|
| most valuable first | 13 |
| best over all subsets | 15 |

a hand-made case: limit 10, items (6,10) (5,8) (5,8): most valuable first gives 10, best is 16

| coins | first amount where largest-first is not the fewest | what greedy gives | the best |
|---|---:|---|---|
| 1, 3, 4 | 6 | 4+1+1 | 3+3 |
| 1, 4, 5 | 8 | 5+1+1+1 | 4+4 |
| 1, 4, 6 | 8 | 6+1+1 | 4+4 |
| 1, 4, 9 | 12 | 9+1+1+1 | 4+4+4 |

49 of the 91 coin systems {1, a, b} with b at most 15 fail for some amount up to 60
