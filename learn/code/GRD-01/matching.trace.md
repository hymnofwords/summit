dogs sorted: 12 18 20 30 45
kennels sorted: 10 15 20 25 35 50

| dog | kennel tried | result |
|---:|---:|---|
| 12 | 10 | too small, skip |
| 12 | 15 | housed |
| 18 | 20 | housed |
| 20 | 25 | housed |
| 30 | 35 | housed |
| 45 | 50 | housed |

dogs housed: 5

checked against a search over every assignment on 400 random small cases

tasks sorted: 2 3 4 7 8 9

| pairing rule | pairs | heaviest load |
|---|---|---:|
| largest with smallest | (2,9) (3,8) (4,7) | 11 |
| neighbours in sorted order | (2,3) (4,7) (8,9) | 17 |
| first half with second half, in order | (2,7) (3,8) (4,9) | 13 |

largest-with-smallest agrees with a search over every pairing on 300 random cases
