| step | what happens | stack, bottom first |
|---:|---|---|
| 1 | call factorial(4) | factorial(4) |
| 2 | call factorial(3) | factorial(4), factorial(3) |
| 3 | call factorial(2) | factorial(4), factorial(3), factorial(2) |
| 4 | call factorial(1) | factorial(4), factorial(3), factorial(2), factorial(1) |
| 5 | factorial(1) returns 1 | factorial(4), factorial(3), factorial(2), factorial(1) |
| 6 | factorial(2) returns 2 | factorial(4), factorial(3), factorial(2) |
| 7 | factorial(3) returns 6 | factorial(4), factorial(3) |
| 8 | factorial(4) returns 24 | factorial(4) |
