Word abcab (positions 0 to 4). fix[l][r] = fewest insertions that make the piece l..r a palindrome.

| length | piece | letters | ends | rule | fix |
|:---:|:---:|:---:|:---:|:---|:---:|
| 1 | 0..0 | a | a a | one letter: nothing to do | 0 |
| 1 | 1..1 | b | b b | one letter: nothing to do | 0 |
| 1 | 2..2 | c | c c | one letter: nothing to do | 0 |
| 1 | 3..3 | a | a a | one letter: nothing to do | 0 |
| 1 | 4..4 | b | b b | one letter: nothing to do | 0 |
| 2 | 0..1 | ab | a b | ends differ: 1 + best of dropping one end | 1 |
| 2 | 1..2 | bc | b c | ends differ: 1 + best of dropping one end | 1 |
| 2 | 2..3 | ca | c a | ends differ: 1 + best of dropping one end | 1 |
| 2 | 3..4 | ab | a b | ends differ: 1 + best of dropping one end | 1 |
| 3 | 0..2 | abc | a c | ends differ: 1 + best of dropping one end | 2 |
| 3 | 1..3 | bca | b a | ends differ: 1 + best of dropping one end | 2 |
| 3 | 2..4 | cab | c b | ends differ: 1 + best of dropping one end | 2 |
| 4 | 0..3 | abca | a a | ends match: copy the inside | 1 |
| 4 | 1..4 | bcab | b b | ends match: copy the inside | 1 |
| 5 | 0..4 | abcab | a b | ends differ: 1 + best of dropping one end | 2 |

The whole word needs 2 insertion(s).

The same numbers as a grid (row = l, column = r; blanks are pieces with l > r that are never needed):

| l \ r | 0 | 1 | 2 | 3 | 4 |
|:---|:---:|:---:|:---:|:---:|:---:|
| 0 | 0 | 1 | 2 | 1 | 2 |
| 1 |  | 0 | 1 | 2 | 1 |
| 2 |  |  | 0 | 1 | 2 |
| 3 |  |  |  | 0 | 1 |
| 4 |  |  |  |  | 0 |
