| what happens | frames on the stack, oldest first |
|---|---|
| program starts | main |
| call scoreOf | main, scoreOf(n=4) |
| call triple | main, scoreOf(n=4), triple(x=5) |
| triple returns 15 | main, scoreOf(n=4) |
| scoreOf returns 14 | main |
