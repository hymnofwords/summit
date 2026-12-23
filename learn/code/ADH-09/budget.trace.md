Two phones, 100 floors, budget x = 14. The first breaking floor is 64, unknown to the solver.

| drop | phone | floor | result | floors still possible | drops left |
|---:|---|---:|---|---|---:|
| 1 | first | 14 | safe | 15..101 | 13 |
| 2 | first | 27 | safe | 28..101 | 12 |
| 3 | first | 39 | safe | 40..101 | 11 |
| 4 | first | 50 | safe | 51..101 | 10 |
| 5 | first | 60 | safe | 61..101 | 9 |
| 6 | first | 69 | break | 61..69 | 8 |
| 7 | second | 61 | safe | 62..69 | 7 |
| 8 | second | 62 | safe | 63..69 | 6 |
| 9 | second | 63 | safe | 64..69 | 5 |
| 10 | second | 64 | break | 64..64 | 4 |

Answer 64 after 10 drops.
