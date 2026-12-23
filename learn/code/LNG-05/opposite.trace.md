| Hour h | `h >= 9 && h <= 17` | `!(h >= 9 && h <= 17)` | `h < 9 \|\| h > 17` | `h < 9 && h > 17` |
|---:|---|---|---|---|
| 8 | false | true | true | false |
| 9 | true | false | false | false |
| 13 | true | false | false | false |
| 17 | true | false | false | false |
| 18 | false | true | true | false |
