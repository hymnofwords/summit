Input: `4·9·2⏎`

| Attempt | Result | x afterwards | `cin.eof()` | `cin.fail()` | Does `while (cin >> x)` run its body? |
|---:|---|---:|---|---|---|
| 1 | read a number | 4 | false | false | yes |
| 2 | read a number | 9 | false | false | yes |
| 3 | read a number | 2 | false | false | yes |
| 4 | nothing to read | 2 | true | true | no, the loop ends |

Input: `4·9·2`

| Attempt | Result | x afterwards | `cin.eof()` | `cin.fail()` | Does `while (cin >> x)` run its body? |
|---:|---|---:|---|---|---|
| 1 | read a number | 4 | false | false | yes |
| 2 | read a number | 9 | false | false | yes |
| 3 | read a number | 2 | true | false | yes |
| 4 | nothing to read | 2 | true | true | no, the loop ends |

