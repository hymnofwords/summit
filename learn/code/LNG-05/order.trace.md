| Expression | Called in this order | Promised by C++? |
|---|---|---|
| `A() + B() * C()` | ABC | no |
| `both(A(), B())` | BA | no |
| `max(A(), B())` | BA | no |
| `cout << A() << B()` | AB | yes, since C++17 |
| `A() && B(), A is false` | A | yes |
| `A() ? B() : C(), A is true` | AB | yes |
