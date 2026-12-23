Nine coins, and coin 7 (unknown to the program) is lighter. A question `? a b m` weighs coins a..a+m-1 against b..b+m-1.

| step | who speaks | line |
|---:|---|---|
| 1 | the judge | `9` |
| 2 | your program | `? 1 4 3` |
| 3 | the judge | `=` |
| 4 | your program | `? 7 8 1` |
| 5 | the judge | `<` |
| 6 | your program | `! 7` |

Two weighings, and 3^2 = 9: the number of coins the program can handle in q weighings is exactly 3^q.
