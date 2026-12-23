The strip at the start: `··12·7.5⏎kiwi·x9⏎`

| Read | Skipped first | Taken | Variable holds | Still on the strip |
|---|---|---|---|---|
| `cin >> n` | `··` | `12` | n = 12 | `·7.5⏎kiwi·x9⏎` |
| `cin >> price` | `·` | `7.5` | price = 7.5 | `⏎kiwi·x9⏎` |
| `cin >> fruit` | `⏎` | `kiwi` | fruit = kiwi | `·x9⏎` |
| `cin >> letter` | `·` | `x` | letter = x | `9⏎` |
| `cin >> seat` | nothing | `9` | seat = 9 | `⏎` |
