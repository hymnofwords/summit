```output
Each row doubles n. Times are wall-clock seconds on this machine.

work                                 n     seconds    x previous
one pass: add them up         10000000       0.006
                              20000000       0.014          2.2x
                              40000000       0.028          2.0x
                              80000000       0.055          1.9x

sort                            500000       0.024
                               1000000       0.049          2.0x
                               2000000       0.105          2.1x
                               4000000       0.219          2.1x

all pairs                         4000       0.005
                                  8000       0.019          3.7x
                                 16000       0.080          4.2x
                                 32000       0.315          3.9x

(checksum 421)
```

Exit code: 0
