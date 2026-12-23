| n | smallest permutation with no number in its own place | how it is built |
|---:|---|---|
| 2 | 2 1 | swapped pairs only |
| 3 | 2 3 1 | one rotation of three |
| 4 | 2 1 4 3 | swapped pairs only |
| 5 | 2 1 4 5 3 | swapped pairs, then a rotation of the last three |
| 6 | 2 1 4 3 6 5 | swapped pairs only |
| 7 | 2 1 4 3 6 7 5 | swapped pairs, then a rotation of the last three |
| 8 | 2 1 4 3 6 5 8 7 | swapped pairs only |
| 9 | 2 1 4 3 6 5 8 9 7 | swapped pairs, then a rotation of the last three |

n = 1 has no answer: the only permutation puts 1 in its own place.
