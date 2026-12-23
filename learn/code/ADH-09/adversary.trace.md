A secret from 1 to 20 that the judge has not chosen yet. You ask `? x` and read `<` (secret below x), `>` or `=`.

| question | your x | judge says | numbers still possible |
|---:|---:|---|---|
| 1 | 10 | `>` | 11..20 (10 left, was 20) |
| 2 | 15 | `>` | 16..20 (5 left, was 10) |
| 3 | 18 | `<` | 16..17 (2 left, was 5) |
| 4 | 16 | `>` | 17..17 (1 left, was 2) |
| 5 | 17 | `=` | only 17 |

Halving used 5 questions, and floor(log2 20) + 1 = 5.

Worst case over strategies that ask at a fixed fraction of the range, against the same judge:

| ask at | n = 20 | n = 1000 | n = 1000000 |
|---|---:|---:|---:|
| 50% of the range | 5 | 10 | 20 |
| 33% of the range | 8 | 17 | 35 |
| 10% of the range | 15 | 50 | 115 |
| the lowest number left | 20 | 1000 | 1000000 |

Random guesses against a judge that fixed its number first, and against the judge that had not (n = 1000, 2000 games).

| judge | average questions | worst seen |
|---|---:|---:|
| number fixed first | 11.75 | 25 |
| still deciding | 20.05 | 30 |
