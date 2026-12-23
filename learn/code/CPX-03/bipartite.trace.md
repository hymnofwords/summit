Workers a, b, c and jobs 1, 2, 3. Edges a-1, a-2, b-1, c-2, c-3.

| worker | augmenting path used | matching size |
|:---:|:---:|:---:|
| a | a to 1 | 1 |
| b | b to 1, a moves to 2 | 2 |
| c | c to 2, a tries 1 (held by b), then c takes 3 | 3 |
