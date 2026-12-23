Number first, then `getline` straight away:

| Step | Characters used up | Result | Still on the roll |
|---|---|---|---|
| `cin >> n` | `2` | n = 2 | `⏎Red·Moon⏎Home⏎` |
| `getline(cin, s)` | `⏎` | s is **empty** | `Red·Moon⏎Home⏎` |
| `getline(cin, s)` | `Red·Moon⏎` | s = `Red·Moon` | `Home⏎` |

With `cin >> ws` after the number:

| Step | Characters used up | Result | Still on the roll |
|---|---|---|---|
| `cin >> n` | `2` | n = 2 | `⏎Red·Moon⏎Home⏎` |
| `cin >> ws` | `⏎` | no variable changes | `Red·Moon⏎Home⏎` |
| `getline(cin, s)` | `Red·Moon⏎` | s = `Red·Moon` | `Home⏎` |
| `getline(cin, s)` | `Home⏎` | s = `Home` | nothing |

