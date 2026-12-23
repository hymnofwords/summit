First problem in a bracket string (0 means balanced):

| text | answer | why |
|---|---:|---|
| `([]{})` | 0 | every closer meets its opener |
| `([)]` | 3 | the ) arrives while [ is on top |
| `())` | 3 | a closer with nothing open |
| `((]` | 3 | wrong type of closer |
| `(()` | 4 | ends with one bracket still open |
| `(empty)` | 0 | nothing to match |

Partners in `{[()()]}` (position of the bracket it pairs with): 0->7 1->6 2->3 3->2 4->5 5->4 6->1 7->0
Deepest nesting: 3.

Postfix expressions (each number is pushed, each operator uses the top two):

| postfix | value |
|---|---:|
| `2 6 3 * +` | 20 |
| `2 6 + 3 *` | 24 |
| `4 1 2 3 * + 5 - *` | 8 |
| `10 4 - 3 -` | 3 |

The stack scan agreed with pair reduction on 20000 random strings (8258 were balanced).
