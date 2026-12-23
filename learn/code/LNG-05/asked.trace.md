| Condition | Asked | Result |
|---|---|---|
| no `&&` yes | first | false |
| yes `&&` no | first, second | false |
| yes `\|\|` no | first | true |
| no `\|\|` yes | first, second | true |
| no `&&` yes `\|\|` yes | first, third | true |
