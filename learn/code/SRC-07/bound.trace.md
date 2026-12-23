friendships: 0-1 0-2 0-3 1-2 1-3 2-3 3-4 4-5 2-5

| call | group | candidates | best so far | decision |
|---:|:---:|:---:|---:|---|
| 1 | {} | {0,1,2,3,4,5} | 0 | go on |
| 2 | {0} | {1,2,3} | 1 | go on |
| 3 | {0,1} | {2,3} | 2 | go on |
| 4 | {0,1,2} | {3} | 3 | go on |
| 5 | {0,1,2,3} | {} | 4 | no candidates left |
| 6 | {1} | {2,3} | 4 | cut: 1 + 2 <= 4 |

Back in the call with group {0,1}: the candidates {3} give 2 + 1 <= 4, so the loop stops and the other branches are never tried.
Back in the call with group {0}: the candidates {2,3} give 1 + 2 <= 4, so the loop stops and the other branches are never tried.
Back in the call with group {}: the candidates {2,3,4,5} give 0 + 4 <= 4, so the loop stops and the other branches are never tried.

largest group: 4 people
