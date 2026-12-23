| mistake | plain `-O2` build | checking build |
|---|---|---|
| `int` overflow: 2147483647 + 1 | ran on: x = -2147483648 | stopped, no message (exit code 0xC000001D) |
| shift by 40 bits: `1 << 40` | ran on: 1 << 40 = 256 | stopped, no message (exit code 0xC000001D) |
| `vector` read at index 5 of 5 | ran on: v[5] is garbage from outside the array | stopped with a message (exit code 0xC0000409) |
| plain array `a[5]` of 5 | ran on: a[5] is garbage from outside the array | stopped, no message (exit code 0xC000001D) |
| heap array read through a pointer | ran on: p[5] is garbage from outside the array | ran on: p[5] is garbage from outside the array |
