```output
variant                                                    seconds
x = (x * 31 + i) % m     (m known only at run time)          0.449
x = (x * 31 + i) % 1000000007   (a constant)                 0.256
x = (x * 31 + i) & 1048575   (a mask)                        0.085
x / 2                                                        0.366
x >> 1                                                       0.371
pass a 100000-element vector by value, 20000 calls           0.129
pass it by const reference, 20000 calls                      0.000
write 300000 lines with endl                                 0.509
write 300000 lines with '\n'                                 0.010
```

Exit code: 0
