string education, at most 2 vowels

| right | window | vowels | best so far |
|---:|---|---:|---:|
| 0 | e | 1 | 1 |
| 1 | ed | 1 | 2 |
| 2 | edu | 2 | 3 |
| 3 | educ | 2 | 4 |
| 4 | duca | 2 | 4 |
| 5 | ducat | 2 | 5 |
| 6 | cati | 2 | 5 |
| 7 | tio | 2 | 5 |
| 8 | tion | 2 | 5 |

longest: 5

window scan agrees with checking every substring on 500 random strings

| n | every substring (about n^3/6 steps) | window scan (about 2n steps) |
|---:|---:|---:|
| 100 | 166666 | 200 |
| 1000 | 166666666 | 2000 |
| 100000 | 166666666666666 | 200000 |
