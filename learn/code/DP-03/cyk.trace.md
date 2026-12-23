Rules: S -> A B, S -> A T, T -> S B, A -> a, B -> b. Word aabb. Each cell lists the nonterminals that can produce those letters (with the number of trees).

| length | letters | which letters | nonterminals |
|:---:|:---:|:---:|:---|
| 1 | a | 0..0 | A  |
| 1 | a | 1..1 | A  |
| 1 | b | 2..2 | B  |
| 1 | b | 3..3 | B  |
| 2 | aa | 0..1 | none |
| 2 | ab | 1..2 | S  |
| 2 | bb | 2..3 | none |
| 3 | aab | 0..2 | none |
| 3 | abb | 1..3 | T  |
| 4 | aabb | 0..3 | S  |

S appears in the cell for the whole word with 1 tree(s), so the word is in the language.
