string abcab

| kind | how many | examples |
|---|---:|---|
| substrings (by position) | 15 | ab, bca, abcab |
| distinct substrings | 12 | ab appears twice, counted once |
| subsequences (by position) | 32 | ac, aab, abb |

| t | s | t is a subsequence of s? | t is a substring of s? |
|---|---|:---:|:---:|
| ace | abcde | yes | no |
| cde | abcde | yes | yes |
| aec | abcde | no | no |
| bd | abcde | yes | no |

the one-pass count of abc agrees with listing all subsequences on 400 random strings

| n | substrings n(n+1)/2 | subsequences 2^n |
|---:|---:|---:|
| 5 | 15 | 32 |
| 10 | 55 | 1024 |
| 20 | 210 | 1048576 |
| 30 | 465 | 1073741824 |
