
Input `([]{})`

| read | stack after | verdict |
|---|---|---|
| `(` | `(` |  |
| `[` | `([` |  |
| `]` | `(` | matches `[` |
| `{` | `({` |  |
| `}` | `(` | matches `{` |
| `)` | `(empty)` | matches `(` |
| end | `(empty)` | correct |

Input `([)]`

| read | stack after | verdict |
|---|---|---|
| `(` | `(` |  |
| `[` | `([` |  |
| `)` | `(` | meets `[`: wrong |
