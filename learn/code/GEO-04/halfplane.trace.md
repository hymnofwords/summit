Box -10..10 with the constraints x >= 0, y >= 0, x + y <= 4, in angle order.

| direction | constraint | deque after |
|:---|:---|:---|
| right | y >= 0 | y>=0 |
| up-left | x + y <= 4 | y>=0, x+y<=4 |
| down | x >= 0 | y>=0, x+y<=4, x>=0 |
| result | triangle | area 8 |
