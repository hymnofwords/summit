| Check | t when checked | Is it non-zero? | t after t-- | What happens next |
|---:|---:|---|---:|---|
| 1 | 3 | yes | 2 | solve() runs (test case 1) |
| 2 | 2 | yes | 1 | solve() runs (test case 2) |
| 3 | 1 | yes | 0 | solve() runs (test case 3) |
| 4 | 0 | no | -1 | the loop ends |

solve() ran 3 times. After the loop, t is -1, not 0.
