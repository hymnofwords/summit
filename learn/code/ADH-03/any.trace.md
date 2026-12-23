Four different positive numbers with sum S (k = 4, the least possible sum is 10):

| S | answer | valid |
|---:|---|:-:|
| 9 | impossible | - |
| 10 | 1 2 3 4  | yes |
| 11 | 1 2 3 5  | yes |
| 14 | 1 2 3 8  | yes |
| 20 | 1 2 3 14  | yes |

Strings with no palindrome of length 2 or 3:

| n | k = 2 | k = 3 |
|---:|---|---|
| 1 | a | a |
| 2 | ab | ab |
| 3 | impossible | abc |
| 4 | impossible | abca |
| 5 | impossible | abcab |

A checker catches a wrong answer: "abca" is valid, "abab" is invalid.

The two builders agreed with exhaustive search on 356 small inputs: they succeed exactly when an answer exists, and every answer passes the checker.
